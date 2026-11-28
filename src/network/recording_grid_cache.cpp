#include "recording_grid_internal.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::network {
using namespace grid_detail;

void __thiscall RecordedGridView::reset_column_00544220(std::uint32_t column) {
    const auto base = word(this, 0x14);
    word(pointer(base + column * 4u)) = 0xffffffffu;
}
void __thiscall RecordedGridView::reset_00544240() {
    const auto initial_rows = word(this);
    word(this, 0x18) = 0;
    word(this, 0x1c) = 0xffffffffu;
    word(this, 0x20) = 0xffffffffu;
    word(this, 0x24) = 0xffffffffu;
    word(this, 0x28) = 0xffffffffu;
    word(this, 0x2c) = 0xffffffffu;
    word(this, 0x30) = 0;
    word(this, 0x34) = 0xbff00000u;
    std::uint32_t row = 0, offset = 0;
    if (static_cast<std::int32_t>(initial_rows) > 0) {
        do {
            word(pointer(word(this, 0x10) + offset)) = 0xffffffffu;
            word(pointer(word(this, 0x10) + offset + 4u)) = 0xffffffffu;
            const auto base = word(this, 0x10);
            word(pointer(base + offset + 8u)) = 0;
            word(pointer(base + offset + 12u)) = 0xbff00000u;
            ++row;
            offset += 16u;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(word(this)));
    }
    std::uint32_t column = 0;
    if (static_cast<std::int32_t>(word(this, 4)) > 0) {
        do { reset_column_00544220(column++); }
        while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(word(this, 4)));
    }
    word(this, 0x38) = 0xffffffffu;
    word(this, 0x3c) = 0xffffffffu;
    word(this, 0x40) = 0xffffffffu;
}

// Main 00543410 / Server 00542F20 clear the cells before rebuilding the cache.
void __thiscall RecordedGridView::clear_00543410() {
    auto* base = reinterpret_cast<std::uint8_t*>(this);
    const auto rows = recording_word(base + 4u);
    const auto output = recording_word(base + 12u);
    const auto columns = recording_word(base);
    const auto words = (rows * columns) & 0x3fffffffu;
    for (std::uint32_t index = 0; index != words; ++index)
        recording_word(reinterpret_cast<void*>(output + index * 4u)) = 0;
    reset_00544240();
    recompute_005442c0();
}

// Main 00593FC0 / Server 00593AD0 reset the same packed result layout.
void __cdecl reset_recorded_results_00593fc0(void* results) {
    auto* base = static_cast<std::uint8_t*>(results);
    recording_word(base + 0x1eau) = 0xffffffffu;
    recording_word(base + 0x1eeu) = 0;
    for (std::uint32_t index = 0; index != 48; ++index) {
        auto* row = base + index * 10u;
        recording_byte(reinterpret_cast<std::uintptr_t>(row + 9u)) = 0xff;
        recording_byte(reinterpret_cast<std::uintptr_t>(row + 8u)) = 0;
        recording_word(row) = 0xbf800000;
        recording_word(row + 4u) = 0;
    }
    recording_word(base + 0x1e0u) = 0xbf800000;
    recording_word(base + 0x1f2u) = 0xbf800000;
    recording_byte(reinterpret_cast<std::uintptr_t>(base + 0x1e9u)) = 0xff;
    recording_byte(reinterpret_cast<std::uintptr_t>(base + 0x1e8u)) = 0;
    recording_word(base + 0x1e4u) = 0;
    recording_word(base + 0x1f6u) = 0xffffffffu;
    recording_word(base + 0x1fau) = 0;
    recording_word(base + 0x1feu) = 0;
    recording_word(base + 0x202u) = 0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
