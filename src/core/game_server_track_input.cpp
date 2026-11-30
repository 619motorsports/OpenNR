#include "game_server_track_input.h"
#include "../network/session_transition.h"
#include "../physics/coefficient_table.h"
#include "../physics/model_damage_totals.h"
#include "crt_formatted_output.h"
#include "crt_locale.h"
#include "series_profiles.h"

// Main 0052E8A0 uses ECX and five stack words. EDX is not an argument.
extern "C" void __fastcall
input_apply_mechanical_fault(void *, std::int32_t, std::int32_t, std::int32_t,
                             std::int32_t, std::uint32_t, std::uint32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@input_apply_mechanical_fault@28=?apply_mechanical_fault_0052e8a0@physics@nr@@YEXPAUMechanicalFaultTarget@12@HHHEM@Z")

#pragma section(".data$session_input", read, write)
#pragma section(".rdata$session_input", read)

namespace nr2003::core {

static void __cdecl test_input_005af740();
static void __cdecl fail_input_005af2d0();
static void __cdecl set_input_parameter_005af160();
static void __cdecl get_input_parameter_005aef50();
static void __cdecl set_input_pit_stall_005af6d0();
static void __cdecl get_input_pit_stall_005af6a0();

// Main [00751E5C,00751E9C) labels and [00751E9C,00751ECC) command table.
// i386 COFF: one 48-byte array, DIR32 name at row +0 and callback at row +4.
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_test_00751e5c[8] = "test";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_failure_00751e64[8] = "failure";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_set_param_00751e6c[12] =
    "setParam";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_get_param_00751e78[12] =
    "getParam";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_set_pit_stall_00751e84[12] =
    "setPitStall";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char command_get_pit_stall_00751e90[12] =
    "getPitStall";
alignas(4)
    __declspec(allocate(".data$session_input")) volatile SessionInputCommand
    session_input_commands_00751e9c[6] = {
        {command_test_00751e5c, test_input_005af740},
        {command_failure_00751e64, fail_input_005af2d0},
        {command_set_param_00751e6c, set_input_parameter_005af160},
        {command_get_param_00751e78, get_input_parameter_005aef50},
        {command_set_pit_stall_00751e84, set_input_pit_stall_005af6d0},
        {command_get_pit_stall_00751e90, get_input_pit_stall_005af6a0},
};

alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_none_00751ecc[8] = "NONE";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_suspension_00751ed4[12] =
    "SUSPENSION";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_tires_00751ee0[8] = "TIRES";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_fuel_00751ee8[12] =
    "FUEL_SYSTEM";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_engine_00751ef4[8] = "ENGINE";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_brakes_00751efc[8] = "BRAKES";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_coolant_00751f04[16] =
    "COOLANT_SYSTEM";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_oil_00751f14[12] = "OIL_SYSTEM";
alignas(4) __declspec(allocate(".data$session_input")) static const
    char *volatile failure_components_00751f20[8] = {
        failure_none_00751ecc,    failure_suspension_00751ed4,
        failure_tires_00751ee0,   failure_fuel_00751ee8,
        failure_engine_00751ef4,  failure_brakes_00751efc,
        failure_coolant_00751f04, failure_oil_00751f14,
};

alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_lf_00751f40[4] = "LF";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_rf_00751f44[4] = "RF";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_lr_00751f48[4] = "LR";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_rr_00751f4c[4] = "RR";
alignas(4) __declspec(allocate(".data$session_input")) static const
    char *volatile failure_wheels_00751f50[4] = {
        failure_lf_00751f40,
        failure_rf_00751f44,
        failure_lr_00751f48,
        failure_rr_00751f4c,
};

alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_ok_00751f60[4] = "OK";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_worn_00751f64[8] = "WORN";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_problem_00751f6c[8] = "PROBLEM";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_failure_00751f74[8] = "FAILURE";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_leaky_00751f7c[8] = "LEAKY";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_debris_00751f84[8] = "DEBRIS";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_lock_00751f8c[8] = "LOCK";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_missed_gear_00751f94[12] =
    "MISSED_GEAR";
struct InputFailureType {
  const char *name;
  std::int32_t code;
};
static_assert(sizeof(InputFailureType) == 8 &&
              offsetof(InputFailureType, code) == 4);
alignas(4)
    __declspec(allocate(".data$session_input")) static volatile InputFailureType
    failure_types_00751fa0[8] = {
        {failure_ok_00751f60, 0},      {failure_worn_00751f64, 1},
        {failure_problem_00751f6c, 2}, {failure_failure_00751f74, 4},
        {failure_leaky_00751f7c, 8},   {failure_debris_00751f84, 0x20},
        {failure_lock_00751f8c, 0x22}, {failure_missed_gear_00751f94, 0x23},
};

alignas(4) __declspec(allocate(".data$session_input")) std::uint8_t
    track_input_mode_00751fe0[4]{0x80, 0xff, 0xff, 0xff};
alignas(4) __declspec(allocate(".data$session_input")) static char
    *volatile input_argument_base_00751fe4 = session_input_strings_00e7d1a0 +
                                             0x28;
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_missing_format_00751fe8[20] =
    " - \"%s\" not found";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_substitute_format_00751ffc[24] =
    " - subst \"%s\" for \"%s\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_missing_00752014[20] =
    " - \"%s\" not found";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_substitute_00752028[24] =
    " - subst \"%s\" for \"%s\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char component_missing_00752040[20] =
    " - \"%s\" not found";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char component_substitute_00752054[24] =
    " - subst \"%s\" for \"%s\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_result_00752098[8] =
    "%s = %f";
// Main SHA-256:
// abe08ca80b2eb94e571a2e5228a5f16cf226c140a5fbca0e9a893e6a2d43a6f2.
// 005AF113/005AF118 read two dwords at 007520A0. 005AF128/005AF130 read a dword
// and byte at 007520A8.
alignas(4) __declspec(allocate(".data$session_input")) std::uint8_t
    session_input_failure_suffix_007520a0[8] = {' ', '-', 'E', 'r',
                                                'r', 'o', 'r', 0};
alignas(4) __declspec(allocate(".data$session_input")) std::uint8_t
    session_input_success_suffix_007520a8[5] = {' ', '-', 'O', 'K', 0};
alignas(4) __declspec(allocate(
    ".data$session_input")) static char parameter_usage_007520b0[40] =
    " -need 1 str param and 1 float param";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_unknown_argument_007520d8[44] =
    " - \"%s\" neither subsystem nor falure_type";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_no_focus_00752104[20] =
    " -no AI focus_car";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char failure_usage_00752118[60] =
    " -expect \"falure system [subsystem] [falure_type] [value]\"";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char get_pit_stall_result_00752154[12] =
    "pitIdx = %d";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char set_pit_stall_result_00752160[12] =
    "pitIdx = %d";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char set_pit_stall_usage_0075216c[24] =
    " -need 1 int param only";
alignas(4) __declspec(allocate(
    ".data$session_input")) static char test_usage_00752184[40] =
    " -need 1-2 str param and 1 float param";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_float_format_007521ac[4] = "%f";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_float_error_007521b0[24] =
    " - too many float agrs";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_string_error_007521c8[24] =
    " - too many string agrs";
alignas(4) __declspec(allocate(
    ".data$session_input")) char session_input_length_error_007521e0[16] =
    " - arg too long";

alignas(4) __declspec(allocate(
    ".rdata$session_input")) char session_input_stop_token_006f71ec[4] = "...";
alignas(4) __declspec(allocate(
    ".rdata$session_input")) char session_input_delimiters_006f71f0[4] = " \t";

static std::uint32_t input_scan_bytes(const char *text) {
  auto remaining = 0xFFFFFFFFu;
  auto cursor = reinterpret_cast<std::uintptr_t>(text);
  while (remaining != 0) {
    --remaining;
    const auto value = *reinterpret_cast<const volatile std::uint8_t *>(cursor);
    ++cursor;
    if (value == 0)
      break;
  }
  return ~remaining;
}

// A command name matches the start of its argument, not the other way around.
static std::int32_t input_prefix_mismatch(const char *input,
                                          const char *pattern) {
  auto cursor = reinterpret_cast<std::uintptr_t>(pattern);
  const auto delta = reinterpret_cast<std::uintptr_t>(input) - cursor;
  std::uint32_t matched = 0;
  auto value = *reinterpret_cast<const volatile std::int8_t *>(cursor);
  while (value != 0) {
    const auto argument = lower_char_006c6254(
        *reinterpret_cast<const volatile std::int8_t *>(cursor + delta));
    if (lower_char_006c6254(value) != argument)
      return static_cast<std::int32_t>(matched);
    value = *reinterpret_cast<const volatile std::int8_t *>(cursor + 1u);
    ++matched;
    ++cursor;
  }
  return -1;
}

constexpr std::int32_t no_input_match = -128;

template <std::uint32_t Count, class LoadName>
static std::int32_t find_input_name(char *input, LoadName load_name,
                                    const char *missing,
                                    const char *substitute) {
  std::int32_t longest = no_input_match;
  const char *best = nullptr;
  for (std::uint32_t index = 0; index < Count; ++index) {
    const auto *candidate = load_name(index);
    const auto matched = input_prefix_mismatch(input, candidate);
    if (matched == -1)
      return static_cast<std::int32_t>(index);
    if (matched > longest) {
      best = candidate;
      longest = matched;
    }
  }
  char message[128];
  if (longest < 4)
    format_006c4f81(message, missing, input);
  else {
    format_006c4f81(message, substitute, input, best);
    copy_n_006c4b00(input, best, 0x28);
  }
  append_session_input_error_005aef10(message);
  return no_input_match;
}

static void select_session_input() {
  const auto mode = find_input_name<6>(
      session_input_strings_00e7d1a0,
      [](std::uint32_t index) {
        return session_input_commands_00751e9c[index].name;
      },
      session_input_missing_format_00751fe8,
      session_input_substitute_format_00751ffc);
  server_packet_field<std::int32_t>(track_input_mode_00751fe0, 0) = mode;
}

static char *input_argument(std::uint32_t index) {
  return input_argument_base_00751fe4 + index * 0x28u;
}

static std::int32_t find_input_parameter(char *input) {
  const auto &records = nr::physics::coefficient_records_0074aa70;
  return find_input_name<sizeof(records) / sizeof(records[0])>(
      input,
      [&records](std::uint32_t index) {
        return static_cast<const volatile nr::physics::CoefficientRecord &>(
                   records[index])
            .key;
      },
      parameter_missing_00752014, parameter_substitute_00752028);
}

// Main [005AEF50,005AF0C1), 369 bytes.
static void __cdecl get_input_parameter_005aef50() {
  auto *input = input_argument(0);
  const auto index = find_input_parameter(input);
  if (index < 0)
    return;
  const auto *source = &nr::physics::coefficient_records_0074aa70[index].value;
  double value;
  __asm {
        mov eax, source
        fld dword ptr [eax]
        fstp qword ptr value
  }
  char message[128];
  format_006c4f81(message, parameter_result_00752098, input, value);
  clear_session_input_005af0d0(message);
}

// Main [005AF160,005AF2CE), 366 bytes. The usage error does not prevent the
// write.
static void __cdecl set_input_parameter_005af160() {
  if (server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0,
                                        0) != 1 ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198,
                                        0) != 1)
    append_session_input_error_005aef10(parameter_usage_007520b0);
  const auto index = find_input_parameter(input_argument(0));
  if (index < 0)
    return;
  auto *destination = &nr::physics::coefficient_records_0074aa70[index].value;
  __asm {
        mov eax, destination
        fld dword ptr session_input_floats_00e7d0dc
        fstp dword ptr [eax]
  }
}

