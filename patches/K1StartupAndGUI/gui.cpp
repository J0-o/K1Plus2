#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <cstring>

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
    if (_stricmp(path, "chitin.key") == 0) {
        active = exists("k1k2-gui\\chitin.key");
        if (active) frame[2] = reinterpret_cast<uintptr_t>("k1k2-gui\\chitin.key");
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
