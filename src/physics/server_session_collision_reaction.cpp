#include "session_collision_contact_profile.h"
#include "core/model_frame_lookups.h"
#include "core/game_server_model_updates.h"
#include "menus/audio_backend_dispatch.h"

#if defined(NR2003_MAIN_COLLISION_CONTACTS)
#include "damage_update.h"
#include "graphics/main_model_render_transform.h"
#include "menus/audio_tick.h"
#endif

#include <cstdint>

#if !defined(__clang__) || !defined(_M_IX86)
#error The contact reaction requires the Clang i686 strict x87 profile.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

#if !defined(NR2003_MAIN_COLLISION_CONTACTS)
namespace nr2003::server {
std::uint32_t __cdecl transform_replay_vector_005f6830(float *, const float *,
                                                       const float *);
} // namespace nr2003::server
#endif

namespace nr2003::physics {
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
extern std::uint8_t contact_reaction_effects_00bef3b8[];
#endif

// Both RNG entries return the full x87 value; their linker labels differ.
long double __cdecl contact_random_uniform(std::uint32_t) __asm__(
    COLLISION_CONTACT_PROFILE("?random_uniform_005f56b0@core@nr2003@@YAXI@Z",
                              "?server_random_uniform_005f51c0@core@nr2003@@YANI@Z"));

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using X87 = long double;

constexpr float bits(Word value) { return __builtin_bit_cast(float, value); }
template <class T> T &field(void *base, Word offset) {
  return *reinterpret_cast<T *>(static_cast<Byte *>(base) + offset);
}
#if !defined(NR2003_MAIN_COLLISION_CONTACTS)
template <class T> volatile T &state(Word va) {
  return field<volatile T>(contact_profile::cell(va), 0);
}
#endif

volatile float &reaction_scale() {
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
  return nr::physics::damage_scale_00bef700;
#else
  return state<float>(0x00bee770);
#endif
}

unsigned status(X87 value, float bound) {
  unsigned short result;
  __asm__ volatile("fcoms %2; fnstsw %%ax"
                   : "=a"(result)
                   : "t"(value), "m"(bound)
                   : "memory");
  return result;
}
bool greater(X87 value, float bound) {
  return !(status(value, bound) & 0x4100);
}
bool less(X87 value, float bound) {
  return (status(value, bound) & 0x500) == 0x100;
}
bool below_or_unordered(X87 value, float bound) {
  return status(value, bound) & 0x100;
}
X87 root(X87 value) {
  __asm__ volatile("fsqrt" : "+t"(value));
  return value;
}
std::int32_t truncate_st0(X87 value) {
  unsigned short saved, trunc;
  std::int64_t integer;
  __asm__ volatile("fstcw %0" : "=m"(saved));
  trunc = saved | 0xc00;
  __asm__ volatile("fldcw %2; fistpll %0; fldcw %3"
                   : "=m"(integer)
                   : "t"(value), "m"(trunc), "m"(saved)
                   : "st", "memory");
  return static_cast<std::int32_t>(integer);
}

// Main 0054B4C0 / Server 0054AFD0, both with a true argument.
void trigger_reaction(void *damage) {
  const Word flags = field<Word>(damage, 0xc);
  field<Word>(damage, 0x64) = 0;
  field<Word>(damage, 0xc) = flags | 0x02000000u;
}

// Main 0054B9B0 / 0054B970 / 0054BA50; Server 0054B4C0 / 0054B480 / 0054B560.
void commit_reaction(void *damage, Word index, Word severity, Word lane,
                     Word bank, bool impulse) {
  const unsigned shift = (index * 2) & 31;
  auto &severity_word = field<std::uint16_t>(damage, 0);
  auto &lane_word = field<std::uint16_t>(damage, 2);
  severity_word = static_cast<std::uint16_t>(
      (severity_word & (~(3u << shift) << 6 | 0xc03fu)) |
      (((severity << shift) & 0xffu) << 6));
  lane_word = static_cast<std::uint16_t>(
      (lane_word & (~(3u << shift) | 0xf000u)) | ((lane << shift) & 0xfffu));
  auto &flags = field<volatile Word>(damage, 0xc);
  const Word bit = (1u << (bank & 31)) << 29;
  const Word cleared = flags & ~bit;
  flags = cleared;
  if (impulse)
    flags = cleared | bit;
}

void write_reaction_event(Word slot, Word index, Word lane, Word severity,
                          bool impulse, void *contact, float *frame) {
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
  auto &count = field<volatile std::int32_t>(core::server_damage_event_count_00bf39e8, 0);
  auto *effects = contact_reaction_effects_00bef3b8;
#else
  auto &count = state<std::int32_t>(0x00bf2a58);
  auto *effects = contact_profile::cell(0x00bee428);
#endif
  const auto event_index = count;
  if (event_index >= 16)
    return;
  count = event_index + 1;
  auto *event = effects + 0x34 * static_cast<Word>(event_index);
  field<Word>(event, 0x0c) = severity;
  field<Word>(event, 0x08) = lane;
  field<Word>(event, 0x10) = impulse;
  field<void *>(event, 0x30) = contact;
  field<Word>(event, 0x04) = index;
  field<Word>(event, 0x00) = slot;
  if (lane != 3)
    return;

  // Main 00563430 / Server 00562F40: copy the indexed local effect point.
  // The two transforms round to three floats before the frame translation.
  const auto *points = COLLISION_CONTACT_PROFILE(network::model_render_points_00c533c8,
                                                 contact_profile::cell(0x00c52438));
  const auto *source = reinterpret_cast<const float *>(points + 12 * index);
  float local[3]{source[0], source[1], source[2]};
  float first[3], second[3];
  const auto transform = COLLISION_CONTACT_PROFILE(menus::transform_audio_voice_vector_005f6d20,
                                                    server::transform_replay_vector_005f6830);
  transform(first, frame + 0x58 / 4, local);
  for (unsigned i = 0; i < 3; ++i)
    first[i] = static_cast<float>(static_cast<X87>(frame[i]) + first[i]);
  local[1] = static_cast<float>(static_cast<X87>(local[1]) +
                                (greater(local[1], 0.f) ? -.2f : .2f));
  local[2] = static_cast<float>(static_cast<X87>(local[2]) + bits(0x3e23d70a));
  transform(second, frame + 0x58 / 4, local);
  for (unsigned i = 0; i < 3; ++i)
    second[i] = static_cast<float>(static_cast<X87>(frame[i]) + second[i]);
#if defined(NR2003_MAIN_COLLISION_CONTACTS)
  const volatile float elapsed = static_cast<float>(
      field<volatile std::int32_t>(core::session_contact_iteration_00e8441c, 0));
  const Word duration = field<volatile Word>(core::session_contact_iteration_limit_00bf6e9c, 0) - 1;
#else
  const volatile float elapsed = static_cast<float>(state<std::int32_t>(0x00e8348c));
  const Word duration = state<Word>(0x00bf5f0c) - 1;
#endif
  for (unsigned i = 0; i < 3; ++i)
    field<float>(event, 0x14 + 4 * i) = first[i];
  for (unsigned i = 0; i < 3; ++i)
    field<float>(event, 0x20 + 4 * i) = second[i];
  field<float>(event, 0x2c) = static_cast<float>(
      1.L - static_cast<X87>(elapsed) / static_cast<std::int32_t>(duration));
}
} // namespace

