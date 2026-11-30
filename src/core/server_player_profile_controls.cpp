#include "../graphics/main_model_render_particles.h"
#include "../runtime/rts.h"
#include "../runtime/rts_startup.h"
#include "session_model_geometry.h"

#include <cstring>

__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);

namespace nr2003::server {

extern void *renderer_00f5d8e4;
extern char renderer_filename_0072b6f8[256];
extern std::uint8_t auxiliary_first_flags_0072b818[4],
    auxiliary_second_flags_0072b81c[4];
extern volatile std::uint32_t renderer_gamma_0072b860;
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
void __cdecl format_player_directory_00445a80(char *, std::uint32_t,
                                              const char *, const char *);
bool __cdecl task_update_available_005f88b0(std::uint8_t *);
void __cdecl submit_task_update_005f8930(std::uint8_t *);

bool __cdecl in_background_005f8380();
bool __cdecl foreground_has_background_disabled_005f7460();
void __cdecl disable_background_005f8450();
void __cdecl enable_background_005f8490();
void __cdecl request_foreground_action_005f74b0(RtsForegroundAction, void *,
                                                void *);
void __cdecl clear_invalid_input_axis_bindings_0057a250();
void __cdecl rebuild_input_button_masks_0057c300();
void __cdecl rebuild_input_key_filter_0057c2a0();
void __cdecl begin_005cff00(std::int32_t);
void __cdecl end_005cff20();

extern volatile std::uint32_t input_count_00f5c278, input_mask_00f5c27c;
extern volatile std::uint32_t input_minimum_00f5c280[16],
    input_low_limit_00f5c2c0[16];
extern volatile std::uint32_t input_center_00f5c300[16],
    input_maximum_00f5c340[16];
extern volatile std::uint32_t input_high_limit_00f5c380[16],
    input_curve_mask_00f5c3c0;
extern volatile std::uint32_t input_quadratic_00f5c3c4[16],
    input_linear_00f5c404[16];
extern volatile std::uint32_t input_constant_00f5c444[16];

volatile std::uint8_t braking_help_0072c58e = 1;
volatile std::uint8_t traction_help_0072c58f = 1;
volatile std::uint8_t racing_line_0072c593 = 1;
volatile std::uint8_t stability_control_0072c594 = 1;
volatile std::uint8_t input_automatic_shift_0072b5e8 = 1;
volatile std::uint8_t low_speed_steering_ratio_enabled_0074ba08 = 1;

volatile std::uint8_t graphics_effects_0072b7f8[5]{1, 1, 1, 1, 0};
volatile std::uint8_t graphics_particles_0072b808[6]{1, 1, 1, 1, 1, 1};
volatile std::uint8_t graphics_particle_support_0072b810[6]{1, 1, 1, 1, 1, 1};
volatile std::uint32_t graphics_detail_0072b820[7]{1,           1,  1, 50,
                                                   0xffffffffu, 50, 25};
volatile std::uint32_t graphics_opponent_counts_0072b854[2]{12, 3};
volatile std::uint8_t graphics_lighting_0072b85c[2]{1, 1};
volatile std::uint8_t graphics_shadow_cockpit_0072b865 = 1;
volatile std::uint32_t graphics_shadow_options_0072b868[5]{5, 9, 256, 512, 64};
volatile float graphics_track_specular_0072b87c[3]{1.0f, 50.0f, 75.0f};

volatile std::uint32_t graphics_particle_secondary_0074f1a0 = 0xffffffffu;
volatile float draw_ahead_distance_0074f1ec = 1500.0f,
               draw_behind_distance_0074f1f0 = 300.0f;
volatile float draw_ahead_weight_0074f1f4 = 0.5f,
               draw_behind_weight_0074f1f8 = 0.5f;
volatile std::int32_t graphics_mirror_detail_0074f1fc = 2;
volatile std::int32_t graphics_cars_ahead_0074f210 = 48,
                      graphics_cars_behind_0074f214 = 48;

namespace {

constexpr std::uint8_t *profile_bytes(unsigned address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

#pragma pack(push, 1)
template <class T> struct PackedCell {
  volatile T value;
};
#pragma pack(pop)

template <unsigned Address, class T> volatile T &profile_cell() {
  static_assert(Address >= 0x00760000 &&
                Address - 0x00760000 + sizeof(T) <=
                    sizeof(server_zero_state_00760000));
  return reinterpret_cast<PackedCell<T> *>(profile_bytes(Address))->value;
}

template <unsigned Request, unsigned Payload, class T>
__declspec(noinline) std::int32_t __cdecl publish_control_option(T value) {
  auto *const request = server_zero_state_00760000 + (Request - 0x00760000);
  if (!task_update_available_005f88b0(request))
    return 0;
  profile_cell<Payload, T>() = value;
  submit_task_update_005f8930(request);
  return 1;
}

template <unsigned Slot, class Result, class... Args>
Result call_renderer_method(void *renderer, Args... args) {
  auto *const table = *static_cast<void ***>(renderer);
  using Method = Result(__thiscall *)(void *, Args...);
  return reinterpret_cast<Method>(table[Slot / sizeof(void *)])(renderer,
                                                                args...);
}

template <unsigned Slot, class Result, class... Args>
__declspec(noinline) Result __cdecl control_renderer_call(Args... args) {
  return call_renderer_method<Slot, Result>(
      static_cast<void *volatile &>(renderer_00f5d8e4), args...);
}

// Server 005D3FD0 and 005D3FB0 access the seven-dword renderer settings block.
struct RendererOptions {
  std::uint8_t bytes[0x1c];
};

__declspec(noinline) const void *__cdecl read_renderer_options_005d3fd0() {
  return call_renderer_method<0xac, const void *>(
      static_cast<void *volatile &>(renderer_00f5d8e4));
}

// Server 00445C10 formats the profile name before prepending the players root.
__declspec(noinline) void __cdecl
build_control_profile_path_00445c10(char *output, std::uint32_t capacity,
                                    const char *first, const char *last) {
  constexpr char prefix[] = "players\\";
  if (capacity < sizeof(prefix) + 39) {
    if (output)
      output[0] = 0;
    return;
  }
  char name[0x405]{profile_cell<0x008977fc, char>()};
  format_player_directory_00445a80(name, sizeof(name), first, last);
  output[0] = 0;
  if (!name[0])
    return;
  std::memcpy(output, prefix, sizeof(prefix));
  std::memcpy(output + sizeof(prefix) - 1, name, std::strlen(name) + 1);
}

__declspec(noinline) const char *__cdecl
get_control_profile_path_00445e90(const char *first) {
  auto *const output = reinterpret_cast<char *>(profile_bytes(0x008973e8));
  if (!first) {
    output[0] = 0;
    return nullptr;
  }
  build_control_profile_path_00445c10(output, 0x405, first, first + 0x10);
  return *static_cast<volatile char *>(output) ? output : nullptr;
}

} // namespace

__declspec(noinline) const char *__cdecl
get_current_control_profile_path_00445ee0() {
  return get_control_profile_path_00445e90(
      reinterpret_cast<const char *>(profile_bytes(0x00896fac)));
}

// Server 00445EF0: changing to the RTS home alone is not success.
__declspec(noinline) std::int32_t __cdecl
enter_control_profile_directory_00445ef0() {
  const auto *const directory = get_current_control_profile_path_00445ee0();
  return directory && ::fileChDir(::fileGetHomeDir()) && ::fileChDir(directory);
}

namespace {

// Server 005D0930..005D09A8. The stock block is contiguous; the live Server
// calibration fields in server_game_main.cpp are separate canonical objects.
__declspec(noinline) std::int32_t __cdecl
read_joystick_calibration_005d0930(PapyFile *file) {
  struct Calibration {
    std::uint32_t tag, version, count, mask;
    std::uint32_t minimum[16], low_limit[16], center[16], maximum[16],
        high_limit[16];
    std::uint32_t curve_mask, quadratic[16], linear[16], constant[16];
  } stored;
  static_assert(sizeof(Calibration) == 0x214);
  if (!::_fileReadExact(file, &stored, sizeof(stored)) ||
      stored.tag != 0x504a4f59 || stored.version != 0x100 ||
      input_mask_00f5c27c != stored.mask ||
      input_count_00f5c278 != stored.count)
    return false;

  profile_cell<0x00f5c270, std::uint32_t>() = stored.tag;
  profile_cell<0x00f5c274, std::uint32_t>() = stored.version;
  input_count_00f5c278 = stored.count;
  input_mask_00f5c27c = stored.mask;
  const auto copy = [](volatile std::uint32_t (&out)[16],
                       const std::uint32_t (&in)[16]) {
    for (unsigned i = 0; i != 16; ++i)
      out[i] = in[i];
  };
  copy(input_minimum_00f5c280, stored.minimum);
  copy(input_low_limit_00f5c2c0, stored.low_limit);
  copy(input_center_00f5c300, stored.center);
  copy(input_maximum_00f5c340, stored.maximum);
  copy(input_high_limit_00f5c380, stored.high_limit);
  input_curve_mask_00f5c3c0 = stored.curve_mask;
  copy(input_quadratic_00f5c3c4, stored.quadratic);
  copy(input_linear_00f5c404, stored.linear);
  copy(input_constant_00f5c444, stored.constant);
  return true;
}

__declspec(noinline) void __cdecl
set_binding_sources_0057c0c0(std::int32_t index, std::uint32_t mask) {
  auto *const binding = reinterpret_cast<PackedCell<std::uint32_t> *>(
      profile_bytes(0x00d36d2c + index * 0x1d));
  binding->value = mask;
}

__declspec(noinline) void __cdecl
set_binding_editable_0057c110(std::int32_t index, std::uint8_t editable) {
  auto *const binding = reinterpret_cast<PackedCell<std::uint32_t> *>(
      profile_bytes(0x00d36d34 + index * 0x1d));
  binding->value = editable != 0;
}

// Server 0057B890 overwrites the allowed sources and editable flag for two
// bindings.
__declspec(noinline) void __cdecl restore_control_binding_filters_0057b890() {
  set_binding_sources_0057c0c0(0x14, 7);
  set_binding_editable_0057c110(0x14, 1);
  set_binding_sources_0057c0c0(0x15, 7);
  set_binding_editable_0057c110(0x15, 1);
}

// Server 0057A100 replaces the live bindings' 115-entry persisted prefix.
void __cdecl read_control_bindings_foreground_0057a100(void *output,
                                                       void *argument) {
  constexpr unsigned packed_size = 0xd07;
  auto *const scratch = profile_bytes(0x00d35428);
  auto &result = *static_cast<std::int32_t *>(output);
  if (!::piffReadChunk(scratch, 0x4354524c, 0, packed_size,
                       *static_cast<PapyFile **>(argument))) {
    result = 0;
    return;
  }
  std::memcpy(profile_bytes(0x00d36d28), scratch, packed_size);
  clear_invalid_input_axis_bindings_0057a250();
  restore_control_binding_filters_0057b890();
  profile_cell<0x00d3a095, std::uint8_t>() = 1;
  rebuild_input_button_masks_0057c300();
  rebuild_input_key_filter_0057c2a0();
  result = 1;
}

__declspec(noinline) std::int32_t __cdecl
read_control_bindings_0057a090(PapyFile *file) {
  std::int32_t result;
  if (in_background_005f8380()) {
    request_foreground_action_005f74b0(
        read_control_bindings_foreground_0057a100, &result, &file);
  } else if (!foreground_has_background_disabled_005f7460()) {
    disable_background_005f8450();
    read_control_bindings_foreground_0057a100(&result, &file);
    enable_background_005f8490();
  } else {
    read_control_bindings_foreground_0057a100(&result, &file);
  }
  return result;
}

volatile std::uint8_t input_automatic_clutch_0072b5e9 = 1;
volatile std::int32_t input_steering_linearity_0072b5ec = 50;
volatile std::int32_t input_force_strength_0072b5f0 = 80;
volatile std::uint8_t input_force_enabled_0072b5f4 = 1;
volatile std::int32_t input_controller_mode_0072b5f8 = 1;

// 0043F3D9 / 0043F5A1 both reopen from the file value, even after a failed CTRL
// read.
void reopen_control_input() {
  end_005cff20();
  const auto enabled = profile_cell<0x00893db4, std::int32_t>() != 0;
  profile_cell<0x00893e95, std::uint8_t>() = 0;
  begin_005cff00(enabled);
}

float control_percentage(std::int32_t value) {
  float result;
  __asm {
        fild value
        fmul dword ptr [session_percent_006e94a4]
        fstp result
  }
  return result;
}

void publish_loaded_control_options() {
  profile_cell<0x00893e96, std::uint8_t>() =
      profile_cell<0x00893e95, std::uint8_t>();
  const auto shift = profile_cell<0x00893dac, std::uint8_t>();
  const auto sensitivity_mode = profile_cell<0x00893e54, std::int32_t>();
  profile_cell<0x00893da8, std::int32_t>() = sensitivity_mode;
  input_automatic_shift_0072b5e8 = shift;
  const auto clutch = profile_cell<0x00893de4, std::uint8_t>();
  input_automatic_clutch_0072b5e9 = clutch;
  publish_control_option<0x00c68350, 0x00c5e660>(shift    ? 0
                                                 : clutch ? 1
                                                          : 3); // 005709D0
  const auto mode = profile_cell<0x00893da8, std::int32_t>();
  publish_control_option<0x00c6e728, 0x00c6819c>(
      mode == 1 || mode == 2 ? mode : 0); // 00570A00

  const auto strength = profile_cell<0x00893db0, std::int32_t>();
  input_force_strength_0072b5f0 = strength;
  publish_control_option<0x00c6fb9c, 0x00c66828>(
      control_percentage(strength)); // 00570A30
  const auto first_scale = profile_cell<0x00893e48, std::int32_t>();
  profile_cell<0x00893e88, std::int32_t>() = first_scale;
  publish_control_option<0x00c5e51c, 0x00c693f0>(
      static_cast<float>(first_scale)); // 00570A60
  const auto second_scale = profile_cell<0x00893dec, std::int32_t>();
  profile_cell<0x00893e8c, std::int32_t>() = second_scale;
  publish_control_option<0x00c66834, 0x00c6f3ec>(
      static_cast<float>(second_scale)); // 00570A90
  const auto third_scale = profile_cell<0x00893e4c, std::int32_t>();
  profile_cell<0x00893e90, std::int32_t>() = third_scale;
  publish_control_option<0x00c6eb04, 0x00c680b8>(
      static_cast<float>(third_scale)); // 00570AC0

  const auto force = profile_cell<0x00893de5, std::uint8_t>();
  input_force_enabled_0072b5f4 = force;
  publish_control_option<0x00c6a5a4, 0x00c68185>(force); // 00570AF0
  const auto first_flag = profile_cell<0x00893db8, std::uint8_t>();
  profile_cell<0x00893e94, std::uint8_t>() = first_flag;
  publish_control_option<0x00c6e7a4, 0x00c6fdf1>(first_flag); // 00570B20
  const auto second_flag = profile_cell<0x00893df0, std::uint8_t>();
  profile_cell<0x00893db9, std::uint8_t>() = second_flag;
  publish_control_option<0x00c6e77c, 0x00c5e784>(second_flag); // 00570910

  const auto linearity = profile_cell<0x00893e50, std::int32_t>();
  input_steering_linearity_0072b5ec = linearity;
  publish_control_option<0x00c6821c, 0x00c69474>(
      static_cast<float>(linearity)); // 00570940
  const auto fourth_scale = profile_cell<0x00893e1c, std::int32_t>();
  profile_cell<0x00893e80, std::int32_t>() = fourth_scale;
  publish_control_option<0x00c680a4, 0x00c6a4d0>(
      static_cast<float>(fourth_scale)); // 00570970
  const auto fifth_scale = profile_cell<0x00893de8, std::int32_t>();
  profile_cell<0x00893e84, std::int32_t>() = fifth_scale;
  publish_control_option<0x00c6947c, 0x00c68264>(
      static_cast<float>(fifth_scale)); // 005709A0
  input_controller_mode_0072b5f8 = profile_cell<0x00893db4, std::int32_t>();
}

__declspec(noinline) void __cdecl
write_renderer_options_005d3fb0(const RendererOptions *options) {
  call_renderer_method<0xa8, void>(
      static_cast<void *volatile &>(renderer_00f5d8e4), options);
}

const float ahead_base = 240.0f, ahead_max_offset = 2000.0f;
const float behind_base = 80.0f, behind_max_offset = 800.0f;
const float distance_tenth = 0.1f, behind_spacing_scale = 0.45f;
const float behind_min_multiple = 3.0f;
const double renderer_detail_percent = 0.01;

// Server 00516BBA supplies the shared track spacing directly to ST0.
__declspec(noinline) float __cdecl read_track_spacing_00516bba() {
  return profile_cell<0x00bce768, float>();
}

// Server 005876D0 and 00587780 leave the clamped projections in x87
// registers, including the unordered path. Only bounds and results spill.
__declspec(noinline) void __cdecl
set_draw_ahead_distance_005876d0(float weight) {
  draw_ahead_weight_0074f1f4 = weight;
  float lower, upper;
  __asm {
        call read_track_spacing_00516bba
        fld dword ptr [ahead_base]
        fadd st(0), st(0)
        fstp lower
        fcom lower
        fnstsw ax
        test ah, 5
        jp ahead_check_upper
        fstp st(0)
        fld lower
    ahead_check_upper:
        fld dword ptr [ahead_max_offset]
        fadd dword ptr [ahead_base]
        fstp upper
        fcom upper
        fnstsw ax
        test ax, 4100h
        jne ahead_in_range
        fstp st(0)
        fld upper
    ahead_in_range:
        fld dword ptr [ahead_base]
        fmul dword ptr [session_half_006e944c]
        fstp upper
        fld lower
        fsubr st(0), st(1)
        fmul dword ptr [distance_tenth]
        fadd upper
        fcom upper
        fnstsw ax
        test ah, 5
        jp ahead_check_final
        fstp st(0)
        fld upper
    ahead_check_final:
        fcom dword ptr [ahead_base]
        fnstsw ax
        test ax, 4100h
        jne ahead_scale
        fstp st(0)
        fld dword ptr [ahead_base]
    ahead_scale:
        fxch st(1)
        fsub st(0), st(1)
        fmul weight
        fadd st(0), st(1)
        fstp dword ptr [draw_ahead_distance_0074f1ec]
        fstp st(0)
  }
}

__declspec(noinline) void __cdecl
set_draw_behind_distance_00587780(float weight) {
  draw_behind_weight_0074f1f8 = weight;
  float limit;
  __asm {
        call read_track_spacing_00516bba
        fmul dword ptr [behind_spacing_scale]
        fld dword ptr [behind_base]
        fmul dword ptr [behind_min_multiple]
        fstp limit
        fcom limit
        fnstsw ax
        test ah, 5
        jp behind_check_upper
        fstp st(0)
        fld limit
    behind_check_upper:
        fld dword ptr [behind_max_offset]
        fadd dword ptr [behind_base]
        fstp limit
        fcom limit
        fnstsw ax
        test ax, 4100h
        jne behind_scale
        fstp st(0)
        fld limit
    behind_scale:
        fsub dword ptr [behind_base]
        fmul weight
        fadd dword ptr [behind_base]
        fstp dword ptr [draw_behind_distance_0074f1f0]
  }
}

// Server 004417B0, 00441900, and 00441950 sanitize their live profile cells.
template <unsigned Index>
__declspec(noinline) std::int32_t __cdecl clamp_graphics_percentage() {
  auto &option = graphics_detail_0072b820[Index];
  const auto value = static_cast<std::int32_t>(option);
  const auto clamped = value < 0 ? 0 : value > 100 ? 100 : value;
  if (clamped != value)
    option = clamped;
  return clamped;
}

// Server 004419A0 and 004419E0 restore distinct defaults for invalid counts.
template <unsigned Index, std::int32_t Minimum, std::int32_t Fallback>
__declspec(noinline) std::int32_t __cdecl validated_opponent_count() {
  auto &option = graphics_opponent_counts_0072b854[Index];
  const auto value = static_cast<std::int32_t>(option);
  if (value >= Minimum && value <= 42)
    return value;
  option = Fallback;
  return Fallback;
}

// AL-returning option readers 00441670, 004416F0, 00441710, 00441750, 00441770.
template <auto &Options>
__declspec(noinline) std::uint8_t __cdecl
read_graphics_flag(std::int32_t index) {
  if (index < 0 || static_cast<unsigned>(index) >= sizeof(Options))
    return 0;
  return static_cast<volatile std::uint8_t &>(Options[index]);
}

bool graphics_feature(std::int32_t index) {
  return read_graphics_flag<auxiliary_second_flags_0072b81c>(index) &&
         read_graphics_flag<auxiliary_first_flags_0072b818>(index);
}

void set_renderer_option_word(RendererOptions &options, std::size_t offset,
                              std::uint32_t value) {
  std::memcpy(options.bytes + offset, &value, sizeof(value));
}

__declspec(noinline) std::uint32_t __cdecl read_particle_graphics_00582c50() {
  return static_cast<volatile std::uint32_t &>(particle_flags_0074f198);
}

__declspec(noinline) std::uint32_t __cdecl
read_particle_graphics_secondary_005850a0() {
  return graphics_particle_secondary_0074f1a0;
}

__declspec(noinline) std::int32_t __cdecl
set_particle_graphics_00582c30(std::uint32_t flags) {
  flags |= 0x40u;
  static_cast<volatile std::uint32_t &>(particle_flags_0074f198) = flags;
  return publish_control_option<0x00c6fad4, 0x00c68260>(flags); // 00571510
}

__declspec(noinline) void __cdecl
set_particle_graphics_secondary_00585090(std::uint32_t flags) {
  graphics_particle_secondary_0074f1a0 = flags;
}

void publish_particle_graphics() {
  constexpr std::uint32_t masks[]{0x11, 8, 2, 0x20, 0x100}; // 0072B83C
  auto primary = read_particle_graphics_00582c50();
  auto secondary = read_particle_graphics_secondary_005850a0();
  for (std::int32_t i = 0; i != 6; ++i) {
    const bool enabled =
        read_graphics_flag<graphics_particle_support_0072b810>(i) &&
        read_graphics_flag<graphics_particles_0072b808>(i);
    if (i == 5)
      secondary = enabled ? secondary | 1u : secondary & ~1u;
    else
      primary = enabled ? primary | masks[i] : primary & ~masks[i];
  }
  set_particle_graphics_00582c30(primary);
  set_particle_graphics_secondary_00585090(secondary);
}

void set_graphics_render_weight() {
  const auto weight = clamp_graphics_percentage<3>();
  double detail;
  __asm {
        fild weight
        fmul qword ptr [renderer_detail_percent]
        fstp detail
  }
  control_renderer_call<0xbc, void>(detail); // 005D3BA0
}

void apply_renderer_option_block() {
  RendererOptions options;
  std::memcpy(&options, read_renderer_options_005d3fd0(), sizeof(options));
  options.bytes[0] = read_graphics_flag<graphics_effects_0072b7f8>(0);
  set_renderer_option_word(
      options, 0x0a, profile_cell<0x00894528, std::uint32_t>()); // 00441650
  options.bytes[2] = 1;
  options.bytes[4] = read_graphics_flag<graphics_effects_0072b7f8>(2);
  options.bytes[5] = read_graphics_flag<graphics_effects_0072b7f8>(1);
  options.bytes[7] = read_graphics_flag<graphics_effects_0072b7f8>(4);
  options.bytes[8] = graphics_feature(1);
  set_renderer_option_word(options, 0x10, graphics_detail_0072b820[1]);
  options.bytes[9] = read_graphics_flag<graphics_effects_0072b7f8>(3);
  const bool disable_specular =
      compare_strings_006c6040(renderer_filename_0072b6f8, "rend_ogl.dll") !=
          0 &&
      (profile_cell<0x00894abc, std::uint8_t>() ||
       !control_renderer_call<0xe0, std::uint8_t>()); // 005D3080
  options.bytes[1] =
      disable_specular ? 0 : read_graphics_flag<graphics_effects_0072b7f8>(1);

  const auto car_detail = graphics_detail_0072b820[2]; // 00441AE0
  set_renderer_option_word(options, 0x14,
                           car_detail == 0   ? 8
                           : car_detail == 2 ? 0
                                             : 4);
  const auto pit_crew_detail =
      profile_cell<0x00894aa8, std::uint32_t>(); // 00441B20
  set_renderer_option_word(options, 0x18,
                           pit_crew_detail == 0   ? 0
                           : pit_crew_detail == 2 ? 2
                                                  : 1);
  options.bytes[14] = graphics_feature(2);
  options.bytes[15] = graphics_feature(3);
  write_renderer_options_005d3fb0(&options);
}

// Server 005D3550 is the only dispatch in this sequence with a null check.
__declspec(noinline) void __cdecl
set_renderer_feature_005d3550(std::int32_t feature, std::int32_t value) {
  if (auto *const renderer = static_cast<void *volatile &>(renderer_00f5d8e4))
    call_renderer_method<0xfc, void>(renderer, feature, value);
}

void apply_renderer_shadows() {
  set_renderer_feature_005d3550(0, 1);
  control_renderer_call<0x1b4, void>(profile_cell<0x00894ac0, std::uint32_t>());
  control_renderer_call<0x1b8, void>(profile_cell<0x00894ac4, std::uint32_t>());
  control_renderer_call<0x1bc, void>(graphics_shadow_cockpit_0072b865);
  control_renderer_call<0x1c0, void>(graphics_shadow_options_0072b868[0]);
  control_renderer_call<0x1c4, void>(graphics_shadow_options_0072b868[1]);
  const auto texture_height = graphics_shadow_options_0072b868[3];
  control_renderer_call<0x1c8, void>(graphics_shadow_options_0072b868[2],
                                     texture_height);
  control_renderer_call<0x1cc, void>(graphics_shadow_options_0072b868[4]);
  control_renderer_call<0x1d0, void>(profile_cell<0x00894ac8, std::uint8_t>());
  control_renderer_call<0x1e0, void>(profile_cell<0x00894abd, std::uint8_t>());
  control_renderer_call<0x1ec, void>(profile_cell<0x00894abe, std::uint8_t>());
  control_renderer_call<0x1d4, void>(graphics_track_specular_0072b87c[0]);
  control_renderer_call<0x1d8, void>(graphics_track_specular_0072b87c[1]);
  control_renderer_call<0x1dc, void>(graphics_track_specular_0072b87c[2]);
}

template <auto &Option>
__declspec(noinline) auto __cdecl read_control_assist() {
  return Option;
}

__declspec(noinline) std::int32_t __cdecl read_steering_assist_00443050() {
  return profile_cell<0x00894cec, std::int32_t>();
}

__declspec(noinline) void __cdecl
set_mirror_detail_00587800(std::int32_t value) {
  graphics_mirror_detail_0074f1fc = value;
}

__declspec(noinline) void __cdecl set_cars_ahead_00587810(std::int32_t value) {
  graphics_cars_ahead_0074f210 = value;
}

__declspec(noinline) void __cdecl set_cars_behind_00587820(std::int32_t value) {
  graphics_cars_behind_0074f214 = value;
}

} // namespace

__declspec(noinline) const void *__cdecl read_graphics_session_004552c0() {
  return profile_bytes(0x008afbe8);
}

std::int32_t __cdecl publish_braking_help_00570b50(std::uint8_t value) {
  return publish_control_option<0x00c6fdb8, 0x00c694a1>(value);
}

std::int32_t __cdecl publish_traction_help_00570b80(std::uint8_t value) {
  return publish_control_option<0x00c667b8, 0x00c6a4d8>(value);
}

std::int32_t __cdecl publish_stability_control_00570bb0(std::uint8_t value) {
  return publish_control_option<0x00c6944c, 0x00c6684d>(value);
}

std::int32_t __cdecl publish_steering_assist_00570be0(std::int32_t value) {
  return publish_control_option<0x00c6a610, 0x00c5e788>(value);
}

// Server 00443180..004431DE publishes traction before braking. The line option
// replaces one byte of a copy returned by renderer slot AC, not the entire
// word.
void __cdecl apply_control_assists_00443180() {
  publish_traction_help_00570b80(
      read_control_assist<traction_help_0072c58f>()); // 00443010
  publish_braking_help_00570b50(
      read_control_assist<braking_help_0072c58e>()); // 00442FF0
  publish_stability_control_00570bb0(
      read_control_assist<stability_control_0072c594>()); // 00443030
  publish_steering_assist_00570be0(read_steering_assist_00443050());
  RendererOptions options;
  std::memcpy(&options, read_renderer_options_005d3fd0(), sizeof(options));
  options.bytes[3] = read_control_assist<racing_line_0072c593>(); // 00442FB0
  write_renderer_options_005d3fb0(&options);
}

// Server 00441E50..0044221F applies the loaded graphics profile.
void __cdecl apply_player_graphics_00441e50() {
  publish_particle_graphics();
  set_graphics_render_weight();
  apply_renderer_option_block();

  const auto game_style = static_cast<const volatile std::int32_t *>(
      read_graphics_session_004552c0())[2];
  control_renderer_call<0xb0, void>(game_style == 0   ? 0.6
                                    : game_style == 1 ? 0.8
                                                      : -1.0); // 005D2FE0
  set_cars_ahead_00587810(validated_opponent_count<0, 5, 23>());
  set_cars_behind_00587820(validated_opponent_count<1, 2, 42>());
  set_draw_ahead_distance_005876d0(
      control_percentage(clamp_graphics_percentage<5>()));
  set_draw_behind_distance_00587780(
      control_percentage(clamp_graphics_percentage<6>()));
  set_mirror_detail_00587800(
      static_cast<std::int32_t>(graphics_detail_0072b820[0]));
  control_renderer_call<0x198, void>(graphics_lighting_0072b85c[0]);
  control_renderer_call<0x19c, void>(graphics_lighting_0072b85c[1]);
  control_renderer_call<0x1a4, void>(profile_cell<0x00894ab0, std::uint8_t>());
  control_renderer_call<0x1a0, void>(profile_cell<0x00894ab8, std::uint32_t>());
  if (control_renderer_call<0x15c, std::uint8_t>()) {
    control_renderer_call<0x168, void>(
        control_percentage(static_cast<std::int32_t>(renderer_gamma_0072b860)));
    control_renderer_call<0x170, void>(
        control_percentage(profile_cell<0x00894ab4, std::int32_t>()));
  }
  apply_renderer_shadows();
}

namespace {
// Server 0043F1D0 changes the scratch fields one read at a time, even if
// a truncated controls.cfg ultimately fails.
__declspec(noinline) std::int32_t __cdecl load_player_controls_0043f1d0() {
  profile_cell<0x00893e96, std::uint8_t>() = 0;
  if (!enter_control_profile_directory_00445ef0())
    return 0;
  PapyFile *file;
  if (!::fileOpenRead(&file, "controls.cfg"))
    return 0;

  unsigned long tag, version;
  long length;
  std::int32_t result = 0;
  if (::piffReadChunkHeader(&tag, &version, &length, file) &&
      tag == 0x43434647 && version == 0) {
    struct OptionRead {
      unsigned address;
      unsigned long size;
    };
    static constexpr OptionRead reads[] = {
        {0x00893dac, 1}, {0x00893de4, 1}, {0x00893e54, 4}, {0x00893db0, 4},
        {0x00893e48, 4}, {0x00893dec, 4}, {0x00893e4c, 4}, {0x00893de5, 1},
        {0x00893db8, 1}, {0x00893df0, 1}, {0x00893e50, 4}, {0x00893e1c, 4},
        {0x00893de8, 4}, {0x00893db4, 4},
    };
    bool complete = true;
    for (const auto &read : reads) {
      if (!::_fileReadExact(file, profile_bytes(read.address), read.size)) {
        complete = false;
        break;
      }
    }
    if (complete) {
      if (profile_cell<0x00893db4, std::int32_t>() !=
          input_controller_mode_0072b5f8)
        reopen_control_input();
      if (read_joystick_calibration_005d0930(file))
        profile_cell<0x00893e95, std::uint8_t>() = 1;
      if (read_control_bindings_0057a090(file)) {
        publish_loaded_control_options();
        result = 1;
      } else if (profile_cell<0x00893db4, std::int32_t>() !=
                 input_controller_mode_0072b5f8) {
        reopen_control_input();
      }
    }
  }
  ::fileClose(file);
  return result;
}
} // namespace

std::int32_t __cdecl load_player_controls_0043f1c0() {
  return load_player_controls_0043f1d0();
}

std::uint8_t __cdecl controls_profile_ready_0043f840() {
  return profile_cell<0x00893e96, std::uint8_t>();
}

} // namespace nr2003::server
