#include "../platform/msvc_alias.h"
#if defined(_WIN32) && (!defined(NR2003_EXTENDED_X87))
#error This unit requires the extended x87 compiler rule.
#endif

#include "recording_grid_internal.h"

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr2003::network::grid_abi {

// Main 00543880 / Server 00543390 keep the masked ticks in x87 precision.
__declspec(noinline) long double __thiscall cell_time_00543880(
    RecordedGridView* owner, std::uint32_t row, std::uint32_t column) {
    const auto object = reinterpret_cast<std::uintptr_t>(owner);
    const auto shift = recording_word(reinterpret_cast<void*>(object + 8u));
    const auto cells = recording_word(reinterpret_cast<void*>(object + 12u));
    const auto offset = (row << (shift & 31u)) + column;
    const auto ticks = recording_word(reinterpret_cast<void*>(cells + offset * 4u)) & 0x0fffffffu;
    const long double count = ticks;
    return count * *reinterpret_cast<const volatile double*>(nr::physics::track_link_constant_006ed098);
}

// Main 00543DB0 / Server 005438C0 pass the cutoff as two raw DWORDs.
__declspec(noinline) long double __thiscall best_interval_00543db0(RecordedGridView* owner,
    std::uint32_t row, std::int32_t* output, std::uint32_t exclude) {
    return best_interval_words_00544030(owner, 0xd1eb851fu, 0x4110624du, row, output, exclude);
}

// Main 00543DE0 / Server 005438F0 leave the extended result on the x87 stack.
__declspec(noinline) long double __thiscall best_overall_00543de0(RecordedGridView* owner,
    std::int32_t* row, std::int32_t* column) {
    return best_overall_words_00544150(owner, 0xd1eb851fu, 0x4110624du, row, column);
}
}

namespace nr2003::network {
namespace {

template <class T = std::uint32_t>
volatile T& grid_cell(std::uintptr_t base, std::uint32_t offset = 0) {
#ifdef _WIN32
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
#else
    struct [[gnu::may_alias]] Cell { T value; };
#endif
    return reinterpret_cast<volatile Cell*>(base + offset)->value;
}

} // namespace

// Main 005442C0 / Server 00543DD0 publish one rounded time for each cache entry.
void __thiscall RecordedGridView::recompute_005442c0() {
    const auto grid = reinterpret_cast<std::uintptr_t>(this);
    grid_cell(grid, 0x18) = row_count_00543d60();
    grid_cell(grid, 0x1c) = last_row_00543d50();
    grid_cell(grid, 0x20) = latest_column_00543d90(reinterpret_cast<std::int32_t*>(grid + 0x24));
    const auto best = grid_abi::best_overall_00543de0(this, reinterpret_cast<std::int32_t*>(grid + 0x2c),
                                                    reinterpret_cast<std::int32_t*>(grid + 0x28));
    auto rows = static_cast<std::int32_t>(grid_cell(grid));
    grid_cell<double>(grid, 0x30) = static_cast<double>(best);
    for (std::int32_t row = 0; row < rows; ++row) {
        const auto offset = static_cast<std::uint32_t>(row) * 16u;
        const auto last = last_column_00543d70(row);
        grid_cell(grid_cell(grid, 0x10), offset) = last;
        auto* const leader = reinterpret_cast<std::int32_t*>(grid_cell(grid, 0x10) + offset + 4);
        const auto interval = grid_abi::best_interval_00543db0(this, row, leader, 1);
        grid_cell<double>(grid_cell(grid, 0x10), offset + 8) = static_cast<double>(interval);
        rows = static_cast<std::int32_t>(grid_cell(grid));
    }

    auto maximum = grid_cell(grid, 0x20);
    auto column = maximum;
    if (static_cast<std::int32_t>(column) >= 0) {
        const auto leaders = grid_cell(grid, 0x14);
        while (grid_cell(leaders, column * 4u) == 0xffffffffu) {
            if (static_cast<std::int32_t>(--column) < 0) break;
        }
    }
    auto leaders = grid_cell(grid, 0x14);
    for (++column; static_cast<std::int32_t>(column) <= static_cast<std::int32_t>(maximum); ++column) {
        const auto offset = column * 4u;
        earliest_row_00543cc0(reinterpret_cast<std::int32_t*>(leaders + offset), column);
        leaders = grid_cell(grid, 0x14);
        const auto winner = grid_cell(leaders, offset);
        if (winner != 0xffffffffu && winner != grid_cell(grid, 0x3c) && static_cast<std::int32_t>(column) > 0) {
            grid_cell(grid, 0x40) = column;
            grid_cell(grid, 0x3c) = grid_cell(leaders, offset);
            ++grid_cell(grid, 0x38);
        }
        maximum = grid_cell(grid, 0x20);
    }
}

} // namespace nr2003::network
