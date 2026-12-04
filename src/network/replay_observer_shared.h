#pragma once
#include "core/x87_trig.h"
#include "recording_events.h"

namespace nr2003::network::replay_observer {
using Predicate = bool(__cdecl *)(std::uint32_t, std::uint32_t, std::int32_t,
                                  void *);

template <typename Alignment>
__forceinline bool scan(
    volatile std::uint32_t &result_record, volatile std::uint32_t &result_index,
    std::uint32_t &result_event, std::uint32_t record, std::uint32_t index,
    std::int32_t direction, Predicate accept, void *context, std::int32_t limit,
    volatile std::uint32_t &ring_begin, volatile std::uint32_t &ring_end,
    Alignment(__cdecl *align)(std::uint32_t),
    std::uint32_t(__cdecl *previous)(std::uint32_t),
    std::uint32_t(__cdecl *next)(std::uint32_t)) {
  while (record != 0) {
    auto event = record + 8u;
    auto remaining = static_cast<std::int32_t>(recording_half(record)) - 8;
    while (remaining > 0) {
      if (event == ring_end)
        event = ring_begin;
      if (accept(record, event, direction, context)) {
        result_record = record;
        result_index = index;
        result_event = event;
        return true;
      }
      auto &length = recording_half(event + 2u);
      const auto padding = static_cast<std::int32_t>(align(event + length));
      // The native scan reloads the length separately for each adjustment.
      remaining -= length + padding;
      event += length + padding;
    }
    // The limit counts whole records rather than individual events.
    if (limit > 0 && --limit == 0) {
      result_record = record;
      result_index = index;
      result_event = 0;
      return false;
    }
    if (static_cast<std::int32_t>(index) >= 0)
      index += direction < 0 ? -1u : 1u;
    record = direction < 0 ? previous(record) : next(record);
  }
  result_record = 0;
  result_index = 0xffffffffu;
  result_event = 0;
  return false;
}

inline void attach(void *receiver, std::int32_t direction, std::uint32_t limit,
                   volatile std::uint32_t &playback_cursor,
                   volatile std::uint32_t &playback_index,
                   volatile std::uint32_t &record_count,
                   volatile std::uint32_t &observer,
                   std::uint32_t(__cdecl *last)()) {
  auto record = playback_cursor;
  auto index = playback_index;
  if (!record) {
    record = last();
    index = record_count;
    if (!record)
      return;
  }
  auto *const bytes = static_cast<std::uint8_t *>(receiver);
  recording_word(bytes + 8) = record;
  recording_word(bytes + 0xc) = index;
  recording_word(bytes + 4) = 1;
  recording_word(bytes + 0x10) = direction;
  recording_word(bytes + 0x14) = limit;
  observer = reinterpret_cast<std::uintptr_t>(receiver);
}

inline void detach(void *receiver, volatile std::uint32_t &observer) {
  recording_word(static_cast<std::uint8_t *>(receiver) + 4) = 0;
  observer = 0;
}

inline bool match_lap(std::uint32_t, std::uint32_t event,
                      std::int32_t direction, void *context) {
  if (recording_half(event) != 0xd)
    return false;
  auto *const lap = static_cast<std::uint8_t *>(context);
  auto &payload = recording_word(reinterpret_cast<const void *>(event + 4u));
  const auto number = static_cast<std::int32_t>(payload & 0xfu);
  const auto target = static_cast<std::int32_t>(recording_word(lap));
  auto &seen_target = recording_byte(reinterpret_cast<std::uintptr_t>(lap + 8));
  if (number == target)
    seen_target = 1;
  if (direction < 0) {
    if (seen_target && number < target)
      return true;
    if (number > target)
      return false;
  } else {
    if (number > target)
      return true;
    if (number != target)
      return false;
  }
  constexpr float hundredth = 0x1.47ae14p-7f;
  const auto elapsed = static_cast<std::int32_t>(payload) >> 8;
  const auto status = core::binding_compare_float(
      core::binding_multiply_float(static_cast<long double>(elapsed),
                                   hundredth),
      *reinterpret_cast<const volatile float *>(lap + 4));
  return direction < 0
             ? status == core::X87Order::less || status == core::X87Order::equal
             : (static_cast<unsigned>(status) & 0x100u) == 0;
}
} // namespace nr2003::network::replay_observer
