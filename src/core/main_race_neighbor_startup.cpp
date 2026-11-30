#include "crt_curve_math.h"
#include "game_server_model_prepare.h"
#include "game_server_track_model_update.h"
#include "game_server_track_reactions.h"
#include "race_crash_providers.h"
#include "vehicle_state_startup.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

// These Main providers already return their live value in ST0. Their original
// source declarations are void because their callers recover ST0 separately.
long double __cdecl race_neighbor_pair_wrap(
    std::uint32_t,
    std::uint32_t) __asm__("?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
long double __thiscall
race_neighbor_default_path_limit(void *, void *, std::uint32_t) __asm__(
    "?limit_00527560@TrackPairDefault@core@nr2003@@QAEXPAXI@Z");
long double __thiscall race_neighbor_default_path_scale(void *, void *) __asm__(
    "?scale_00527970@TrackPairDefault@core@nr2003@@QAEXPAX@Z");

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using SignedWord = std::int32_t;

#pragma pack(push, 1)
template <class T> struct Packed {
  T value;
};
#pragma pack(pop)

template <class T> volatile T &field(void *base, Word offset = 0) {
  return reinterpret_cast<volatile Packed<T> *>(static_cast<Byte *>(base) +
                                                offset)
      ->value;
}

template <class T> T method(Byte *object, Word slot) {
  return field<T>(field<void *>(object), slot);
}

template <Word Bits>
constexpr float stock_float = __builtin_bit_cast(float, Bits);

using ControllerRatio = long double(__thiscall *)(Byte *, Byte *);
using ControllerLimit = long double(__thiscall *)(Byte *, Byte *, Word);
using ControllerPath = Byte *(__thiscall *)(Byte *, Byte *);
using StateAction = void(__thiscall *)(void *, Byte *);
using StateFlag = Byte(__thiscall *)(void *, Byte *);
using StatePredicate = Word(__thiscall *)(void *, Byte *);
using NeighborAction = void(__thiscall *)(void *, Byte *, Byte *);
using NeighborPriority = long double(__thiscall *)(void *, Byte *, Byte *);

long double longitudinal_distance(Byte *from, Byte *to) {
  const auto end = field<Word>(to, 0x186a);
  const auto start = field<Word>(from, 0x186a);
  return race_neighbor_pair_wrap(start, end);
}

// Main 0051CE80: returns an extended priority; the queue, not this callback,
// rounds a new incumbent to its native float home.
long double __thiscall neighbor_priority_0051ce80(void *, Byte *car,
                                                  Byte *neighbor) {
  if (neighbor ==
      static_cast<void *const volatile &>(nr::physics::selected_model_00760b38))
    return 0.0L;
  auto distance = longitudinal_distance(car, neighbor);
  if (binding_compare_float(distance, stock_float<0>) == X87Order::greater) {
    const auto speed = binding_load_float(field<float>(car, 0x1872));
    const auto speed_squared = speed * speed;
    const auto scale = binding_load_float(stock_float<0x4381999a>); // 006F4948
    const auto ratio = distance / (scale * speed_squared + distance);
    const auto neighbor_speed =
        binding_load_float(field<float>(neighbor, 0x1872));
    const auto positive_speed =
        binding_compare_float(neighbor_speed, stock_float<0>) ==
                X87Order::greater
            ? neighbor_speed
            : 0.0L;
    const auto lateral = binding_load_float(field<float>(car, 0x1886));
    const auto gap = __builtin_fabsl(
        binding_subtract_float(lateral, field<float>(neighbor, 0x1886)));
    const auto weight =
        binding_subtract_from_float(ratio, stock_float<0x3f800000>) /
        speed_squared;
    return ((positive_speed * positive_speed * weight) + ratio) * distance +
           gap;
  }
  if (binding_compare_float(distance, stock_float<0xc0e12179>) ==
      X87Order::less) {
    const auto excess = binding_add_float(distance, stock_float<0x40e12179>);
    distance += binding_multiply_float(excess, stock_float<0x40800000>);
  }
  const auto lateral = binding_load_float(field<float>(car, 0x1886));
  const auto gap = __builtin_fabsl(
      binding_subtract_float(lateral, field<float>(neighbor, 0x1886)));
  const auto speed = binding_load_float(field<float>(car, 0x1872));
  const auto difference =
      binding_subtract_float(speed, field<float>(neighbor, 0x1872));
  return (binding_multiply_float(difference, stock_float<0x42100000>) -
          distance) +
         gap;
}

// Main 005316E0 restarts a type-6 event when its neighbor changes.
void write_neighbor_event(Byte *entry, Word kind, Word code, Byte *neighbor,
                          Word extra) {
  if (kind == 6 &&
      (field<Word>(entry, 0x10) != 6 || field<Byte *>(entry, 0x1c) != neighbor))
    field<Word>(entry, 0x18) = 0;
  field<Word>(entry, 0x10) = kind;
  field<Word>(entry, 0x0c) = extra;
  field<Word>(entry, 0x14) = code;
  const auto flags = field<Byte>(entry, 0x48);
  field<Byte *>(entry, 0x1c) = neighbor;
  field<Byte>(entry, 0x48) = flags & ~0x10u;
}

// Main 0052A220: an existing event wins over an empty slot, and empty slots
// win over replacement. Equal and unordered scores do not replace a slot.
void publish_neighbor(Byte *car, Word kind, Word code, Byte *neighbor) {
  if (!field<Byte>(car, 0x59b))
    return;
  auto *const entries = car + 0x13c3;
  constexpr Word count = 8, stride = 0x5d;
  for (Word i = 0; i != count; ++i) {
    auto *const entry = entries + i * stride;
    if (field<Byte *>(entry, 0x1c) == neighbor) {
      if (static_cast<SignedWord>(kind) > field<SignedWord>(entry, 0x10))
        write_neighbor_event(entry, kind, code, neighbor, 0);
      return;
    }
  }
  for (Word i = 0; i != count; ++i) {
    auto *const entry = entries + i * stride;
    if (!field<Word>(entry, 0x10)) {
      write_neighbor_event(entry, kind, code, neighbor, 0);
      return;
    }
  }
  auto *const incoming_state = field<Byte *>(car, 0x13a7);
  float best;
  binding_store_float(&best, method<NeighborPriority>(incoming_state, 0x14)(
                                 incoming_state, car, neighbor));
  Byte *replacement = nullptr;
  for (Word i = 0; i != count; ++i) {
    auto *const entry = entries + i * stride;
    auto *const state = field<Byte *>(car, 0x13a7);
    auto *const candidate = field<Byte *>(entry, 0x1c);
    const auto score =
        method<NeighborPriority>(state, 0x14)(state, car, candidate);
    if (binding_compare_float(score, best) == X87Order::greater) {
      binding_store_float(&best, score);
      replacement = entry;
    }
  }
  if (replacement)
    write_neighbor_event(replacement, kind, code, neighbor, 0);
}

void refresh_primary_if_needed(Byte *car, Byte *owner) {
  auto *const controller = field<Byte *>(owner, 0x13b3);
  const auto path = method<ControllerPath>(controller, 0x4c)(controller, owner);
  if (path != field<Byte *>(car, 0x1bce))
    reinterpret_cast<SessionTrackModel *>(car)->refresh_primary_0052bf80(owner);
}

// Main 005319C0 queries the owner's path before reading each cached edge.
Word edge_code(Word base, Byte *car, Byte *neighbor) {
  refresh_primary_if_needed(neighbor, car);
  const auto neighbor_end = __builtin_bit_cast(
      float, static_cast<Word>(field<Word>(neighbor, 0x1bd6)));
  refresh_primary_if_needed(neighbor, car);
  const auto neighbor_start =
      binding_load_float(field<float>(neighbor, 0x1bd2));
  auto *const controller = field<Byte *>(car, 0x13b3);
  const auto width = binding_subtract_from_float(neighbor_start, neighbor_end);
  const auto path_query = method<ControllerPath>(controller, 0x4c);
  float neighbor_width;
  binding_store_float(&neighbor_width, width);
  if (path_query(controller, car) != field<Byte *>(car, 0x1bce))
    reinterpret_cast<SessionTrackModel *>(car)->refresh_primary_0052bf80(car);
  const auto car_end =
      __builtin_bit_cast(float, static_cast<Word>(field<Word>(car, 0x1bd6)));
  refresh_primary_if_needed(car, car);
  const auto car_start = binding_load_float(field<float>(car, 0x1bd2));
  return base +
         (binding_compare_float(binding_subtract_from_float(car_start, car_end),
                                neighbor_width) == X87Order::greater);
}

// Main 00531820.
Word lateral_code(Word base, Byte *car, Byte *neighbor) {
  const auto offset = binding_load_float(field<float>(car, 0x1886));
  return base +
         (binding_compare_float(offset, field<float>(neighbor, 0x1886)) ==
          X87Order::greater);
}

long double neighbor_power(long double base, long double exponent) {
  __asm__ volatile("call *%[entry]"
                   : "+t"(exponent)
                   : "u"(base), [entry] "r"(&crt_x87_pow_006c5c40)
                   : "st(1)", "eax", "ecx", "edx", "cc", "memory");
  return exponent;
}

// Main 0052A450's two powers stay extended through their product. Both FSTs
// use the same float home; the second rounded value is the final numerator.
bool distance_gate(Byte *neighbor, Byte *car) {
  const auto gap = longitudinal_distance(car, neighbor);
  const auto active = field<Byte>(car, 0x59b);
  const auto distance = binding_subtract_float(gap, stock_float<0x40a8d91a>);
  const auto neighbor_segment = field<Word>(neighbor, 0x186e);
  float adjusted, limit, reference;
  binding_store_float(&adjusted, distance);
  Word car_segment;
  Byte *path;
  if (active) {
    auto *const controller = field<Byte *>(car, 0x13b3);
    const auto segment_limit = method<ControllerLimit>(controller, 0x20)(
        controller, car, neighbor_segment);
    const auto scale = method<ControllerRatio>(controller, 0x34);
    binding_store_float(&limit, segment_limit);
    const auto target = binding_multiply_float(scale(controller, car), limit);
    auto *const receiver = field<Byte *>(car, 0x13b3);
    car_segment = field<Word>(car, 0x186e);
    const auto query_path = method<ControllerPath>(receiver, 0x4c);
    binding_store_float(&reference, target);
    path = query_path(receiver, car);
  } else {
    path =
        track_pair_default_00bd7954; // 00527B10 returns its receiver unchanged.
    binding_store_float(
        &limit, race_neighbor_default_path_limit(path, car, neighbor_segment));
    const auto target = binding_multiply_float(
        race_neighbor_default_path_scale(path, car), limit);
    car_segment = field<Word>(car, 0x186e);
    binding_store_float(&reference, target);
  }
  const auto curvature = binding_load_float(
      field<float>(field<Byte *>(path, 0x0c) + car_segment * 0x1cu, 0x10));
  const auto curved_speed =
      binding_multiply_float(curvature, field<float>(car, 0x1872));
  const auto curved_speed_squared =
      binding_multiply_float(curved_speed, field<float>(car, 0x1872));
  constexpr auto distance_limit = stock_float<0x40a0cec4>;
  long double weight = 0.0L;
  if (binding_compare_float(binding_load_float(adjusted), distance_limit) !=
      X87Order::less) {
    const auto fast =
        binding_compare_float(binding_load_float(field<float>(car, 0x1872)),
                              stock_float<0x3f6e3bcd>) != X87Order::less;
    const auto beyond =
        binding_subtract_float(binding_load_float(adjusted), distance_limit);
    if (fast) {
      const auto rate =
          binding_divide_float(binding_load_float(stock_float<0x3ecccccd>),
                               field<float>(car, 0x1872));
      weight = rate * beyond;
    } else {
      weight = binding_multiply_float(beyond, stock_float<0x3edc12b5>);
    }
    if (binding_compare_float(weight, stock_float<0x3f800000>) ==
        X87Order::greater)
      weight = 1.0L;
  }
  const auto own_speed =
      binding_multiply_float(1.0L - weight, field<float>(car, 0x1872));
  const auto target = own_speed + binding_multiply_float(weight, reference);
  float delta, rounded_curved_speed;
  binding_store_float(
      &delta, binding_subtract_float(target, field<float>(neighbor, 0x1872)));
  binding_store_float(&rounded_curved_speed, curved_speed_squared);
  const auto absolute_speed = __builtin_bit_cast(
      float, __builtin_bit_cast(Word, rounded_curved_speed) & 0x7fffffffu);
  constexpr auto exponent_scale =
      __builtin_bit_cast(double, std::uint64_t{0xc00357a4e3c68f99});
  const auto first_power =
      neighbor_power(2.0L, binding_load_float(delta) * exponent_scale);
  float power_home;
  binding_copy_float(&power_home, first_power);
  const auto second_power =
      neighbor_power(4.0L, binding_multiply_float(binding_load_float(delta),
                                                  stock_float<0x42a12fb3>));
  binding_copy_float(&power_home, second_power);
  const auto product = first_power * second_power;
  const auto curvature_weight = binding_add_float(
      binding_multiply_float(binding_load_float(absolute_speed),
                             stock_float<0x41d39591>),
      stock_float<0x3f800000>);
  const auto denominator = binding_multiply_float(product * curvature_weight,
                                                  stock_float<0x3e800000>);
  auto quotient = denominator;
  __asm__ volatile("fdivrs %1" : "+t"(quotient) : "m"(power_home));
  const auto result = binding_multiply_float(quotient, stock_float<0x3f18d41a>);
  return binding_compare_float(binding_load_float(delta), stock_float<0>) ==
             X87Order::less ||
         binding_compare_float(result, stock_float<0x3f800000>) ==
             X87Order::greater;
}

void __thiscall report_neighbor_0051cf70(void *, Byte *car, Byte *neighbor) {
  publish_neighbor(car, 6, edge_code(9, car, neighbor), neighbor);
}

void __thiscall classify_neighbor_0051cfa0(void *, Byte *car, Byte *neighbor) {
  if (track_pair_notify_gate_0052a860(car, neighbor)) {
    publish_neighbor(car, 6, edge_code(9, car, neighbor), neighbor);
    return;
  }
  const auto neighbor_speed =
      binding_add_float(binding_load_float(field<float>(neighbor, 0x1872)),
                        stock_float<0x3ccb4aed>); // 0052A930
  if (binding_compare_float(neighbor_speed, field<float>(car, 0x1872)) ==
      X87Order::less) {
    publish_neighbor(car, 4, 0, neighbor);
  } else if (binding_compare_float(longitudinal_distance(car, neighbor),
                                   stock_float<0x41c80000>) ==
             X87Order::greater) {
    publish_neighbor(car, 3, 0, neighbor);
  } else if (distance_gate(neighbor, car)) {
    publish_neighbor(car, 4, 0, neighbor);
  } else {
    const Word code =
        binding_compare_float(longitudinal_distance(car, neighbor),
                              stock_float<0x40c00000>) == X87Order::greater
            ? edge_code(9, car, neighbor)
            : lateral_code(7, car, neighbor);
    publish_neighbor(car, 4, code, neighbor);
  }
}

void __thiscall report_short_neighbor_0051d080(void *, Byte *car,
                                               Byte *neighbor) {
  const Word code =
      binding_compare_float(longitudinal_distance(neighbor, car),
                            stock_float<0x40c00000>) == X87Order::greater
          ? 0
          : lateral_code(5, car, neighbor);
  publish_neighbor(car, 1, code, neighbor);
}

void __thiscall report_neighbor_pair_0051d0d0(void *, Byte *car,
                                              Byte *neighbor) {
  publish_neighbor(car, 2, 0, neighbor);
}

// Distinct stock RET 4 entries.
void __thiscall non_ai_enter_0051d6b0(void *, Byte *) {}
void __thiscall non_ai_update_0051d6c0(void *, Byte *) {}
void __thiscall non_ai_finish_0051d6d0(void *, Byte *) {}
void __thiscall non_ai_lap_0051d6e0(void *, Byte *) {}
void __thiscall non_ai_event_0051d6f0(void *, Byte *) {}

long double controller_ratio(Byte *car) {
  auto *const controller = field<Byte *>(car, 0x13b3);
  return method<ControllerRatio>(controller, 0x34)(controller, car);
}

Word __thiscall non_ai_status_0051d0f0(void *, Byte *car) {
  return binding_compare_float(controller_ratio(car),
                               stock_float<0x3f400000>) == X87Order::less ||
         (field<Word>(car, 0x139f) & 0x200u) != 0;
}

Word __thiscall non_ai_stopped_0051d130(void *, Byte *car) {
  const float limit =
      field<Word>(model_weight_selection_00bdbd00) == 5 ? 0.2f : 0.4f;
  return field<Word>(field<Byte *>(car, 0x5ae), 0x50) == 1 &&
         binding_compare_float(controller_ratio(car), limit) == X87Order::less;
}

Byte __thiscall non_ai_active_00409040(void *, Byte *) { return 1; }
void __thiscall mark_outputs_00408f50(void *, Word, Word, volatile Byte *first,
                                      volatile Byte *second) {
  *second = 1;
  *first = 1;
}
Byte __thiscall accept_0051d190(void *, Word, Word, Word, volatile Byte *out) {
  if (out)
    *out = 0;
  return 1;
}
// These stock predicates clear AL without changing the rest of EAX.
__declspec(naked) Byte __thiscall secondary_accept_0051d1a0(void *, Word, Word,
                                                            Word) {
  __asm__ volatile(".byte 0x32, 0xc0; retl $12");
}
__declspec(naked) Byte __thiscall query_first_00408f70(void *) {
  __asm__ volatile(".byte 0x32, 0xc0; retl");
}
__declspec(naked) Byte __thiscall query_second_00408f80(void *) {
  __asm__ volatile(".byte 0x32, 0xc0; retl");
}

struct NonAICarMethods {
  StateAction enter, update, finish, on_lap, on_event;
  NeighborPriority priority;
  NeighborAction report, classify, report_short, report_pair;
  StatePredicate status, stopped;
  StateFlag active;
  decltype(&mark_outputs_00408f50) mark_outputs;
  decltype(&accept_0051d190) accept;
  decltype(&secondary_accept_0051d1a0) secondary_accept;
  decltype(&query_first_00408f70) query_first, query_second;
};
static_assert(sizeof(NonAICarMethods) == 0x48);

constexpr NonAICarMethods non_ai_car_methods_006f48f8{
    non_ai_enter_0051d6b0,
    non_ai_update_0051d6c0,
    non_ai_finish_0051d6d0,
    non_ai_lap_0051d6e0,
    non_ai_event_0051d6f0,
    neighbor_priority_0051ce80,
    report_neighbor_0051cf70,
    classify_neighbor_0051cfa0,
    report_short_neighbor_0051d080,
    report_neighbor_pair_0051d0d0,
    non_ai_status_0051d0f0,
    non_ai_stopped_0051d130,
    non_ai_active_00409040,
    mark_outputs_00408f50,
    accept_0051d190,
    secondary_accept_0051d1a0,
    query_first_00408f70,
    query_second_00408f80,
};
constexpr char non_ai_car_name_0074ba44[] = "NonAICar";

void __thiscall done_enter_0051d1b0(void *, Byte *car) {
  const auto previous_flags = field<Word>(car, 0x139f);
  field<Byte *>(car, 0x13b7) = nullptr;
  field<Byte *>(car, 0x1b91) = nullptr;
  field<Word>(car, 0x139f) = previous_flags & ~0x200u;

  auto *const model = reinterpret_cast<ModelPreparation *>(car);
  model->reset_children_0052b4c0();
  auto *const stop = vehicle_control_stop_00bd78f8;
  if (!field<Byte *>(car, 0x13b7)) {
    field<Byte *>(car, 0x1b91) = stop;
    field<Byte *>(car, 0x13b7) = stop;
    field<Byte *>(car, 0x13b3) = stop;
    using StopEnter = Byte *(__thiscall *)(Byte *, Byte *);
    method<StopEnter>(stop, 0)(stop, car);
  } else {
    field<Byte *>(car, 0x13b7) = stop;
    field<Byte>(car, 0x16b9) = 1;
  }
  model->send_damage_0052e4e0(1);
  field<Byte>(car, 0x1b32) = 0;
}

// Separate native entries; the predicates modify AL, not all of EAX.
__declspec(naked) void __thiscall done_update_0051d640(void *, Byte *) {
  __asm__ volatile("retl $4");
}
__declspec(naked) void __thiscall done_finish_0051d650(void *, Byte *) {
  __asm__ volatile("retl $4");
}
__declspec(naked) void __thiscall done_lap_0051d660(void *, Byte *) {
  __asm__ volatile("retl $4");
}
__declspec(naked) void __thiscall done_event_0051d670(void *, Byte *) {
  __asm__ volatile("retl $4");
}
__declspec(naked) Byte __thiscall done_status_0051d680(void *, Byte *) {
  __asm__ volatile("xorb %al, %al; retl $4");
}
__declspec(naked) Byte __thiscall done_stopped_0051d690(void *, Byte *) {
  __asm__ volatile("xorb %al, %al; retl $4");
}
__declspec(naked) Byte __thiscall done_active_0051d6a0(void *, Byte *) {
  __asm__ volatile("xorb %al, %al; retl $4");
}

struct DoneForSessionMethods {
  StateAction enter, update, finish, on_lap, on_event;
  NeighborPriority priority;
  NeighborAction report, classify, report_short, report_pair;
  StateFlag status, stopped, active;
  decltype(&mark_outputs_00408f50) mark_outputs;
  decltype(&accept_0051d190) accept;
  decltype(&secondary_accept_0051d1a0) secondary_accept;
  decltype(&query_first_00408f70) query_first, query_second;
};
static_assert(sizeof(DoneForSessionMethods) == 0x48);

constexpr DoneForSessionMethods done_for_session_methods_006f4820{
    done_enter_0051d1b0,
    done_update_0051d640,
    done_finish_0051d650,
    done_lap_0051d660,
    done_event_0051d670,
    neighbor_priority_0051ce80,
    report_neighbor_0051cf70,
    classify_neighbor_0051cfa0,
    report_short_neighbor_0051d080,
    report_neighbor_pair_0051d0d0,
    done_status_0051d680,
    done_stopped_0051d690,
    done_active_0051d6a0,
    mark_outputs_00408f50,
    accept_0051d190,
    secondary_accept_0051d1a0,
    query_first_00408f70,
    query_second_00408f80,
};
constexpr char done_for_session_name_0074ba20[] = "DoneForSession";

// The two stock predicates have distinct entry points and write only AL.
__declspec(naked) Byte __thiscall crash_status_004090d0(void *, Byte *) {
  __asm__ volatile("movb $1, %al; retl $4");
}
__declspec(naked) Byte __thiscall crash_stopped_004090e0(void *, Byte *) {
  __asm__ volatile("movb $1, %al; retl $4");
}

struct CrashStateMethods {
  StateAction enter;
  StatePredicate leave;
  StateAction finish;
  StatePredicate update_frame, update_angles;
  NeighborPriority priority;
  NeighborAction report, classify, report_short, report_pair;
  StateFlag status, stopped, active;
  decltype(&mark_outputs_00408f50) mark_outputs;
  decltype(&accept_0051d190) accept;
  decltype(&secondary_accept_0051d1a0) secondary_accept;
  decltype(&query_first_00408f70) query_first, query_second;
};
static_assert(sizeof(CrashStateMethods) == 0x48);

constexpr CrashStateMethods crashing_methods_006f4868{
    enter_crashing,
    leave_crash_state,
    finish_crashing,
    update_crash_frame,
    update_crash_angles,
    neighbor_priority_0051ce80,
    report_neighbor_0051cf70,
    classify_neighbor_0051cfa0,
    report_short_neighbor_0051d080,
    report_neighbor_pair_0051d0d0,
    crash_status_004090d0,
    crash_stopped_004090e0,
    non_ai_active_00409040,
    mark_outputs_00408f50,
    accept_0051d190,
    secondary_accept_0051d1a0,
    query_first_00408f70,
    query_second_00408f80,
};
constexpr char crashing_name_0074ba30[] = "Crashing";

constexpr CrashStateMethods crashed_methods_006f48b0{
    enter_crashed,
    leave_crash_state,
    finish_crashed,
    update_crash_frame,
    update_crash_angles,
    neighbor_priority_0051ce80,
    report_neighbor_0051cf70,
    classify_neighbor_0051cfa0,
    report_short_neighbor_0051d080,
    report_neighbor_pair_0051d0d0,
    crash_status_004090d0,
    crash_stopped_004090e0,
    non_ai_active_00409040,
    mark_outputs_00408f50,
    accept_0051d190,
    secondary_accept_0051d1a0,
    query_first_00408f70,
    query_second_00408f80,
};
constexpr char crashed_name_0074ba3c[] = "Crashed";

// Main garage action leaves each pop one stack car argument.
void __thiscall garage_slow_lap_00408f90(void *, Byte *) {}
void __thiscall garage_slow_event_00408fa0(void *, Byte *) {}
void __thiscall garage_fast_lap_00408fc0(void *, Byte *) {}
void __thiscall garage_fast_event_00408fd0(void *, Byte *) {}

// Keep distinct entries and leave the upper bytes of EAX intact.
__declspec(naked) Byte __thiscall garage_slow_active_00408fb0(void *, Byte *) {
  __asm__ volatile(".byte 0x32, 0xc0; retl $4");
}
__declspec(naked) Byte __thiscall garage_fast_active_00408fe0(void *, Byte *) {
  __asm__ volatile(".byte 0x32, 0xc0; retl $4");
}
} // namespace

