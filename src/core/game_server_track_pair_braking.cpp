#include "game_server_track_geometry.h"

namespace nr2003::core {
using nr::physics::track_length_00516e1a;

// NR2003.exe 00401B10, 120 bytes. The two trailing caller words remain unused.
void __cdecl track_pair_braking_00401b10(void* model, void*, std::uint32_t) {
    if (track_session_rules_00415210()->mode_00417fc0() != 1) goto fallback;
    {
        auto* selected = *reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::selected_model_00760b38);
        auto* fields = static_cast<std::uint8_t*>(*reinterpret_cast<void* volatile*>(&model));
        auto first = server_packet_field<std::int32_t>(selected, 0x1B02);
        auto second = server_packet_field<std::int32_t>(fields, 0x1B02);
        if (first >= second) goto fallback;
        const auto turns = static_cast<std::uint32_t>(second) - static_cast<std::uint32_t>(first);
        std::uint32_t braking;
        __asm {
            mov eax, turns
            mov model, eax
            fild model
            fmul dword ptr [track_pair_braking_scale_006e9828]
            fmul dword ptr [input_span_threshold_006e9824]
            fsubr dword ptr [track_pair_braking_base_006e9820]
            fstp braking
            mov edx, fields
            fld dword ptr [edx + 0186ah]
            fmul dword ptr [track_lower_limit_006e981c]
            fstp model
            call track_length_00516e1a
            fdivr model
            fsubr braking
            fmul dword ptr [model_prepare_numerator_006e9818]
        }
        return;
    }
fallback:
    __asm fld dword ptr [track_pair_small_006e9814]
}
}
