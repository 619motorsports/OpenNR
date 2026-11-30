#include "main_model_render_update.h"
#include "core/crt_binary_dispatch.h"
#include "core/game_background.h"
#include "core/game_server_model_updates.h"
#include "core/game_server_session_step.h"
#include "core/game_server_track_extended.h"
#include "core/game_server_track_frame.h"
#include "core/x87_trig.h"
#include "main_model_render_selection.h"
#include "network/communication.h"
#include "network/recording_playback.h"
#include "physics/model_drafting.h"

#pragma STDC FENV_ACCESS ON

#if defined(NR2003_SERVER_MODEL_RENDER_UPDATE)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl extract_track_frame_angles_005f6fd0(void *, void *,
                                                          void *, const void *);
std::int32_t __cdecl context_mode_005c2830(void *);
void __cdecl prepare_model_render_frame_00564900(void *, std::uint32_t);
void __cdecl adjust_model_render_frame_00564690(void *, std::uint32_t);
void __cdecl draw_model_render_frame_005636e0(void *, std::uint32_t);
#else
namespace nr2003::network {
#endif

namespace {
using Word = std::uint32_t;
using core::binding_load_float;
using core::binding_store_float;

template <class T = Word>
volatile T &field(const void *model, unsigned offset) {
  return *reinterpret_cast<volatile T *>(
      reinterpret_cast<std::uintptr_t>(model) + offset);
}

void *address(const void *model, unsigned offset) {
  return reinterpret_cast<void *>(reinterpret_cast<std::uintptr_t>(model) +
                                  offset);
}

#if defined(NR2003_SERVER_MODEL_RENDER_UPDATE)
using Mode = std::int32_t;
constexpr auto *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x760000u);
}
constexpr auto angles = extract_track_frame_angles_005f6fd0;
constexpr auto transform_frame = transform_model_render_frame_005646f0;
constexpr auto prepare_frame = prepare_model_render_frame_00564900;
constexpr auto blend = update_model_render_blend_00565280;
constexpr auto copy_frame = copy_model_render_frame_005652f0;
constexpr auto style_variant = model_render_style_00565340;
constexpr auto style_pair = model_render_style_pair_00565350;
constexpr auto select_frame = select_model_render_frame_005514a0;
constexpr auto draft = update_model_drafting_005af890;
constexpr auto adjust_frame = adjust_model_render_frame_00564690;
constexpr auto draw_frame = draw_model_render_frame_005636e0;
constexpr auto *object_table = cell(0x00882570);
constexpr auto *render_object = cell(0x00c7d7cc);
constexpr auto *frame_origin = cell(0x00e0a8b0);
constexpr auto *wind_enabled = cell(0x00c524c8);
bool selected_model(Word index) {
  return is_selected_model_0055a620(index) != 0;
}
void *transition(bool live) {
  return live ? active_model_transition_0055a120()
              : replay_model_transition_00502f80();
}
std::int32_t render_context() {
  return context_mode_005c2830(field<void *>(cell(0x00c07204), 0));
}
void write_packet(void *model, void *source) {
  write_session_model_packet_0054abe0(address(model, 0x1493), source, 1);
}
#else
using Mode = Word;
constexpr auto angles = core::extract_track_frame_angles_005f74c0;
constexpr auto transform_frame = transform_model_render_frame_00564be0;
constexpr auto prepare_frame = prepare_model_render_frame_00564df0;
constexpr auto blend = update_model_render_blend_00565770;
constexpr auto copy_frame = copy_model_render_frame_005657e0;
constexpr auto style_variant = model_render_style_00565830;
constexpr auto style_pair = model_render_style_pair_00565840;
constexpr auto select_frame = select_model_render_frame_00551990;
constexpr auto draft = nr::physics::update_model_drafting_005afd80;
constexpr auto adjust_frame = adjust_model_render_frame_00564b80;
constexpr auto draw_frame = draw_model_render_frame_00563bd0;
constexpr auto *object_table = core::server_model_objects_00883500;
constexpr auto *render_object = model_render_packet_00c7e75c;
constexpr auto *frame_origin = core::track_frame_origin_00e0b840;
constexpr auto *wind_enabled = sound_wind_enabled_00c53458;
bool selected_model(Word index) {
  return static_cast<std::uint8_t>(
             core::server_model_selected_0055ab10(index)) != 0;
}
void *transition(bool live) {
  return live ? default_session_transition_0055a610()
              : recording_transition_00503470();
}
std::int32_t render_context() {
  return context_mode_005c2d20(core::game_background_context_00c08194);
}
void write_packet(void *model, void *source) {
  core::write_session_model_packet_0054b0d0(
      core::server_model_packet_00592db0(static_cast<std::uint8_t *>(model)),
      source, 1);
}
#endif