using GarageStateCallback =
    decltype(&VehicleStateCallbacks::begin_garage_slow_00403720);
static_assert(sizeof(GarageStateCallback) == sizeof(Word));

struct GarageStateMethods {
  GarageStateCallback begin, advance, finish;
  StateAction on_lap, on_event;
  NeighborPriority priority;
  NeighborAction report, classify, report_short, report_pair;
  StatePredicate status, stopped;
  StateFlag active;
  decltype(&mark_outputs_00408f50) mark_outputs;
  decltype(&accept_0051d190) accept;
  decltype(&secondary_accept_0051d1a0) secondary_accept;
  decltype(&query_first_00408f70) query_first, query_second;
};
static_assert(sizeof(GarageStateMethods) == 0x48);

// Main 006E9870 and 006E98B8 store direct addresses. Keep the COFF labels
// used by the installers' existing DWORD-array declarations.
extern const GarageStateMethods garage_slow_methods __asm__(
    "?vehicle_state_methods_006e9870@core@nr2003@@3QBIB") = {
    &VehicleStateCallbacks::begin_garage_slow_00403720,
    &VehicleStateCallbacks::advance_garage_slow_004037a0,
    &VehicleStateCallbacks::finish_garage_slow_004037e0,
    &garage_slow_lap_00408f90,
    &garage_slow_event_00408fa0,
    &neighbor_priority_0051ce80,
    &report_neighbor_0051cf70,
    &classify_neighbor_0051cfa0,
    &report_short_neighbor_0051d080,
    &report_neighbor_pair_0051d0d0,
    &non_ai_status_0051d0f0,
    &non_ai_stopped_0051d130,
    &garage_slow_active_00408fb0,
    &mark_outputs_00408f50,
    &accept_0051d190,
    &secondary_accept_0051d1a0,
    &query_first_00408f70,
    &query_second_00408f80,
};

