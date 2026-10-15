#include "game_server_track_updates.h"

namespace nr2003::core {
// This fragment keeps the accumulator extended across every native row update.
static std::int32_t average_track_rows(float* output) {
    using nr::physics::track_zero_006ea454;
    using nr::physics::surface_three_quarters_006ed6c8;
    using nr::physics::track_three_halves_006ea494;
    std::uint32_t step, gain;
    float updated;
    std::int32_t selected;
    __asm {
        mov eax, dword ptr [track_step_0074b218]
        mov ecx, dword ptr [track_gain_0074b200]
        fld dword ptr [track_zero_006ea454]
        mov step, eax
        mov eax, dword ptr [track_target_count_00bdaa38]
        xor esi, esi
        mov gain, ecx
        test eax, eax
        jle rows_pop
        lea ecx, track_values_00bd7a20 + 0Ch
        mov edx, eax
    rows_next:
        fld dword ptr [ecx - 0Ch]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jnz rows_second
        fld dword ptr step
        fmul dword ptr [ecx - 8]
        fsubr dword ptr [ecx - 0Ch]
        fstp dword ptr [ecx - 0Ch]
    rows_second:
        fld dword ptr [ecx]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        and eax, 04100h
        jnz rows_advance
        fld dword ptr step
        fmul dword ptr [ecx + 4]
        fsubr dword ptr [ecx]
        fstp updated
        fld updated
        fcomp dword ptr [track_zero_006ea454]
        mov eax, updated
        mov [ecx], eax
        fnstsw ax
        and eax, 04100h
        jnz rows_advance
        fld dword ptr [track_reference_00b8fa5c]
        fmul dword ptr [surface_three_quarters_006ed6c8]
        fcomp dword ptr [ecx - 0Ch]
        fnstsw ax
        test ah, 5
        jp rows_advance
        fld dword ptr [track_reference_00b8fa5c]
        fmul dword ptr [track_three_halves_006ea494]
        fcomp dword ptr [ecx - 0Ch]
        fnstsw ax
        and eax, 04100h
        jnz rows_advance
        fld updated
        fsub dword ptr [ecx - 0Ch]
        fmul dword ptr gain
        fadd dword ptr [ecx + 8]
        fst dword ptr [ecx - 4]
        fcomp dword ptr [track_upper_limit_006f41a0]
        fnstsw ax
        and eax, 04100h
        jnz rows_lower
        mov dword ptr [ecx - 4], 03F933333h
    rows_lower:
        fld dword ptr [ecx - 4]
        fcomp dword ptr [track_lower_limit_006e981c]
        fnstsw ax
        test ah, 5
        jp rows_accumulate
        mov dword ptr [ecx - 4], 03F333333h
    rows_accumulate:
        fadd dword ptr [ecx - 4]
        inc esi
    rows_advance:
        add ecx, 018h
        dec edx
        jnz rows_next
        test esi, esi
        jle rows_pop
        mov selected, esi
        fild selected
        fdivr st(0), st(1)
        mov eax, output
        fstp dword ptr [eax]
    rows_pop:
        fstp st(0)
        mov selected, esi
    }
    return selected;
}

// NR2003.exe 0050F2E0, 525 bytes.
void __cdecl update_session_track_0050f2e0() {
    if (*reinterpret_cast<volatile std::int32_t*>(track_target_count_00bdaa38) > 0
        && game_server_model_mode_00509b60(-1) >= 5) {
        float average;
        if (average_track_rows(&average) > 0) {
            auto* first = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
            const auto special = (server_packet_field<std::uint8_t>(first, 0x50) & 4) != 0;
            auto* second = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
            const std::int32_t percent = special ? server_packet_field<std::uint8_t>(second, 0x64) >> 1
                : server_packet_field<std::uint8_t>(second, 0x5F);
            using nr2003::menus::audio_percent_scale_006ea4a4;
            float target;
            __asm {
                fild percent
                fmul dword ptr [audio_percent_scale_006ea4a4]
                fstp target
            }
            const auto previous = track_target_count_0045ae70();
            auto next = static_cast<std::uint32_t>(previous) + 1u;
            std::uint16_t status;
            __asm {
                fld average
                fcomp target
                fnstsw status
            }
            if ((status & 0x4100) == 0) next = 1;
            const std::int32_t blend = static_cast<std::int32_t>(next) > 3 ? 3 : static_cast<std::int32_t>(next);
            using nr::physics::track_one_006e97d8;
            using nr::physics::track_field_three_006ea62c;
            using nr::physics::track_constant_006ed00c;
            float value;
            __asm {
                fild blend
                fadd dword ptr [track_one_006e97d8]
                fadd st(0), st(0)
                fdivr dword ptr [track_field_three_006ea62c]
                fld dword ptr [track_one_006e97d8]
                fsub st(0), st(1)
                fmul target
                fxch st(1)
                fmul average
                faddp st(1), st(0)
                fmul dword ptr [track_constant_006ed00c]
                fadd dword ptr [track_one_006e97d8]
                fstp value
            }
            set_track_target_0045ae20(*reinterpret_cast<volatile std::uint32_t*>(&value));
            set_track_target_count_0045aec0(next);
        }
    }
    release_track_pending_0050d710();
}
}
