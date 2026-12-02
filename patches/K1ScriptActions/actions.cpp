#include <cstdint>

extern "C" void __cdecl RouteScriptAction(unsigned char* frame) {
    auto& id = *reinterpret_cast<std::uint16_t*>(frame - 0x74);
    const unsigned char argc = frame[-0x69];
    switch (id) {
    case 768: if (argc == 0) id = 805; break; // IsMoviePlaying
    case 769: if (argc == 2) id = 806; break; // QueueMovie
    case 770: id = 807; break; // PlayMovieQueue
    case 771: if (argc == 1) id = 808; break; // YavinHackCloseDoor
    }
}