extern const GarageStateMethods garage_fast_methods __asm__(
    "?vehicle_state_methods_006e98b8@core@nr2003@@3QBIB") = {
    &VehicleStateCallbacks::begin_garage_fast_00403800,
    &VehicleStateCallbacks::advance_garage_fast_00403870,
    &VehicleStateCallbacks::finish_garage_fast_004038b0,
    &garage_fast_lap_00408fc0,
    &garage_fast_event_00408fd0,
    &neighbor_priority_0051ce80,
    &report_neighbor_0051cf70,
    &classify_neighbor_0051cfa0,
    &report_short_neighbor_0051d080,
    &report_neighbor_pair_0051d0d0,
    &non_ai_status_0051d0f0,
    &non_ai_stopped_0051d130,
    &garage_fast_active_00408fe0,
    &mark_outputs_00408f50,
    &accept_0051d190,
    &secondary_accept_0051d1a0,
    &query_first_00408f70,
    &query_second_00408f80,
};

// Main CRT 2206: 0051CDB0 jumps to the state constructor at 0051CDC0.
void __cdecl cpp_initializer_0051cdb0() {
  auto *const state = main_zero_state_00761000 + (0x00bcf7f4 - 0x00761000);
  field<const char *>(state, 4) = done_for_session_name_0074ba20;
  field<Word>(state, 8) = 0;
  field<const DoneForSessionMethods *>(state) =
      &done_for_session_methods_006f4820;
}

