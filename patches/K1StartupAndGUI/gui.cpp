#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <cstring>
#include <cwchar>

namespace {
#include "menu-sources.h"

bool active = false;
// Use the high byte to mark K2 menu rows in the cache.
constexpr uint32_t menuCacheTag = 0xFE000000;
template<size_t N>
bool contains(const uintptr_t (&sources)[N], uintptr_t caller) {
    return std::binary_search(std::begin(sources), std::end(sources), caller);
}

struct ExoString {
    const char* text;
    uint32_t capacity;
};
constexpr char fallbackName[] = "TEXTUREPACKS:k1k2gui";
constexpr ExoString fallbackPack{fallbackName, sizeof(fallbackName)};
constexpr unsigned guiSlot = 2;

// The engine copies the table name from this borrowed string.
struct ResourceManager {
    void* self;
    int (__thiscall *add)(void*, const ExoString*, unsigned);
    int (__thiscall *remove)(void*, const ExoString*);
};
ResourceManager resourceManager() {
    const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    return {*reinterpret_cast<void**>(base + 0x611bf0),
            reinterpret_cast<decltype(ResourceManager::add)>(base + 0x21af20),
            reinterpret_cast<decltype(ResourceManager::remove)>(base + 0x21b010)};
}

bool exists(const char* name) {
    DWORD attr = GetFileAttributesA(name);
    return attr != INVALID_FILE_ATTRIBUTES && !(attr & FILE_ATTRIBUTE_DIRECTORY);
}

constexpr ExoString guiDrive{"K2GUI", sizeof("K2GUI")};
constexpr ExoString gameRoot{"..\\", sizeof("..\\")};
constexpr ExoString guiKey{"K2GUI:chitin", sizeof("K2GUI:chitin")};
constexpr ExoString guiOverride{"K2GUI:Override", sizeof("K2GUI:Override")};

const ExoString* guiCompanion(const uintptr_t* frame) {
    const auto* name = reinterpret_cast<const ExoString*>(frame[2]);
    if (!name->text) return nullptr;
    if (frame[3] == 1 && !_stricmp(name->text, "HD0:chitin")) return &guiKey;
    if (frame[3] == 2 && !_stricmp(name->text, "OVERRIDE:")) return &guiOverride;
    return nullptr;
}

// Open a separate K2 talk table for menu text.
struct LayoutTalkTable {
    alignas(4) uint8_t table[0x58]{};
    bool opened;
    explicit LayoutTalkTable(uintptr_t image) {
        using Construct = void (__thiscall*)(void*);
        using AddFile = int (__thiscall*)(void*, const ExoString*, int);
        constexpr char path[] = "HD0:..\\dialog";
        const ExoString name{path, sizeof(path)};
        reinterpret_cast<Construct>(image + 0x227590)(table);
        opened = reinterpret_cast<AddFile>(image + 0x228430)(table, &name, 0) != 0;
    }
    ~LayoutTalkTable() {
        const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
        using Destroy = void (__thiscall*)(void*);
        reinterpret_cast<Destroy>(image + 0x227640)(table);
    }
};
}

extern "C" HMODULE __cdecl CursorResourceModule(unsigned id) {
    // Keep the resource mapping for the lifetime of the game's shared cursor handles.
    static const HMODULE k1 = []() -> HMODULE {
        wchar_t path[32768];
        const DWORD length = GetModuleFileNameW(nullptr, path, std::size(path));
        if (!length || length >= std::size(path)) return nullptr;
        wchar_t* slash = std::wcsrchr(path, L'\\');
        constexpr wchar_t suffix[] = L"swkotor\\swkotor.exe";
        if (!slash || (slash + 1 - path) + std::size(suffix) > std::size(path)) return nullptr;
        std::copy_n(suffix, std::size(suffix), slash + 1);
        return LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    }();
    if (k1 && FindResourceW(k1, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(12))) // RT_GROUP_CURSOR
        return k1;
    return GetModuleHandleW(nullptr);
}

extern "C" void __cdecl QueueLegalMovie(void* const* frame) {
    static constexpr ExoString movie{"legal", sizeof("legal")};
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    using AddMovie = int (__thiscall*)(void*, const ExoString*, int);
    auto* client = frame[-(0x58 / 4)];
    reinterpret_cast<AddMovie>(image + 0x4D510)(client, &movie, 1);
}

extern "C" void __cdecl MatchCheckboxTextColor(uint8_t* const* frame) {
    auto* checkbox = frame[-3];
    const auto* textColor = checkbox + 0x178 + 0x1C;
    // Normal, highlighted, checked, and checked-highlighted icon tints.
    constexpr size_t iconColors[] = {0x98, 0x110, 0x200, 0x278};
    for (auto offset : iconColors)
        std::memcpy(checkbox + offset, textColor, 3 * sizeof(float));
}

