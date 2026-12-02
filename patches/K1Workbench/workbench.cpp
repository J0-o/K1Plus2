#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>

namespace {
using Bytes = unsigned char*;

template<class T>
T& field(Bytes object, int offset) {
    return *reinterpret_cast<T*>(object + offset);
}

struct Slot {
    int type;
    const char* icon;
    int label;
};

constexpr Slot slots[][4] = {
    {{0, "i_powerc", 36977}, {-1, "i_colorc", 36978}, {0, "i_powerc", 36977}},
    {{4, "i_scope", 32487}, {5, "i_energy", 32488}, {6, "i_beam", 32489}, {7, "i_hair", 32490}},
    {{1, "i_vcell", 32493}, {2, "i_durasteel", 32494}, {3, "i_imp_eng", 32495}},
    {{8, "i_armorrein", 32491}, {9, "i_armorrein", 32492}}
};
constexpr int counts[] = {3, 4, 3, 2};

const Slot& panelSlot(Bytes panel, int index) {
    static constexpr Slot empty{-2, "", 0};
    const unsigned mode = unsigned(panel[0x3d2c]) - 1;
    if (mode >= 4 || unsigned(index) >= unsigned(counts[mode])) return empty;
    return slots[mode][index];
}

Bytes selected(Bytes panel) {
    return field<Bytes>(panel, 0x3d34);
}

template<class Visit>
void visitRows(Bytes item, Visit visit) {
    for (int bank = 0; bank < 2; ++bank) {
        const auto properties = field<Bytes>(item, 0x290 + bank * 4);
        const int count = field<int>(item, 0x288 + bank * 4);
        for (int i = 0; i < count; ++i) {
            const unsigned row = properties[i * 0x1c + 0x11];
            if (row < 32) visit(row);
        }
    }
}

uint32_t authoredRows(Bytes item) {
    uint32_t rows = 0;
    visitRows(item, [&](unsigned row) { rows |= uint32_t{1} << row; });
    return rows;
}

int upgradeType(Bytes table, int row) {
    if (!table || row >= field<int>(table, 0x24)) return -1;
    struct ExoString { const char* text; unsigned capacity; };
    static constexpr ExoString column{"UpgradeType", sizeof("UpgradeType")};
    using GetInt = int (__thiscall*)(void*, int, const ExoString*, int*);
    static const auto getInt = reinterpret_cast<GetInt>(
        reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr)) + 0x221790);
    int value = -1;
    return getInt(table, row, &column, &value) ? value : -1;
}

int category(int type) {
    if (type == 0) return 1;
    if (type >= 1 && type <= 3) return 3;
    if (type >= 4 && type <= 7) return 2;
    if (type == 8 || type == 9) return 4;
    return 0;
}

void filterRow(Bytes item, int row, int& type) {
    if (unsigned(row) >= 32 || !(authoredRows(item) & (uint32_t{1} << row))) type = -2;
}

void showControl(Bytes panel, int offset, bool show) {
    auto& flags = field<unsigned>(panel, offset + 0x48);
    flags = (flags & ~2u) | (show ? 2u : 0u);
}
}

extern "C" int __cdecl ClassifyHost(Bytes frame) {
    auto item = field<Bytes>(frame, -12);
    auto table = field<Bytes>(frame, 8);
    int result = 0;
    visitRows(item, [&](unsigned row) {
        const int mode = category(upgradeType(table, row));
        if (mode) result = mode;
    });
    field<unsigned char>(frame, -1) = static_cast<unsigned char>(result);
    return 1;
}

extern "C" void __cdecl OpenSlots(Bytes frame) {
    auto panel = field<Bytes>(frame, -0x150);
    auto item = selected(panel);
    const int mode = panel[0x3d2c];
    if (mode == 2) {
        field<Bytes>(frame, -0x50) = panel + 0x17f8;
    }
    auto installed = reinterpret_cast<int*>(item + 0x2f4);
    for (int i = 0; i < 6; ++i) installed[i] = -1;
    const auto mask = field<uint32_t>(item, 0x2d4) & authoredRows(item);
    for (int row = 0; row < 32; ++row) {
        if (!(mask & (uint32_t{1} << row))) continue;
        const int type = upgradeType(field<Bytes>(panel, 0x3db4), row);
        for (int i = 0; i < counts[mode - 1]; ++i) {
            if (type < 0 || panelSlot(panel, i).type != type || installed[i] != -1) continue;
            installed[i] = row;
            break;
        }
    }
}

extern "C" void __cdecl ShowSlots(Bytes frame) {
    auto panel = field<Bytes>(frame, -0xa8);
    const int mode = panel[0x3d2c];
    if (mode != 1 && mode != 2) return;
    for (int i = 0; i < 6; ++i) {
        showControl(panel, 0x7a8 + i * 0x1d0, i < counts[mode - 1]);
        showControl(panel, 0x17f8 + i * 0x148, i < counts[mode - 1]);
    }
    if (mode == 2) {
        for (int i = 0; i < 3; ++i) {
            showControl(panel, 0x1288 + i * 0x1d0, false);
            showControl(panel, 0x1fa8 + i * 0x148, false);
        }
    }
}

extern "C" int __cdecl FindPanelSlot(Bytes frame) {
    auto panel = field<Bytes>(frame, -0x150);
    const int row = field<int>(frame, -0x30);
    int type = field<int>(frame, -0x40);
    filterRow(selected(panel), row, type);
    const int end = field<int>(frame, -0x54);
    int slot = field<int>(frame, -0x34);
    for (; slot < end; ++slot) {
        if (type >= 0 && panelSlot(panel, slot).type == type &&
            !field<Bytes>(panel, 0x3d54 + slot * 4)) break;
    }
    field<int>(frame, -0x2c) = slot;
    return 1;
}

extern "C" void __cdecl FilterCrystal(Bytes frame) {
    filterRow(selected(field<Bytes>(frame, -0x16c)), field<int>(frame, -0x28), field<int>(frame, -0x3c));
}

extern "C" void __cdecl FilterPart(Bytes frame) {
    auto panel = field<Bytes>(frame, -0x16c);
    field<int>(frame, -0x68) = panelSlot(panel, field<int>(frame, -0x10)).type;
    filterRow(selected(panel), field<int>(frame, -0x64), field<int>(frame, -0x70));
}

extern "C" uintptr_t __cdecl SlotIcon(Bytes frame) {
    return reinterpret_cast<uintptr_t>(panelSlot(field<Bytes>(frame, -0x80), field<int>(frame, -0x18)).icon);
}

extern "C" void __cdecl SlotLabel(Bytes frame) {
    field<int>(frame, -0x18) = panelSlot(field<Bytes>(frame, -0xa8), field<int>(frame, -0x14)).label;
}

extern "C" void __cdecl InstallPart(Bytes frame) {
    auto item = selected(field<Bytes>(frame, -0xcc));
    const unsigned row = field<unsigned>(frame, -0x50);
    if (row < 32) field<uint32_t>(item, 0x2d4) |= uint32_t{1} << row;
}

extern "C" void __cdecl RemovePart(Bytes frame) {
    auto item = selected(field<Bytes>(frame, -0xcc));
    const int slot = field<int>(frame, -0x18);
    const unsigned row = field<unsigned>(item, 0x2f4 + slot * 4);
    if (row < 32) field<uint32_t>(item, 0x2d4) &= ~(uint32_t{1} << row);
}