// Main CRT 2207: 0051CDE0 jumps to the state constructor at 0051CDF0.
void __cdecl cpp_initializer_0051cde0() {
  auto *const state = main_zero_state_00761000 + (0x00bcf80c - 0x00761000);
  field<const char *>(state, 4) = crashing_name_0074ba30;
  field<Word>(state, 8) = 1;
  field<const CrashStateMethods *>(state) = &crashing_methods_006f4868;
}

// Main CRT 2208: 0051CE10 jumps to the state constructor at 0051CE20.
void __cdecl cpp_initializer_0051ce10() {
  auto *const state = main_zero_state_00761000 + (0x00bcf7b4 - 0x00761000);
  field<const char *>(state, 4) = crashed_name_0074ba3c;
  field<Word>(state, 8) = 2;
  field<const CrashStateMethods *>(state) = &crashed_methods_006f48b0;
}

// Main CRT 2209: 0051CE40 jumps to the state constructor at 0051CE50.
void __cdecl cpp_initializer_0051ce40() {
  auto *const state = main_zero_state_00761000 + (0x00bcf7c8 - 0x00761000);
  field<const char *>(state, 4) = non_ai_car_name_0074ba44;
  field<Word>(state, 8) = 3;
  field<const NonAICarMethods *>(state) = &non_ai_car_methods_006f48f8;
}
} // namespace nr2003::core
