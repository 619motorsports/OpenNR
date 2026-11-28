#pragma once
#include "recording_playback_reset.h"
#include "physics/track_initialization.h"
#include "physics/track_links.h"
#include "core/task_clock_math.h"

#if defined(NR2003_EXTENDED_X87)
namespace nr2003::network::grid_abi {
// The original grid methods return extended results in ST0. Cutoffs use two raw words.
long double __thiscall cell_time_00543880(RecordedGridView*, std::uint32_t, std::uint32_t)
    __asm__("?cell_time_00543880@RecordedGridView@network@nr2003@@QAENII@Z");
long double __thiscall gap_to_earliest_00543be0(RecordedGridView*, std::uint32_t, std::uint32_t)
    __asm__("?gap_to_earliest_00543be0@RecordedGridView@network@nr2003@@QAENII@Z");
long double __thiscall best_interval_00543db0(RecordedGridView*, std::uint32_t, std::int32_t*, std::uint32_t)
    __asm__("?best_interval_00543db0@RecordedGridView@network@nr2003@@QAENIPAHI@Z");
long double __thiscall best_overall_00543de0(RecordedGridView*, std::int32_t*, std::int32_t*)
    __asm__("?best_overall_00543de0@RecordedGridView@network@nr2003@@QAENPAH0@Z");
std::int32_t __thiscall last_row_words_00543e80(RecordedGridView*, std::uint32_t, std::uint32_t)
    __asm__("?last_row_before_00543e80@RecordedGridView@network@nr2003@@QAEHN@Z");
std::int32_t __thiscall row_count_words_00543ec0(RecordedGridView*, std::uint32_t, std::uint32_t)
    __asm__("?row_count_before_00543ec0@RecordedGridView@network@nr2003@@QAEHN@Z");
std::int32_t __thiscall last_column_words_00543f10(RecordedGridView*, std::uint32_t, std::uint32_t, std::uint32_t)
    __asm__("?last_column_before_00543f10@RecordedGridView@network@nr2003@@QAEHNI@Z");
long double __thiscall best_interval_words_00544030(RecordedGridView*, std::uint32_t, std::uint32_t,
    std::uint32_t, std::int32_t*, std::uint32_t)
    __asm__("?best_interval_before_00544030@RecordedGridView@network@nr2003@@QAENNIPAHI@Z");
long double __thiscall best_overall_words_00544150(RecordedGridView*, std::uint32_t, std::uint32_t, std::int32_t*, std::int32_t*)
    __asm__("?best_overall_before_00544150@RecordedGridView@network@nr2003@@QAENNPAH0@Z");
long double __thiscall cached_best_interval_005443f0(RecordedGridView*, std::uint32_t, std::int32_t*)
    __asm__("?cached_best_interval_005443f0@RecordedGridView@network@nr2003@@QAENIPAH@Z");
long double __thiscall cached_best_overall_00544410(RecordedGridView*, std::int32_t*, std::int32_t*)
    __asm__("?cached_best_overall_00544410@RecordedGridView@network@nr2003@@QAENPAH0@Z");

// FCOMP raises invalid for quiet NaNs, unlike C++ equality.
template<class T>
inline std::uint16_t compare_time(const T& left, const T& right) {
    static_assert(sizeof(T) == 8);
    std::uint16_t status;
    __asm__ volatile("fldl %1; fcompl %2; fnstsw %%ax"
                     : "=a"(status) : "m"(left), "m"(right) : "st");
    return status;
}

template<class T>
inline bool equal_time(const T& left, const T& right) {
    return (compare_time(left, right) & 0x4400u) == 0x4000u;
}
}
#endif

namespace nr2003::network::grid_detail {
#pragma pack(push, 1)
struct Extended { std::uint32_t cutoff_low, cutoff_high; std::uint16_t exponent; };
#pragma pack(pop)
static_assert(sizeof(Extended) == 10);
constexpr std::uint32_t mask = 0x0fffffffu;
constexpr std::uint32_t maximum_low = 0xd1eb851fu;
constexpr std::uint32_t maximum_high = 0x4110624du;
inline void* pointer(std::uint32_t value) { return reinterpret_cast<void*>(value); }
inline std::uint32_t address(const void* value) { return reinterpret_cast<std::uintptr_t>(value); }
inline void* add(const void* value, std::uint32_t offset) { return pointer(address(value) + offset); }
inline volatile std::uint32_t& word(const void* value, std::uint32_t offset = 0) { return recording_word(add(value, offset)); }

#if !defined(NR2003_EXTENDED_X87)
inline std::uint16_t compare(const Extended& value, const void* right) {
    std::uint16_t status;
    __asm {
        mov eax, value
        mov ecx, right
        fld tbyte ptr [eax]
        fcomp qword ptr [ecx]
        fnstsw ax
        mov status, ax
    }
    return status;
}
inline bool at_most(std::uint16_t status) {
    const auto condition = status & 0x4100u;
    return condition == 0x0100u || condition == 0x4000u;
}

// Push raw double words so packet copies do not round or quiet their operands.
inline std::int32_t last_row(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high) {
    std::int32_t result;
    __asm { push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::last_row_before_00543e80
        mov result, eax }
    return result;
}
inline std::int32_t row_count(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high) {
    std::int32_t result;
    __asm { push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::row_count_before_00543ec0
        mov result, eax }
    return result;
}
inline bool available(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high, std::uint32_t row) {
    std::uint32_t result;
    __asm { push row
        push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::row_available_00543e00
        mov result, eax }
    return static_cast<std::uint8_t>(result) != 0;
}
inline std::int32_t last_column(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high, std::uint32_t row) {
    std::int32_t result;
    __asm { push row
        push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::last_column_before_00543f10
        mov result, eax }
    return result;
}
inline std::int32_t latest_column(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high, std::int32_t* output) {
    std::int32_t result;
    __asm { push output
        push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::latest_column_before_00543fd0
        mov result, eax }
    return result;
}
inline void cell_time(RecordedGridView* owner, std::uint32_t row, std::uint32_t column, Extended& value) {
    __asm { push column
        push row
        mov ecx, owner
        call RecordedGridView::cell_time_00543880
        mov eax, value
        fstp tbyte ptr [eax] }
}
inline void interval(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high,
                     std::uint32_t row, std::int32_t* output, std::uint32_t exclude, Extended& value) {
    __asm { push exclude
        push output
        push row
        push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::best_interval_before_00544030
        mov eax, value
        fstp tbyte ptr [eax] }
}
#endif

} // namespace nr2003::network::grid_detail
