#include "core/game_server_status_packets.h"
#include "core/interface_startup.h"
#include "core/session_result_gate.h"
#include "network/session_result_native_construction.h"
#include "physics/model_damage_totals.h"
#include "physics/pit_lane_query.h"

#include <cstddef>
#include <cstdint>

namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
extern const void *startup_flag_table_00721b40[22];

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;
constexpr Word lanes = 48;

template <class T> struct __attribute__((packed, may_alias)) Cell {
  T value;
};

template <class T> auto &cell(const void *object, std::size_t offset) {
  return *reinterpret_cast<volatile Cell<T> *>(
      const_cast<Byte *>(static_cast<const Byte *>(object)) + offset);
}

Byte *storage(Word address) {
  return main_zero_state_00761000 + (address - 0x00761000);
}

template <class Result, class... Args>
Result virtual_call(const void *self, unsigned slot, Args... args) {
  using Method = Result(__thiscall *)(const void *, Args...);
  return cell<Method>(cell<const Byte *>(self, 0).value, slot * sizeof(Method))
      .value(self, args...);
}

Word kind(Word word) { return word & 0xf; }
Word amount(Word word) { return (word >> 4) & 0xfff; }
Word lane_word(const void *rule, Word lane) {
  return cell<Word>(rule, 4 + 4 * lane).value;
}
bool active(const void *rule) { return cell<Byte>(rule, 0xc4).value != 0; }
Index rule_count(const void *self) { return cell<Index>(self, 8).value; }
const void *const *rule_table(const void *self) {
  return cell<const void *const *>(self, 4).value;
}

// 00534ED0 reloads the bound table and count between callbacks.
void visit_active(const void *self, unsigned slot) {
  for (Index i = 0; i < rule_count(self); ++i)
    if (const auto *rule = rule_table(self)[i]; active(rule))
      virtual_call<void>(rule, slot);
}

void __thiscall reset_0041c160(const void *self) {
  visit_active(self, 6);
  constexpr Word banks[]{0xc, 0x3cd, 0x3c, 0x6c, 0x9c};
  for (auto bank : banks)
    for (Word i = 0; i < 12; ++i)
      cell<Word>(self, bank + i * 4).value = 0;
  cell<Byte>(self, 0x3fd).value = 0;
}

void __thiscall disable_00534a50(const void *self) { visit_active(self, 7); }

void set_word(Word *word, Word new_kind, Word new_amount) {
  auto &dest = cell<Word>(word, 0);
  const auto with_kind = (dest.value & ~0xfu) | kind(new_kind);
  dest.value = with_kind;
  dest.value =
      (with_kind & ~0xfff0u) |
      ((static_cast<Index>(new_amount) > 0xfff ? 0xfffu : new_amount & 0xfff)
       << 4);
}

void __thiscall update_word_0041c860(const void *, Word *word, Word next,
                                     Word added) {
  auto &dest = cell<Word>(word, 0);
  const auto original = dest.value;
  const auto previous = kind(original);
  const auto cost = amount(original);
  if (next != previous) {
    if (previous == 7) {
      set_word(word, next, cost + added + 15);
      return;
    }
    if (!previous || next != 7) {
      if (kind(next) > previous ||
          (kind(next) == previous && (added & 0xfff) > cost))
        set_word(word, next, added);
      return;
    }
  } else if (next == 7) {
    set_word(word, 3, 1);
    return;
  }
  auto total = cost + (cost ? 15u : 0u) + added;
  if (static_cast<Index>(total) > 0xfff)
    total = 0xfff;
  dest.value = (original & ~0xfff0u) | ((total & 0xfff) << 4);
}

struct Price {
  // All individual amounts are 12-bit integers. Even INT32_MAX prices fit
  // exactly in double before the native x87 final additions.
  double cost = 0;
  unsigned priced = 0;
  bool surcharge = false;
  bool has_one = false;

  void add(Word type, Word word, Byte *status) {
    if ((type >= 3 && type <= 5) || (status && type == 7)) {
      if (status && type != 3)
        *status = 1;
      cost += amount(word);
      ++priced;
    } else if (type == 6) {
      surcharge = true;
    } else if (type == 1) {
      has_one = true;
    }
  }
  long double total(Byte *status) const {
    if (status && (!priced || has_one))
      *status = 1;
    return 15.0L * (priced ? priced - 1 : 0) + (surcharge ? 18.0L : 0.0L) +
           cost;
  }
};