constexpr float zero = 0, one = 1;

long double add(long double left, const volatile float &right) {
  __asm__ volatile("fadds %1" : "+t"(left) : "m"(right));
  return left;
}

long double subtract(long double left, const volatile float &right) {
  __asm__ volatile("fsubs %1" : "+t"(left) : "m"(right));
  return left;
}

long double multiply(long double left, const volatile float &right) {
  __asm__ volatile("fmuls %1" : "+t"(left) : "m"(right));
  return left;
}

unsigned compare(long double value, const volatile float &boundary) {
  unsigned short status;
  __asm__ volatile("fcomps %2; fnstsw %%ax"
                   : "=a"(status)
                   : "t"(value), "m"(boundary)
                   : "st");
  return status;
}

bool less(unsigned status) { return (status & 0x500u) == 0x100u; }
bool greater(unsigned status) { return (status & 0x4100u) == 0; }

long double fraction_part(long double value) {
#if defined(NR2003_SERVER_MODEL_RENDER_UPDATE)
  return crt_remainder_006c4d3a(value, 1.0L);
#else
  long double result;
  __asm__ volatile(
      "call \"?model_render_binary_math_006c522a@network@nr2003@@YAXXZ\""
      : "=t"(result)
      : "0"(1.0L), "u"(value)
      : "st(1)", "eax", "ecx", "edx", "cc", "memory");
  return result;
#endif
}

void advance_clamped(void *model, unsigned field_offset, float minimum,
                     float maximum) {
  const auto next =
      add(binding_load_float(field<float>(model, field_offset + 4)),
          field<float>(model, field_offset));
  const auto side = compare(next, minimum);
  binding_store_float(address(model, field_offset), next);
  if (less(side))
    field<float>(model, field_offset) = minimum;
  else if (greater(compare(next, maximum)))
    field<float>(model, field_offset) = maximum;
}

void fill_style(void *model) {
  model_render_configuration_004284f0(address(model, 0x58e));
  const auto alternative = style_variant(field(model, 0x14fc) & 7);
  style_pair(address(model, 0x1588), address(model, 0x158c),
             field(model, 0x14fc) & 7, alternative);
}

void update_effect(void *model) {
  if (greater(compare(binding_load_float(field<float>(model, 0x1508)),
                      field<float>(model, 0x1518))))
    field(model, 0x1518) = field(model, 0x1508);
  constexpr float base = 3000.f;
  constexpr auto scale = __builtin_bit_cast(float, 0x3a5a740eu);
  constexpr float maximum = 3.9f;
  const auto load = [model](unsigned offset) -> long double {
    return binding_load_float(field<float>(model, offset));
  };
  const auto throttle = subtract(1.0L, field<float>(model, 0x1510));
  const auto speed = subtract(load(0x1508), base);
  const auto value =
      subtract(multiply(throttle * (speed * throttle), scale), one);
  const auto side = compare(value, one);
  binding_store_float(address(model, 0x15b0), value);
  if (!greater(side)) {
    field(model, 0x15b0) = 0;
    return;
  }
  if (greater(compare(value, maximum)))
    field<float>(model, 0x15b0) = maximum;
  const auto *const frame = field<void *>(model, 0x5ae);
  constexpr float phase_scale = 100;
  constexpr float curve_amplitude = 16;
  const auto phase =
      add(multiply(add(binding_load_float(field<float>(frame, 0x3c)),
                       field<float>(model, 0x1510)),
                   phase_scale),
          field<float>(model, 0x1508));
  auto current = multiply(fraction_part(phase), curve_amplitude);
  __asm__ volatile("fsubrs %1"
                   : "+t"(current)
                   : "m"(field<float>(model, 0x15b0)));
  binding_store_float(address(model, 0x15b0), current);
  if (less(compare(current, zero)))
    field(model, 0x15b0) = 0;
}