// Severity/lane evaluation, selected-driver impulse, and effect queue.
__declspec(noinline) bool __cdecl COLLISION_CONTACT_PROFILE(apply_contact_reaction_0054aa20,
                                                           apply_contact_reaction_0054a530)(
    Word slot, void *damage, void *contact, int reaction) {
  const Word index = static_cast<Word>(reaction);
  const X87 material = COLLISION_CONTACT_PROFILE(core::model_material_response_00579e50,
                                                 server::model_material_response_00579960)(
      field<Word>(contact, 0xc));
  const X87 scale = reaction_scale();
  const volatile float initial_strength =
      ((scale * field<float>(contact, 4)) * material) * .5f;
  const unsigned shift = (index * 2) & 31;
  const Word old_lane =
      ((field<std::uint16_t>(damage, 2) & 0xfff) >> shift) & 3;
  constexpr float lane_fraction[] = {0.f, .25f, .5f, 1.f};
  Word lane = old_lane;
  const Word old_severity =
      ((field<std::uint16_t>(damage, 0) >> 6 & 0xff) >> shift) & 3;
  Word severity = old_severity;
  const Word bank = index != 0 && index != 3;
  const bool old_impulse =
      (field<Word>(damage, 0xc) & (1u << (29 + bank))) != 0;
  bool impulse = old_impulse;
  const float threshold = index < 2 ? 65000.f : 75000.f;
  const float span = index < 2 ? 95000.f : 110000.f;
  const auto in_background = COLLISION_CONTACT_PROFILE(core::in_background_005f8870,
                                                        server::in_background_005f8380);
  const auto render_record = COLLISION_CONTACT_PROFILE(core::server_model_interface_00562f70,
                                                        server::model_render_record_00562a80);
  void *model = in_background() ? render_record(slot) : contact_profile::model_record(slot);
  auto *frame = field<float *>(model, 0x5ae);
  if (!frame)
    return false;

  float local[3];
  menus::transform_listener_vector_005f6dc0(local, frame + 0x58 / 4,
                                            &field<float>(contact, 0x40));
  const volatile float y = static_cast<X87>(local[1]) * .5f;
  const X87 z = static_cast<X87>(local[2]) * .4f;
  const volatile float rounded_z = z;
  X87 weight = root((z * rounded_z + static_cast<X87>(y) * y) +
                    static_cast<X87>(local[0]) * local[0]);
  if (greater(weight, 1.f))
    weight = 1.L;
  const X87 impact = weight * initial_strength;
  const volatile float rounded_impact = impact;

  if (greater(impact, threshold) && old_lane != 3) {
    X87 response =
        ((static_cast<X87>(rounded_impact) - threshold) * (1.L / span)) +
        lane_fraction[old_lane];
    if (greater(response, 1.f))
      response = 1.L;
    lane = 0;
    if (!below_or_unordered(response, .75f)) {
      lane = severity = 3;
    } else if (!below_or_unordered(response, .5f)) {
      lane = 1;
    } else if (!below_or_unordered(response, .25f)) {
      lane = 2;
    }
    trigger_reaction(damage);
  }

  if (severity < 3 && lane < 3) {
    if (greater(rounded_impact, threshold)) {
      const X87 fade =
          (static_cast<X87>(rounded_impact) - threshold) * (1.L / span);
      volatile float rounded_fade = fade;
      if (greater(fade, 1.f))
        rounded_fade = 1.f;
      else if (less(rounded_fade, .2f))
        rounded_fade = .2f;
      const X87 sample = contact_random_uniform(0);
      severity = static_cast<Word>(
          truncate_st0(((sample * rounded_impact * .75f) +
                        static_cast<X87>(rounded_fade) * .5f) *
                           3.f +
                       .5f));
      trigger_reaction(damage);
      if (static_cast<std::int32_t>(severity) >= 2) {
        const X87 draw = contact_random_uniform(0);
        const X87 cutoff = severity == 2 ? .25L : .75L;
        unsigned short flags;
        __asm__ volatile("fcompp; fnstsw %%ax"
                         : "=a"(flags)
                         : "t"(cutoff), "u"(draw)
                         : "st", "st(1)", "memory");
        if (!(flags & 0x4100))
          impulse = true;
      }
    }
    const auto selected_slot = COLLISION_CONTACT_PROFILE(core::selected_server_model_0055ab00,
                                                          server::selected_model_index_0055a610);
    if (static_cast<Word>(selected_slot()) == slot &&
        static_cast<std::int32_t>(severity) < 3 && severity == old_severity &&
        greater(rounded_impact, 16000.f)) {
      X87 response = (1.L / (static_cast<X87>(threshold) * 1.25f)) *
                     (static_cast<X87>(rounded_impact) - 16000.f);
      if (greater(response, 1.f))
        response = 1.L;
      const volatile float probability =
          response * response * bits(0x3dd950c8) + bits(0x3ba3d70a);
      void *selected_model = COLLISION_CONTACT_PROFILE(core::in_server_005f8890, server::in_server_005f83a0)()
                                 ? contact_profile::model_record(slot)
                                 : render_record(slot);
      const float load =
          field<float>(field<void *>(selected_model, 0x58a), 0x98);
      const X87 scaled_draw = contact_random_uniform(0) * load;
      const X87 scaled_probability = static_cast<X87>(probability) * reaction_scale();
      unsigned short flags;
      __asm__ volatile("fcompp; fnstsw %%ax"
                       : "=a"(flags)
                       : "t"(scaled_draw), "u"(scaled_probability)
                       : "st", "st(1)", "memory");
      if ((flags & 0x500) == 0x100)
        ++severity;
    }
    if (static_cast<std::int32_t>(severity) > 3)
      severity = 3;
  }
  if (lane <= old_lane &&
      static_cast<std::int32_t>(severity) <=
          static_cast<std::int32_t>(old_severity) &&
      !(impulse && !old_impulse))
    return false;

  if (in_background()) {
    COLLISION_CONTACT_PROFILE(network::publish_record_controller_model_00592dc0,
                              server::notify_render_damage_005928d0)(render_record(slot), 1);
  }
  write_reaction_event(slot, index, lane, severity, impulse, contact, frame);
  commit_reaction(damage, index, severity, lane, bank, impulse);
  return true;
}
} // namespace nr2003::physics
