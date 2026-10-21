#include "session_profile.h"
#include "session_renderer_queries.h"
#include "core/series_profiles.h"
#include "core/task_scheduler.h"
#include "core/task_clock_math.h"
#include "core/task_thread.h"
#include "core/crt_curve_math.h"
#include "physics/track_coordinates.h"

namespace nr2003::core {
namespace {
template<class T> volatile T& state(std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(session_profile_state_008b0b78 + offset);
}
}

// Main 00454DB0..004552BC. Keep native x87 stores, clamps, and rounding boundaries.
void __cdecl prepare_session_profile_00454db0() {
    using menus::registry_timing_threshold_006ef604;
    using menus::query_renderer_190_005d4fa0;
    using nr::physics::track_zero_006ea454;
    using nr::physics::track_half_006ea44c;
    const auto rate = task_cpu_rate_005f7fb0();
    const auto lower = rate & 0x7FFFFFFFFFFFFFFFull;
    const auto sign = rate & 0x8000000000000000ull;
    float frequency;
    __asm {
        fild qword ptr lower
        fild qword ptr sign
        fchs
        faddp st(1), st(0)
        fmul dword ptr [registry_timing_threshold_006ef604]
        fst dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c+0Ch]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_one
        mov dword ptr [session_profile_state_008b0b78+10h], 0
        jmp cpu_rank_done
    cpu_at_least_one:
        fld dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c+8]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_two
        mov dword ptr [session_profile_state_008b0b78+10h], 1
        jmp cpu_rank_done
    cpu_at_least_two:
        fld dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c+4]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_three
        mov dword ptr [session_profile_state_008b0b78+10h], 2
        jmp cpu_rank_done
    cpu_at_least_three:
        fld dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c]
        mov dword ptr [session_profile_state_008b0b78+10h], 3
        fnstsw ax
        test ah, 5
        jnp cpu_rank_done
        mov dword ptr [session_profile_state_008b0b78+10h], 4
    cpu_rank_done:
        fld dword ptr frequency
        fsub dword ptr [session_cpu_base_006efb38]
        fmul dword ptr [session_cpu_scale_006efb34]
        fst dword ptr [session_profile_state_008b0b78+14h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp cpu_nonnegative
        mov dword ptr [session_profile_state_008b0b78+14h], 0
    cpu_nonnegative:
        fld dword ptr [session_profile_state_008b0b78+14h]
        fld qword ptr [session_cpu_exponent_006ef7a8]
        call crt_x87_pow_006c5c40
        fstp dword ptr [session_profile_state_008b0b78+14h]
    }
    state<std::uint32_t>(0) = menus::query_renderer_c8_005d3510() >= 2;
    __asm {
        call query_renderer_190_005d4fa0
        fmul dword ptr frequency
        fsub dword ptr [session_gpu_base_006efb30]
        fmul dword ptr [session_gpu_scale_006efb2c]
        fstp dword ptr [session_profile_state_008b0b78+4]
    }
    if (menus::query_renderer_c8_005d3510() < 2) {
        __asm {
            fld dword ptr [session_profile_state_008b0b78+4]
            fmul dword ptr [track_finish_bias_006efb28]
            fstp dword ptr [session_profile_state_008b0b78+4]
        }
    }
    __asm {
        fld dword ptr [session_profile_state_008b0b78+4]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp gpu_nonnegative
        mov dword ptr [session_profile_state_008b0b78+4], 0
    gpu_nonnegative:
        fld dword ptr [session_profile_state_008b0b78+4]
        fld qword ptr [session_gpu_exponent_006efb20]
        call crt_x87_pow_006c5c40
        fstp dword ptr [session_profile_state_008b0b78+4]
    }
    const auto memory_mb = session_total_physical_005cfd6e() >> 20;
    state<std::uint32_t>(8) = memory_mb < 96 ? 0 : memory_mb < 128 ? 1 : 2;
    __asm {
        fild dword ptr [session_profile_state_008b0b78+8]
        fmul dword ptr [track_half_006ea44c]
        fst dword ptr [session_profile_state_008b0b78+0Ch]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp memory_nonnegative
        mov dword ptr [session_profile_state_008b0b78+0Ch], 0
    memory_nonnegative:
        mov edi, offset session_profile_strings_008a41f8
        mov ecx, 1000h
        xor eax, eax
        rep stosd
    }
    for (std::uint32_t index = 0; index < 5; ++index) {
        auto* key = session_profile_keys_008a39f8 + index * 0x20;
        auto* text = session_profile_strings_008a41f8 + index * 0x100;
        auto* profile = session_string_profiles_008a81f8 + index * 0x226;
        format_006c4f81(key, session_speed_key_format_00734254, index);
        reinterpret_cast<SeriesProfileValue*>(profile)->initialize_005cfcc6(15,
            session_speed_section_00734260, key, nullptr, 2, 2);
        *reinterpret_cast<char* volatile*>(profile + 0x22) = text;
        copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x26), text, 0x100);
        copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x126), reinterpret_cast<char*>(profile + 0x26), 0x100);
    }
    const auto speeds_loaded = load_profile_005cfd26(15, session_speed_filename_00734268);
    for (std::uint32_t index = 0; index < 5; ++index) {
        reinterpret_cast<SeriesProfileValue*>(session_string_profiles_008a81f8 + index * 0x226)->uninitialize_005cfcc0();
    }
    if (speeds_loaded == 1) {
        for (std::uint32_t index = 0; index < 5; ++index) {
            scan_006c4ac9(session_profile_strings_008a41f8 + index * 0x100,
                session_speed_scan_format_00734278, const_cast<std::int32_t*>(session_speed_thresholds_007336e8) + index);
        }
        __asm {
            mov edi, offset session_profile_strings_008a41f8
            mov ecx, 1000h
            xor eax, eax
            rep stosd
        }
        for (std::uint32_t index = 0; index < 25; ++index) {
            auto* key = session_profile_keys_008a39f8 + index * 0x20;
            auto* text = session_profile_strings_008a41f8 + index * 0x100;
            auto* profile = session_string_profiles_008a81f8 + index * 0x226;
            format_006c4f81(key, session_system_key_format_0073427c, index);
            reinterpret_cast<SeriesProfileValue*>(profile)->initialize_005cfcc6(15,
                session_system_section_00734288, key, nullptr, 2, 2);
            *reinterpret_cast<char* volatile*>(profile + 0x22) = text;
            copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x26), text, 0x100);
            copy_n_006c4b00(reinterpret_cast<char*>(profile + 0x126), reinterpret_cast<char*>(profile + 0x26), 0x100);
        }
        const auto systems_loaded = load_profile_005cfd26(15, session_system_filename_00734290);
        for (std::uint32_t index = 0; index < 25; ++index) {
            reinterpret_cast<SeriesProfileValue*>(session_string_profiles_008a81f8 + index * 0x226)->uninitialize_005cfcc0();
        }
        if (systems_loaded == 1) {
            // The native parser reads five rows even though it registers twenty-five profiles.
            for (std::uint32_t index = 0; index < 5; ++index) {
                auto* row = const_cast<std::uint32_t*>(session_system_defaults_00733700) + index * 29;
                scan_006c4ac9(session_profile_strings_008a41f8 + index * 0x100, session_system_scan_format_007342a0,
                    row, row+1, row+2, row+3, row+4, row+5, row+6, row+7, row+8, row+9,
                    row+10, row+11, row+12, row+13, row+14, row+15, row+16, row+17, row+18, row+19,
                    row+20, row+21, row+22, row+23, row+24, row+25, row+26, row+27, row+28);
            }
        }
    }
    std::uint32_t score;
    __asm {
        fld dword ptr frequency
        call ftol_006c5018
        mov score, eax
    }
    state<std::uint32_t>(0x18) = score;
    if (memory_mb < 80) {
        score -= 350;
        state<std::uint32_t>(0x18) = score;
    } else if (memory_mb < 120) {
        score -= 150;
        state<std::uint32_t>(0x18) = score;
    }
    std::uint32_t speed_class = 0;
    state<std::uint32_t>(0x1C) = 0;
    for (std::uint32_t index = 1; index < 5; ++index) {
        if (static_cast<std::int32_t>(score) > session_speed_thresholds_007336e8[index]) ++speed_class;
    }
    state<std::uint32_t>(0x1C) = speed_class;
    state<std::uint32_t>(0x20) = 0;
    const auto cc = menus::query_renderer_cc_005d3520();
    const auto d0 = menus::query_renderer_d0_005d3530();
    const auto d4 = menus::query_renderer_d4_005d3540();
    const auto d8 = menus::query_renderer_d8_005d3550();
    const auto dc = menus::query_renderer_dc_005d3560();
    const std::uint32_t renderer_class = dc > 260 || (dc != 0 && d0 >= 16 && cc >= 8) ? 4 :
        dc > 0 ? 3 : d4 ? 2 : d8 || d0 >= 2 || cc >= 3 ? 1 : 0;
    state<std::uint32_t>(0x20) = renderer_class;
    auto selected = renderer_class + state<std::uint32_t>(0x1C) * 5;
    state<std::uint32_t>(0x24) = selected;
    for (std::uint32_t index = 0; index < 29; ++index) {
        if (index) selected = state<std::uint32_t>(0x24);
        const auto source = reinterpret_cast<std::uintptr_t>(session_system_defaults_00733700) + selected * 0x74u + index * 4;
        state<std::uint32_t>(0x28 + index * 4) = *reinterpret_cast<const volatile std::uint32_t*>(source);
    }
}
}
