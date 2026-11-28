#include <windows.h>

#include "dxg_surface_filter_math.h"
#include "pixels.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <new>

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using Result = std::int32_t;
constexpr Result invalid_surface = static_cast<Result>(0x8876086cu);
constexpr Result conversion_failed = static_cast<Result>(0x80004005u);
constexpr Result out_of_memory = static_cast<Result>(0x8007000eu);
constexpr GUID texture_id{0xe4cdd575, 0x2866, 0x4f01, {0xb1, 0x2e, 0x7e, 0xec, 0xe1, 0xec, 0x93, 0x58}};
constexpr GUID surface_probe_id{0xb4211cfa, 0x51b9, 0x4a9f, {0xab, 0x78, 0xdb, 0x99, 0xb2, 0xbb, 0x67, 0x8e}};

struct SurfaceDesc {
    Word format, type, usage, pool, size, multisample, width, height;
};
struct LockedRect { int pitch; void* bits; };

template<unsigned Offset, class... Args>
Result com_call(void* object, Args... args) {
    using Method = Result (__stdcall*)(void*, Args...);
    return reinterpret_cast<Method>((*static_cast<void***>(object))[Offset / sizeof(void*)])(object, args...);
}

// 1006B3F2. Only look up debug exports in modules already present.
void mute_d3d(int mute) {
    using DebugMute = void (__cdecl*)(int);
    static DebugMute retail, debug;
    if (!retail && !debug) {
        const auto find = [](const char* name) -> DebugMute {
            if (!GetModuleHandleA(name)) return nullptr;
            const auto module = LoadLibraryA(name);
            return module ? reinterpret_cast<DebugMute>(GetProcAddress(module, "DebugSetMute")) : nullptr;
        };
        retail = find("d3d8.dll");
        debug = find("d3d8d.dll");
    }
    if (retail) retail(mute);
    if (debug) debug(mute);
}

RECT full_rect(const SurfaceDesc& desc) {
    return {0, 0, static_cast<LONG>(desc.width), static_cast<LONG>(desc.height)};
}
bool is_full(const RECT& rect, Word width, Word height) {
    return !rect.left && !rect.top && Word(rect.right) == width && Word(rect.bottom) == height;
}
bool compressed(Word format) {
    return format == 0x31545844 || format == 0x32545844 || format == 0x33545844 ||
           format == 0x34545844 || format == 0x35545844;
}
Word align_block(Word size) { return (size + 3) & ~3u; }
} // namespace

struct DxgPixelBuffer {
    void* bits;
    Word format;
    int pitch;
    Word slice_pitch, left, top, right, bottom, front, back;
    RECT region;
    Word first_slice, last_slice, dither, color_key;
    const void* palette;
};
static_assert(sizeof(DxgPixelBuffer) == 0x4c && offsetof(DxgPixelBuffer, region) == 0x28);

struct DxgPixelCodec;

struct PixelCodecMethods {
    // EDX is unused. These entries take ECX and pop the same stack words as thiscall.
    DxgPixelCodec* (__fastcall* destroy)(DxgPixelCodec*, void*, Word);
    void (__fastcall* read_row)(DxgPixelCodec*, void*, Word row, Word slice, FloatPixel*);
    void (__fastcall* write_row)(DxgPixelCodec*, void*, Word row, Word slice, FloatPixel*);
    void (__fastcall* prepare_key)(DxgPixelCodec*, void*);
};
static_assert(sizeof(PixelCodecMethods) == 0x10);

// Common prefix built by 1006F9B2. Block and paired-YUV codecs extend it.
struct DxgPixelCodec {
    const PixelCodecMethods* methods;
    Word format, channel_kind, packed_rows, color_key, indexed;
    std::byte* bits;
    FloatPixel key_channels;
    const void* dither_table;
    FloatPixel palette[256];
    Word left, top, right, bottom, first_slice, last_slice;
    Word input_channel_kind;
    FloatPixel* adapted_row;
    Word pitch, slice_pitch, width, height, depth, row_bytes, pixel_bytes;

