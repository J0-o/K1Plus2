#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cstdint>

extern "C" void __cdecl ResumeAppearanceAnimation(void* creature, uint16_t current, uint16_t looping) {
    const auto image = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    using Abort = int (__thiscall*)(void*, int);
    using Predicate = int (__thiscall*)(void*, uint16_t);
    using SetAnimation = int (__thiscall*)(void*, uint16_t, int, int);
    const auto abortFireForget = reinterpret_cast<Abort>(image + 0x75460);
    const auto isLooping = reinterpret_cast<Predicate>(image + 0x74660);
    const auto isStationary = reinterpret_cast<Predicate>(image + 0x74420);
    const auto setAnimation = reinterpret_cast<SetAnimation>(image + 0x72B00);

    abortFireForget(creature, 0);
    const auto next = isLooping(creature, current) == 1 || !isStationary(creature, current)
        ? current : looping;
    setAnimation(creature, next, 0, 0);
}