extern "C" void __cdecl SetActiveTabColors(const uintptr_t* frame) {
    constexpr int tabCount = 8;
    const auto panel = reinterpret_cast<const uint8_t*>(frame[-2]);
    const auto selected = frame[2];
    if (selected >= tabCount || *reinterpret_cast<const int*>(panel + 0x28) < 2 * tabCount)
        return;
    const auto controls = *reinterpret_cast<uint8_t* const* const*>(panel + 0x24);
    constexpr float blue[] = {0, 175.f / 255, 1};
    constexpr float green[] = {0, 192.f / 255, 20.f / 255};
    constexpr float yellow[] = {1, 1, 31.f / 255};
    // top_p IDs 0-7 are the icon labels and 8-15 are their button borders.
    for (int tab = 0; tab < tabCount; ++tab) {
        const bool activeTab = static_cast<uintptr_t>(tab) == selected;
        const auto color = activeTab ? green : blue;
        auto icon = controls[tab];
        auto button = controls[tab + tabCount];
        if (icon && button) {
            std::memcpy(icon + 0x88, color, sizeof(blue));
            std::memcpy(icon + 0x170, color, sizeof(blue));
            std::memcpy(button + 0x98, color, sizeof(blue));
            std::memcpy(button + 0x110, activeTab ? green : yellow, sizeof(blue));
        }
    }
}

extern "C" void __cdecl SetSaveButtonColors(uint8_t* panel, const uintptr_t* frame) {
    struct Color { float red, green, blue; };
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    const auto entry = reinterpret_cast<const uint8_t*>(frame[-9]);
    const auto flags = *reinterpret_cast<const uint32_t*>(entry + 0x1D0);
    const bool saveMode = (panel[0x68] & 1) != 0;
    const auto* cancel = panel + 0x10C0;
    const auto& text = *reinterpret_cast<const Color*>(cancel + 0x178 + 0x2C);
    const auto& border = *reinterpret_cast<const Color*>(cancel + 0x98);
    const auto& disabled = *reinterpret_cast<const Color*>(image + 0x6134AC);
    using SetDefaultColor = void (__thiscall*)(void*, const Color*);
    const auto setText = reinterpret_cast<SetDefaultColor>(image + 0x515510);
    auto apply = [&](uint8_t* button, bool available) {
        setText(button + 0x178, available ? &text : &border);
        *reinterpret_cast<Color*>(button + 0x98) = available ? border : disabled;
    };
    apply(panel + 0xEF0, saveMode || (flags & 0x20) == 0);
    apply(panel + 0x1290, (flags & 1) != 0);
}

// Mount the K2 table first so the nested Override keeps priority.
extern "C" void __cdecl MountGuiResources(uintptr_t* frame, void* manager) {
    const auto* mount = guiCompanion(frame);
    if (!mount || !exists("..\\chitin.key") || !exists("chitin.key")) return;
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    auto base = *reinterpret_cast<uint8_t**>(image + 0x611BE8);
    auto aliases = *reinterpret_cast<void**>(base + 0x0C);
    using GetPath = const ExoString* (__thiscall*)(void*, const ExoString*, int);
    using AddAlias = void (__thiscall*)(void*, const ExoString*, const ExoString*);
    auto path = reinterpret_cast<GetPath>(image + 0x20B820)(aliases, &guiDrive, 0);
    if (!path->text || !*path->text)
        reinterpret_cast<AddAlias>(image + 0x20B800)(aliases, &guiDrive, &gameRoot);
    using AddTable = int (__thiscall*)(void*, const ExoString*, unsigned, unsigned);
    int loaded = reinterpret_cast<AddTable>(image + 0x21B0B0)(manager, mount, frame[3], 0);
    if (mount == &guiKey) active = loaded != 0;
}

// Release the companion table when the engine removes its campaign table.
extern "C" void __cdecl UnmountGuiResources(uintptr_t* frame, void* manager) {
    const auto* mount = guiCompanion(frame);
    if (!mount) return;
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    using RemoveTable = int (__thiscall*)(void*, const ExoString*, unsigned);
    reinterpret_cast<RemoveTable>(image + 0x21CB30)(manager, mount, frame[3]);
}

// An empty resource name makes AddKey skip this entry during indexing.
extern "C" void __cdecl FilterGuiResource(uintptr_t* frame, const uint8_t* table) {
    const auto* name = reinterpret_cast<const ExoString*>(table + 0x20)->text;
    if (!name) return;
    const bool layout = static_cast<uint16_t>(frame[3]) == 2047;
    const bool skip = layout ? active && !_stricmp(name, "HD0:chitin")
                             : (!_stricmp(name, guiKey.text) || !_stricmp(name, guiOverride.text));
    static const char emptyResRef[16]{};
    if (skip) frame[2] = reinterpret_cast<uintptr_t>(emptyResRef);
}

