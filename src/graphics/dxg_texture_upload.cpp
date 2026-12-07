#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "ogl_texture_convert.h"
#include "runtime/rts.h"

#include <cstring>

namespace nr::graphics {

struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
std::int32_t __cdecl allocate_dxg_bitmap_10001290(PixelSurface**, std::uint32_t, std::int32_t, std::int32_t);
void __cdecl free_dxg_bitmap_10001f90(void*);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

template<class T> T load(const void* address, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(address) + offset, sizeof value);
    return value;
}

template<class T> void store(Byte* address, T value) {
    std::memcpy(address, &value, sizeof value);
}

template<class Method> Method method(const void* object, std::size_t offset) {
    return load<Method>(load<const void*>(object, 0), offset);
}

// 10001460: the block stream is contiguous; source stride is not used.
// DXG 10010430/100108D0 match the shared OGL decoders after address normalization.
PixelSurface* unpack_blocks(const PixelSurface& source, Word format) {
    PixelSurface* output = nullptr;
    if (!allocate_dxg_bitmap_10001290(&output, format, source.width, source.height)) return output;
    const bool dxt1 = source.format == 10;
    const auto decode = dxt1 ? decode_ogl_upload_block_10008ea0 : decode_ogl_upload_alpha_block_10009340;
    const auto block_size = dxt1 ? 8 : 16;
    const Byte* block = source.pixels;
    for (Int y = 0; y < source.height; y += 4) {
        for (Int x = 0; x < source.width; x += 4, block += block_size)
            decode(block, output, x, y);
    }
    return output;
}

using PackColor = Word (__cdecl*)(const Byte*);

template<Word Format> Word __cdecl pack_color(const Byte* bgra) {
    const Word b = bgra[0], g = bgra[1], r = bgra[2], a = bgra[3];
    if constexpr (Format == 0) return (r & 0xf8) << 8 | (g & 0xfc) << 3 | b >> 3;
    else if constexpr (Format == 1) return (r & 0xf8) << 7 | (g & 0xf8) << 2 | b >> 3;
    else if constexpr (Format == 2) return (r & 0xf0) << 4 | (g & 0xf0) | b >> 4;
    else if constexpr (Format == 3) return (a & 0x80) << 8 | (r & 0xf8) << 7 | (g & 0xf8) << 2 | b >> 3;
    else if constexpr (Format == 4) return (a & 0xf0) << 8 | (r & 0xf0) << 4 | (g & 0xf0) | b >> 4;
    else if constexpr (Format == 5) return r << 16 | g << 8 | b;
    else if constexpr (Format == 7) return a << 24 | r << 16 | g << 8 | b;
    else if constexpr (Format == 8) return r;
    else if constexpr (Format == 9) return a << 8 | r;
    else return a;
}

struct UploadFormat {
    int bits;
    PackColor pack;
};

// Projection of the native 52-byte entries at 100A33B8: +28 bits, +2C packer.
constexpr UploadFormat upload_formats[]{
    {16, pack_color<0>}, {16, pack_color<1>}, {16, pack_color<2>}, {16, pack_color<3>},
    {16, pack_color<4>}, {32, pack_color<5>}, {32, pack_color<5>}, {32, pack_color<7>},
    {8, pack_color<8>}, {16, pack_color<9>}, {8, pack_color<10>}, {4, nullptr},
    {8, nullptr}, {16, nullptr}, {16, nullptr}, {32, nullptr}, {32, nullptr}, {32, nullptr},
};

template<class Packed>
void pack_rows(const PixelSurface& source, Byte* destination, Int pitch, Int x_scale, Int y_scale,
               PackColor pack, Byte* scratch) {
    const bool scaled = x_scale != 1 || y_scale != 1;
    for (Int y = 0; y < source.height; ++y) {
        Byte* row = scaled ? scratch : destination;
        for (Int x = 0; x < source.width; ++x) {
            Byte bgra[4];
            source.read_color(bgra, x, y);
            store(row, static_cast<Packed>(pack(bgra)));
            row += sizeof(Packed);
        }
        if (!scaled) {
            destination += pitch;
            continue;
        }
        for (Int repeat_y = 0; repeat_y < y_scale; ++repeat_y) {
            Byte* pixel = destination;
            for (Int x = 0; x < source.width; ++x) {
                const auto packed = load<Packed>(scratch, std::size_t(x) * sizeof(Packed));
                for (Int repeat_x = 0; repeat_x < x_scale; ++repeat_x) {
                    store(pixel, packed);
                    pixel += sizeof(Packed);
                }
            }
            destination += pitch;
        }
    }
}

