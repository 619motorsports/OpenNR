#include "session_profile.h"
#include "core/crt_pow.h"
#include "core/season_profile_fields.h"
#include "core/task_clock_math.h"
#include "core/task_thread.h"
#include "session_renderer_queries.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/session_model_geometry.h"
#include "runtime/rts_startup.h"
#define SESSION_PROFILE_IMAGE(main, server) server
#else
#include "core/game_server_track_step.h"
#include "physics/track_coordinates.h"
#define SESSION_PROFILE_IMAGE(main, server) main
#endif

#include <intrin.h>

namespace nr2003::SESSION_PROFILE_IMAGE(menus, server) {
const float SESSION_PROFILE_IMAGE(registry_timing_threshold_006ef604,
                                  registry_timing_threshold_006ee604)[]{
    0x1.0c6f7ap-20f};
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::uint64_t __cdecl task_cpu_rate_005f7ac0();
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
#else
namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
#endif

const float SESSION_PROFILE_IMAGE(session_cpu_thresholds_006efb3c,
                                  session_cpu_thresholds_006eeb3c)[]{
    2600.f, 1900.f, 1300.f, 800.f};
const float SESSION_PROFILE_IMAGE(session_cpu_base_006efb38,
                                  session_cpu_base_006eeb38)[]{450.f};
const float SESSION_PROFILE_IMAGE(session_cpu_scale_006efb34,
                                  session_cpu_scale_006eeb34)[]{0x1.57cbap-12f};
const float SESSION_PROFILE_IMAGE(session_gpu_base_006efb30,
                                  session_gpu_base_006eeb30)[]{100000.f};
const float SESSION_PROFILE_IMAGE(session_gpu_scale_006efb2c,
                                  session_gpu_scale_006eeb2c)[]{
    0x1.2a42fap-20f};
const double SESSION_PROFILE_IMAGE(session_cpu_exponent_006ef7a8,
                                   session_cpu_exponent_006ee7a8)[]{
    0x1.999999999999ap-1};
const double SESSION_PROFILE_IMAGE(session_gpu_exponent_006efb20,
                                   session_gpu_exponent_006eeb20)[]{
    0x1.b333333333333p-1};

#if !defined(NR2003_SERVER_FOREGROUND)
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
#endif

namespace {
constexpr std::uint32_t speed_count = 5;
constexpr std::uint32_t renderer_class_count = 5;
constexpr std::uint32_t system_count = speed_count * renderer_class_count;
constexpr std::uint32_t system_word_count = 29;
constexpr std::size_t key_length = 0x20;
constexpr std::size_t text_length = 0x100;
constexpr std::size_t profile_capacity = 64;
constexpr std::size_t text_bank_size = profile_capacity * text_length;
constexpr std::int32_t profile_file_id = 15;
using TextProfile = core::BoundedStringProfile<text_length>;
static_assert(sizeof(TextProfile) == 0x226);
static_assert(offsetof(TextProfile, destination) == 0x22);
static_assert(offsetof(TextProfile, default_value) == 0x26);
static_assert(offsetof(TextProfile, current_value) == 0x126);

#if defined(NR2003_SERVER_FOREGROUND)
const float session_gpu_legacy_scale_006eeb28[]{0x1.99999ap-1f};

template <std::uintptr_t Address, std::size_t Bytes>
constexpr std::uint8_t *zero_region() {
  constexpr auto base = 0x00760000u;
  static_assert(Address >= base &&
                Address - base + Bytes <= sizeof(server_zero_state_00760000));
  return server_zero_state_00760000 + (Address - base);
}

constexpr auto *profile_keys =
    zero_region<0x008a2a68u, profile_capacity * key_length>();
constexpr auto *profile_strings = zero_region<0x008a3268u, text_bank_size>();
constexpr auto *profile_entries =
    zero_region<0x008a7268u, profile_capacity * sizeof(TextProfile)>();
constexpr auto *profile_state =
    zero_region<0x008afbe8u, 0x28 + system_word_count * 4>();
#else
constexpr auto *profile_keys = session_profile_keys_008a39f8;
constexpr auto *profile_strings = session_profile_strings_008a41f8;
constexpr auto *profile_entries = session_string_profiles_008a81f8;
constexpr auto *profile_state =
    main_zero_state_00761000 + (0x008b0b78u - 0x00761000u);
#endif

volatile std::uint32_t &state(std::uint32_t offset) {
  return *reinterpret_cast<volatile std::uint32_t *>(profile_state + offset);
}

char *profile_text(std::uint32_t index) {
  return reinterpret_cast<char *>(profile_strings) + index * text_length;
}

TextProfile &profile_entry(std::uint32_t index) {
  return *reinterpret_cast<TextProfile *>(profile_entries +
                                          index * sizeof(TextProfile));
}

bool load_profiles(std::uint32_t count, const char *key_format,
                   const char *section, const char *filename) {
  __stosd(reinterpret_cast<unsigned long *>(profile_strings), 0,
          text_bank_size / 4);
  for (std::uint32_t index = 0; index < count; ++index) {
    auto *key = reinterpret_cast<char *>(profile_keys) + index * key_length;
    auto *text = profile_text(index);
    auto &entry = profile_entry(index);
    SESSION_PROFILE_IMAGE(format_006c4f81, format_006c4a91)(key, key_format,
                                                            index);
    entry.value.initialize_005cfcc6(profile_file_id, section, key, nullptr, 2,
                                    2);
    static_cast<volatile TextProfile &>(entry).destination = text;
    core::copy_n_006c4b00(entry.default_value, text, text_length);
    core::copy_n_006c4b00(entry.current_value, entry.default_value,
                          text_length);
  }
  const auto loaded = core::load_profile_005cfd26(profile_file_id, filename);
  for (std::uint32_t index = 0; index < count; ++index) {
    profile_entry(index).value.uninitialize_005cfcc0();
  }
  return loaded == 1;
}
} // namespace

// Main and Server 00454DB0..004552BC differ only in relocated operands.
void __cdecl prepare_session_profile_00454db0() {
#if defined(NR2003_SERVER_FOREGROUND)
  using core::_ftol;
#else
  using menus::query_renderer_190_005d4fa0;
  using menus::registry_timing_threshold_006ef604;
  using nr::physics::track_half_006ea44c;
  using nr::physics::track_zero_006ea454;
#endif
  const auto rate =
      SESSION_PROFILE_IMAGE(task_cpu_rate_005f7fb0, task_cpu_rate_005f7ac0)();
  const auto lower = rate & 0x7FFFFFFFFFFFFFFFull;
  const auto sign = rate & 0x8000000000000000ull;
  auto *const profile = profile_state;
  float frequency;
  __asm {
        mov edx, profile
        fild qword ptr lower
        fild qword ptr sign
        fchs
        faddp st(1), st(0)
        fmul dword ptr [SESSION_PROFILE_IMAGE(registry_timing_threshold_006ef604, registry_timing_threshold_006ee604)]
        fst dword ptr frequency
        fcomp dword ptr [SESSION_PROFILE_IMAGE(session_cpu_thresholds_006efb3c, session_cpu_thresholds_006eeb3c)+0Ch]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_one
        mov dword ptr [edx+10h], 0
        jmp cpu_rank_done
    cpu_at_least_one:
        fld dword ptr frequency
        fcomp dword ptr [SESSION_PROFILE_IMAGE(session_cpu_thresholds_006efb3c, session_cpu_thresholds_006eeb3c)+8]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_two
        mov dword ptr [edx+10h], 1
        jmp cpu_rank_done
    cpu_at_least_two:
        fld dword ptr frequency
        fcomp dword ptr [SESSION_PROFILE_IMAGE(session_cpu_thresholds_006efb3c, session_cpu_thresholds_006eeb3c)+4]
        fnstsw ax
        test ah, 5
        jp cpu_at_least_three
        mov dword ptr [edx+10h], 2
        jmp cpu_rank_done
    cpu_at_least_three:
        fld dword ptr frequency
        fcomp dword ptr [SESSION_PROFILE_IMAGE(session_cpu_thresholds_006efb3c, session_cpu_thresholds_006eeb3c)]
        mov dword ptr [edx+10h], 3
        fnstsw ax
        test ah, 5
        jnp cpu_rank_done
        mov dword ptr [edx+10h], 4
    cpu_rank_done:
        fld dword ptr frequency
        fsub dword ptr [SESSION_PROFILE_IMAGE(session_cpu_base_006efb38, session_cpu_base_006eeb38)]
        fmul dword ptr [SESSION_PROFILE_IMAGE(session_cpu_scale_006efb34, session_cpu_scale_006eeb34)]
        fst dword ptr [edx+14h]
        fcomp dword ptr [SESSION_PROFILE_IMAGE(track_zero_006ea454, session_zero_006e9454)]
        fnstsw ax
        test ah, 5
        jp cpu_nonnegative
        mov dword ptr [edx+14h], 0
    cpu_nonnegative:
        fld dword ptr [edx+14h]
        fld qword ptr [SESSION_PROFILE_IMAGE(session_cpu_exponent_006ef7a8, session_cpu_exponent_006ee7a8)]
        call SESSION_PROFILE_IMAGE(crt_x87_pow_006c5c40, crt_x87_pow_006c5750)
        mov edx, profile
        fstp dword ptr [edx+14h]
  }
  state(0) = SESSION_PROFILE_IMAGE(menus::query_renderer_c8_005d3510,
                                   query_renderer_c8_005d3020)() >= 2;
  __asm {
        call SESSION_PROFILE_IMAGE(query_renderer_190_005d4fa0, query_renderer_190_005d4ab0)
        fmul dword ptr frequency
        fsub dword ptr [SESSION_PROFILE_IMAGE(session_gpu_base_006efb30, session_gpu_base_006eeb30)]
        fmul dword ptr [SESSION_PROFILE_IMAGE(session_gpu_scale_006efb2c, session_gpu_scale_006eeb2c)]
        mov edx, profile
        fstp dword ptr [edx+4]
  }
  if (SESSION_PROFILE_IMAGE(menus::query_renderer_c8_005d3510,
                            query_renderer_c8_005d3020)() < 2) {
    __asm {
            mov edx, profile
            fld dword ptr [edx+4]
            fmul dword ptr [SESSION_PROFILE_IMAGE(controller_step_constant_006efb28, session_gpu_legacy_scale_006eeb28)]
            fstp dword ptr [edx+4]
    }
  }
  __asm {
        mov edx, profile
        fld dword ptr [edx+4]
        fcomp dword ptr [SESSION_PROFILE_IMAGE(track_zero_006ea454, session_zero_006e9454)]
        fnstsw ax
        test ah, 5
        jp gpu_nonnegative
        mov dword ptr [edx+4], 0
    gpu_nonnegative:
        fld dword ptr [edx+4]
        fld qword ptr [SESSION_PROFILE_IMAGE(session_gpu_exponent_006efb20, session_gpu_exponent_006eeb20)]
        call SESSION_PROFILE_IMAGE(crt_x87_pow_006c5c40, crt_x87_pow_006c5750)
        mov edx, profile
        fstp dword ptr [edx+4]
  }
  const auto memory_mb = SESSION_PROFILE_IMAGE(session_total_physical_005cfd6e,
                                               ::memTotalPhysical)() >>
                         20;
  state(8) = memory_mb < 96 ? 0 : memory_mb < 128 ? 1 : 2;
  __asm {
        mov edx, profile
        fild dword ptr [edx+8]
        fmul dword ptr [SESSION_PROFILE_IMAGE(track_half_006ea44c, session_half_006e944c)]
        fst dword ptr [edx+0Ch]
        fcomp dword ptr [SESSION_PROFILE_IMAGE(track_zero_006ea454, session_zero_006e9454)]
        fnstsw ax
        test ah, 5
        jp memory_nonnegative
        mov dword ptr [edx+0Ch], 0
    memory_nonnegative:
  }
  auto *const speed_thresholds = SESSION_PROFILE_IMAGE(
      session_speed_thresholds_007336e8, session_speed_thresholds_007326e8);
  auto *const system_defaults = SESSION_PROFILE_IMAGE(
      session_system_defaults_00733700, session_system_defaults_00732700);
  if (load_profiles(speed_count,
                    SESSION_PROFILE_IMAGE(session_speed_key_format_00734254,
                                          session_speed_key_format_00733254),
                    SESSION_PROFILE_IMAGE(session_speed_section_00734260,
                                          session_speed_section_00733260),
                    SESSION_PROFILE_IMAGE(session_speed_filename_00734268,
                                          session_speed_filename_00733268))) {
    for (std::uint32_t index = 0; index < speed_count; ++index) {
      core::scan_006c4ac9(
          profile_text(index),
          SESSION_PROFILE_IMAGE(session_speed_scan_format_00734278,
                                session_speed_scan_format_00733278),
          const_cast<std::int32_t *>(speed_thresholds) + index);
    }
    if (load_profiles(
            system_count,
            SESSION_PROFILE_IMAGE(session_system_key_format_0073427c,
                                  session_system_key_format_0073327c),
            SESSION_PROFILE_IMAGE(session_system_section_00734288,
                                  session_system_section_00733288),
            SESSION_PROFILE_IMAGE(session_system_filename_00734290,
                                  session_system_filename_00733290))) {
      // The native parser reads five rows even though it registers twenty-five
      // profiles.
      for (std::uint32_t index = 0; index < speed_count; ++index) {
        auto *row = const_cast<std::uint32_t *>(system_defaults) +
                    index * system_word_count;
        core::scan_006c4ac9(
            profile_text(index),
            SESSION_PROFILE_IMAGE(session_system_scan_format_007342a0,
                                  session_system_scan_format_007332a0),
            row, row + 1, row + 2, row + 3, row + 4, row + 5, row + 6, row + 7,
            row + 8, row + 9, row + 10, row + 11, row + 12, row + 13, row + 14,
            row + 15, row + 16, row + 17, row + 18, row + 19, row + 20,
            row + 21, row + 22, row + 23, row + 24, row + 25, row + 26,
            row + 27, row + 28);
      }
    }
  }
  std::uint32_t score;
  __asm {
        fld dword ptr frequency
        call _ftol
        mov score, eax
  }
  state(0x18) = score;
  if (memory_mb < 80) {
    score -= 350;
    state(0x18) = score;
  } else if (memory_mb < 120) {
    score -= 150;
    state(0x18) = score;
  }
  std::uint32_t speed_class = 0;
  state(0x1C) = 0;
  for (std::uint32_t index = 1; index < speed_count; ++index) {
    if (static_cast<std::int32_t>(score) > speed_thresholds[index])
      ++speed_class;
  }
  state(0x1C) = speed_class;
  state(0x20) = 0;
  const auto cc = SESSION_PROFILE_IMAGE(menus::query_renderer_cc_005d3520,
                                        query_renderer_cc_005d3030)();
  const auto d0 = SESSION_PROFILE_IMAGE(menus::query_renderer_d0_005d3530,
                                        query_renderer_d0_005d3040)();
  const auto d4 = SESSION_PROFILE_IMAGE(menus::query_renderer_d4_005d3540,
                                        query_renderer_d4_005d3050)();
  const auto d8 = SESSION_PROFILE_IMAGE(menus::query_renderer_d8_005d3550,
                                        query_renderer_d8_005d3060)();
  const auto dc = SESSION_PROFILE_IMAGE(menus::query_renderer_dc_005d3560,
                                        query_renderer_dc_005d3070)();

  std::uint32_t renderer_class = 0;
  if (dc > 260 || (dc != 0 && d0 >= 16 && cc >= 8))
    renderer_class = 4;
  else if (dc > 0)
    renderer_class = 3;
  else if (d4)
    renderer_class = 2;
  else if (d8 || d0 >= 2 || cc >= 3)
    renderer_class = 1;

  auto selected = renderer_class + state(0x1C) * renderer_class_count;
  state(0x20) = renderer_class;
  state(0x24) = selected;
  for (std::uint32_t index = 0; index < system_word_count; ++index) {
    if (index != 0)
      selected = state(0x24);
    const auto source = reinterpret_cast<std::uintptr_t>(system_defaults) +
                        (selected * system_word_count + index) * 4;
    state(0x28 + index * 4) =
        *reinterpret_cast<const volatile std::uint32_t *>(source);
  }
}
}

#undef SESSION_PROFILE_IMAGE
