#pragma once
#include "../platform/msvc_alias.h"
#include "recording_playback_reset.h"
#include "physics/track_initialization.h"
#include "physics/track_links.h"
#include "core/task_clock_math.h"
#include <cstring>

#if defined(NR2003_EXTENDED_X87)
namespace nr2003::network::grid_abi {
// The original grid methods return extended results in ST0. Cutoffs use two raw words.
long double __thiscall cell_time_00543880(RecordedGridView*, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?cell_time_00543880@RecordedGridView@network@nr2003@@QAENII@Z");
long double __thiscall gap_to_earliest_00543be0(RecordedGridView*, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?gap_to_earliest_00543be0@RecordedGridView@network@nr2003@@QAENII@Z");
long double __thiscall best_interval_00543db0(RecordedGridView*, std::uint32_t, std::int32_t*, std::uint32_t)
    NR_MSVC_ALIAS("?best_interval_00543db0@RecordedGridView@network@nr2003@@QAENIPAHI@Z");
long double __thiscall best_overall_00543de0(RecordedGridView*, std::int32_t*, std::int32_t*)
    NR_MSVC_ALIAS("?best_overall_00543de0@RecordedGridView@network@nr2003@@QAENPAH0@Z");
std::int32_t __thiscall last_row_words_00543e80(RecordedGridView*, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?last_row_before_00543e80@RecordedGridView@network@nr2003@@QAEHN@Z");
std::int32_t __thiscall row_count_words_00543ec0(RecordedGridView*, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?row_count_before_00543ec0@RecordedGridView@network@nr2003@@QAEHN@Z");
std::int32_t __thiscall last_column_words_00543f10(RecordedGridView*, std::uint32_t, std::uint32_t, std::uint32_t)
    NR_MSVC_ALIAS("?last_column_before_00543f10@RecordedGridView@network@nr2003@@QAEHNI@Z");
long double __thiscall best_interval_words_00544030(RecordedGridView*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::int32_t*, std::uint32_t)
    NR_MSVC_ALIAS("?best_interval_before_00544030@RecordedGridView@network@nr2003@@QAENNIPAHI@Z");
long double __thiscall best_overall_words_00544150(RecordedGridView*, std::uint32_t, std::uint32_t, std::int32_t*, std::int32_t*)
    NR_MSVC_ALIAS("?best_overall_before_00544150@RecordedGridView@network@nr2003@@QAENNPAH0@Z");
long double __thiscall cached_best_interval_005443f0(RecordedGridView*, std::uint32_t, std::int32_t*)
    NR_MSVC_ALIAS("?cached_best_interval_005443f0@RecordedGridView@network@nr2003@@QAENIPAH@Z");
long double __thiscall cached_best_overall_00544410(RecordedGridView*, std::int32_t*, std::int32_t*)
    NR_MSVC_ALIAS("?cached_best_overall_00544410@RecordedGridView@network@nr2003@@QAENPAH0@Z");

template<class T>
inline std::uint16_t compare_time(const T& left, const T& right) {
    NR_ASSERT_LAYOUT_32((sizeof(T) == 8), "");
    double lhs, rhs;
    std::memcpy(&lhs, &left, sizeof(lhs));
    std::memcpy(&rhs, &right, sizeof(rhs));
    if (lhs < rhs) return 0x0100u;
    if (lhs == rhs) return 0x4000u;
    if (lhs > rhs) return 0x0000u;
    return 0x4500u;
}

template<class T>
inline bool equal_time(const T& left, const T& right) {
    return (compare_time(left, right) & 0x4400u) == 0x4000u;
}
}
#endif

namespace nr2003::network::grid_detail {
struct Extended { double value; };
constexpr std::uint32_t mask = 0x0fffffffu;
constexpr std::uint32_t maximum_low = 0xd1eb851fu;
constexpr std::uint32_t maximum_high = 0x4110624du;
inline void* pointer(std::uintptr_t value) { return reinterpret_cast<void*>(value); }
inline std::uintptr_t address(const void* value) { return reinterpret_cast<std::uintptr_t>(value); }
inline void* add(const void* value, std::uint32_t offset) { return pointer(address(value) + offset); }
inline volatile std::uint32_t& word(const void* value, std::uint32_t offset = 0) { return recording_word(add(value, offset)); }
inline double pack_cutoff(std::uint32_t cutoff_low, std::uint32_t cutoff_high) {
    const std::uint32_t words[2]{cutoff_low, cutoff_high};
    double result;
    std::memcpy(&result, words, sizeof(result));
    return result;
}
inline double read_double(const void* source) {
    double result;
    std::memcpy(&result, source, sizeof(result));
    return result;
}

#if !defined(NR2003_EXTENDED_X87)
inline std::uint16_t compare(const Extended& value, const void* right) {
    double rhs;
    std::memcpy(&rhs, right, sizeof(rhs));
    if (value.value < rhs) return 0x0100u;
    if (value.value == rhs) return 0x4000u;
    if (value.value > rhs) return 0x0000u;
    return 0x4500u;
}
inline bool at_most(std::uint16_t status) {
    const auto condition = status & 0x4100u;
    return condition == 0x0100u || condition == 0x4000u;
}

inline std::int32_t last_row(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high) {
    return owner->last_row_before_00543e80(pack_cutoff(cutoff_low, cutoff_high));
}
inline std::int32_t row_count(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high) {
    return owner->row_count_before_00543ec0(pack_cutoff(cutoff_low, cutoff_high));
}
inline bool available(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high, std::uint32_t row) {
    return owner->row_available_00543e00(pack_cutoff(cutoff_low, cutoff_high), row);
}
inline std::int32_t last_column(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high, std::uint32_t row) {
    return owner->last_column_before_00543f10(pack_cutoff(cutoff_low, cutoff_high), row);
}
inline std::int32_t latest_column(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high, std::int32_t* output) {
    return owner->latest_column_before_00543fd0(pack_cutoff(cutoff_low, cutoff_high), output);
}
inline void cell_time(RecordedGridView* owner, std::uint32_t row, std::uint32_t column, Extended& value) {
    value.value = owner->cell_time_00543880(row, column);
}
inline void interval(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high,
                     std::uint32_t row, std::int32_t* output, std::uint32_t exclude, Extended& value) {
    value.value = owner->best_interval_before_00544030(pack_cutoff(cutoff_low, cutoff_high), row, output, exclude);
}
#endif

} // namespace nr2003::network::grid_detail
