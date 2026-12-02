#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <cstdio>
#include <cwchar>
#include <set>
#include <utility>

using Word = uintptr_t;
static_assert(sizeof(Word) == 4);
static Word base, imageSize;

struct ExoString {
    const char* text;
    Word capacity;
    template<size_t N> constexpr ExoString(const char (&value)[N]) : text(value), capacity(N) {}
};

enum class Kind { RowIndex, RowName, ColIndex, ColName };
struct Check { unsigned column; const char* header; const char* value; };
struct Rule {
    const char* table;
    Kind kind;
    const char* sourceName;
    Word sourceIndex, targetIndex, rows, columns;
    ExoString targetLabel;
    unsigned count;
    Check checks[5];
};
struct Site { Word call, reader, slot; Kind kind; const char* name; Word index; };
#include "redirect-data.h"

// The two loaded C2DA representations used by the stock reader. In packed
// tables the labels share a pool and cell strings have a separate pool.
struct Table {
    char prefix[12], name[16], defaultString[8];
    Word rows, columns, reserved;
    const ExoString *rowNames, *colNames;
    const ExoString* const* cells;
    Word packed;
    const char* values;
    const uint16_t* offsets;
    const char* labels;
    const uint16_t *rowOffsets, *colOffsets;

    const char* label(bool column, Word index) const {
        if (packed) {
            auto offsets = column ? colOffsets : rowOffsets;
            return offsets && labels ? labels + offsets[index] : nullptr;
        }
        auto names = column ? colNames : rowNames;
        return names ? names[index].text : nullptr;
    }

    const char* cell(Word row, Word col) const {
        if (packed) return values && offsets ? values + offsets[row * columns + col] : nullptr;
        return cells && cells[row] ? cells[row][col].text : nullptr;
    }
};
static_assert(offsetof(Table, rows) == 0x24 && offsetof(Table, colOffsets) == 0x50);

static bool same(const char* actual, const char* expected) {
    return actual && _stricmp(actual, expected) == 0;
}

static bool targetMatches(const Table& t, const Rule& r) {
    if (t.rows != r.rows || t.columns != r.columns) return false;
    bool col = r.kind == Kind::ColIndex || r.kind == Kind::ColName;
    if (r.targetIndex >= (col ? t.columns : t.rows) ||
        !same(t.label(col,r.targetIndex), r.targetLabel.text)) return false;
    for (unsigned i = 0; i < r.count; ++i) {
        const auto& c = r.checks[i];
        if (c.column >= t.columns || !same(t.label(true,c.column), c.header)) return false;
        const char* value = t.cell(r.targetIndex,c.column);
        if (!same(value ? value : "", c.value)) return false;
    }
    // A named lookup takes the first match. A mod can introduce duplicates.
    if (r.kind == Kind::RowName || r.kind == Kind::ColName) {
        for (Word i = 0; i < r.targetIndex; ++i)
            if (same(t.label(col,i),r.targetLabel.text)) return false;
    }
    return true;
}

// Report each applied site/rule pair once per launch, including its original
// operand. Failure to open or write the diagnostic file cannot affect the fix.
static INIT_ONCE logOnce = INIT_ONCE_STATIC_INIT;
static SRWLOCK logLock = SRWLOCK_INIT;
static HANDLE logFile = INVALID_HANDLE_VALUE;
static std::set<std::pair<Word, unsigned>> logged;