// Main [005AF2D0,005AF69E), 974 bytes.
static void __cdecl fail_input_005af2d0() {
  if (server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0,
                                        0) < 1 ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198, 0) >
          1) {
    append_session_input_error_005aef10(failure_usage_00752118);
    return;
  }
  const auto component = find_input_name<8>(
      input_argument(0),
      [](std::uint32_t index) { return failure_components_00751f20[index]; },
      component_missing_00752040, component_substitute_00752054);
  if (component == no_input_match)
    return;

  std::int32_t consumed = 1;
  std::int32_t wheel = no_input_match;
  std::int32_t severity = no_input_match;
  if (consumed < server_packet_field<std::int32_t>(
                     session_input_string_count_00e7d0d0, 0)) {
    const auto *input = input_argument(consumed);
    for (std::int32_t index = 0; index < 4; ++index) {
      if (input_prefix_mismatch(input, failure_wheels_00751f50[index]) == -1) {
        wheel = index;
        ++consumed;
        break;
      }
    }
    if (consumed < server_packet_field<std::int32_t>(
                       session_input_string_count_00e7d0d0, 0)) {
      input = input_argument(consumed);
      for (std::uint32_t index = 0; index < 8; ++index) {
        if (input_prefix_mismatch(input, failure_types_00751fa0[index].name) ==
            -1) {
          severity = failure_types_00751fa0[index].code;
          if (severity != no_input_match)
            ++consumed;
          break;
        }
      }
      if (consumed < server_packet_field<std::int32_t>(
                         session_input_string_count_00e7d0d0, 0)) {
        char message[128];
        format_006c4f81(message, failure_unknown_argument_007520d8,
                        input_argument(consumed));
        append_session_input_error_005aef10(message);
        return;
      }
    }
  }

  std::uint32_t amount_bits = 0xc3000000u;
  if (server_packet_field<std::int32_t>(session_input_float_count_00e7d198, 0) >
      0)
    amount_bits =
        server_packet_field<std::uint32_t>(session_input_floats_00e7d0dc, 0);
  auto *transition = reinterpret_cast<std::uint8_t *>(
      network::default_session_transition_0055a610());
  auto *focus = server_packet_field<std::uint8_t *>(transition, 0x0c);
  const auto model_index =
      focus == nullptr ? -1 : server_packet_field<std::int32_t>(focus, 0x5b2);
  if (model_index < 0 ||
      server_packet_field<std::uint8_t>(
          nr::physics::get_model_record_004f5970(model_index), 0x59b) == 0) {
    append_session_input_error_005aef10(failure_no_focus_00752104);
    return;
  }
  auto *model = nr::physics::get_model_record_004f5970(model_index);
  if (severity == 0x22) {
    server_packet_field<std::uint32_t>(model, 0x139f) |= 0x40u;
  } else if (severity == 0x23) {
    server_packet_field<std::uint32_t>(model, 0x139f) |= 0x80u;
  } else {
    input_apply_mechanical_fault(model, wheel, component, severity, wheel, 1,
                                 amount_bits);
  }
}