void publish_distance(void *model) {
  const auto *frame = field<void *>(model, 0x5ae);
  const auto x = binding_load_float(field<float>(frame, 0xc));
  const auto y = binding_load_float(field<float>(frame, 0x10));
  const auto dx = subtract(x, field<float>(frame_origin, 0));
  const auto z_word = field(frame, 0x14);
  float rounded_x;
  binding_store_float(&rounded_x, dx);
  const auto dy = subtract(y, field<float>(frame_origin, 4));
  const auto z = __builtin_bit_cast(float, z_word);
  const auto dz =
      subtract(binding_load_float(z), field<float>(frame_origin, 8));
  field(model, 0x59e) = 0x3f800000;
  field(model, 0x5a2) = 0x3f800000;
  field(model, 0x5a6) = 0x3f800000;
  const auto vx = binding_load_float(rounded_x);
  const auto xx = multiply(vx, rounded_x);
  binding_store_float(address(model, 0x5aa),
                      __builtin_sqrtl(dz * dz + dy * dy + xx));
}

void publish_wind(void *model) {
  if (!field<std::uint8_t>(wind_enabled, 0)) {
    field(model, 0x1196) = 0;
    return;
  }
  constexpr float maximum = 1000000.f;
  const auto distance = binding_load_float(field<float>(model, 0x5aa));
  auto gain =
      multiply(multiply(distance * distance, field<float>(model, 0x5aa)),
               field<float>(model, 0x5a2));
  if (greater(compare(gain, maximum)))
    gain = maximum;
  long double scale = 1.0L;
  __asm__ volatile("fdivs %1" : "+t"(scale) : "m"(maximum));
  binding_store_float(address(model, 0x1196), scale * gain);
}
} // namespace

// Main 005637E0 / Server 005632F0 capture mode after the frame callbacks.
__declspec(noinline) void __cdecl
#if defined(NR2003_SERVER_MODEL_RENDER_UPDATE)
render_replay_model_005632f0(
#else
update_recorded_model_render_005637e0(
#endif
    void *model, Mode mode_input) {
  auto &mode_slot = static_cast<volatile Mode &>(mode_input);
  const bool selected = selected_model(field(model, 0x5b2));
  const auto *frame = field<void *>(model, 0x5ae);
  angles(address(model, 0x1530), address(model, 0x1534), address(model, 0x1538),
         address(frame, 0x58));

  Word mode;
  if (!selected) {
    advance_clamped(model, 0x1508, 300, 32000);
    advance_clamped(model, 0x1510, 0, 1);
    transform_frame(address(model, 0x1558), field<void *>(model, 0x5ae));
    mode = mode_slot;
    prepare_frame(model, mode);
    blend(model);
    field(model, 0x151c) = 0x40accccd;
    field(model, 0x1520) = 0x42be0000;
    field(model, 0x1524) = 0x42b40000;
    field(model, 0x1528) = 0x3f1cbc15;
    field(model, 0x152c) = 0x415ccccd;
    field(model, 0x1504) = 0;
    field(model, 0x1500) = 0;
    copy_frame(model);
    fill_style(model);
    if (static_cast<std::uint8_t>(mode) == 0)
      write_packet(model, field<void *>(object_table, field(model, 0x5b2) * 4));
  } else {
    mode = mode_slot;
    if (static_cast<std::uint8_t>(mode) == 0) {
      if (render_context() == 1)
        select_frame(model);
      else
        write_packet(model, field<void *>(render_object, 0));
    } else {
      blend(model);
      fill_style(model);
    }
  }

  update_effect(model);
  publish_distance(model);
  const bool live = static_cast<std::uint8_t>(mode) == 0;
  if (field<void *>(transition(live), 0xc) == model)
    draft(model);
  publish_wind(model);
  if (live)
    adjust_frame(model, selected);
  draw_frame(model, mode);
}
}