    DxgPixelCodec* __thiscall initialize_1006f9b2(DxgPixelBuffer*, Word pixel_bits, Word kind);
    DxgPixelCodec* __thiscall construct_10072ce1(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10072cfd(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10072df5(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10072e11(DxgPixelBuffer*);

    DxgPixelCodec* __thiscall construct_10072e2d(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073035(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073051(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007333e(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007335f(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007337b(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073397(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_100733b3(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007345c(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_100734e7(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_100736f5(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007372d(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073749(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073765(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007379d(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007399a(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073c5f(DxgPixelBuffer*);

    DxgPixelCodec* __thiscall construct_100738ba(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_100738d6(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_100738f2(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007390e(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007392a(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073946(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073962(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_1007397e(DxgPixelBuffer*);

    // Strong providers for the other supported formats.
    DxgPixelCodec* __thiscall construct_10073c7b(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073c97(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073503(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073cb3(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073ce7(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073cff(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073d1c(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073d34(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073d95(DxgPixelBuffer*);
    DxgPixelCodec* __thiscall construct_10073dad(DxgPixelBuffer*);
};
static_assert(sizeof(DxgPixelCodec) == 0x106c &&
              offsetof(DxgPixelCodec, palette) == 0x30 &&
              offsetof(DxgPixelCodec, left) == 0x1030 &&
              offsetof(DxgPixelCodec, adapted_row) == 0x104c &&
              offsetof(DxgPixelCodec, pitch) == 0x1050 &&
              offsetof(DxgPixelCodec, width) == 0x1058);

using PixelCodecConstructor = DxgPixelCodec* (__thiscall DxgPixelCodec::*)(DxgPixelBuffer*);

struct DxgPixelConversion {
    DxgPixelCodec* source{};
    DxgPixelCodec* destination{};
    Word filter;
    ~DxgPixelConversion();
    Result copy_1006ec3d(DxgPixelBuffer* to, DxgPixelBuffer* from, Word options);

    // Native filter entry points. ECX is this; no stack arguments.
    Result __thiscall box_2d_1006d3cf();
    Result __thiscall box_3d_1006d7f2();
    Result __thiscall linear_2d_1006dd84();
    Result __thiscall linear_3d_1006e16a();
    Result __thiscall area_2d_1006e89b();
    Result __thiscall area_3d_1006b7c9();
};
static_assert(sizeof(DxgPixelConversion) == 0xc && offsetof(DxgPixelConversion, filter) == 0x8);

namespace {
struct YuvPixelCodec : DxgPixelCodec {
    FloatPixel* row_cache;
    Word pair_left, cached_y, pair_right, cached_y_end, cached_z, cached_z_end;
    Word pair_width, dirty, available, y_shift, uv_shift;
};
static_assert(sizeof(YuvPixelCodec) == 0x109c);

struct DxtWriteBand {
    Word rows;
    FloatPixel* pixels;
};
static_assert(sizeof(DxtWriteBand) == 8);

struct DxtPixelCodec : DxgPixelCodec {
    float alpha_scale, alpha_step;
    Word repeat_edges, x_mask, y_mask, block_bytes;
    int (*decode)(FloatPixel*, const void*);
    int (*encode)(void*, FloatPixel*);
    Word block_left, block_top, block_right, block_bottom;
    Word slice_begin, slice_end, blocks_across, bands_per_slice, slice_count;
    Word read_y, read_z;
    FloatPixel* read_band;
    Word live_write_bands;
    DxtWriteBand* write_bands;
};
static_assert(sizeof(DxtPixelCodec) == 0x10c4 &&
              offsetof(DxtPixelCodec, alpha_scale) == 0x106c &&
              offsetof(DxtPixelCodec, block_bytes) == 0x1080 &&
              offsetof(DxtPixelCodec, block_left) == 0x108c &&
              offsetof(DxtPixelCodec, read_y) == 0x10b0 &&
              offsetof(DxtPixelCodec, write_bands) == 0x10c0);

void destroy_codec(DxgPixelCodec* codec) {
    if (codec) codec->methods->destroy(codec, nullptr, 1);
}

void* allocate_copy_storage(Word bytes) {
    void* storage;
    return ::_memAlloc(&storage, bytes) ? storage : nullptr;
}

void free_copy_storage(void* storage) {
    if (storage) ::_memFree(storage);
}

FloatPixel* allocate_row(Word width) {
    // 10065453 does not initialize the pixels.
    return static_cast<FloatPixel*>(allocate_copy_storage(width << 4));
}

// 1006FC1A. The destination needs a row of scratch pixels only if the kinds differ.
Result prepare_channel_conversion(DxgPixelCodec& to, const DxgPixelCodec& from) {
    if (to.channel_kind == from.channel_kind) return 0;
    to.adapted_row = allocate_row(to.width);
    if (!to.adapted_row) return out_of_memory;
    to.input_channel_kind = from.channel_kind;
    return 0;
}

bool same_extent(const DxgPixelCodec& to, const DxgPixelCodec& from) {
    return to.width == from.width && to.height == from.height && to.depth == from.depth;
}

std::byte* offset_bits(std::byte* bits, Word offset) {
    return reinterpret_cast<std::byte*>(reinterpret_cast<std::uintptr_t>(bits) + offset);
}

void copy_row_forward(std::byte* to, const std::byte* from, Word bytes) {
    if (!bytes) return;
    const auto dst = reinterpret_cast<std::uintptr_t>(to);
    const auto src = reinterpret_cast<std::uintptr_t>(from);
    if ((dst >= src ? dst - src : src - dst) >= bytes) {
        std::memcpy(to, from, bytes);
        return;
    }
    // The native overlap path copies forward in words, then in bytes.
    for (; bytes >= sizeof(Word); bytes -= sizeof(Word), to += sizeof(Word), from += sizeof(Word)) {
        Word value;
        std::memcpy(&value, from, sizeof(value));
        std::memcpy(to, &value, sizeof(value));
    }
    while (bytes--) *to++ = *from++;
}

void copy_rows(const DxgPixelCodec& to, const DxgPixelCodec& from,
               Word to_offset, Word from_offset, Word bytes, Word row_step) {
    for (Word slice = 0; slice < to.depth; ++slice) {
        Word out = to_offset + slice * to.slice_pitch;
        Word in = from_offset + slice * from.slice_pitch;
        for (Word y = 0; y < to.height; y += row_step) {
            copy_row_forward(offset_bits(to.bits, out), offset_bits(from.bits, in), bytes);
            out += to.pitch;
            in += from.pitch;
        }
    }
}

// 1006BC3D. Both rectangles must consist of whole DXT blocks.
Result copy_blocks(const DxgPixelCodec& to, const DxgPixelCodec& from) {
    if (((to.left | to.top | to.right | to.bottom |
          from.left | from.top | from.right | from.bottom) & 3) || !compressed(to.format))
        return conversion_failed;
    const Word block_bytes = to.format == 0x31545844 ? 8 : 16;
    const auto start = [block_bytes](const DxgPixelCodec& codec) {
        return (codec.left >> 2) * block_bytes + (codec.top >> 2) * codec.pitch +
               codec.first_slice * codec.slice_pitch;
    };
    copy_rows(to, from, start(to), start(from), (to.width >> 2) * block_bytes, 4);
    return 0;
}

// 1006CDA0. Same format, extent and palette, with no source color key.
Result copy_matching_pixels(const DxgPixelCodec& to, const DxgPixelCodec& from) {
    if (to.format != from.format || from.color_key || !same_extent(to, from))
        return conversion_failed;
    if (!to.packed_rows) return copy_blocks(to, from);
    if (to.indexed && &to != &from && std::memcmp(to.palette, from.palette, sizeof(to.palette)))
        return conversion_failed;
    copy_rows(to, from, 0, 0, to.row_bytes, 1);
    return 0;
}

// 1006CED8. Convert equal-size rows through the codecs without resampling.
Result convert_matching_rows(DxgPixelCodec& to, DxgPixelCodec& from) {
    if (!same_extent(to, from)) return conversion_failed;
    auto* row = allocate_row(to.width);
    if (!row) return conversion_failed;
    for (Word slice = 0; slice < to.depth; ++slice) {
        for (Word y = 0; y < to.height; ++y) {
            from.methods->read_row(&from, nullptr, y, slice, row);
            to.methods->write_row(&to, nullptr, y, slice, row);
        }
    }
    free_copy_storage(row);
    return 0;
}

// 1006CFC9. Filter 1 copies the shared area and fills the remaining output with zero pixels.
Result copy_without_scaling(DxgPixelCodec& to, DxgPixelCodec& from, Word filter) {
    if ((filter & 0xff) != 1) return conversion_failed;
    const Word shared_height = to.height < from.height ? to.height : from.height;
    const Word shared_depth = to.depth < from.depth ? to.depth : from.depth;
    const Word work_width = to.width > from.width ? to.width : from.width;
    auto* row = allocate_row(work_width);
    if (!row) return conversion_failed;
    auto* zero_row = allocate_row(to.width);
    if (!zero_row) {
        free_copy_storage(row);
        return conversion_failed;
    }
    std::memset(row, 0, work_width << 4);
    std::memset(zero_row, 0, to.width << 4);
    for (Word slice = 0; slice < shared_depth; ++slice) {
        for (Word y = 0; y < shared_height; ++y) {
            from.methods->read_row(&from, nullptr, y, slice, row);
            to.methods->write_row(&to, nullptr, y, slice, row);
        }
        for (Word y = shared_height; y < to.height; ++y)
            to.methods->write_row(&to, nullptr, y, slice, zero_row);
    }
    for (Word slice = shared_depth; slice < to.depth; ++slice)
        for (Word y = 0; y < to.height; ++y)
            to.methods->write_row(&to, nullptr, y, slice, zero_row);
    free_copy_storage(row);
    free_copy_storage(zero_row);
    return 0;
}

// 1006D1CB. Filter 2 uses unsigned 16.16 source coordinates.
Result copy_nearest(DxgPixelCodec& to, DxgPixelCodec& from, Word filter) {
    if ((filter & 0xff) != 2) return conversion_failed;
    auto* in = allocate_row(from.width);
    if (!in) return out_of_memory;
    auto* out = allocate_row(to.width);
    if (!out) {
        free_copy_storage(in);
        return out_of_memory;
    }
    const Word dx = (from.width << 16) / to.width;
    const Word dy = (from.height << 16) / to.height;
    const Word dz = (from.depth << 16) / to.depth;
    Word z_fixed = 0;
    for (Word z = 0; z < to.depth; ++z, z_fixed += dz) {
        Word last_y = ~0u;
        Word y_fixed = 0;
        for (Word y = 0; y < to.height; ++y, y_fixed += dy) {
            const Word source_y = y_fixed >> 16;
            if (last_y != source_y) {
                from.methods->read_row(&from, nullptr, source_y, z_fixed >> 16, in);
                last_y = source_y;
            }
            Word x_fixed = 0;
            for (Word x = 0; x < to.width; ++x, x_fixed += dx)
                std::memcpy(out + x, in + (x_fixed >> 16), sizeof(FloatPixel));
            to.methods->write_row(&to, nullptr, y, z, out);
        }
    }
    free_copy_storage(in);
    free_copy_storage(out);
    return 0;
}

bool box_axis(Word to, Word from) {
    return to == (from >> 1) || (to == 1 && from == 1);
}

void trim_box_source(DxgPixelCodec& from) {
    if (from.width > 1 && (from.width & 1)) {
        --from.width;
        from.row_bytes -= from.pixel_bytes;
    }
    if (from.height > 1) from.height &= ~1u;
}

bool packed_box_mmx() {
    static const bool enabled = [] {
        HKEY key;
        if (RegOpenKeyA(HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Direct3D", &key) == ERROR_SUCCESS) {
            DWORD type = 0, value = 0, size = sizeof(value);
            const auto status = RegQueryValueExA(key, "DisableMMX", nullptr, &type,
                                                 reinterpret_cast<BYTE*>(&value), &size);
            RegCloseKey(key);
            if (status == ERROR_SUCCESS && type == REG_DWORD && value) return false;
        }
        int registers[4];
        __cpuid(registers, 1);
        return (registers[3] & (1 << 23)) != 0;
    }();
    return enabled;
}

template<Word Mask, Word Bias>
Word average_packed_lanes(Word a, Word b, Word c, Word d) {
    return (((a & Mask) + (b & Mask) + (c & Mask) + (d & Mask) + Bias) >> 2) & Mask;
}

// 1006BDCB keeps all four bytes. 1006BF22 clears the high byte.
Word average_bgra_box(Word a, Word b, Word c, Word d) {
    return average_packed_lanes<0x00ff00ff, 0x00020002>(a, b, c, d) |
           (average_packed_lanes<0x00ff00ff, 0x00020002>(a >> 8, b >> 8, c >> 8, d >> 8) << 8);
}

template<class Pixel, class Average>
Word sample_packed_box(const std::byte* top, const std::byte* bottom, Word offset, Average average) {
    Pixel a, b, c, d;
    std::memcpy(&a, top + offset, sizeof(a));
    std::memcpy(&b, top + offset + sizeof(a), sizeof(b));
    std::memcpy(&c, bottom + offset, sizeof(c));
    std::memcpy(&d, bottom + offset + sizeof(c), sizeof(d));
    return average(a, b, c, d);
}

template<class Pixel, Word MaskA, Word BiasA, Word MaskB = 0, Word BiasB = 0>
Result packed_box(DxgPixelCodec& to, const DxgPixelCodec& from) {
    const bool mmx = sizeof(Pixel) == sizeof(Word) && packed_box_mmx();
    const bool wide = mmx && !(from.width & 3);
    const bool clear_high_byte = from.format == 0x16 && !mmx;
    const auto average = [&](Word a, Word b, Word c, Word d) {
        if constexpr (sizeof(Pixel) == sizeof(Word)) {
            const Word pixel = average_bgra_box(a, b, c, d);
            return clear_high_byte ? pixel & 0x00ffffff : pixel;
        } else {
            return average_packed_lanes<MaskA, BiasA>(a, b, c, d) |
                   average_packed_lanes<MaskB, BiasB>(a, b, c, d);
        }
    };
    // The MMX path uses signed address comparisons and reads two blocks before writing.
    const auto before = [wide](const std::byte* a, const std::byte* b) {
        const auto x = reinterpret_cast<std::uintptr_t>(a), y = reinterpret_cast<std::uintptr_t>(b);
        return wide ? static_cast<std::int32_t>(x) < static_cast<std::int32_t>(y) : x < y;
    };
    auto* out = to.bits;
    const auto* end = offset_bits(from.bits, from.height * from.pitch);
    for (auto* row = from.bits; before(row, end); row = offset_bits(row, 2 * from.pitch)) {
        const auto* bottom = offset_bits(row, from.pitch);
        const Word bytes = from.width * sizeof(Pixel);
        const auto* row_end = offset_bits(row, bytes);
        for (Word offset = 0; before(offset_bits(row, offset), row_end);) {
            if (wide) {
                const Word a = sample_packed_box<Pixel>(row, bottom, offset, average);
                const Word b = sample_packed_box<Pixel>(row, bottom, offset + 8, average);
                const Word pair[]{a, b};
                std::memcpy(out + (offset >> 1), pair, sizeof(pair));
                offset += 16;
            } else {
                const auto pixel = static_cast<Pixel>(sample_packed_box<Pixel>(row, bottom, offset, average));
                std::memcpy(out + (offset >> 1), &pixel, sizeof(pixel));
                offset += 2 * sizeof(Pixel);
            }
        }
        out = offset_bits(out, to.pitch);
    }
    return 0;
}

Result try_packed_box(DxgPixelCodec& to, const DxgPixelCodec& from, Word filter) {
    if ((filter & 0x80000) || to.format != from.format || from.width < 2 || from.height < 2)
        return conversion_failed;
    using Half = std::uint16_t;
    using Byte = std::uint8_t;
    switch (from.format) {
    case 0x15:
    case 0x16: return packed_box<Word, 0, 0>(to, from);
    case 0x17: return packed_box<Half, 0xf81f, 0x1002, 0x07e0, 0x40>(to, from);
    case 0x18: return packed_box<Half, 0x7c1f, 0x802, 0x03e0, 0x40>(to, from);
    case 0x19: return packed_box<Half, 0x7c1f, 0x802, 0x83e0, 0x10040>(to, from);
    case 0x1a: return packed_box<Half, 0x0f0f, 0x202, 0xf0f0, 0x2020>(to, from);
    case 0x1b: return packed_box<Byte, 0x1c, 0x8, 0xe3, 0x42>(to, from);
    case 0x1c:
    case 0x32: return packed_box<Byte, 0xff, 0x2>(to, from);
    case 0x1d: return packed_box<Half, 0xe3, 0x42, 0xff1c, 0x208>(to, from);
    case 0x1e: return packed_box<Half, 0x0f0f, 0x202, 0x00f0, 0x20>(to, from);
    case 0x33: return packed_box<Half, 0x00ff, 0x2, 0xff00, 0x200>(to, from);
    case 0x34: return packed_box<Byte, 0xf, 0x2, 0xf0, 0x20>(to, from);
    default: return conversion_failed;
    }
}

template<bool Volume>
Result filter_box_rows(DxgPixelCodec& to, DxgPixelCodec& from) {
    auto* out = allocate_row(to.width);
    if (!out) return out_of_memory;
    const bool single_row = from.height == 1;
    const Word row_count = (Volume ? 2u : 1u) * (single_row ? 1u : 2u);
    auto* rows = allocate_row(from.width * row_count);
    if (!rows) {
        free_copy_storage(out);
        return out_of_memory;
    }
    const Word width = from.width;
    const Word right = width == 1 ? 0 : 1;
    const auto scratch_row = [&](Word index) {
        return reinterpret_cast<FloatPixel*>(offset_bits(reinterpret_cast<std::byte*>(rows), (width * index) << 4));
    };
    auto* row1 = scratch_row(Volume || !single_row ? 1 : 0);
    auto* row2 = scratch_row(Volume && !single_row ? 2 : 0);
    auto* row3 = Volume && !single_row ? scratch_row(3) : row1;
    const auto read = [&](Word y, Word z, FloatPixel* row) {
        from.methods->read_row(&from, nullptr, y, z, row);
    };
    for (Word z = 0; z < (Volume ? to.depth : 1); ++z) {
        for (Word y = 0; y < to.height; ++y) {
            read(2 * y, 2 * z, rows);
            if constexpr (Volume) {
                if (row1 != rows) read(2 * y, 2 * z + 1, row1);
                if (row2 != rows) read(2 * y + 1, 2 * z, row2);
                if (row3 != row1 && row3 != row2) read(2 * y + 1, 2 * z + 1, row3);
            } else {
                if (row1 != rows) read(2 * y + 1, 0, row1);
            }
            if constexpr (Volume) write_box_row(out, to.width, right, rows, row1, row2, row3);
            else write_box_row(out, to.width, right, rows, row1);
            to.methods->write_row(&to, nullptr, y, z, out);
        }
    }
    free_copy_storage(rows);
    free_copy_storage(out);
    return 0;
}

LinearTap* make_linear_axis_1006dc84(Word from, Word to, bool wrap) {
    auto* taps = static_cast<LinearTap*>(allocate_copy_storage(to << 4));
    if (taps) fill_linear_axis(taps, from, to, wrap);
    return taps;
}

template<bool Volume>
struct LinearRows {
    FloatPixel* first[Volume ? 2 : 1];
    FloatPixel* second[Volume ? 2 : 1];
};

template<bool Volume>
void write_linear_rows(DxgPixelCodec& to, DxgPixelCodec& from, const LinearTap* x_axis,
                       const LinearTap* y_axis, const LinearTap* z_axis,
                       FloatPixel* out, FloatPixel* input) {
    const Word width = from.width;
    const auto scratch = [&](Word index) {
        return reinterpret_cast<FloatPixel*>(offset_bits(reinterpret_cast<std::byte*>(input), (width * index) << 4));
    };
    LinearRows<Volume> rows;
    rows.first[0] = input;
    rows.second[0] = scratch(1);
    if constexpr (Volume) {
        rows.first[1] = scratch(2);
        rows.second[1] = scratch(3);
    }
    for (Word slice = 0; slice < (Volume ? to.depth : 1); ++slice) {
        const auto* z = Volume ? z_axis + slice : nullptr;
        Word first_y = ~0u, second_y = ~0u;
        const auto read = [&](Word row, FloatPixel* const* pixels) {
            from.methods->read_row(&from, nullptr, row, Volume ? z->first : 0, pixels[0]);
            if constexpr (Volume) from.methods->read_row(&from, nullptr, row, z->second, pixels[1]);
        };
        for (Word row = 0; row < to.height; ++row) {
            const auto& y = y_axis[row];
            if (y.first != first_y) {
                first_y = y.first;
                if (first_y == second_y) {
                    // Move the cached second row into the first slot. The old
                    // first slot does not count as a cache hit for the second tap.
                    for (unsigned i = 0; i < (Volume ? 2u : 1u); ++i) {
                        auto* previous = rows.first[i];
                        rows.first[i] = rows.second[i];
                        rows.second[i] = previous;
                    }
                    second_y = ~0u;
                } else {
                    read(first_y, rows.first);
                }
            }
            if (y.second != second_y) {
                second_y = y.second;
                read(second_y, rows.second);
            }
            if constexpr (Volume) {
                write_linear_row(out, to.width, x_axis, y, *z,
                                 rows.first[0], rows.second[0], rows.first[1], rows.second[1]);
            } else {
                write_linear_row(out, to.width, x_axis, y, rows.first[0], rows.second[0]);
            }
            to.methods->write_row(&to, nullptr, row, slice, out);
        }
    }
}

template<bool Volume>
Result filter_linear_rows(DxgPixelCodec& to, DxgPixelCodec& from, Word filter) {
    auto* x = make_linear_axis_1006dc84(from.width, to.width, !(filter & 0x10000));
    auto* y = make_linear_axis_1006dc84(from.height, to.height, !(filter & 0x20000));
    LinearTap* z = nullptr;
    if constexpr (Volume) z = make_linear_axis_1006dc84(from.depth, to.depth, !(filter & 0x40000));
    FloatPixel* out = nullptr;
    FloatPixel* input = nullptr;
    if (x && y && (!Volume || z)) {
        out = allocate_row(to.width);
        if (out) input = allocate_row(from.width * (Volume ? 4 : 2));
        if (input) write_linear_rows<Volume>(to, from, x, y, z, out, input);
    }
    const Result result = input ? 0 : out_of_memory;
    free_copy_storage(x);
    free_copy_storage(y);
    if constexpr (Volume) free_copy_storage(z);
    free_copy_storage(out);
    free_copy_storage(input);
    return result;
}

// 1006B4AA / 1006B77D. The slot-array header holds its element count.
struct AreaStorage {
    AreaAxis* x{};
    AreaAxis* y{};
    AreaAxis* z{};
    Word* target_block{};
    FloatPixel* input{};
    AreaTarget* free_target{};

    AreaTarget* targets() const { return reinterpret_cast<AreaTarget*>(target_block + 1); }

    bool allocate_targets(Word count) {
        target_block = static_cast<Word*>(allocate_copy_storage(count * sizeof(AreaTarget) + sizeof(Word)));
        if (!target_block) return false;
        *target_block = count;
        auto* slots = targets();
        for (int i = 0; i < static_cast<int>(count); ++i) ::new (slots + i) AreaTarget{};
        return true;
    }

    template<bool Volume>
    bool prepare(const AreaSpan& span, const DxgPixelCodec& to) {
        const auto pixels = [&] { return to.width * (Volume ? to.height : 1u); };
        for (const auto& tap : span) {
            auto& target = targets()[tap.index];
            if (target.pixels) continue;
            if (free_target) {
                // Move ownership to this slot; the old slot remains in the array.
                target.pixels = free_target->pixels;
                free_target->pixels = nullptr;
                free_target = free_target->next_free;
            } else {
                target.pixels = allocate_row(pixels());
                if (!target.pixels) return false;
            }
            std::memset(target.pixels, 0, pixels() << 4);
        }
        return true;
    }

    void recycle(AreaTarget& target) {
        target.next_free = free_target;
        free_target = &target;
    }

    ~AreaStorage() {
        if (target_block) {
            for (Word i = *target_block - 1; static_cast<int>(i) >= 0; --i)
                free_copy_storage(targets()[i].pixels);
            free_copy_storage(target_block);
        }
        free_copy_storage(z);
        free_copy_storage(y);
        free_copy_storage(x);
        free_copy_storage(input);
    }
};
static_assert(sizeof(AreaTarget) == 12);

template<bool Volume>
Result filter_area_rows(DxgPixelCodec& to, DxgPixelCodec& from, Word filter) {
    AreaStorage work;
    work.x = make_area_axis(from.width, to.width, !(filter & 0x10000), allocate_copy_storage);
    if (!work.x) return conversion_failed;
    work.y = make_area_axis(from.height, to.height, !(filter & 0x20000), allocate_copy_storage);
    if (!work.y) return conversion_failed;
    if constexpr (Volume) {
        work.z = make_area_axis(from.depth, to.depth, !(filter & 0x40000), allocate_copy_storage);
        if (!work.z) return conversion_failed;
    }
    if (!work.allocate_targets(Volume ? to.depth : to.height)) return out_of_memory;
    work.input = allocate_row(from.width);
    if (!work.input) return out_of_memory;

    auto* targets = work.targets();
    const auto& outer_axis = Volume ? *work.z : *work.y;
    for (auto* span = outer_axis.first(); span < outer_axis.end(); span = span->next())
        for (const auto& tap : *span) ++targets[tap.index].remaining;

    Word source_outer = 0;
    for (auto* span = outer_axis.first(); span < outer_axis.end(); span = span->next(), ++source_outer) {
        if (!work.prepare<Volume>(*span, to)) return out_of_memory;
        if constexpr (Volume) {
            Word y = 0;
            for (auto* row = work.y->first(); row < work.y->end(); row = row->next(), ++y) {
                from.methods->read_row(&from, nullptr, y, source_outer, work.input);
                add_area_row(targets, work.input, *work.x, *row, *span, to.width);
            }
        } else {
            from.methods->read_row(&from, nullptr, source_outer, 0, work.input);
            add_area_row(targets, work.input, *work.x, *span);
        }
        for (const auto& tap : *span) {
            auto& target = targets[tap.index];
            if (--target.remaining) continue;
            if constexpr (Volume) {
                for (Word y = 0; y < to.height; ++y) {
                    auto* row = offset_bits(reinterpret_cast<std::byte*>(target.pixels), (y * to.width) << 4);
                    to.methods->write_row(&to, nullptr, y, tap.index, reinterpret_cast<FloatPixel*>(row));
                }
            } else {
                to.methods->write_row(&to, nullptr, tap.index, 0, target.pixels);
            }
            work.recycle(target);
        }
    }
    return 0;
}

struct DitherPattern { float values[32]; };
alignas(8) constexpr auto no_dither_100adbb8 = [] {
    DitherPattern table{};
    for (float& value : table.values) value = 0.5f;
    return table;
}();
alignas(8) constexpr DitherPattern dither_100adc38{{
    31/32.f, 15/32.f, 27/32.f, 11/32.f, 31/32.f, 15/32.f, 27/32.f, 11/32.f,
     7/32.f, 23/32.f,  3/32.f, 19/32.f,  7/32.f, 23/32.f,  3/32.f, 19/32.f,
    25/32.f,  9/32.f, 29/32.f, 13/32.f, 25/32.f,  9/32.f, 29/32.f, 13/32.f,
     1/32.f, 17/32.f,  5/32.f, 21/32.f,  1/32.f, 17/32.f,  5/32.f, 21/32.f
}};

float normalize_byte_1009523c(Word channel) {
    static constexpr float scale = 0x1.010102p-8f;
    float normalized;
    __asm {
        fild channel
        fmul scale
        fstp normalized
    }
    return normalized;
}

float adapt_channel(float sample, bool from_unsigned) {
    static constexpr float two = 2.0f, one = 1.0f, half = 0.5f;
    float result;
    if (from_unsigned) {
        __asm {
            fld sample
            fmul two
            fsub one
            fstp result
        }
    } else {
        __asm {
            fld sample
            fadd one
            fmul half
            fstp result
        }
    }
    return result;
}

// 1006F1FE. Kind 2 has signed RGB and unsigned alpha; kind 3 is all signed.
FloatPixel* adapt_row_1006f1fe(DxgPixelCodec& codec, const FloatPixel* row) {
    auto* out = codec.adapted_row;
    const Word from = codec.input_channel_kind, to = codec.channel_kind;
    if (from < 1 || from > 3 || to < 1 || to > 3 || from == to) return out;
    for (Word x = 0; x < codec.width; ++x) {
        const auto& in = row[x];
        if (from == 1 || to == 1) {
            out[x].red = adapt_channel(in.red, from == 1);
            out[x].green = adapt_channel(in.green, from == 1);
            out[x].blue = adapt_channel(in.blue, from == 1);
        } else {
            out[x].red = in.red;
            out[x].green = in.green;
            out[x].blue = in.blue;
        }
        out[x].alpha = from == 3 || to == 3 ? adapt_channel(in.alpha, to == 3) : in.alpha;
    }
    return out;
}

// 1006FC95. Round-trip the key through the codec on one temporary pixel.
void __fastcall prepare_key_1006fc95(DxgPixelCodec* codec, void*) {
    const Word width = codec->width, row_bytes = codec->row_bytes, key = codec->color_key;
    const auto* dither = codec->dither_table;
    auto* bits = codec->bits;
    std::byte scratch[8];
    codec->row_bytes = codec->pixel_bytes;
    codec->width = 1;
    codec->bits = scratch;
    codec->dither_table = no_dither_100adbb8.values;
    codec->color_key = 0;
    auto* channels = &codec->key_channels;
    if (codec->channel_kind != 1) {
        const Word kind = codec->input_channel_kind;
        auto* adapted = codec->adapted_row;
        codec->input_channel_kind = 1;
        codec->adapted_row = channels;
        adapt_row_1006f1fe(*codec, channels);
        codec->input_channel_kind = kind;
        codec->adapted_row = adapted;
    }
    codec->methods->write_row(codec, nullptr, 0, 0, channels);
    codec->methods->read_row(codec, nullptr, 0, 0, channels);
    codec->width = width;
    codec->row_bytes = row_bytes;
    codec->bits = bits;
    codec->dither_table = dither;
    codec->color_key = key;
}

void __fastcall empty_row_1006f1fb(DxgPixelCodec*, void*, Word, Word, FloatPixel*) {}
DxgPixelCodec* __fastcall delete_codec_1006fbfe(DxgPixelCodec*, void*, Word);
constexpr PixelCodecMethods base_methods_1009cec8{
    delete_codec_1006fbfe, empty_row_1006f1fb, empty_row_1006f1fb, prepare_key_1006fc95
};

// 10073711 also reaches this base destructor through 1007335A.
DxgPixelCodec* __fastcall delete_codec_1006fbfe(DxgPixelCodec* codec, void*, Word flags) {
    auto* row = codec->adapted_row;
    codec->methods = &base_methods_1009cec8;
    free_copy_storage(row);
    if (flags & 1) free_copy_storage(codec);
    return codec;
}

// 1006FD61. All four channels must match. Unordered values never match.
void clear_matching_key(const DxgPixelCodec& codec, FloatPixel* out, Word count) {
    const auto& key = codec.key_channels;
    for (Word x = 0; x < count; ++x, ++out)
        if (out->red == key.red && out->green == key.green &&
            out->blue == key.blue && out->alpha == key.alpha)
            *out = {};
}

// 10071B60, 10071BEC, 10071C92: BGR24, BGRA32, BGRX32.
template<Word Bytes, bool HasAlpha>
void __fastcall read_rgb(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    const auto* in = reinterpret_cast<const unsigned char*>(
        offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch));
    const Word bytes = Bytes == 3 ? codec->row_bytes : codec->width << 2;
    const auto end = reinterpret_cast<std::uintptr_t>(in) + bytes;
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += Bytes, ++out)
        *out = {normalize_byte_1009523c(in[2]), normalize_byte_1009523c(in[1]),
                normalize_byte_1009523c(in[0]), HasAlpha ? normalize_byte_1009523c(in[3]) : 1.0f};
    if (codec->color_key) clear_matching_key(*codec, out - codec->width, codec->width);
}

// The writers store the scaled value as float before the i386 integer store.
Word quantize_rgb(float channel, float bias) {
    static constexpr float scale = 255.0f;
    float scaled;
    Word sample;
    __asm {
        fld channel
        fmul scale
        fadd bias
        fstp scaled
        fld scaled
        fistp sample
    }
    return sample;
}

std::uint16_t codec_control_word_100c70d8;

// 1006F98F saves the previous control word in a slot shared by the packed writers.
void begin_codec_truncation_1006f98f() {
    std::uint16_t previous;
    __asm fnstcw previous
    const auto truncation = static_cast<std::uint16_t>(previous | 0x0c00);
    __asm fldcw truncation
    codec_control_word_100c70d8 = previous;
}

// 1006FDD1, 1006FEBD, 1006FFE0. Round toward zero in the x87 unit.
template<Word Bytes, bool HasAlpha>
void __fastcall write_rgb(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
    begin_codec_truncation_1006f98f();
    for (Word x = 0; x < codec->width; ++x, dst += Bytes) {
        const float bias = table[x & 3];
        const auto& pixel = in[x];
        if constexpr (Bytes == 3) {
            dst[0] = static_cast<std::byte>(quantize_rgb(pixel.blue, bias));
            dst[1] = static_cast<std::byte>(quantize_rgb(pixel.green, bias));
            dst[2] = static_cast<std::byte>(quantize_rgb(pixel.red, bias));
        } else {
            Word packed = quantize_rgb(pixel.red, bias);
            const Word green = quantize_rgb(pixel.green, bias);
            const Word blue = quantize_rgb(pixel.blue, bias);
            if constexpr (HasAlpha) packed |= quantize_rgb(pixel.alpha, bias) << 8;
            // Native word stores do not mask individual channel results.
            packed = (((packed << 8) | green) << 8) | blue;
            std::memcpy(dst, &packed, sizeof(packed));
        }
    }
    __asm fldcw codec_control_word_100c70d8
}

template<Word Bytes, bool HasAlpha>
constexpr PixelCodecMethods rgb_methods{
    delete_codec_1006fbfe, read_rgb<Bytes, HasAlpha>, write_rgb<Bytes, HasAlpha>, prepare_key_1006fc95
};

template<Word Bits>
constexpr Word packed_mask = (1u << Bits) - 1;

template<class Storage>
Storage load_packed_value(const void* in) {
    Storage value;
    std::memcpy(&value, in, sizeof(value));
    return value;
}

void clear_packed_row_key(const DxgPixelCodec& codec, FloatPixel* out_end) {
    if (!codec.color_key) return;
    const Word key_bytes = codec.width << 4;
    const auto key_end = reinterpret_cast<std::uintptr_t>(out_end);
    if (key_end >= key_bytes)
        clear_matching_key(codec, reinterpret_cast<FloatPixel*>(key_end - key_bytes), key_bytes >> 4);
}

template<Word Bits, Word Shift>
Word read_packed_channel(const unsigned char* in) {
    if constexpr ((Shift & 7) + Bits <= 8) {
        return (in[Shift >> 3] >> (Shift & 7)) & packed_mask<Bits>;
    } else {
        std::uint16_t word;
        std::memcpy(&word, in, sizeof(word));
        return (word >> Shift) & packed_mask<Bits>;
    }
}

template<Word Bits, bool Signed = false>
void store_packed_channel(float* output, int sample) {
    if constexpr (Bits == 1) {
        __asm {
            mov eax, output
            fild sample
            fstp dword ptr [eax]
        }
    } else {
        static constexpr float scale = 1.0f / (Signed ? (1u << (Bits - 1)) : packed_mask<Bits>);
        __asm {
            mov eax, output
            fild sample
            fmul scale
            fstp dword ptr [eax]
        }
    }
}

// 10071D2E..10071FD4, 1007213C..100723A1. Read R, G, B, then A.
template<Word Red, Word Green, Word Blue, Word Alpha>
void __fastcall read_packed(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    constexpr Word bytes = (Red + Green + Blue + Alpha + 7) >> 3;
    const auto* in = reinterpret_cast<const unsigned char*>(
        offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch));
    const auto end = reinterpret_cast<std::uintptr_t>(in) + codec->width * bytes;
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += bytes, ++out) {
        if constexpr (Red != 0) {
            store_packed_channel<Red>(&out->red, read_packed_channel<Red, Green + Blue>(in));
            store_packed_channel<Green>(&out->green, read_packed_channel<Green, Blue>(in));
            store_packed_channel<Blue>(&out->blue, read_packed_channel<Blue, 0>(in));
        } else {
            out->red = 0.0f;
            out->green = 0.0f;
            out->blue = 0.0f;
        }
        if constexpr (Alpha != 0)
            store_packed_channel<Alpha>(&out->alpha, read_packed_channel<Alpha, Red + Green + Blue>(in));
        else
            out->alpha = 1.0f;
    }
    clear_packed_row_key(*codec, out);
}

// 10071FD4. The red field starts at bit zero.
void __fastcall read_packed_10071fd4(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    const auto* in = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto end = reinterpret_cast<std::uintptr_t>(in) + (codec->width << 2);
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += 4, ++out) {
        store_packed_channel<10>(&out->red, load_packed_value<Word>(in) & packed_mask<10>);
        store_packed_channel<10>(&out->green, (load_packed_value<Word>(in) >> 10) & packed_mask<10>);
        store_packed_channel<10>(&out->blue, (load_packed_value<Word>(in) >> 20) & packed_mask<10>);
        store_packed_channel<2>(&out->alpha, load_packed_value<Word>(in) >> 30);
    }
    clear_packed_row_key(*codec, out);
}

template<Word Bits, Word Shift, bool Signed>
void read_vector_channel(float* out, Word packed) {
    const Word field = (packed >> Shift) & packed_mask<Bits>;
    if constexpr (Signed) {
        constexpr Word sign = 1u << (Bits - 1);
        const int sample = static_cast<int>(field ^ sign) - static_cast<int>(sign);
        store_packed_channel<Bits, true>(out, sample);
    } else {
        store_packed_channel<Bits>(out, field);
    }
}

// 1007260C..10072A77. Vector fields start at the low end in U, V, W, alpha order.
template<class Storage, Word U, Word V, Word W, Word Alpha, bool SignedAlpha>
void __fastcall read_vector(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    constexpr Word bytes = sizeof(Storage);
    const auto* in = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto end = reinterpret_cast<std::uintptr_t>(in) + codec->width * bytes;
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += bytes, ++out) {
        Word packed;
        if constexpr (U + V + W + Alpha == 24) {
            // X8L8V8U8 advances four bytes but does not read X.
            packed = load_packed_value<std::uint16_t>(in) |
                     (std::to_integer<Word>(in[2]) << 16);
        } else {
            packed = load_packed_value<Storage>(in);
        }
        read_vector_channel<U, 0, true>(&out->red, packed);
        read_vector_channel<V, U, true>(&out->green, packed);
        if constexpr (W)
            read_vector_channel<W, U + V, true>(&out->blue, packed);
        else
            out->blue = 0.0f;
        if constexpr (Alpha)
            read_vector_channel<Alpha, U + V + W, SignedAlpha>(&out->alpha, packed);
        else
            out->alpha = 1.0f;
    }
    clear_packed_row_key(*codec, out);
}

template<Word Bits>
void store_luminance_channels(FloatPixel* output, Word sample) {
    static constexpr float scale = 1.0f / packed_mask<Bits>;
    __asm {
        mov eax, output
        fild sample
        fmul scale
        fst dword ptr [eax + 8]
        fst dword ptr [eax + 4]
        fstp dword ptr [eax]
    }
}

// 1007248C, 100724FA, 10072583, 10072A77.
template<Word Luminance, Word Alpha>
void __fastcall read_luminance(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    constexpr Word bytes = (Luminance + Alpha) >> 3;
    const auto* in = reinterpret_cast<const unsigned char*>(
        offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch));
    const auto end = reinterpret_cast<std::uintptr_t>(in) + codec->width * bytes;
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += bytes, ++out) {
        store_luminance_channels<Luminance>(out, read_packed_channel<Luminance, 0>(in));
        if constexpr (Alpha)
            store_packed_channel<Alpha>(&out->alpha, read_packed_channel<Alpha, Luminance>(in));
        else
            out->alpha = 1.0f;
    }
    clear_packed_row_key(*codec, out);
}

// 100723A1 and 10072428. A8P8 replaces the palette alpha with its high byte.
template<bool SeparateAlpha>
void __fastcall read_palette(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    constexpr Word bytes = SeparateAlpha ? 2 : 1;
    const auto* in = reinterpret_cast<const unsigned char*>(
        offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch));
    const auto end = reinterpret_cast<std::uintptr_t>(in) + codec->width * bytes;
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += bytes, ++out) {
        *out = codec->palette[in[0]];
        if constexpr (SeparateAlpha) store_packed_channel<8>(&out->alpha, in[1]);
    }
    clear_packed_row_key(*codec, out);
}

// 100720AA and 10072AE7. Both have two unsigned 16-bit fields per pixel.
template<bool LuminanceAlpha>
void __fastcall read_word_pair(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* output) {
    const auto* in = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto end = reinterpret_cast<std::uintptr_t>(in) + (codec->width << 2);
    for (; reinterpret_cast<std::uintptr_t>(in) < end; in += 4, ++output) {
        const Word low_word = load_packed_value<Word>(in) & packed_mask<16>;
        if constexpr (LuminanceAlpha) {
            store_luminance_channels<16>(output, low_word);
            store_packed_channel<16>(&output->alpha, load_packed_value<std::uint16_t>(in + 2));
        } else {
            store_packed_channel<16>(&output->red, low_word);
            store_packed_channel<16>(&output->green, load_packed_value<std::uint16_t>(in + 2));
            output->blue = 1.0f;
            output->alpha = 1.0f;
        }
    }
    clear_packed_row_key(*codec, output);
}

// The first lane loads the bias before the channel. A1 adds without multiplying.
template<Word Bits, bool First = false, Word Scale = packed_mask<Bits>>
Word quantize_packed(const float* channel, const float* bias, float* saved_bias = nullptr) {
    static constexpr float scale = static_cast<float>(Scale);
    float scaled;
    Word sample;
    if constexpr (First && Bits == 8 && Scale == 255) {
        // A8 uses a popping add instead of saving the bias.
        __asm {
            mov eax, bias
            fld dword ptr [eax]
            mov eax, channel
            fld dword ptr [eax]
            fmul scale
            faddp st(1), st(0)
            fstp scaled
        }
    } else if constexpr (First) {
        __asm {
            mov eax, bias
            fld dword ptr [eax]
            mov eax, saved_bias
            fst dword ptr [eax]
            mov eax, channel
            fld dword ptr [eax]
            fmul scale
            fadd st(0), st(1)
            fstp scaled
            fstp st(0)
        }
    } else if constexpr (Bits == 1) {
        __asm {
            mov eax, bias
            fld dword ptr [eax]
            mov eax, channel
            fadd dword ptr [eax]
            fstp scaled
        }
    } else if constexpr (Scale == 2) {
        // A2W10V10U10 doubles alpha instead of multiplying by the field mask.
        __asm {
            mov eax, channel
            fld dword ptr [eax]
            fadd st(0), st(0)
            mov eax, bias
            fadd dword ptr [eax]
            fstp scaled
        }
    } else {
        __asm {
            mov eax, channel
            fld dword ptr [eax]
            fmul scale
            mov eax, bias
            fadd dword ptr [eax]
            fstp scaled
        }
    }
    __asm {
        fld scaled
        fistp sample
    }
    return sample;
}

// 100700E1..10070A11. The final store does not mask individual channels.
template<Word Red, Word Green, Word Blue, Word Alpha, bool RedLow = false>
void __fastcall write_packed(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    constexpr Word bytes = (Red + Green + Blue + Alpha + 7) >> 3;
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
    begin_codec_truncation_1006f98f();
    for (Word x = 0; x < codec->width; ++x, dst += bytes) {
        const float* bias = table + (x & 3);
        const auto& pixel = in[x];
        Word packed;
        if constexpr (Red == 0) {
            packed = quantize_packed<Alpha, true>(&pixel.alpha, bias);
        } else {
            float saved_bias;
            const Word red = quantize_packed<Red, true>(&pixel.red, bias, &saved_bias);
            const Word green = quantize_packed<Green>(&pixel.green, &saved_bias);
            const Word blue = quantize_packed<Blue>(&pixel.blue, &saved_bias);
            if constexpr (RedLow)
                packed = red | (green << Red) | (blue << (Red + Green));
            else
                packed = (red << (Green + Blue)) | (green << Blue) | blue;
            if constexpr (Alpha != 0)
                packed |= quantize_packed<Alpha>(&pixel.alpha, &saved_bias) << (Red + Green + Blue);
        }
        if constexpr (bytes == 1) {
            *dst = static_cast<std::byte>(static_cast<unsigned char>(packed));
        } else if constexpr (bytes == 2) {
            const auto word = static_cast<std::uint16_t>(packed);
            std::memcpy(dst, &word, sizeof(word));
        } else {
            std::memcpy(dst, &packed, sizeof(packed));
        }
    }
    __asm fldcw codec_control_word_100c70d8
}

// 10070F64..10071699. Signed fields use a power-of-two scale, then wrap at field width.
template<class Storage, Word U, Word V, Word W, Word Alpha, bool SignedAlpha>
void __fastcall write_vector(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
    begin_codec_truncation_1006f98f();
    for (Word x = 0; x < codec->width; ++x, dst += sizeof(Storage)) {
        const auto& pixel = in[x];
        float bias;
        const Word u = quantize_packed<U, true, (1u << (U - 1))>(&pixel.red, table + (x & 3), &bias);
        const Word v = quantize_packed<V, false, (1u << (V - 1))>(&pixel.green, &bias);
        Word packed = (u & packed_mask<U>) | ((v & packed_mask<V>) << U);
        if constexpr (W) {
            const Word w = quantize_packed<W, false, (1u << (W - 1))>(&pixel.blue, &bias);
            packed |= (w & packed_mask<W>) << (U + V);
        }
        if constexpr (Alpha) {
            constexpr Word scale = Alpha == 2 ? 2 :
                                   (SignedAlpha ? (1u << (Alpha - 1)) : packed_mask<Alpha>);
            const Word alpha = quantize_packed<Alpha, false, scale>(&pixel.alpha, &bias);
            packed |= (alpha & packed_mask<Alpha>) << (U + V + W);
        }
        const auto stored = static_cast<Storage>(packed);
        std::memcpy(dst, &stored, sizeof(stored));
    }
    __asm fldcw codec_control_word_100c70d8
}

// Add blue and green first, then red, without a float store between them.
template<Word Bits, bool HasAlpha>
Word quantize_luminance(const FloatPixel* pixel, const float* bias, float* saved_bias = nullptr) {
    static constexpr float blue_weight = 0x1.275254p-4f;
    static constexpr float green_weight = 0x1.6e48e8p-1f;
    static constexpr float red_weight = 0x1.b33334p-3f;
    static constexpr float scale = static_cast<float>(packed_mask<Bits>);
    float scaled;
    Word sample;
    if constexpr (HasAlpha) {
        __asm {
            mov eax, bias
            fld dword ptr [eax]
            mov eax, saved_bias
            fst dword ptr [eax]
        }
    }
    __asm {
        mov eax, pixel
        fld dword ptr [eax + 8]
        fmul blue_weight
        fld dword ptr [eax + 4]
        fmul green_weight
        faddp st(1), st(0)
        fld dword ptr [eax]
        fmul red_weight
        faddp st(1), st(0)
        fmul scale
    }
    if constexpr (HasAlpha) {
        __asm {
            fadd st(0), st(1)
            fstp scaled
            fstp st(0)
        }
    } else {
        __asm {
            mov eax, bias
            fld dword ptr [eax]
            faddp st(1), st(0)
            fstp scaled
        }
    }
    __asm {
        fld scaled
        fistp sample
    }
    return sample;
}

// 10070CBE, 10070D83, 10070E79, 10071760. Do not mask the low field.
template<Word Luminance, Word Alpha>
void __fastcall write_luminance(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    constexpr Word bytes = (Luminance + Alpha) >> 3;
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
    begin_codec_truncation_1006f98f();
    for (Word x = 0; x < codec->width; ++x, dst += bytes) {
        const auto* bias = table + (x & 3);
        Word packed;
        if constexpr (Alpha) {
            float saved_bias;
            packed = quantize_luminance<Luminance, true>(in + x, bias, &saved_bias);
            packed |= quantize_packed<Alpha>(&in[x].alpha, &saved_bias) << Luminance;
        } else {
            packed = quantize_luminance<Luminance, false>(in + x, bias);
        }
        if constexpr (bytes == 1) {
            *dst = static_cast<std::byte>(packed);
        } else {
            const auto word = static_cast<std::uint16_t>(packed);
            std::memcpy(dst, &word, sizeof(word));
        }
    }
    __asm fldcw codec_control_word_100c70d8
}

template<bool SeparateAlpha>
Word inverse_palette_index(const FloatPixel* palette, const FloatPixel* pixel) {
    static constexpr float distance_limit = 0x1.fffffep127f;
    Word result;
    // Keep each distance in x87 until the comparison.
    if constexpr (SeparateAlpha) {
        // A8P8 never lowers its limit. The last RGB result below it wins.
        __asm {
            mov edx, pixel
            mov ecx, palette
            xor ebx, ebx
            xor esi, esi
        rgb_candidate:
            fld dword ptr [edx]
            fsub dword ptr [ecx]
            fld dword ptr [edx + 4]
            fsub dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
            fmul st(0), st(0)
            fxch st(1)
            fmul st(0), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fmul st(0), st(0)
            faddp st(1), st(0)
            fcomp distance_limit
            fnstsw ax
            test ah, 5
            jp next_rgb
            mov esi, ebx
        next_rgb:
            add ecx, 16
            inc ebx
            cmp ebx, 256
            jb rgb_candidate
            mov result, esi
        }
    } else {
        // P8 stores the new best as float only after a strict RGBA comparison.
        float best_distance = distance_limit;
        __asm {
            mov edx, pixel
            mov ecx, palette
            xor ebx, ebx
            xor esi, esi
        rgba_candidate:
            fld dword ptr [edx]
            fsub dword ptr [ecx]
            fld dword ptr [edx + 4]
            fsub dword ptr [ecx + 4]
            fld dword ptr [edx + 8]
            fsub dword ptr [ecx + 8]
            fld dword ptr [edx + 12]
            fsub dword ptr [ecx + 12]
            fmul st(0), st(0)
            fxch st(1)
            fmul st(0), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fmul st(0), st(0)
            faddp st(1), st(0)
            fxch st(1)
            fmul st(0), st(0)
            faddp st(1), st(0)
            fcom best_distance
            fnstsw ax
            test ah, 5
            jp not_closer
            mov esi, ebx
            fstp best_distance
            jmp next_rgba
        not_closer:
            fstp st(0)
        next_rgba:
            add ecx, 16
            inc ebx
            cmp ebx, 256
            jb rgba_candidate
            mov result, esi
        }
    }
    return result;
}

// 10070AE1 and 10070BF9. P8 neither uses dither nor changes the x87 control word.
template<bool SeparateAlpha>
void __fastcall write_palette(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    if constexpr (SeparateAlpha) {
        const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
        begin_codec_truncation_1006f98f();
        for (Word x = 0; x < codec->width; ++x, dst += 2) {
            const Word index = inverse_palette_index<true>(codec->palette, in + x);
            const Word alpha = quantize_packed<8>(&in[x].alpha, table + (x & 3));
            const auto word = static_cast<std::uint16_t>(index | (alpha << 8));
            std::memcpy(dst, &word, sizeof(word));
        }
        __asm fldcw codec_control_word_100c70d8
    } else {
        for (Word x = 0; x < codec->width; ++x, ++dst)
            *dst = static_cast<std::byte>(inverse_palette_index<false>(codec->palette, in + x));
    }
}

// 10070A11 and 10071827. Results can spill into the neighboring field.
template<bool LuminanceAlpha>
void __fastcall write_word_pair(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
    begin_codec_truncation_1006f98f();
    for (Word x = 0; x < codec->width; ++x, dst += 4) {
        const float* bias = table + (x & 3);
        const auto& pixel = in[x];
        float saved_bias;
        Word low;
        if constexpr (LuminanceAlpha)
            low = quantize_luminance<16, true>(&pixel, bias, &saved_bias);
        else
            low = quantize_packed<16, true>(&pixel.red, bias, &saved_bias);
        const Word high = quantize_packed<16>(LuminanceAlpha ? &pixel.alpha : &pixel.green, &saved_bias);
        const Word packed = low | (high << 16);
        std::memcpy(dst, &packed, sizeof(packed));
    }
    __asm fldcw codec_control_word_100c70d8
}

// 10073711 calls 1007335A, which jumps to the common destructor.
DxgPixelCodec* __fastcall delete_packed_10073711(DxgPixelCodec* codec, void*, Word flags) {
    return delete_codec_1006fbfe(codec, nullptr, flags);
}

template<Word Red, Word Green, Word Blue, Word Alpha>
constexpr PixelCodecMethods packed_methods{
    delete_packed_10073711, read_packed<Red, Green, Blue, Alpha>,
    write_packed<Red, Green, Blue, Alpha>, prepare_key_1006fc95
};

constexpr PixelCodecMethods packed_methods_1009d034{
    delete_packed_10073711, read_packed_10071fd4, write_packed<10, 10, 10, 2, true>, prepare_key_1006fc95
};

template<bool LuminanceAlpha>
constexpr PixelCodecMethods word_pair_methods{
    delete_packed_10073711, read_word_pair<LuminanceAlpha>, write_word_pair<LuminanceAlpha>,
    prepare_key_1006fc95
};

template<Word Luminance, Word Alpha>
constexpr PixelCodecMethods luminance_methods{
    delete_packed_10073711, read_luminance<Luminance, Alpha>, write_luminance<Luminance, Alpha>,
    prepare_key_1006fc95
};

template<bool SeparateAlpha>
constexpr PixelCodecMethods palette_methods{
    delete_packed_10073711, read_palette<SeparateAlpha>, write_palette<SeparateAlpha>, prepare_key_1006fc95
};

template<class Storage, Word U, Word V, Word W = 0, Word Alpha = 0, bool SignedAlpha = false>
constexpr PixelCodecMethods vector_methods{
    delete_packed_10073711, read_vector<Storage, U, V, W, Alpha, SignedAlpha>,
    write_vector<Storage, U, V, W, Alpha, SignedAlpha>, prepare_key_1006fc95
};

// 1009D114 shares the L16 reader. Its separate writer differs only in two call displacements.
constexpr PixelCodecMethods depth16_methods_1009d114{
    delete_packed_10073711, read_luminance<16, 0>, write_luminance<16, 0>, prepare_key_1006fc95
};

// 10072B75 and 10072C01. The unsigned words are stored B, G, R, then A if present.
template<bool HasAlpha>
void __fastcall read_high_color(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* out) {
    constexpr Word bytes = HasAlpha ? 8 : 6;
    const auto* src = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto end = reinterpret_cast<std::uintptr_t>(src) + (HasAlpha ? codec->width << 3 : codec->row_bytes);
    for (; reinterpret_cast<std::uintptr_t>(src) < end; src += bytes, ++out) {
        store_packed_channel<16>(&out->red, load_packed_value<std::uint16_t>(src + 4));
        store_packed_channel<16>(&out->green, load_packed_value<std::uint16_t>(src + 2));
        store_packed_channel<16>(&out->blue, load_packed_value<std::uint16_t>(src));
        if constexpr (HasAlpha)
            store_packed_channel<16>(&out->alpha, load_packed_value<std::uint16_t>(src + 6));
        else
            out->alpha = 1.0f;
    }
    clear_packed_row_key(*codec, out);
}

// 10071915 and 10071A04. Only the 48-bit writer stores each word separately.
template<bool HasAlpha>
void __fastcall write_high_color(DxgPixelCodec* codec, void*, Word y, Word z, FloatPixel* in) {
    constexpr Word bytes = HasAlpha ? 8 : 6;
    if (codec->input_channel_kind) in = adapt_row_1006f1fe(*codec, in);
    auto* dst = offset_bits(codec->bits, y * codec->pitch + z * codec->slice_pitch);
    const auto* table = static_cast<const float*>(codec->dither_table) + (y & 3) * 8 + (z & 3);
    begin_codec_truncation_1006f98f();
    for (Word x = 0; x < codec->width; ++x, dst += bytes) {
        const auto& pixel = in[x];
        const float* bias = table + (x & 3);
        float saved_bias;
        if constexpr (HasAlpha) {
            const auto as_lane = [](Word sample) {
                return static_cast<std::uint64_t>(static_cast<std::int32_t>(sample));
            };
            const auto red = as_lane(quantize_packed<16, true>(&pixel.red, bias, &saved_bias));
            const auto green = as_lane(quantize_packed<16>(&pixel.green, &saved_bias));
            const auto blue = as_lane(quantize_packed<16>(&pixel.blue, &saved_bias));
            const auto alpha = as_lane(quantize_packed<16>(&pixel.alpha, &saved_bias));
            // The native ORs use sign-extended results without masking.
            const std::uint64_t packed = (alpha << 48) | (red << 32) | (green << 16) | blue;
            std::memcpy(dst, &packed, sizeof(packed));
        } else {
            const auto blue = static_cast<std::uint16_t>(
                quantize_packed<16, true>(&pixel.blue, bias, &saved_bias));
            std::memcpy(dst, &blue, sizeof(blue));
            const auto green = static_cast<std::uint16_t>(quantize_packed<16>(&pixel.green, &saved_bias));
            std::memcpy(dst + 2, &green, sizeof(green));
            const auto red = static_cast<std::uint16_t>(quantize_packed<16>(&pixel.red, &saved_bias));
            std::memcpy(dst + 4, &red, sizeof(red));
        }
    }
    __asm fldcw codec_control_word_100c70d8
}

template<bool HasAlpha>
constexpr PixelCodecMethods high_color_methods{
    delete_packed_10073711, read_high_color<HasAlpha>, write_high_color<HasAlpha>, prepare_key_1006fc95
};

struct YuvSamples { int y0, y1, u, v; };

// 10072EAF..10072F8D. The writer uses the caller's x87 rounding mode, not the dither table.
YuvSamples encode_yuv_pair(const FloatPixel* pixels) {
    static constexpr float yr = 0x1.05ec8cp+6f, yg = 0x1.011b22p+7f, yb = 0x1.8f74bcp+4f;
    static constexpr float ur = 0x1.2e6042p+5f, ug = 0x1.28cfep+6f;
    static constexpr float vg = 0x1.7724dep+6f, vb = 0x1.236c8cp+4f;
    static constexpr float chroma = 112.0f, half = 0.5f;
    float odd_y, cb, cr, scaled;
    int y0, y1, u, v;
    __asm {
        mov eax, pixels
        fld dword ptr [eax + 16]
        fmul yr
        fld dword ptr [eax + 24]
        fmul yb
        faddp st(1), st(0)
        fld dword ptr [eax + 20]
        fmul yg
        faddp st(1), st(0)
        fstp odd_y

        fld dword ptr [eax + 8]
        fmul chroma
        fld dword ptr [eax + 4]
        fmul ug
        fsubp st(1), st(0)
        fld dword ptr [eax]
        fmul ur
        fsubp st(1), st(0)
        fstp cb

        fld dword ptr [eax]
        fmul chroma
        fld dword ptr [eax + 4]
        fmul vg
        fld dword ptr [eax + 8]
        fmul vb
        faddp st(1), st(0)
        fsubp st(1), st(0)
        fstp cr

        fld dword ptr [eax]
        fmul yr
        fld dword ptr [eax + 4]
        fmul yg
        faddp st(1), st(0)
        fld dword ptr [eax + 8]
        fmul yb
        faddp st(1), st(0)
        fadd half
        fstp scaled
        fld scaled
        fistp y0
        fld odd_y
        fadd half
        fstp odd_y
        fld odd_y
        fistp y1
        fld cb
        fadd half
        fstp cb
        fld cb
        fistp u
        fld cr
        fadd half
        fstp cr
        fld cr
        fistp v
    }
    return {y0, y1, u, v};
}

Word clamp_yuv_byte(int sample, Word bias) {
    const auto shifted = static_cast<std::int32_t>(static_cast<Word>(sample) + bias);
    return shifted < 0 ? 0 : shifted > 255 ? 255 : shifted;
}

float clamp_yuv_channel(float sample) {
    return sample < 0.0f ? 0.0f : sample > 1.0f ? 1.0f : sample;
}

// 10073162..10073314. Keep the native float stores between x87 steps.
void decode_yuv_pair(YuvSamples samples, FloatPixel* out) {
    const int y0 = samples.y0 - 16, y1 = samples.y1 - 16, u = samples.u - 128, v = samples.v - 128;
    static constexpr float y_scale = 0x1.2b404ap-8f, v_to_red = 0x1.9a2f6cp-8f;
    static constexpr float u_to_green = 0x1.92bcbp-10f, v_to_green = 0x1.a1df38p-9f;
    static constexpr float u_to_blue = 0x1.0337d8p-7f;
    float luma, green_u, blue_u, red0, green0, blue0, red1, green1, blue1;
    __asm {
        fild v
        fmul v_to_red
        fild y0
        fmul y_scale
        fst luma
        fadd st(0), st(1)
        fstp red0
        fild u
        fmul u_to_green
        fstp green_u
        fild v
        fmul v_to_green
        fld luma
        fsub green_u
        fsub st(0), st(1)
        fstp green0
        fstp st(0)
        fild u
        fmul u_to_blue
        fst blue_u
        fadd luma
        fstp blue0
        fild y1
        fmul y_scale
        fst luma
        faddp st(1), st(0)
        fstp red1
        fld luma
        fsub green_u
        // The second pixel subtracts the first pixel's unclamped green.
        fsub green0
        fstp green1
        fld luma
        fadd blue_u
        fstp blue1
    }
    out[0] = {clamp_yuv_channel(red0), clamp_yuv_channel(green0), clamp_yuv_channel(blue0), 1.0f};
    out[1] = {clamp_yuv_channel(red1), clamp_yuv_channel(green1), clamp_yuv_channel(blue1), 1.0f};
}

std::byte* paired_row_bits(const YuvPixelCodec& codec) {
    return offset_bits(codec.bits, 2 * codec.pair_left +
                       codec.cached_y * codec.pitch + codec.cached_z * codec.slice_pitch);
}

// 10072E49. An odd edge shares chroma with its neighbor outside the copy rectangle.
void flush_yuv_row(YuvPixelCodec& codec) {
    if (!codec.dirty || !codec.available) return;
    auto* dst = paired_row_bits(codec);
    const auto* pixels = codec.row_cache;
    for (Word x = codec.pair_left; x < codec.pair_right; x += 2, dst += 4, pixels += 2) {
        const auto samples = encode_yuv_pair(pixels);
        const auto first = static_cast<std::uint16_t>(
            (clamp_yuv_byte(samples.y0, 16) << codec.y_shift) |
            (clamp_yuv_byte(samples.u, 128) << codec.uv_shift));
        const auto second = static_cast<std::uint16_t>(
            (clamp_yuv_byte(samples.y1, 16) << codec.y_shift) |
            (clamp_yuv_byte(samples.v, 128) << codec.uv_shift));
        std::memcpy(dst, &first, sizeof(first));
        std::memcpy(dst + 2, &second, sizeof(second));
    }
    codec.dirty = 0;
}

// 1007306D. Reads and partial writes need the old row. Whole-row writes do not.
bool select_yuv_row(YuvPixelCodec& codec, Word y, Word z, bool load) {
    if (!codec.available) return false;
    if (y >= codec.cached_y && y < codec.cached_y_end &&
        z >= codec.cached_z && z < codec.cached_z_end)
        return true;
    flush_yuv_row(codec);
    codec.cached_y = y;
    codec.cached_y_end = y + 1;
    codec.cached_z = z;
    codec.cached_z_end = z + 1;
    if (load) {
        const auto* src = paired_row_bits(codec);
        auto* pixels = codec.row_cache;
        for (Word x = codec.pair_left; x < codec.pair_right; x += 2, src += 4, pixels += 2) {
            const Word first = load_packed_value<std::uint16_t>(src);
            const Word second = load_packed_value<std::uint16_t>(src + 2);
            decode_yuv_pair({
                static_cast<int>((first >> codec.y_shift) & 255),
                static_cast<int>((second >> codec.y_shift) & 255),
                static_cast<int>((first >> codec.uv_shift) & 255),
                static_cast<int>((second >> codec.uv_shift) & 255)}, pixels);
        }
    }
    return true;
}

// 10073478 and 100733CF.
void __fastcall read_yuv(DxgPixelCodec* base, void*, Word y, Word z, FloatPixel* out) {
    auto& codec = *static_cast<YuvPixelCodec*>(base);
    if (!select_yuv_row(codec, y + codec.top, z + codec.first_slice, true)) return;
    const auto* row = codec.row_cache + (codec.left - codec.pair_left);
    copy_row_forward(reinterpret_cast<std::byte*>(out), reinterpret_cast<const std::byte*>(row),
                     codec.width << 4);
    if (codec.color_key) clear_matching_key(codec, out, (codec.width << 4) >> 4);
}

void __fastcall write_yuv(DxgPixelCodec* base, void*, Word y, Word z, FloatPixel* in) {
    auto& codec = *static_cast<YuvPixelCodec*>(base);
    if (codec.input_channel_kind) in = adapt_row_1006f1fe(codec, in);
    if (!select_yuv_row(codec, y + codec.top, z + codec.first_slice, codec.pair_width != codec.width))
        return;
    auto* row = codec.row_cache + (codec.left - codec.pair_left);
    copy_row_forward(reinterpret_cast<std::byte*>(row), reinterpret_cast<const std::byte*>(in),
                     codec.width << 4);
    codec.dirty = 1;
}

// 10085BE3 returns without rounding the key through this codec.
void __fastcall prepare_yuv_key_10085be3(DxgPixelCodec*, void*) {}

DxgPixelCodec* __fastcall delete_yuv_base_10074521(DxgPixelCodec*, void*, Word);
constexpr PixelCodecMethods yuv_base_methods_1009cf50{
    delete_yuv_base_10074521, read_yuv, write_yuv, prepare_yuv_key_10085be3
};

// 10073D4C. Flush before releasing either the cached row or the adapted row.
DxgPixelCodec* __fastcall delete_yuv_base_10074521(DxgPixelCodec* base, void*, Word flags) {
    auto& codec = *static_cast<YuvPixelCodec*>(base);
    codec.methods = &yuv_base_methods_1009cf50;
    flush_yuv_row(codec);
    free_copy_storage(codec.row_cache);
    return delete_codec_1006fbfe(base, nullptr, flags);
}

DxgPixelCodec* __fastcall delete_yuv_1007453d(DxgPixelCodec* base, void*, Word flags) {
    return delete_yuv_base_10074521(base, nullptr, flags);
}

constexpr PixelCodecMethods yuv_methods_1009d1b4{
    delete_yuv_1007453d, read_yuv, write_yuv, prepare_yuv_key_10085be3
};
constexpr PixelCodecMethods yuv_methods_1009d1c4{
    delete_yuv_1007453d, read_yuv, write_yuv, prepare_yuv_key_10085be3
};

std::byte* dxt_block_bits(const DxtPixelCodec& codec, Word x, Word y, Word z) {
    return offset_bits(codec.bits, (x >> 2) * codec.block_bytes + (y >> 2) * codec.pitch +
                       z * codec.slice_pitch);
}

void decode_dxt_band(const DxtPixelCodec& codec, Word y, Word z, FloatPixel* pixels) {
    auto* bits = dxt_block_bits(codec, codec.block_left, y, z);
    for (Word x = codec.block_left; x < codec.block_right; x += 4) {
        codec.decode(pixels, bits);
        bits += codec.block_bytes;
        pixels += 16;
    }
}

// The key and read paths use different x87 rounding modes. Both round the
// biased value to float before converting it to an integer.
int dxt_key_index(float sample, float scale) {
    static constexpr float half = 0.5f;
    float scaled;
    int index;
    __asm {
        fld sample
        fmul scale
        fadd half
        fstp scaled
        fld scaled
        fistp index
    }
    return index;
}

float dxt_key_channel(float sample, float scale, float step) {
    const int index = dxt_key_index(sample, scale);
    float quantized;
    __asm {
        fild index
        fmul step
        fstp quantized
    }
    return quantized;
}

// 100737B9 uses the caller's rounding mode, not the read path's truncation.
void __fastcall prepare_dxt_key_100737b9(DxgPixelCodec* base, void*) {
    auto& codec = *static_cast<DxtPixelCodec*>(base);
    const bool explicit_alpha = codec.format == 0x32545844 || codec.format == 0x33545844;
    codec.alpha_scale = explicit_alpha ? 15.0f : 255.0f;
    const float scale = codec.alpha_scale;
    float step;
    __asm {
        fld1
        fdiv scale
        fstp step
    }
    codec.alpha_step = step;
    auto& key = codec.key_channels;
    key.red = dxt_key_channel(key.red, 31.0f, 0x1.08421p-5f);
    key.green = dxt_key_channel(key.green, 63.0f, 0x1.041042p-6f);
    key.blue = dxt_key_channel(key.blue, 31.0f, 0x1.08421p-5f);
    key.alpha = dxt_key_channel(key.alpha, scale, step);
}

bool dxt_alpha_matches(int index, float step, float key) {
    // Unlike RGB, the native read compares the product without a float spill.
    std::uint16_t status;
    __asm {
        fild index
        fmul step
        fcomp key
        fnstsw status
    }
    return (status & 0x4500) == 0x4000;
}

// 10073B0D. Clear the output row, not the decoded cache.
void clear_dxt_key(const DxtPixelCodec& codec, FloatPixel* out) {
    begin_codec_truncation_1006f98f();
    const auto& key = codec.key_channels;
    for (Word x = 0; x < codec.width; ++x) {
        auto& pixel = out[x];
        const float red = dxt_key_channel(pixel.red, 31.0f, 0x1.08421p-5f);
        const float green = dxt_key_channel(pixel.green, 63.0f, 0x1.041042p-6f);
        const float blue = dxt_key_channel(pixel.blue, 31.0f, 0x1.08421p-5f);
        const int alpha = dxt_key_index(pixel.alpha, codec.alpha_scale);
        if (red == key.red && green == key.green && blue == key.blue &&
            dxt_alpha_matches(alpha, codec.alpha_step, key.alpha))
            pixel = {};
    }
    __asm fldcw codec_control_word_100c70d8
}

FloatPixel& dxt_band_pixel(FloatPixel* band, Word x, Word row) {
    return band[((x & ~3u) + row) * 4 + (x & 3)];
}

void __fastcall read_dxt_100739b6(DxgPixelCodec* base, void*, Word y, Word z, FloatPixel* out) {
    auto& codec = *static_cast<DxtPixelCodec*>(base);
    y += codec.top;
    z += codec.first_slice;
    if (!codec.read_band) {
        codec.read_band = allocate_row(codec.blocks_across << 4);
        if (!codec.read_band) return;
    }
    const Word band_y = y & ~3u;
    if (codec.read_y != band_y || codec.read_z != z) {
        codec.read_y = band_y;
        codec.read_z = z;
        decode_dxt_band(codec, band_y, z, codec.read_band);
    }
    const Word first_x = codec.left - codec.block_left;
    const Word row = (y - codec.block_top) & 3;
    for (Word x = 0; x < codec.width; ++x)
        out[x] = dxt_band_pixel(codec.read_band, first_x + x, row);
    if (codec.color_key) clear_dxt_key(codec, out);
}

// 1006F68B. The full-band path needs only the old horizontal edges.
void seed_dxt_write_band(const DxtPixelCodec& codec, Word y, Word z, FloatPixel* pixels) {
    const Word row = y & 3;
    const Word vertical_end = codec.bottom < 4 ? 4 : codec.bottom;
    if (row < codec.top || row + 4 > vertical_end) {
        decode_dxt_band(codec, y, z, pixels);
        return;
    }
    if (codec.block_left < codec.left)
        codec.decode(pixels, dxt_block_bits(codec, codec.block_left, y, z));
    const Word horizontal_end = codec.right < 4 ? 4 : codec.right;
    // The right-edge decode also targets the first cache block in the native writer.
    if (codec.block_right > horizontal_end)
        codec.decode(pixels, dxt_block_bits(codec, codec.block_right - 4, y, z));
}

// 1006F876. Flush only a band with all four row bits marked.
void flush_dxt_write_band(const DxtPixelCodec& codec, Word y, Word z, FloatPixel* pixels) {
    auto* bits = dxt_block_bits(codec, codec.block_left, y, z);
    for (Word x = codec.block_left; x < codec.block_right; x += 4) {
        if (codec.repeat_edges) {
            for (Word row = 0; row < 4; ++row)
                for (Word col = 0; col < 4; ++col) {
                    const Word source = (row & codec.y_mask) * 4 + (col & codec.x_mask);
                    const Word destination = row * 4 + col;
                    if (source != destination) pixels[destination] = pixels[source];
                }
        }
        codec.encode(bits, pixels);
        bits += codec.block_bytes;
        pixels += 16;
    }
}

void __fastcall write_dxt_1006f595(DxgPixelCodec* base, void*, Word y, Word z, FloatPixel* in) {
    auto& codec = *static_cast<DxtPixelCodec*>(base);
    y += codec.top;
    z += codec.first_slice;
    const Word band_count = codec.bands_per_slice * codec.slice_count;
    if (!codec.write_bands) {
        const Word bytes = band_count * sizeof(DxtWriteBand);
        codec.write_bands = static_cast<DxtWriteBand*>(allocate_copy_storage(bytes));
        if (!codec.write_bands) return;
        std::memset(codec.write_bands, 0, bytes);
    }
    const Word index = (z - codec.slice_begin) * codec.bands_per_slice + ((y - codec.block_top) >> 2);
    auto& band = codec.write_bands[index];
    if (!band.pixels) {
        band.pixels = allocate_row(codec.blocks_across << 4);
        if (!band.pixels) return;
        band.rows = 0;
        ++codec.live_write_bands;
    }
    if (!band.rows) seed_dxt_write_band(codec, y, z, band.pixels);
    if (codec.input_channel_kind) in = adapt_row_1006f1fe(codec, in);
    const Word first_x = codec.left - codec.block_left;
    const Word row = (y - codec.block_top) & 3;
    for (Word x = 0; x < codec.width; ++x)
        dxt_band_pixel(band.pixels, first_x + x, row) = in[x];

    for (Word slot = 0; slot < 4; ++slot)
        if ((slot & codec.y_mask) == row) band.rows |= 1u << slot;
    if (band.rows != 0xf) return;

    flush_dxt_write_band(codec, y, z, band.pixels);
    // Reuse the buffer for the next untouched band, including across slices.
    if (index + 1 < band_count && !codec.write_bands[index + 1].rows &&
        !codec.write_bands[index + 1].pixels) {
        codec.write_bands[index + 1].pixels = band.pixels;
    } else {
        free_copy_storage(band.pixels);
        --codec.live_write_bands;
    }
    band.pixels = nullptr;
}

DxgPixelCodec* __fastcall delete_dxt_10073781(DxgPixelCodec*, void*, Word);
constexpr PixelCodecMethods dxt_base_methods_1009ced8{
    delete_dxt_10073781, read_dxt_100739b6, write_dxt_1006f595, prepare_dxt_key_100737b9
};

// 1006F4F5 discards incomplete bands rather than encoding them.
void destroy_dxt_1006f4f5(DxtPixelCodec& codec) {
    codec.methods = &dxt_base_methods_1009ced8;
    if (codec.live_write_bands && codec.write_bands) {
        auto* band = codec.write_bands;
        for (Word z = codec.slice_begin; z < codec.slice_end; ++z)
            for (Word y = codec.block_top; y < codec.block_bottom; y += 4, ++band)
                free_copy_storage(band->pixels);
    }
    free_copy_storage(codec.read_band);
    free_copy_storage(codec.write_bands);
}

DxgPixelCodec* __fastcall delete_dxt_10073781(DxgPixelCodec* base, void*, Word flags) {
    destroy_dxt_1006f4f5(*static_cast<DxtPixelCodec*>(base));
    return delete_codec_1006fbfe(base, nullptr, flags);
}

DxgPixelCodec* __fastcall delete_dxt_10073ccb(DxgPixelCodec* base, void*, Word flags) {
    // 10073D17 is a tail jump to the same block destructor.
    return delete_dxt_10073781(base, nullptr, flags);
}

// Five distinct native tables at 1009D164 through 1009D1A4 have the same slots.
constexpr PixelCodecMethods dxt_methods[5]{
    {delete_dxt_10073ccb, read_dxt_100739b6, write_dxt_1006f595, prepare_dxt_key_100737b9},
    {delete_dxt_10073ccb, read_dxt_100739b6, write_dxt_1006f595, prepare_dxt_key_100737b9},
    {delete_dxt_10073ccb, read_dxt_100739b6, write_dxt_1006f595, prepare_dxt_key_100737b9},
    {delete_dxt_10073ccb, read_dxt_100739b6, write_dxt_1006f595, prepare_dxt_key_100737b9},
    {delete_dxt_10073ccb, read_dxt_100739b6, write_dxt_1006f595, prepare_dxt_key_100737b9},
};

// 100A106C. The factory frees raw storage if construction unwinds, not if PrepareKey unwinds.
struct CodecAllocation {
    void* storage;
    ~CodecAllocation() { free_copy_storage(storage); }
};
} // namespace

Result __thiscall DxgPixelConversion::box_2d_1006d3cf() {
    if ((filter & 0xff) != 5 || !box_axis(destination->width, source->width) ||
        !box_axis(destination->height, source->height) || destination->depth != 1 || source->depth != 1)
        return conversion_failed;
    trim_box_source(*source);
    if (try_packed_box(*destination, *source, filter) >= 0) return 0;
    return filter_box_rows<false>(*destination, *source);
}

Result __thiscall DxgPixelConversion::box_3d_1006d7f2() {
    if ((filter & 0xff) != 5 || !box_axis(destination->width, source->width) ||
        !box_axis(destination->height, source->height) || destination->depth != (source->depth >> 1))
        return conversion_failed;
    trim_box_source(*source);
    if (source->depth > 1) source->depth &= ~1u;
    return filter_box_rows<true>(*destination, *source);
}

Result __thiscall DxgPixelConversion::linear_2d_1006dd84() {
    if ((filter & 0xff) != 3) return conversion_failed;
    // This entry only visits slice zero, even if a codec has more slices.
    return filter_linear_rows<false>(*destination, *source, filter);
}

Result __thiscall DxgPixelConversion::linear_3d_1006e16a() {
    if ((filter & 0xff) != 3) return conversion_failed;
    return filter_linear_rows<true>(*destination, *source, filter);
}

Result __thiscall DxgPixelConversion::area_2d_1006e89b() {
    if (destination->depth != 1 || source->depth != 1) return conversion_failed;
    return filter_area_rows<false>(*destination, *source, filter);
}

Result __thiscall DxgPixelConversion::area_3d_1006b7c9() {
    return filter_area_rows<true>(*destination, *source, filter);
}

DxgPixelCodec* __thiscall DxgPixelCodec::initialize_1006f9b2(DxgPixelBuffer* buffer, Word bpp, Word kind) {
    methods = &base_methods_1009cec8;
    bits = static_cast<std::byte*>(buffer->bits);
    format = buffer->format;
    pitch = static_cast<Word>(buffer->pitch);
    slice_pitch = buffer->slice_pitch;
    left = static_cast<Word>(buffer->region.left);
    top = static_cast<Word>(buffer->region.top);
    right = static_cast<Word>(buffer->region.right);
    bottom = static_cast<Word>(buffer->region.bottom);
    first_slice = buffer->first_slice;
    last_slice = buffer->last_slice;
    dither_table = buffer->dither ? dither_100adc38.values : no_dither_100adbb8.values;
    pixel_bytes = bpp >> 3;
    packed_rows = bpp != 0;
    input_channel_kind = 0;
    adapted_row = nullptr;
    channel_kind = kind;
    color_key = buffer->color_key;
    if (color_key)
        key_channels = {normalize_byte_1009523c((color_key >> 16) & 255),
                        normalize_byte_1009523c((color_key >> 8) & 255),
                        normalize_byte_1009523c(color_key & 255),
                        normalize_byte_1009523c(color_key >> 24)};
    indexed = format == 0x28 || format == 0x29;
    if (indexed) {
        const auto* entry = static_cast<const unsigned char*>(buffer->palette);
        for (auto& pixel : palette) {
            if (entry) {
                pixel = {normalize_byte_1009523c(entry[0]), normalize_byte_1009523c(entry[1]),
                         normalize_byte_1009523c(entry[2]), normalize_byte_1009523c(entry[3])};
                entry += 4;
            } else {
                pixel = {1.0f, 1.0f, 1.0f, 1.0f};
            }
        }
    }
    width = right - left;
    height = bottom - top;
    depth = last_slice - first_slice;
    row_bytes = pixel_bytes * width;
    if (packed_rows) {
        bits = offset_bits(bits, left * pixel_bytes + top * pitch + first_slice * slice_pitch);
        left = top = first_slice = 0;
        right = width;
        bottom = height;
        last_slice = depth;
    }
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10072ce1(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 24, 1);
    methods = &rgb_methods<3, false>; // 1009CF40
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10072cfd(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 0, 1);
    auto& codec = *static_cast<YuvPixelCodec*>(this);
    codec.pair_left = left & ~1u;
    codec.pair_right = (right + 1) & ~1u;
    codec.pair_width = codec.pair_right - codec.pair_left;
    codec.cached_y = codec.cached_y_end = codec.cached_z = codec.cached_z_end = 0;
    codec.dirty = 0;
    codec.available = 1;
    codec.methods = &yuv_base_methods_1009cf50;
    codec.row_cache = allocate_row(codec.pair_width);
    if (!codec.row_cache) codec.available = 0;
    codec.y_shift = buffer->format == 0x59565955 ? 8 : 0;
    codec.uv_shift = codec.y_shift ^ 8;
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10072df5(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 1);
    methods = &rgb_methods<4, true>; // 1009CF60
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10072e11(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 1);
    methods = &rgb_methods<4, false>; // 1009CF70
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10072e2d(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &packed_methods<5, 6, 5, 0>; // 1009CF80: R5G6B5
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073035(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &packed_methods<5, 5, 5, 0>; // 1009CFB0: X1R5G5B5
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073051(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &packed_methods<5, 5, 5, 1>; // 1009CFC0: A1R5G5B5
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007333e(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &packed_methods<4, 4, 4, 4>; // 1009CFE4: A4R4G4B4
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007335f(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 8, 1);
    methods = &packed_methods<3, 3, 2, 0>; // 1009CFF4: R3G3B2
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007337b(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 8, 1);
    methods = &packed_methods<0, 0, 0, 8>; // 1009D004: A8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073397(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &packed_methods<3, 3, 2, 8>; // 1009D014: A8R3G3B2
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_100733b3(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &packed_methods<4, 4, 4, 0>; // 1009D024: X4R4G4B4
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007345c(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 1);
    methods = &packed_methods_1009d034;
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_100734e7(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 1);
    methods = &word_pair_methods<false>; // 1009D044
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_100736f5(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &palette_methods<true>; // 1009D054: A8P8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007372d(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 8, 1);
    methods = &palette_methods<false>; // 1009D064: P8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073749(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 8, 1);
    methods = &luminance_methods<8, 0>; // 1009D074: L8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073765(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &luminance_methods<8, 8>; // 1009D084: A8L8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007379d(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 8, 1);
    methods = &luminance_methods<4, 4>; // 1009D094: A4L4
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_100738ba(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 2);
    methods = &vector_methods<std::uint16_t, 8, 8>; // 1009D0A4: V8U8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_100738d6(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 2);
    methods = &vector_methods<std::uint16_t, 5, 5, 0, 6>; // 1009D0B4: L6V5U5
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_100738f2(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 2);
    methods = &vector_methods<Word, 8, 8, 0, 8>; // 1009D0C4: X8L8V8U8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007390e(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 3);
    methods = &vector_methods<Word, 8, 8, 8, 8, true>; // 1009D0D4: Q8W8V8U8
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007392a(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 2);
    methods = &vector_methods<Word, 16, 16>; // 1009D0E4: V16U16
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073946(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 2);
    methods = &vector_methods<Word, 10, 11, 11>; // 1009D0F4: W11V11U10
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073962(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 2);
    methods = &vector_methods<Word, 10, 10, 10, 2>; // 1009D104: A2W10V10U10
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007397e(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &depth16_methods_1009d114;
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_1007399a(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 16, 1);
    methods = &luminance_methods<16, 0>; // 1009D124: L16
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073c5f(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 32, 1);
    methods = &word_pair_methods<true>; // 1009D134
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073c7b(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 48, 1);
    methods = &high_color_methods<false>; // 1009D144
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073c97(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 64, 1);
    methods = &high_color_methods<true>; // 1009D154
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073503(DxgPixelBuffer* buffer) {
    initialize_1006f9b2(buffer, 0, 1);
    auto& codec = *static_cast<DxtPixelCodec*>(this);
    methods = &dxt_base_methods_1009ced8;
    const auto edge_mask = [](Word end) -> Word { return end == 1 ? 0 : end == 2 ? 1 : 3; };
    codec.x_mask = edge_mask(buffer->right);
    codec.y_mask = edge_mask(buffer->bottom);
    codec.repeat_edges = codec.x_mask != 3 || codec.y_mask != 3;
    codec.block_bytes = format == 0x31545844 ? 8 : 16;
    switch (format) {
    case 0x31545844:
        codec.decode = decode_dxt1_1007889b;
        codec.encode = encode_dxt1_10078b98;
        break;
    case 0x32545844:
        codec.decode = decode_dxt2_10079116;
        codec.encode = encode_dxt2_1007915c;
        break;
    case 0x33545844:
        codec.decode = decode_dxt3_100789d9;
        codec.encode = encode_dxt3_10078bb0;
        break;
    case 0x34545844:
        codec.decode = decode_dxt4_10079139;
        codec.encode = encode_dxt4_10079190;
        break;
    case 0x35545844:
        codec.decode = decode_dxt5_10078a5c;
        codec.encode = encode_dxt5_10078cc4;
        break;
    }
    codec.block_left = left & ~3u;
    codec.block_top = top & ~3u;
    codec.block_right = align_block(right);
    codec.block_bottom = align_block(bottom);
    codec.slice_begin = first_slice;
    codec.slice_end = last_slice;
    codec.blocks_across = (codec.block_right - codec.block_left) >> 2;
    codec.bands_per_slice = (codec.block_bottom - codec.block_top) >> 2;
    codec.slice_count = last_slice - first_slice;
    codec.read_y = codec.read_z = ~0u;
    codec.read_band = nullptr;
    codec.live_write_bands = 0;
    codec.write_bands = nullptr;
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073cb3(DxgPixelBuffer* buffer) {
    construct_10073503(buffer);
    methods = &dxt_methods[0];
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073ce7(DxgPixelBuffer* buffer) {
    construct_10073503(buffer);
    methods = &dxt_methods[1];
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073cff(DxgPixelBuffer* buffer) {
    construct_10073503(buffer);
    methods = &dxt_methods[2];
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073d1c(DxgPixelBuffer* buffer) {
    construct_10073503(buffer);
    methods = &dxt_methods[3];
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073d34(DxgPixelBuffer* buffer) {
    construct_10073503(buffer);
    methods = &dxt_methods[4];
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073d95(DxgPixelBuffer* buffer) {
    construct_10072cfd(buffer);
    methods = &yuv_methods_1009d1b4;
    return this;
}

DxgPixelCodec* __thiscall DxgPixelCodec::construct_10073dad(DxgPixelBuffer* buffer) {
    construct_10072cfd(buffer);
    methods = &yuv_methods_1009d1c4;
    return this;
}

// 10073DC5. A supported format always calls its own constructor.
DxgPixelCodec* __cdecl dxg_create_pixel_codec_10073dc5(DxgPixelBuffer* buffer) {
    Word bytes = 0x106c;
    PixelCodecConstructor construct;
    switch (buffer->format) {
    case 0x14: construct = &DxgPixelCodec::construct_10072ce1; break;
    case 0x15: construct = &DxgPixelCodec::construct_10072df5; break;
    case 0x16: construct = &DxgPixelCodec::construct_10072e11; break;
    case 0x17: construct = &DxgPixelCodec::construct_10072e2d; break;
    case 0x18: construct = &DxgPixelCodec::construct_10073035; break;
    case 0x19: construct = &DxgPixelCodec::construct_10073051; break;
    case 0x1a: construct = &DxgPixelCodec::construct_1007333e; break;
    case 0x1b: construct = &DxgPixelCodec::construct_1007335f; break;
    case 0x1c: construct = &DxgPixelCodec::construct_1007337b; break;
    case 0x1d: construct = &DxgPixelCodec::construct_10073397; break;
    case 0x1e: construct = &DxgPixelCodec::construct_100733b3; break;
    case 0x1f: construct = &DxgPixelCodec::construct_1007345c; break;
    case 0x22: construct = &DxgPixelCodec::construct_100734e7; break;
    case 0x28: construct = &DxgPixelCodec::construct_100736f5; break;
    case 0x29: construct = &DxgPixelCodec::construct_1007372d; break;
    case 0x32: construct = &DxgPixelCodec::construct_10073749; break;
    case 0x33: construct = &DxgPixelCodec::construct_10073765; break;
    case 0x34: construct = &DxgPixelCodec::construct_1007379d; break;
    case 0x3c: construct = &DxgPixelCodec::construct_100738ba; break;
    case 0x3d: construct = &DxgPixelCodec::construct_100738d6; break;
    case 0x3e: construct = &DxgPixelCodec::construct_100738f2; break;
    case 0x3f: construct = &DxgPixelCodec::construct_1007390e; break;
    case 0x40: construct = &DxgPixelCodec::construct_1007392a; break;
    case 0x41: construct = &DxgPixelCodec::construct_10073946; break;
    case 0x43: construct = &DxgPixelCodec::construct_10073962; break;
    case 0x46: construct = &DxgPixelCodec::construct_1007397e; break;
    case 0x36314c20: construct = &DxgPixelCodec::construct_1007399a; break;
    case 0x36314c41: construct = &DxgPixelCodec::construct_10073c5f; break;
    case 0x36315220: construct = &DxgPixelCodec::construct_10073c7b; break;
    case 0x36315241: construct = &DxgPixelCodec::construct_10073c97; break;
    case 0x31545844: bytes = 0x10c4; construct = &DxgPixelCodec::construct_10073cb3; break;
    case 0x32545844: bytes = 0x10c4; construct = &DxgPixelCodec::construct_10073ce7; break;
    case 0x33545844: bytes = 0x10c4; construct = &DxgPixelCodec::construct_10073cff; break;
    case 0x34545844: bytes = 0x10c4; construct = &DxgPixelCodec::construct_10073d1c; break;
    case 0x35545844: bytes = 0x10c4; construct = &DxgPixelCodec::construct_10073d34; break;
    case 0x59565955: bytes = 0x109c; construct = &DxgPixelCodec::construct_10073d95; break;
    case 0x32595559: bytes = 0x109c; construct = &DxgPixelCodec::construct_10073dad; break;
    default: return nullptr;
    }
    CodecAllocation allocation{allocate_copy_storage(bytes)};
    if (!allocation.storage) return nullptr;
    DxgPixelCodec* storage;
    if (bytes == sizeof(DxtPixelCodec)) storage = ::new (allocation.storage) DxtPixelCodec;
    else if (bytes == sizeof(YuvPixelCodec)) storage = ::new (allocation.storage) YuvPixelCodec;
    else storage = ::new (allocation.storage) DxgPixelCodec;
    auto* codec = (storage->*construct)(buffer);
    allocation.storage = nullptr;
    if (codec && codec->color_key) codec->methods->prepare_key(codec, nullptr);
    return codec;
}

// 1006B482, 1006B48C. Destination codecs can flush buffered writes on deletion.
DxgPixelConversion::~DxgPixelConversion() {
    destroy_codec(destination);
    destroy_codec(source);
}

Result DxgPixelConversion::copy_1006ec3d(DxgPixelBuffer* to, DxgPixelBuffer* from, Word options) {
    destination = nullptr;
    source = nullptr;
    filter = options;
    const Word mode = options & 0xffff;
    if (!mode || mode > 5 || (options & 0xfff00000u)) return invalid_surface;

    to->dither = options & 0x80000u;
    Result result = conversion_failed;
    destination = dxg_create_pixel_codec_10073dc5(to);
    if (destination) source = dxg_create_pixel_codec_10073dc5(from);
    if (source) {
        auto& out = *destination;
        auto& in = *source;
        result = prepare_channel_conversion(out, in);
        if (result >= 0) {
            if (copy_matching_pixels(out, in) >= 0 || convert_matching_rows(out, in) >= 0 ||
                copy_without_scaling(out, in, filter) >= 0 || copy_nearest(out, in, filter) >= 0 ||
                box_2d_1006d3cf() >= 0 || box_3d_1006d7f2() >= 0 || linear_2d_1006dd84() >= 0 ||
                linear_3d_1006e16a() >= 0 || area_2d_1006e89b() >= 0 || area_3d_1006b7c9() >= 0)
                result = 0;
            else
                result = conversion_failed;
        }
    }
    destroy_codec(destination);
    destination = nullptr;
    destroy_codec(source);
    source = nullptr;
    return result;
}

namespace {
// 1006ED57, 1006ED67, 1006EDD0. A written staging surface copies back after unlock.
struct SurfaceLock {
    Word flags{};
    void* original{};
    void* staging{};
    void* device{};

    ~SurfaceLock() { release(); }
    void release() {
        if (auto* locked = staging ? staging : original) com_call<0x28>(locked);
        if (original && staging && device && !(flags & 1))
            com_call<0x70>(device, staging, nullptr, 0u, original, nullptr);
        if (staging) com_call<0x08>(staging);
        if (device) com_call<0x08>(device);
        original = staging = device = nullptr;
    }

    // 1006EDD5. Keep the copy area separate from the aligned area passed to LockRect.
    Result acquire(DxgPixelBuffer& buffer, void* surface, const void* palette, const RECT* requested,
                   Word color_key, Word access) {
        release();
        SurfaceDesc desc;
        com_call<0x20>(surface, &desc);
        RECT region = requested ? *requested : full_rect(desc);
        if (requested && (region.left < 0 || Word(region.right) > desc.width || region.left > region.right ||
                          region.top < 0 || Word(region.bottom) > desc.height || region.top > region.bottom))
            return invalid_surface;
        bool subrect = requested && !is_full(region, desc.width, desc.height);
        const bool overwrite = !(access & 1) && !subrect;
        Word use_staging = access & 0x10000;
        if (!use_staging && !desc.pool && !(desc.usage & 0x200)) {
            mute_d3d(1);
            void* peer;
            if (com_call<0x1c>(surface, &surface_probe_id, &peer) >= 0) {
                use_staging = 1;
                if (peer) com_call<0x08>(peer);
            } else {
                const auto surface_flags = static_cast<const Word*>(surface)[4];
                use_staging = (surface_flags & 0x04000000) == 0;
            }
            mute_d3d(0);
        }

        auto* target = surface;
        const bool blocks = compressed(desc.format);
        Word lock_width = desc.width;
        Word lock_height = desc.height;
        if (use_staging) {
            if (blocks) {
                lock_width = align_block(lock_width);
                lock_height = align_block(lock_height);
            }
            com_call<0x0c>(surface, &device);
            auto result = com_call<0x6c>(device, lock_width, lock_height, desc.format, &staging);
            if (result < 0) return result;
            if (!overwrite) {
                result = com_call<0x70>(device, surface, nullptr, 0u, staging, nullptr);
                if (result < 0) return result;
            }
            target = staging;
        }

        Word lock_flags = 0x800 | ((access & 1) << 4);
        if (overwrite && !use_staging && (desc.usage & 0x200)) {
            if (access & 0x20000) {
                lock_flags |= 0x2000;
            } else {
                mute_d3d(1);
                void* texture;
                if (com_call<0x1c>(surface, &texture_id, &texture) >= 0) {
                    if (com_call<0x34>(texture) == 1) {
                        lock_flags |= 0x2000;
                        subrect = false;
                    }
                    com_call<0x08>(texture);
                }
                mute_d3d(0);
            }
        }
        RECT aligned;
        if (subrect) {
            aligned = region;
            if (desc.format == 0x32595559 || desc.format == 0x59565955) {
                aligned.left &= ~1L;
                const auto right = (Word(aligned.right) + 1) & ~1u;
                aligned.right = static_cast<LONG>(right <= desc.width ? right : desc.width);
                subrect = !is_full(aligned, desc.width, desc.height);
            } else if (blocks) {
                aligned.left &= ~3L;
                aligned.top &= ~3L;
                const auto right = align_block(Word(aligned.right));
                const auto bottom = align_block(Word(aligned.bottom));
                aligned.right = static_cast<LONG>(right <= lock_width ? right : lock_width);
                aligned.bottom = static_cast<LONG>(bottom <= lock_height ? bottom : lock_height);
                subrect = !is_full(aligned, lock_width, lock_height);
            }
        }
        LockedRect locked;
        const auto result = com_call<0x24>(target, &locked, subrect ? &aligned : nullptr, lock_flags);
        if (result < 0) return result;
        if (subrect) {
            region.left -= aligned.left;
            region.right -= aligned.left;
            region.top -= aligned.top;
            region.bottom -= aligned.top;
        }
        buffer = {locked.bits, desc.format, locked.pitch, 0, 0, 0, desc.width, desc.height, 0, 1,
                  region, 0, 1, 1, color_key, palette};
        original = surface;
        flags = access;
        return 0;
    }
};

// 10065374. Lock the destination and keep both pixel records through conversion.
Result copy_pixels(void* destination, const void* palette, const RECT* region, const DxgPixelBuffer& source,
                   Word filter, Word color_key) {
    DxgPixelConversion conversion;
    SurfaceLock lock;
    if (!destination || !source.bits) return invalid_surface;
    if (filter == 0xffffffffu) filter = 0x80004;
    DxgPixelBuffer output;
    const auto result = lock.acquire(output, destination, palette, region, 0, 0);
    if (result < 0) return result;
    const auto& r = source.region;
    DxgPixelBuffer input{source.bits, source.format, source.pitch, 0,
                         Word(r.left), Word(r.top), Word(r.right), Word(r.bottom), 0, 1,
                         r, 0, 1, 0, color_key, source.palette};
    const auto copied = conversion.copy_1006ec3d(&output, &input, filter);
    return copied < 0 ? copied : 0;
}

RECT copy_rect(void* surface, const RECT* rect) {
    if (rect) return *rect;
    SurfaceDesc desc;
    com_call<0x20>(surface, &desc);
    return full_rect(desc);
}
} // namespace

// 10065478. A failed device copy falls through to the software path.
Result __stdcall dxg_load_surface_from_surface_10065478(void* destination, const void* destination_palette,
    const void* destination_rect, void* source, const void* source_palette, const void* source_rect,
    Word filter, Word color_key) {
    SurfaceLock lock;
    if (!destination || !source) return invalid_surface;
    const auto* to = static_cast<const RECT*>(destination_rect);
    const auto* from = static_cast<const RECT*>(source_rect);
    if ((filter & 0xffff) != 5 && !color_key &&
        (destination_palette == source_palette || (destination_palette && source_palette &&
         std::memcmp(destination_palette, source_palette, 256 * sizeof(Word)) == 0))) {
        const auto target_rect = copy_rect(destination, to);
        const auto source_box = copy_rect(source, from);
        if (Word(target_rect.right) - Word(target_rect.left) == Word(source_box.right) - Word(source_box.left) &&
            Word(target_rect.bottom) - Word(target_rect.top) == Word(source_box.bottom) - Word(source_box.top)) {
            void* device;
            com_call<0x0c>(source, &device);
            mute_d3d(1);
            const POINT origin{target_rect.left, target_rect.top};
            const auto result = com_call<0x70>(device, source, &source_box, 1u, destination, &origin);
            mute_d3d(0);
            com_call<0x08>(device);
            if (result >= 0) return 0;
        }
    }
    DxgPixelBuffer input;
    const auto result = lock.acquire(input, source, source_palette, from, 0, source == destination ? 0x10001 : 1);
    if (result < 0) return result;
    return copy_pixels(destination, destination_palette, to, input, filter, color_key);
}

namespace {
using UploadByte = std::uint8_t;
using UploadInt = std::int32_t;

// 10007910..10007A89 truncate the decoded byte lanes; the D3DX float
// quantizers above round instead and are not interchangeable with these.
template<unsigned Red, unsigned Green, unsigned Blue, unsigned Alpha = 0>
Word pack_upload_rgb(const UploadByte* bgra) {
    return ((Word(bgra[3]) >> (8 - Alpha)) << (Red + Green + Blue)) |
           ((Word(bgra[2]) >> (8 - Red)) << (Green + Blue)) |
           ((Word(bgra[1]) >> (8 - Green)) << Blue) |
           (Word(bgra[0]) >> (8 - Blue));
}

Word pack_upload_red(const UploadByte* bgra) { return bgra[2]; }
Word pack_upload_alpha(const UploadByte* bgra) { return bgra[3]; }
Word pack_upload_alpha_red(const UploadByte* bgra) { return Word(bgra[3]) << 8 | bgra[2]; }

using NamedPixelPacker = Word (__cdecl*)(const UploadByte*);
struct NamedPixelFormat {
    unsigned bits;
    NamedPixelPacker pack;
};

// 100A33B8, +28/+2C of each 0x34-byte entry. A null packer is not
// equivalent to an unsupported bit depth: it is reached only for a pixel.
constexpr NamedPixelFormat named_pixel_formats[] = {
    {16, pack_upload_rgb<5, 6, 5>}, {16, pack_upload_rgb<5, 5, 5>},
    {16, pack_upload_rgb<4, 4, 4>}, {16, pack_upload_rgb<5, 5, 5, 1>},
    {16, pack_upload_rgb<4, 4, 4, 4>}, {32, pack_upload_rgb<8, 8, 8>},
    {32, pack_upload_rgb<8, 8, 8>}, {32, pack_upload_rgb<8, 8, 8, 8>},
    {8, pack_upload_red}, {16, pack_upload_alpha_red}, {8, pack_upload_alpha},
    {4, nullptr}, {8, nullptr}, {16, nullptr}, {16, nullptr}, {32, nullptr},
    {32, nullptr}, {32, nullptr},
};

template<class Packed>
void upload_named_rows(const PixelSurface* image, UploadInt x, UploadInt y, UploadInt width,
                       UploadInt height, UploadInt columns, UploadInt rows, UploadInt pitch,
                       UploadByte* destination, UploadByte border, NamedPixelPacker pack) {
    constexpr Word bytes = sizeof(Packed);
    const Word edge = border != 0;
    const Word row_bytes = Word(columns) * bytes;
    const auto right_bytes = static_cast<UploadInt>((Word(columns) - edge - Word(width)) * bytes);
    const auto bottom_rows = static_cast<UploadInt>(Word(rows) - edge - Word(height));
    const auto end_x = static_cast<UploadInt>(Word(x) + Word(width));
    const auto end_y = static_cast<UploadInt>(Word(y) + Word(height));
    const UploadByte white[]{255, 255, 255, 255};
    auto row_address = reinterpret_cast<std::uintptr_t>(destination);

    if (edge) {
        if (row_bytes) std::memset(reinterpret_cast<void*>(row_address), 0, row_bytes);
        row_address += Word(pitch);
    }
    for (; y < end_y; ++y) {
        auto* out = reinterpret_cast<UploadByte*>(row_address);
        if (edge) {
            std::memset(out, 0, bytes);
            out += bytes;
        }
        for (auto column = x; column < end_x; ++column) {
            UploadByte decoded[4];
            const UploadByte* color = white;
            if (image) {
                // All three jump tables decode 3..9 with these same byte
                // expansions; other source formats take the opaque-black path.
                const auto format = image->format;
                if (format >= 3 && format <= 9) {
                    image->read_color(decoded, column, y);
                } else {
                    decoded[0] = decoded[1] = decoded[2] = 0;
                    decoded[3] = 255;
                }
                color = decoded;
            }
            const auto packed = static_cast<Packed>(pack(color));
            std::memcpy(out, &packed, bytes);
            out += bytes;
        }
        if (right_bytes > 0) std::memset(out, 0, right_bytes);
        row_address += Word(pitch);
    }
    for (UploadInt row = 0; row < bottom_rows; ++row) {
        if (row_bytes) std::memset(reinterpret_cast<void*>(row_address), 0, row_bytes);
        row_address += Word(pitch);
    }
}
} // namespace

// 100351A0. Store forward, pixel by pixel, without a staging row or pitch-wide fills.
Word __fastcall upload_dxg_named_pixels_100351a0(
    void*, void*, const void* image, UploadInt x, UploadInt y, UploadInt width, UploadInt height,
    UploadInt columns, UploadInt rows, Word format, UploadInt pitch, UploadByte* destination,
    UploadByte border) {
    const auto& target = named_pixel_formats[format];
    const auto* source = static_cast<const PixelSurface*>(image);
    switch (target.bits) {
    case 8:
        upload_named_rows<UploadByte>(source, x, y, width, height, columns, rows, pitch,
                                      destination, border, target.pack);
        return 1;
    case 16:
        upload_named_rows<std::uint16_t>(source, x, y, width, height, columns, rows, pitch,
                                        destination, border, target.pack);
        return 1;
    case 32:
        upload_named_rows<Word>(source, x, y, width, height, columns, rows, pitch,
                                destination, border, target.pack);
        return 1;
    default:
        return 0;
    }
}
} // namespace nr::graphics