// 1003C7A0..1003D0FB. Raw block/vector uploads ignore pitch and scales.
Word copy_texture_level(const PixelSurface* source, Byte* destination, Int x_scale,
                        Int y_scale, Int pitch, Word format) {
    const auto& target = upload_formats[format];
    const Word source_format = source->format;
    PixelSurface* decoded = nullptr;
    if (source_format >= 10 && source_format <= 16) {
        if (format == source_format + 1) {
            if (source->allocation_size != 0)
                std::memcpy(destination, source->pixels, source->allocation_size);
            return 1;
        }
        if (source_format >= 12) return 0;
        decoded = unpack_blocks(*source, source_format == 10 ? 4u : 5u);
        if (!decoded) return 0;
        source = decoded;
    }

    void* scratch = nullptr;
    if (x_scale != 1 || y_scale != 1) {
        // Native allocates exactly one destination pitch, and on failure leaves any decoded bitmap allocated.
        if (::_memAlloc(&scratch, static_cast<Word>(pitch)) == 0 || !scratch) return 0;
    }
    auto* const row = static_cast<Byte*>(scratch);
    if (target.bits == 8)
        pack_rows<Byte>(*source, destination, pitch, x_scale, y_scale, target.pack, row);
    else if (target.bits == 16)
        pack_rows<std::uint16_t>(*source, destination, pitch, x_scale, y_scale, target.pack, row);
    else
        pack_rows<Word>(*source, destination, pitch, x_scale, y_scale, target.pack, row);

    if (decoded) free_dxg_bitmap_10001f90(decoded);
    if (scratch) ::_memFree(scratch);
    return 1;
}

struct LockedRect {
    Int pitch;
    Byte* pixels;
};
NR_ASSERT_LAYOUT_32((sizeof(LockedRect) == 8 && offsetof(LockedRect, pixels) == 4), "");

using GetTextureFormats = const Byte* (__thiscall*)(DxgRenderer*);
using LockRect = Int (__stdcall*)(void*, Int, LockedRect*, const void*, Word);
using UnlockRect = Int (__stdcall*)(void*, Int);
} // namespace

// 1003D170, jump table 1003D2EC. The source output is written even on failure.
Word __fastcall dxg_select_texture_format_1003d170(void* record, void*, Word* format, Word* source_format) {
    const auto* bytes = static_cast<const Byte*>(record);
    *source_format = load<Word>(bytes, 0x6c);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    const auto* caps = method<GetTextureFormats>(renderer, 0x210)(renderer);
    if (!caps) return 0;
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    const bool compressed = load<Int>(bytes, 0x60) >= 4 && load<Int>(bytes, 0x64) >= 4 && !config[0x11];
    const Word source = load<Word>(bytes, 0x6c);
    switch (source) {
    case 10:
        if (caps[0x18] && compressed) {
            *format = 11;
            return 1;
        }
        [[fallthrough]];
    case 3: case 4: case 5: case 6: case 7:
        *format = load<Word>(caps, bytes[0x89] ? 0x0c : bytes[0x88] ? 0x08 : 0x04);
        break;
    case 8: *format = load<Word>(caps, 0x10); break;
    case 9: *format = load<Word>(caps, 0x14); break;
    case 11: *format = caps[0x19] && compressed ? 12u : load<Word>(caps, 0x08); break;
    case 12: case 13: case 14: case 15: case 16:
        *format = source + 1;
        break;
    default: return 0;
    }
    return 1;
}

// 1003C6B0 selects the input mip by skip, not by the D3D level.
Word __fastcall dxg_upload_texture_level_1003c6b0(void* record, void*, Int level, Int skip,
                                                Int x_scale, Int y_scale, Word format, const void* source) {
    const auto* bitmap = load<const PixelSurface* const*>(source, 0x30)[skip];
    auto* texture = load<void*>(record, 0x92);
    LockedRect locked{};
    if (method<LockRect>(texture, 0x40)(texture, level, &locked, nullptr, 0) < 0) return 0;
    const Word result = copy_texture_level(bitmap, locked.pixels, x_scale, y_scale, locked.pitch, format);
    texture = load<void*>(record, 0x92);
    method<UnlockRect>(texture, 0x44)(texture, level);
    return result;
}

} // namespace nr::graphics