// Main [005AFB20,005AFB26) and [005AFB30,005AFB36). Both leaves return
// -111; the setter has a cdecl integer argument but does not read it.
__declspec(naked) static std::int32_t __cdecl get_pit_stall_005afb20() {
  __asm {
        mov eax, 0FFFFFF91h
        ret
  }
}

__declspec(naked) static std::int32_t __cdecl
set_pit_stall_005afb30(std::int32_t) {
  __asm {
        mov eax, 0FFFFFF91h
        ret
  }
}

// Main [005AF6A0,005AF6CC), 44 bytes.
static void __cdecl get_input_pit_stall_005af6a0() {
  const auto index = get_pit_stall_005afb20();
  char message[128];
  format_006c4f81(message, get_pit_stall_result_00752154, index);
  clear_session_input_005af0d0(message);
}

// Main [005AF6D0,005AF734), 100 bytes.
static void __cdecl set_input_pit_stall_005af6d0() {
  if (server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0,
                                        0) != 0 ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198,
                                        0) != 1) {
    append_session_input_error_005aef10(set_pit_stall_usage_0075216c);
    return;
  }
  std::int32_t index;
  __asm {
        fld dword ptr session_input_floats_00e7d0dc
        fistp dword ptr index
        push index
        call set_pit_stall_005afb30
        add esp, 4
        mov index, eax
  }
  char message[128];
  format_006c4f81(message, set_pit_stall_result_00752160, index);
  clear_session_input_005af0d0(message);
}

