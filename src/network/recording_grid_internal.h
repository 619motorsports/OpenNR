#pragma once
#include "recording_playback_reset.h"
#include "physics/track_initialization.h"
#include "physics/track_links.h"
#include "core/task_clock_math.h"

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
inline void overall(RecordedGridView* owner, std::uint32_t cutoff_low, std::uint32_t cutoff_high,
                    std::int32_t* row, std::int32_t* column, Extended& value) {
    __asm { push column
        push row
        push cutoff_high
        push cutoff_low
        mov ecx, owner
        call RecordedGridView::best_overall_before_00544150
        mov eax, value
        fstp tbyte ptr [eax] }
}
}