long double __thiscall sum_words_0041c200(const void *, const Word *words,
                                          Index count, Byte *status) {
  Price price;
  *status = 0;
  for (Index i = 0; i < count; ++i) {
    const auto word = words[i];
    if (!(word & 0x10000))
      price.add(kind(word), word, status);
  }
  return price.total(status);
}

long double __thiscall sum_selected_0041c2f0(const void *, const Word *words,
                                             Index count) {
  Price price;
  for (Index i = 0; i < count; ++i) {
    const auto word = words[i];
    if (!(word & 0x30000))
      price.add(kind(word), word, nullptr);
  }
  return price.total(nullptr);
}

Byte __thiscall test_words_0041c7f0(const void *, const Word *words,
                                    Index count, Byte *status) {
  bool any = false, has_one = false;
  *status = 0;
  for (Index i = 0; i < count; ++i) {
    const auto type = kind(words[i]);
    if (type >= 3 && type <= 6) {
      any = true;
      if (type != 3)
        *status = 1;
    } else if (type == 1) {
      has_one = true;
    }
  }
  if (!any || has_one)
    *status = 1;
  return any;
}

Byte lane_race_flags(Word lane) {
  auto *race =
      static_cast<ServerRaceFlags *>(nr::physics::race_interface_00538ae0());
  Byte flags;
  return *race->read_flag_0053d5f0(&flags, static_cast<Index>(lane));
}

long double __thiscall sum_rules_0041c390(const void *self, Word lane,
                                          Byte *status) {
  const bool bypass = (lane_race_flags(lane) & 4) != 0;
  Price price;
  *status = 0;
  const auto count = rule_count(self);
  const auto *rules = rule_table(self);
  for (Index i = 0; i < count; ++i) {
    const auto *rule = rules[i];
    if (!active(rule) || virtual_call<Byte>(rule, 0, lane) ||
        (!bypass && virtual_call<Byte>(rule, 12, lane)))
      continue;
    const auto word = lane_word(rule, lane);
    price.add(kind(word), word, status);
  }
  return price.total(status);
}

Byte __thiscall has_seven_0041c5e0(const void *self, Word lane) {
  const auto count = rule_count(self);
  const auto *rules = rule_table(self);
  for (Index i = 0; i < count; ++i) {
    const auto *rule = rules[i];
    if (active(rule) && !virtual_call<Byte>(rule, 0, lane) &&
        kind(lane_word(rule, lane)) == 7)
      return 1;
  }
  return 0;
}

Byte __thiscall has_seven_word_0041c640(const void *, const Word *words,
                                        Index count) {
  for (Index i = 0; i < count; ++i)
    if ((words[i] & 0x1000f) == 7)
      return 1;
  return 0;
}

void __thiscall apply_three_to_seven_0041c670(const void *self, Word lane,
                                              Word conditional) {
  virtual_call<void>(self, 11, lane, conditional);
  const auto count = rule_count(self);
  const auto *rules = rule_table(self);
  for (Index i = 0; i < count; ++i) {
    const auto *rule = rules[i];
    if (!active(rule))
      continue;
    const auto type = kind(lane_word(rule, lane));
    if (type >= 3 && type <= 6 &&
        (!static_cast<Byte>(conditional) ||
         !virtual_call<Byte>(rule, 12, lane)))
      virtual_call<void>(rule, 14, lane);
  }
}

void __thiscall apply_seven_0041c6f0(const void *self, Word lane,
                                     Word conditional) {
  const auto count = rule_count(self);
  const auto *rules = rule_table(self);
  for (Index i = 0; i < count; ++i) {
    const auto *rule = rules[i];
    if (active(rule) && kind(lane_word(rule, lane)) == 7 &&
        virtual_call<Byte>(rule, 15, lane) &&
        (!static_cast<Byte>(conditional) ||
         !virtual_call<Byte>(rule, 12, lane)))
      virtual_call<void>(rule, 14, lane);
  }
}

bool override_enabled() {
  return cell<Byte>(cell<const Byte *>(model_reset_interface_00bdb9d8, 0).value,
                    0x3cc)
             .value != 0;
}

