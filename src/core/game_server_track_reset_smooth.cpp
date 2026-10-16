#include "game_server_track_reset.h"
#include "../physics/track_surface_population.h"

namespace nr2003::core {
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::surface_milli_006ea67c;

// NR2003.exe 0051BDE0, 27 bytes. The second output pointer remains a late incoming-word read.
__declspec(noinline) std::uint32_t __thiscall TrackResetChannels::read_0051bde0(void*, void*) {
    struct Capture { std::uint8_t* channels; volatile std::uint32_t* words; std::uint32_t value; } volatile saved;
    __asm {
        mov saved.channels, ecx
        lea eax, [ebp + 8]
        mov saved.words, eax
    }
    auto* first = reinterpret_cast<volatile std::uint32_t*>(saved.words[0]);
    *first = server_packet_field<std::uint32_t>(saved.channels, 0x494);
    saved.value = server_packet_field<std::uint32_t>(saved.channels, 0x498);
    auto* second = reinterpret_cast<volatile std::uint32_t*>(saved.words[1]);
    *second = saved.value;
    return saved.value;
}

// NR2003.exe 0052DBB0, 192 bytes. Keep the four native smoothing streams and the adjacent channel outputs.
__declspec(noinline) void __thiscall TrackInitialModel::smooth_0052dbb0() {
    struct Capture { std::uint8_t* model; std::uint16_t status; } volatile saved;
    volatile std::uint32_t channels[2];
    __asm {
        mov saved.model, ecx
        mov esi, ecx
        fld dword ptr [esi + 018b2h]
        fsub dword ptr [esi + 019b6h]
        fmul dword ptr [esi + 019b2h]
        fadd dword ptr [esi + 019b6h]
        fstp dword ptr [esi + 019b6h]
        fld dword ptr [esi + 01876h]
        fsub dword ptr [esi + 019ceh]
        fmul dword ptr [esi + 019cah]
        fadd dword ptr [esi + 019ceh]
        fstp dword ptr [esi + 019ceh]
        fld dword ptr [esi + 0188eh]
        fsub dword ptr [esi + 019dah]
        fmul dword ptr [esi + 019d6h]
        fadd dword ptr [esi + 019dah]
        fstp dword ptr [esi + 019dah]
        fld dword ptr [esi + 0560h]
        fcomp dword ptr [surface_milli_006ea67c]
        fnstsw saved.status
    }
    if (!(saved.status & 0x4100)) {
        reinterpret_cast<TrackResetChannels*>(saved.model + 0xC)->read_0051bde0(
            const_cast<std::uint32_t*>(channels + 1), const_cast<std::uint32_t*>(channels));
        __asm {
            fld dword ptr channels[0]
            fmul dword ptr [track_half_006ea44c]
            fadd dword ptr channels[4]
            fmul dword ptr [track_reset_channel_scale_006f51f0]
        }
    } else {
        __asm fld dword ptr [track_zero_006ea454]
    }
    __asm {
        mov esi, saved.model
        fsub dword ptr [esi + 019c2h]
        fmul dword ptr [esi + 019beh]
        fadd dword ptr [esi + 019c2h]
        fstp dword ptr [esi + 019c2h]
    }
}
}
