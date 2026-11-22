#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>

struct ResRef { char name[16]; };

static bool usingK1Data() {
    static const bool active = [] {
        wchar_t exe[32768];
        const DWORD length = GetModuleFileNameW(nullptr, exe, _countof(exe));
        if (!length || length >= _countof(exe)) return false;
        std::error_code error;
        const auto root = std::filesystem::path(exe).parent_path() / L"swkotor";
        return std::filesystem::equivalent(L".", root, error);
    }();
    return active;
}

// K1 DLG Sound names already identify the exact recording, including any digit.
extern "C" int __cdecl KeepAuthoredVoiceName() {
    return usingK1Data();
}

extern "C" int __cdecl UseDialogueSound(uint8_t* entry, void* gff, void* node) {
    if (!usingK1Data()) return 0;

    // Let the engine apply its voice fallback and wait flags after reading Sound.
    using Read = ResRef* (__thiscall*)(void*, ResRef*, void*, const char*, int*, const ResRef*);
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    const auto read = reinterpret_cast<Read>(base + 0x224FA0);
    ResRef empty{};
    int present = 0;
    read(gff, reinterpret_cast<ResRef*>(entry + 0x80), node, "Sound", &present, &empty);
    return 1;
}

// Both callers supply a CExoString containing the unqualified voice ResRef.
static void formatVoicePath(char (&path)[64], const char* name) {
    if (!name) name = "";
    if (std::strlen(name) == 16 && (name[0] == 'n' || name[0] == 'N') && name[1] != '_') {
        std::snprintf(path, sizeof(path), "HD0:streamwaves\\%.5s\\%.6s\\%s", name + 1, name + 6, name);
    } else {
        std::snprintf(path, sizeof(path), "HD0:streamwaves\\%.16s", name);
    }
}

extern "C" int __cdecl ResolveVoicePath(void* exoString) {
    if (!usingK1Data()) return 0;

    char path[64];
    formatVoicePath(path, *static_cast<const char* const*>(exoString));
    using Assign = void* (__thiscall*)(void*, const char*);
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    reinterpret_cast<Assign>(base + 0x2059E0)(exoString, path);
    return 1;
}
