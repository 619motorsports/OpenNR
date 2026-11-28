#include "session_profile.h"
#include "session_renderer_queries.h"
#include "core/series_profiles.h"
#include "core/task_scheduler.h"
#include "core/task_clock_math.h"
#include "core/task_thread.h"
#include "core/crt_curve_math.h"
#include "core/game_server_track_step.h"
#include "physics/track_coordinates.h"

#include <cstring>

namespace nr2003::menus {
const float registry_timing_threshold_006ef604[]{0x1.0c6f7ap-20f};
}

namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];

const float session_cpu_thresholds_006efb3c[]{2600.f, 1900.f, 1300.f, 800.f};
const float session_cpu_base_006efb38[]{450.f};
const float session_cpu_scale_006efb34[]{0x1.57cbap-12f};
const float session_gpu_base_006efb30[]{100000.f};
const float session_gpu_scale_006efb2c[]{0x1.2a42fap-20f};
const double session_cpu_exponent_006ef7a8[]{0x1.999999999999ap-1};
const double session_gpu_exponent_006efb20[]{0x1.b333333333333p-1};
const char session_speed_key_format_00734254[] = "speed_%d";
const char session_speed_section_00734260[] = "speeds";
const char session_speed_filename_00734268[] = "sysspecs.ini";
const char session_speed_scan_format_00734278[] = "%d";
const char session_system_key_format_0073427c[] = "system_%d";
const char session_system_section_00734288[] = "systems";
const char session_system_filename_00734290[] = "sysspecs.ini";
const char session_system_scan_format_007342a0[] =
    "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
    "%d %d %d %d %d %d %d %d %d %d %d %d %d %d";

namespace {
std::uint8_t* profile_state() {
    return main_zero_state_00761000 + (0x008b0b78u - 0x00761000u);
}

template<class T> volatile T& state(std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(profile_state() + offset);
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
    auto* const profile = profile_state();
    float frequency;
    __asm {
        mov edx, profile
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
        mov dword ptr [edx+10h], 0
        jmp cpu_rank_done
    cpu_at_least_one:
        fld dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c+8]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_two
        mov dword ptr [edx+10h], 1
        jmp cpu_rank_done
    cpu_at_least_two:
        fld dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c+4]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_three
        mov dword ptr [edx+10h], 2
        jmp cpu_rank_done
    cpu_at_least_three:
        fld dword ptr frequency
        fcomp dword ptr [session_cpu_thresholds_006efb3c]
        mov dword ptr [edx+10h], 3
        fnstsw ax
        test ah, 5
        jnp cpu_rank_done
        mov dword ptr [edx+10h], 4
    cpu_rank_done:
        fld dword ptr frequency
        fsub dword ptr [session_cpu_base_006efb38]
        fmul dword ptr [session_cpu_scale_006efb34]
        fst dword ptr [edx+14h]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp cpu_nonnegative
        mov dword ptr [edx+14h], 0
    cpu_nonnegative:
        fld dword ptr [edx+14h]
        fld qword ptr [session_cpu_exponent_006ef7a8]
        call crt_x87_pow_006c5c40
        mov edx, profile
        fstp dword ptr [edx+14h]
    }
    state<std::uint32_t>(0) = menus::query_renderer_c8_005d3510() >= 2;
    __asm {
        call query_renderer_190_005d4fa0
        fmul dword ptr frequency
        fsub dword ptr [session_gpu_base_006efb30]
        fmul dword ptr [session_gpu_scale_006efb2c]
        mov edx, profile
        fstp dword ptr [edx+4]
    }
    if (menus::query_renderer_c8_005d3510() < 2) {
        __asm {
            mov edx, profile
            fld dword ptr [edx+4]
            fmul dword ptr [controller_step_constant_006efb28]
            fstp dword ptr [edx+4]
        }
    }
    __asm {
        mov edx, profile
        fld dword ptr [edx+4]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp gpu_nonnegative
        mov dword ptr [edx+4], 0
    gpu_nonnegative:
        fld dword ptr [edx+4]
        fld qword ptr [session_gpu_exponent_006efb20]
        call crt_x87_pow_006c5c40
        mov edx, profile
        fstp dword ptr [edx+4]
    }
    const auto memory_mb = session_total_physical_005cfd6e() >> 20;
    state<std::uint32_t>(8) = memory_mb < 96 ? 0 : memory_mb < 128 ? 1 : 2;
    __asm {
        mov edx, profile
        fild dword ptr [edx+8]
        fmul dword ptr [track_half_006ea44c]
        fst dword ptr [edx+0Ch]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 5
        jp memory_nonnegative
        mov dword ptr [edx+0Ch], 0
    memory_nonnegative:
    }
    std::memset(session_profile_strings_008a41f8, 0, 0x4000);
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
        std::memset(session_profile_strings_008a41f8, 0, 0x4000);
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
        call _ftol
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