// Both texture hooks read arguments from the engine stack frame.
extern "C" int __cdecl MountTexturePack(uintptr_t* frame) {
    const auto manager = resourceManager();
    const auto* pack = reinterpret_cast<const ExoString*>(frame[3]);
    // Mount K1 textures last so the engine searches them first.
    const bool fallback = active && static_cast<uint8_t>(frame[2]) == guiSlot &&
                          manager.add(manager.self, &fallbackPack, 2);
    const int loaded = manager.add(manager.self, pack, 2);
    if (!loaded && fallback) manager.remove(manager.self, &fallbackPack);
    return loaded;
}

extern "C" int __cdecl UnmountTexturePack(uintptr_t* frame) {
    const auto manager = resourceManager();
    const auto* pack = reinterpret_cast<const ExoString*>(frame - 5);
    const int removed = manager.remove(manager.self, pack);
    if (removed && active && static_cast<uint8_t>(frame[2]) == guiSlot)
        manager.remove(manager.self, &fallbackPack);
    return removed;
}

// The file hook reads the path and mode from the fopen stack frame.
extern "C" void __cdecl RouteGuiFile(uintptr_t* frame) {
    auto path = reinterpret_cast<const char*>(frame[2]);
    auto mode = reinterpret_cast<const char*>(frame[3]);
    if (!path || !mode || mode[0] != 'r' || strchr(mode, '+')) return;
    if (path[0] == '.' && path[1] == '\\') path += 2;
    if ((!_stricmp(path, "override/custom.txt") || !_stricmp(path, "override\\custom.txt")) &&
        !exists(path) && exists("..\\Override\\custom.txt")) {
        frame[2] = reinterpret_cast<uintptr_t>("..\\Override\\custom.txt");
    } else if (active && _stricmp(path, "texturepacks\\k1k2gui.erf") == 0) {
        frame[2] = reinterpret_cast<uintptr_t>("..\\TexturePacks\\swpc_tex_gui.erf");
    }
}

// Give K1 and K2 separate cache entries when they share a row number.
extern "C" void __cdecl KeyMenuCache(uintptr_t* frame) {
    if (!active) return;
    // Clear any existing menu tag before classifying the row.
    if ((frame[3] & 0xFF000000) == menuCacheTag) frame[3] &= 0x00FFFFFF;
    if (frame[3] > 0x00FFFFFF) return;
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    auto caller = frame[1] - image;
    if (caller == 0xDDD3) { // Follow the GetGUIString wrapper to its caller.
        const auto* wrapper = reinterpret_cast<const uintptr_t*>(frame[0]);
        caller = wrapper[1] - image;
    }
    if (contains(cachedLabels, caller)) frame[3] |= menuCacheTag;
}

// Fetch reads the selected talk table from the stack slot at EBP - 0x0C.
extern "C" uint32_t __cdecl SelectMenuTalkTable(uintptr_t* frame, void* receiver) {
    frame[-3] = reinterpret_cast<uintptr_t>(receiver);
    auto& row = frame[2];
    if (!active) return row;
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    if (receiver != *reinterpret_cast<void**>(image + 0x611C10)) return row;
    auto caller = frame[1] - image;
    const uintptr_t* sourceFrame = frame;
    if (caller == 0x5152ED || caller == 0x227EA2) { // SetStrRef or GetSimpleString
        sourceFrame = reinterpret_cast<const uintptr_t*>(frame[0]);
        caller = sourceFrame[1] - image;
    }
    if (caller == 0x4A92D && (row & 0xFF000000) == menuCacheTag) {
        row &= 0x00FFFFFF;
    } else if (contains(forwarders, caller)) {
        const auto* producer = reinterpret_cast<const uintptr_t*>(sourceFrame[0]);
        if (!contains(forwardedLabels, producer[1] - image)) return row;
    } else if (contains(classNames, caller)) {
        // K1 Starting Classes replaces these three native K2 literals.
        if (row < 353 || row > 355) return row;
    } else if (caller == 0x1DEF79) {
        // KPM can replace the default K2 class descriptions at startup.
        if (row < 0xBB9F || row > 0xBBA1) return row;
    } else if (!contains(labels, caller)) {
        return row;
    }
    static LayoutTalkTable menu(image);
    if (menu.opened) {
        frame[-3] = reinterpret_cast<uintptr_t>(menu.table);
    } else {
        row = UINT32_MAX;
    }
    return row;
}