// Main [005AF740,005AF767), 39 bytes; successful validation has no action.
static void __cdecl test_input_005af740() {
  const auto strings =
      server_packet_field<std::int32_t>(session_input_string_count_00e7d0d0, 0);
  if ((strings != 1 && strings != 2) ||
      server_packet_field<std::int32_t>(session_input_float_count_00e7d198,
                                        0) != 1)
    append_session_input_error_005aef10(test_usage_00752184);
}

// NR2003.exe 005AEE00, 270 bytes.
void __cdecl reset_session_input_005aee00() { select_session_input(); }

// NR2003.exe 0057AF40, 29 bytes.
std::uint32_t __cdecl session_input_active_0057af40(std::uint32_t index) {
  return server_packet_field<std::uint32_t>(session_input_values_00d35b18,
                                            index * 10u) == 0x3F800000u
             ? 1u
             : 0u;
}

// NR2003.exe 005AF890, 653 bytes.
void __cdecl poll_session_input_005af890() {
  if (*reinterpret_cast<volatile std::uint8_t *>(session_input_text_00e7d100) ==
      0)
    return;
  char *next = session_input_text_00e7d100;
  std::uint32_t strings = 0, floats = 0;
  auto *token = session_input_token_005cff54(
      session_input_delimiters_006f71f0, session_input_text_00e7d100, &next);
  auto output =
      reinterpret_cast<std::uintptr_t>(session_input_strings_00e7d1a0);
  while (token != nullptr) {
    auto left = reinterpret_cast<std::uintptr_t>(token);
    auto right =
        reinterpret_cast<std::uintptr_t>(session_input_stop_token_006f71ec);
    bool equal;
    do {
      const auto a = *reinterpret_cast<const volatile std::uint8_t *>(left);
      const auto b = *reinterpret_cast<const volatile std::uint8_t *>(right);
      equal = a == b;
      if (!equal || a == 0)
        break;
      ++left;
      ++right;
    } while (true);
    if (equal) {
      select_session_input();
      return;
    }
    float value;
    if (scan_006c4ac9(token, session_input_float_format_007521ac, &value) ==
        1) {
      if (floats == 4) {
        append_session_input_error_005aef10(session_input_float_error_007521b0);
        return;
      }
      auto *destination = session_input_floats_00e7d0dc + floats * 4u;
      __asm {
                mov eax, destination
                fld value
                fstp dword ptr [eax]
      }
      ++floats;
    } else {
      if (input_scan_bytes(token) - 1u >= 0x27u) {
        append_session_input_error_005aef10(
            session_input_length_error_007521e0);
        return;
      }
      if (output == reinterpret_cast<std::uintptr_t>(
                        session_input_strings_end_00e7d240)) {
        append_session_input_error_005aef10(
            session_input_string_error_007521c8);
        return;
      }
      ++strings;
      auto destination = output;
      output += 0x28u;
      auto source = reinterpret_cast<std::uintptr_t>(token);
      std::uint8_t byte;
      do {
        byte = *reinterpret_cast<const volatile std::uint8_t *>(source++);
        *reinterpret_cast<volatile std::uint8_t *>(destination++) = byte;
      } while (byte != 0);
    }
    token = session_input_token_005cff54(session_input_delimiters_006f71f0,
                                         next, &next);
  }
  server_packet_field<std::uint32_t>(session_input_float_count_00e7d198, 0) =
      floats;
  server_packet_field<std::uint32_t>(session_input_string_count_00e7d0d0, 0) =
      strings - 1u;
  if (static_cast<std::int32_t>(strings) > -1)
    select_session_input();
}