static BOOL CALLBACK openLog(PINIT_ONCE, PVOID, PVOID*) {
    wchar_t path[32768];
    DWORD n = GetModuleFileNameW(nullptr,path,_countof(path));
    if (n && n < _countof(path)) {
        wchar_t* leaf = wcsrchr(path,L'\\');
        if (leaf && wcscpy_s(leaf+1,_countof(path)-(leaf+1-path),L"k1-2da-redirects.tsv") == 0)
            logFile = CreateFileW(path,GENERIC_WRITE,FILE_SHARE_READ,nullptr,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
    }
    if (logFile != INVALID_HANDLE_VALUE) {
        static const char header[] = "producer_or_call_va\ttable\taxis\tkey_type\tstock_k2\tapplied_k1\r\n";
        DWORD written;
        WriteFile(logFile,header,sizeof(header)-1,&written,nullptr);
    }
    return TRUE;
}

static void startLog() {
    DWORD error = GetLastError();
    InitOnceExecuteOnce(&logOnce,openLog,nullptr,nullptr);
    SetLastError(error);
}

static void record(const Site& s, const Rule& r) noexcept {
    DWORD error = GetLastError();
    if (logFile != INVALID_HANDLE_VALUE) {
        AcquireSRWLockExclusive(&logLock);
        try {
            if (logged.emplace(s.call,static_cast<unsigned>(&r-rules)).second) {
                char line[256];
                bool row = s.kind == Kind::RowName || s.kind == Kind::RowIndex;
                int len = s.name
                    ? snprintf(line,sizeof(line),"%08X\t%s\t%s\tname\t%s\t%s\r\n",
                               s.call,r.table,row ? "row" : "column",s.name,r.targetLabel.text)
                    : snprintf(line,sizeof(line),"%08X\t%s\t%s\tindex\t%u\t%u\r\n",
                               s.call,r.table,row ? "row" : "column",s.index,r.targetIndex);
                DWORD written;
                if (len > 0 && static_cast<size_t>(len) < sizeof(line))
                    WriteFile(logFile,line,len,&written,nullptr);
            }
        } catch (...) {}
        ReleaseSRWLockExclusive(&logLock);
    }
    SetLastError(error);
}

static void redirect(const Table* t, const Site& s, Word& arg) {
    startLog();
    if (!t) return;
    bool named = s.kind == Kind::RowName || s.kind == Kind::ColName;
    if (named) {
        if (!arg || !same(reinterpret_cast<const ExoString*>(arg)->text,s.name)) return;
    } else if (arg != s.index) return;  // Includes operands already patched to K1.
    auto r = std::lower_bound(std::begin(rules), std::end(rules), t->name,
        [](const Rule& rule, const char* name) { return _strnicmp(rule.table,name,16) < 0; });
    for (; r != std::end(rules) && _strnicmp(r->table,t->name,16) == 0; ++r) {
        if (r->kind != s.kind || (named ? !same(r->sourceName,s.name) : r->sourceIndex != arg)) continue;
        if (targetMatches(*t,*r)) {
            // Name arguments are borrowed const references. Replace only the
            // callee argument with a DLL-lifetime string; caller retains ownership.
            arg = named ? reinterpret_cast<Word>(&r->targetLabel) : r->targetIndex;
            record(s,*r);
        }
        return;
    }
}

static Word caller(Word ret) {
    Word rva = ret - base;
    return rva >= 5 && rva < imageSize ? rva + 0x400000 - 5 : 0;
}
static bool calls(Word ret, Word reader) {
    const auto* p = reinterpret_cast<const BYTE*>(ret - 5);
    Word rel;
    memcpy(&rel,p+1,4);
    return *p == 0xe8 && ret + rel == base + reader - 0x400000;
}

extern "C" void __cdecl RedirectLookup(Word* frame, const Table* table) {
    Word call = caller(frame[1]);
    auto s = std::lower_bound(std::begin(sites),std::end(sites),call,
        [](const Site& site, Word addr) { return site.call < addr; });
    for (; s != std::end(sites) && s->call == call; ++s)
        if (calls(frame[1],s->reader)) redirect(table,*s,frame[s->slot]);
}

extern "C" void __cdecl RedirectIcon(Word* frame, const void* effect) {
    // Convert at the native mastery writer, before the effect can be copied,
    // serialized, or compared. Other slot-zero writers share this setter.
    static constexpr Site mastery{0x74c89a,0x734b40,3,Kind::RowIndex,nullptr,62};
    if (caller(frame[1]) != mastery.call || frame[2] != 0 || frame[3] != mastery.index ||
        !calls(frame[1],mastery.reader) || !effect ||
        *reinterpret_cast<const uint16_t*>(static_cast<const BYTE*>(effect)+8) != 67) return;
    // Same rules -> 2DA array -> effecticon path used by OnApplyEffectIcon.
    auto rulesObject = *reinterpret_cast<Word*>(base + (0xa11c30 - 0x400000));
    if (!rulesObject) return;
    auto arrays = *reinterpret_cast<Word*>(rulesObject+0x130);
    if (!arrays) return;
    auto table = *reinterpret_cast<const Table* const*>(arrays+0x124);
    if (table && _strnicmp(table->name,"effecticon",16) == 0) redirect(table,mastery,frame[3]);
}

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        base = reinterpret_cast<Word>(GetModuleHandleW(nullptr));
        auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
        imageSize = reinterpret_cast<const IMAGE_NT_HEADERS*>(base+dos->e_lfanew)->OptionalHeader.SizeOfImage;
    }
    if (reason == DLL_PROCESS_DETACH && logFile != INVALID_HANDLE_VALUE) CloseHandle(logFile);
    return TRUE;
}