Word __thiscall test_override_0041c760(const void *, Word lane) {
  return override_enabled() ||
         cell<Word>(storage(0x008701f7), 4 * lane).value == 7;
}

Word __thiscall test_pair_0041c790(const void *, Word lane) {
  return override_enabled() ||
         cell<Byte>(storage(0x0086da68), 0x6f7 + lane).value ||
         override_enabled() ||
         cell<Byte>(storage(0x0086f9c8), 0x6f7 + lane).value;
}

void __thiscall clear_pair_0041c7d0(const void *, Word lane) {
  cell<Byte>(storage(0x0086da68), 0x6f7 + lane).value = 0;
  cell<Byte>(storage(0x0086f9c8), 0x6f7 + lane).value = 0;
}

// 00536510 uses the raw fixed-stride segments (no segment-index clamp).
bool range_contains(float distance, Index index) {
  const auto offset = 0x394u * static_cast<Word>(index);
  const auto *map = &nr::physics::pit_lane_map_00bdbd98;
  const auto wrap = cell<Byte>(map, offset + 0x16).value;
  if (wrap > 1)
    return false;
  const bool after = distance > cell<float>(map, offset + 0x17).value;
  if (after == (wrap != 0))
    return after;
  return distance <= cell<float>(map, offset + 0x1b).value;
}

bool pit_ready(Word lane) {
  return static_cast<Byte>(
             static_cast<SessionResultGate *>(
                 nr::physics::model_interface_00538ab0())
                 ->pit_ready_0053a660(static_cast<Index>(lane))) != 0;
}

bool read_credit(Word lane, double &credit) {
  if (!pit_ready(lane))
    return false;
  const auto *model = nr::physics::model_interface_00538ab0();
  credit = cell<double>(model, 0x290f6 + 8 * lane).value;
  return cell<Byte>(model, 0x290c6 + lane).value != 0;
}

bool timer_unset(const void *timer) {
  return cell<Word>(timer, 4).value == 0 &&
         cell<Word>(timer, 8).value == 0xbff00000u;
}

void reset_timer(const void *timer) {
  cell<Word>(timer, 4).value = 0;
  cell<Word>(timer, 8).value = 0xbff00000u;
}

// 00534B30: the virtual clock is reread for the remaining-time comparison.
void update_lane(const Byte *self, Word lane) {
  auto *timer = self + 0xcc + 12 * lane;
  auto &deadline = cell<double>(timer, 4);
  const auto now = [timer] { return virtual_call<long double>(timer, 0); };
  const auto expired = [&] {
    const auto time = now();
    return time > deadline.value;
  };
  const auto remaining_time = [&] {
    const auto time = now();
    return deadline.value - time;
  };
  auto *session =
      static_cast<SessionResetAccess *>(server_session_interface_00538ac0());
  if (!static_cast<Byte>(session->query_0053b6a0(lane))) {
    if (!timer_unset(timer) && (expired() || remaining_time() == 0.0L))
      return;
    reset_timer(timer);
    return;
  }

  Byte status = 0;
  const double price =
      static_cast<double>(virtual_call<long double>(self, 7, lane, &status));
  const auto *model =
      nr::physics::get_model_record_004f5970(static_cast<Index>(lane));
  auto &map = nr::physics::pit_lane_map_00bdbd98;
  Index index = -1;
  if (cell<const Byte *>(model, 0x5ae).value) {
    for (index = 0; index < map.count_00536160(); ++index) {
      const auto *pose = cell<const Byte *>(model, 0x5ae).value;
      if (range_contains(cell<float>(pose, 0x3c).value, index))
        break;
    }
  }
  cell<Byte>(self, 0x9c + lane).value = index >= map.count_00536160();
  auto &conditional = cell<Byte>(self, 0xc + lane);
  if (price > 0.0001f) {
    double credit;
    if (!read_credit(lane, credit)) {
      cell<Word>(self, 0x30c + 4 * lane).value = UINT32_MAX;
      reset_timer(timer);
      return;
    }
    if (timer_unset(timer)) {
      const auto flags = lane_race_flags(lane);
      const volatile double remaining = price - credit;
      conditional.value = !(flags & 4);
      deadline.value = static_cast<double>(now() + remaining);
    }
    if (!timer_unset(timer) && !expired() && !(remaining_time() < 0.001f))
      return;
    virtual_call<void>(self, 10, lane, static_cast<Word>(conditional.value));
    reset_timer(timer);
    return;
  }

  if (!virtual_call<Byte>(self, 8, lane))
    return;
  auto &triggered = cell<Byte>(self, 0x3c + lane);
  auto &ready = cell<Byte>(self, 0x6c + lane);
  if (!triggered.value) {
    if (index >= map.count_00536160() || !virtual_call<Byte>(self, 12, lane))
      return;
    ready.value = 0;
    triggered.value = 1;
    virtual_call<void>(self, 14, lane);
  } else {
    if (pit_ready(lane))
      ready.value = 1;
    if (virtual_call<Byte>(self, 13, lane)) {
      const Word filter = conditional.value;
      triggered.value = 0;
      virtual_call<void>(self, 11, lane, filter);
    } else if (index >= map.count_00536160()) {
      triggered.value = 0;
    }
  }
}