// NR2003.exe 005AEF10, 59 bytes.
void __cdecl append_session_input_error_005aef10(const char *text) {
  server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) =
      0xFFFFFF80u;
  const auto bytes = input_scan_bytes(text);
  auto source = reinterpret_cast<std::uintptr_t>(text);
  auto destination =
      reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100) +
      input_scan_bytes(session_input_text_00e7d100) - 1u;
  for (std::uint32_t remaining = bytes >> 2; remaining != 0; --remaining) {
    const auto value =
        *reinterpret_cast<const volatile std::uint32_t *>(source);
    *reinterpret_cast<volatile std::uint32_t *>(destination) = value;
    source += 4u;
    destination += 4u;
  }
  for (std::uint32_t remaining = bytes & 3u; remaining != 0; --remaining)
    *reinterpret_cast<volatile std::uint8_t *>(destination++) =
        *reinterpret_cast<const volatile std::uint8_t *>(source++);
}

// NR2003.exe 005AF0D0, 141 bytes.
void __cdecl clear_session_input_005af0d0(const char *text) {
  const auto first =
      *reinterpret_cast<volatile std::uint8_t *>(session_input_text_00e7d100);
  if (first == 0 && text == nullptr)
    return;
  if (text != nullptr)
    copy_n_006c4b00(session_input_text_00e7d100, text, 0x80);
  else {
    const auto mode =
        server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0);
    if (mode == 0xFFFFFF80u) {
      auto destination =
          reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100) +
          input_scan_bytes(session_input_text_00e7d100) - 1u;
      const auto low = server_packet_field<std::uint32_t>(
          session_input_failure_suffix_007520a0, 0);
      const auto high = server_packet_field<std::uint32_t>(
          session_input_failure_suffix_007520a0, 4);
      *reinterpret_cast<volatile std::uint32_t *>(destination) = low;
      *reinterpret_cast<volatile std::uint32_t *>(destination + 4u) = high;
    } else {
      const auto low = server_packet_field<std::uint32_t>(
          session_input_success_suffix_007520a8, 0);
      auto destination =
          reinterpret_cast<std::uintptr_t>(session_input_text_00e7d100) +
          input_scan_bytes(session_input_text_00e7d100) - 1u;
      const auto high = server_packet_field<std::uint8_t>(
          session_input_success_suffix_007520a8, 4);
      *reinterpret_cast<volatile std::uint32_t *>(destination) = low;
      *reinterpret_cast<volatile std::uint8_t *>(destination + 4u) = high;
    }
  }
  write_game_server_report_004fabc0(1, session_input_text_00e7d100);
  *reinterpret_cast<volatile std::uint8_t *>(session_input_text_00e7d100) = 0;
  server_packet_field<std::uint32_t>(track_input_mode_00751fe0, 0) =
      0xFFFFFF80u;
}
} // namespace nr2003::core
