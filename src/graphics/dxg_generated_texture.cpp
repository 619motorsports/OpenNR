#include "pixels.h"
#include "runtime/rts_startup.h"

#include <algorithm>
#include <atomic>
#include <cstring>
#include <intrin.h>

namespace nr::graphics {

extern const char* volatile dxg_generated_texture_name_format_100a9df4;
volatile std::uint32_t dxg_generated_texture_name_serial_100a9df8 = 1;

std::int32_t __cdecl allocate_dxg_bitmap_10001290(PixelSurface**, std::uint32_t, std::int32_t, std::int32_t);
int __cdecl dxg_crt_sprintf_1008620b(char*, const char*, ...);
// Both mip providers forward the raw priority dword to their sampling helpers.
void __cdecl build_dxg_filtered_mips_10016360(PixelSurface*, PixelSurface**, std::int32_t, std::uint32_t);
void __fastcall resample_dxg_bitmap_10001bf0(PixelSurface*, void*, PixelSurface*, std::uint32_t);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

constexpr unsigned cache_name_field = 0x08;
constexpr unsigned width_field = 0x1c;
constexpr unsigned height_field = 0x20;
constexpr unsigned first_flag_field = 0x24;
constexpr unsigned second_flag_field = 0x26;
constexpr unsigned level_count_field = 0x28;
constexpr unsigned extra_field = 0x2c;
constexpr unsigned bitmaps_field = 0x30;
constexpr unsigned priority_field = 0x35;

template<class T> void store(void* record, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(record) + offset, &value, sizeof value);
}

PixelSurface** bitmap_list(const void* record) {
    PixelSurface** result;
    std::memcpy(&result, static_cast<const Byte*>(record) + bitmaps_field, sizeof result);
    return result;
}

// 10001660..10001680. The signed size check includes row padding when clearing.
void clear_bitmap(PixelSurface* bitmap) {
    if (bitmap->pixels && static_cast<Int>(bitmap->allocation_size) > 0)
        std::memset(bitmap->pixels, 0, bitmap->allocation_size);
}
} // namespace

// 10017BD0..10017BE3. Counts trailing zero bits, not the logarithm of the extent.
Int __cdecl count_dxg_dimension_shift_10017bd0(Int extent) {
    unsigned long shift;
    if (!_BitScanForward(&shift, static_cast<unsigned long>(extent))) {
        // The native SAR loop never terminates on zero.
        for (;;) std::atomic_signal_fence(std::memory_order_seq_cst);
    }
    return static_cast<Int>(shift);
}

// 10018180..10018541; format table 10018544..1001855F. Both exits pop 0x1c.
Int __fastcall populate_dxg_generated_texture_10018180(
    void* record, void*, PixelSurface* source, Byte first_flag, Byte second_flag, Byte extra,
    Byte single_level, float priority, Int filtered_levels) {
    const Int width = source->width;
    const Int width_shift = count_dxg_dimension_shift_10017bd0(width);
    const Int height = source->height;
    const Int height_shift = count_dxg_dimension_shift_10017bd0(height);
    const Int level_count = single_level ? 1 : 1 + std::max(width_shift, height_shift);
    const Word format = source->format;

    store(record, width_field, width);
    store(record, first_flag_field, static_cast<std::uint16_t>(first_flag != 0));
    store(record, second_flag_field, static_cast<std::uint16_t>(second_flag != 0));
    store(record, height_field, height);
    store(record, level_count_field, level_count);
    store(record, extra_field, static_cast<Word>(extra));

    void* allocation;
    const bool list_allocated = ::_memAlloc(&allocation, sizeof(PixelSurface*) * static_cast<Word>(level_count)) != 0;
    store(record, bitmaps_field, list_allocated ? static_cast<PixelSurface**>(allocation) : nullptr);
    Word priority_bits;
    std::memcpy(&priority_bits, &priority, sizeof priority_bits);
    store(record, priority_field, priority_bits);

    // Attempt both allocations even when the first fails; do not roll back either field.
    const bool name_allocated = ::_memAlloc(&allocation, 0x20) != 0;
    auto* const list = bitmap_list(record);
    auto* const name = name_allocated ? static_cast<char*>(allocation) : nullptr;
    store(record, cache_name_field, name);
    if (!list || !name) return 0;

    const auto serial = dxg_generated_texture_name_serial_100a9df8;
    const auto* const name_format = dxg_generated_texture_name_format_100a9df4;
    dxg_generated_texture_name_serial_100a9df8 = serial + 1u;
    dxg_crt_sprintf_1008620b(name, name_format, static_cast<Int>(serial));

    for (Int i = 0; i < level_count; ++i) {
        const Int columns = std::max(1, source->width >> i);
        const Int rows = std::max(1, source->height >> i);
        if (allocate_dxg_bitmap_10001290(bitmap_list(record) + i, format, columns, rows) != 1) return 0;
    }

    auto* const base = bitmap_list(record)[0];
    clear_bitmap(base);
    // The 10018CF0 reader and the inline writer have the same channels as PixelSurface.
    for (Int y = 0; y < source->height; ++y) {
        for (Int x = 0; x < source->width; ++x) {
            Word color;
            source->read_color(reinterpret_cast<Byte*>(&color), x, y);
            base->write_color(color, x, y);
        }
    }
    for (Int i = 1; i < level_count; ++i) clear_bitmap(bitmap_list(record)[i]);

    const Int filtered = std::min(filtered_levels, level_count - 1);
    if (filtered != 0) {
        auto* const levels = bitmap_list(record);
        build_dxg_filtered_mips_10016360(levels[0], levels, filtered, priority_bits);
    }
    for (Int i = filtered + 1; i < level_count; ++i)
        resample_dxg_bitmap_10001bf0(bitmap_list(record)[i], nullptr, source, priority_bits);
    return 1;
}

} // namespace nr::graphics