void __thiscall refresh_0041c180(const void *receiver) {
  const auto *self = static_cast<const Byte *>(receiver);
  if (game_server_model_mode_00509b60(-1) != 6)
    visit_active(self, 8);
  for (Word lane = 0; lane < lanes; ++lane) {
    cell<Byte>(self, 0x3cd + lane).value = 0;
    if (cell<Byte>(storage(0x00accfca), 0x2214 * lane).value)
      update_lane(self, lane);
  }
  const bool clear =
      (cell<std::uint16_t>(nr::physics::race_interface_00538ae0(), 0xc9).value &
       4) != 0;
  if (clear) {
    for (const auto *row = startup_flag_table_00721b40; *row; ++row)
      for (Word lane = 0; lane < lanes; ++lane)
        if (kind(lane_word(*row, lane)) == 2)
          virtual_call<void>(*row, 14, lane);
  }
  cell<Byte>(self, 0x3fd).value = clear;
}

struct FlagMethods {
  decltype(&reset_0041c160) reset;
  decltype(&disable_00534a50) disable;
  decltype(&refresh_0041c180) refresh;
  decltype(&update_word_0041c860) update_word;
  decltype(&sum_words_0041c200) sum_words;
  decltype(&sum_selected_0041c2f0) sum_selected;
  decltype(&test_words_0041c7f0) test_words;
  decltype(&sum_rules_0041c390) sum_rules;
  decltype(&has_seven_0041c5e0) has_seven;
  decltype(&has_seven_word_0041c640) has_seven_word;
  decltype(&apply_three_to_seven_0041c670) apply_three_to_seven;
  decltype(&apply_seven_0041c6f0) apply_seven;
  decltype(&test_override_0041c760) test_override;
  decltype(&test_pair_0041c790) test_pair;
  decltype(&clear_pair_0041c7d0) clear_pair;
};
static_assert(sizeof(FlagMethods) == 0x3c);
constexpr FlagMethods flag_methods_006ed640{
    reset_0041c160,
    disable_00534a50,
    refresh_0041c180,
    update_word_0041c860,
    sum_words_0041c200,
    sum_selected_0041c2f0,
    test_words_0041c7f0,
    sum_rules_0041c390,
    has_seven_0041c5e0,
    has_seven_word_0041c640,
    apply_three_to_seven_0041c670,
    apply_seven_0041c6f0,
    test_override_0041c760,
    test_pair_0041c790,
    clear_pair_0041c7d0,
};
} // namespace

// Main 0041C090 jumps to 0041C0A0. It only links the timers, leaving
// their deadlines, rule state banks and all other bytes untouched.
void __cdecl cpp_initializer_0041c090() {
  auto *self = startup_flag_object_00871358;
  cell<const void *const *>(self, 4).value = nullptr;
  cell<Index>(self, 8).value = 0;
  // The table entry 0041B410 tail-jumps to the shared model clock 00509A20.
  for (Word lane = 0; lane < lanes; ++lane)
    cell<const network::ValueClockEntry *>(self, 0xcc + 12 * lane).value =
        network::value_table_006eccf0;
  cell<Byte>(self, 0x3cc).value = 0;
  cell<const FlagMethods *>(self, 0).value = &flag_methods_006ed640;
}
} // namespace nr2003::core
