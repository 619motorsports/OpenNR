#include "../platform/msvc_alias.h"
#include "renderer_texture_image.h"
#include "core/x87_trig.h"
#include "menus/bff_input.h"
#include "server_startup_image.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern void* renderer_00f5d8e4;
namespace {
using Surface = nr::graphics::PixelSurface;
auto& renderer = static_cast<void* volatile&>(renderer_00f5d8e4);
constexpr auto read_surface = read_startup_surface_005eb440;
constexpr auto skip_surface = skip_startup_surface_005eb4d0;
}
#else
namespace nr2003::menus {
namespace {
using Surface = void;
auto& renderer = static_cast<void* volatile&>(renderer_00f5e874);
constexpr auto read_surface = read_main_surface_005eb930;
constexpr auto skip_surface = skip_main_surface_005eb9c0;
}
#endif

namespace {
#pragma pack(push, 1)
struct MipHeader {
    std::uint16_t version;
    std::uint8_t reserved;
    std::uint8_t axis_flags;
    std::uint32_t width_exponent, height_exponent, reserved_word, levels, format;
    float mip_bias;
    std::uint8_t use_alpha, alpha_mode;
    std::uint16_t tail;
};

template<class T> struct PackedCell { T value; };
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(MipHeader) == 32 && offsetof(MipHeader, mip_bias) == 0x18), "");

template<class T> volatile T& image_field(void* image, unsigned offset) {
    return reinterpret_cast<volatile PackedCell<T>*>(static_cast<std::uint8_t*>(image) + offset)->value;
}

constexpr float zero = 0.0f, one = 1.0f;
}

// Main 005EA270..005EA45E / Server 005E9D80..005E9F6E.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(noinline) std::uint32_t __fastcall read_texture_surfaces_005e9d80(
#else
__declspec(noinline) std::uint32_t __fastcall read_texture_surfaces_005ea270(
#endif
    void* image, void*, PapyFile* file, std::uint32_t) {
    using Word = std::uint32_t;
    volatile MipHeader header{};
    auto* bytes = reinterpret_cast<std::uint8_t*>(const_cast<MipHeader*>(&header));
    auto* stream = reinterpret_cast<::PapyFile*>(file);
    if (::_fileReadExact(stream, bytes, 2) != 1) return 0;
    const auto version = header.version;
    if (version != 2 && version != 3 && version != 4) return 0;
    if (::_fileReadExact(stream, bytes + 2, 30) != 1) return 0;

    auto* const allocation_home = static_cast<void* volatile*>(_AddressOfReturnAddress()) + 2;
    auto& skipped = image_field<Word>(image, 0x3d);
    if (*reinterpret_cast<const volatile std::uint8_t*>(allocation_home)) {
        long double bias = 0.0L;
        if (auto* device = renderer) {
            using MipBias = long double (__fastcall*)(void*, void*);
            auto* table = *static_cast<void***>(device);
            bias = reinterpret_cast<MipBias>(table[0xf0 / sizeof(void*)])(device, table);
        }
        bias = nr2003::core::binding_subtract_float(bias, header.mip_bias);
        skipped = 0;
        using nr2003::core::X87Order;
        using nr2003::core::binding_compare_float;
        if (binding_compare_float(bias, zero) == X87Order::greater) {
            auto width = header.width_exponent;
            auto height = header.height_exponent;
            auto levels = header.levels;
            while (static_cast<std::int32_t>(levels) > 1 &&
                   static_cast<std::int32_t>(width) > 2 && static_cast<std::int32_t>(height) > 2) {
                bias = nr2003::core::binding_subtract_float(bias, one);
                --levels;
                --width;
                --height;
                skipped = skipped + 1u;
                if (binding_compare_float(bias, zero) != X87Order::greater) break;
            }
            header.height_exponent = height;
            header.width_exponent = width;
            header.levels = levels;
        }
    }

    if (::_memAlloc(const_cast<void**>(allocation_home), header.levels * 4u) == 0) return 0;
    auto* surfaces = static_cast<Surface**>(*allocation_home);
    if (!surfaces) return 0;
    auto levels = header.levels;
    for (Word i = 0; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(levels); ++i) {
        surfaces[i] = nullptr;
        levels = header.levels;
    }

    auto& surface_array = image_field<Surface**>(image, 0x30);
    surface_array = surfaces;
    const auto width = Word{1} << (header.width_exponent & 31u);
    const auto height = header.height_exponent;
    image_field<Word>(image, 0x28) = levels;
    image_field<Word>(image, 0x1c) = width;
    image_field<Word>(image, 0x20) = Word{1} << (height & 31u);
    const auto flags = header.axis_flags;
    image_field<std::uint16_t>(image, 0x26) = (flags >> 1) & 1u;
    image_field<Word>(image, 0x35) = image_field<Word>(const_cast<MipHeader*>(&header), 0x18);
    const auto use_alpha = header.use_alpha;
    const auto alpha_mode = header.alpha_mode;
    image_field<std::uint16_t>(image, 0x24) = flags & 1u;
    image_field<Word>(image, 0x2c) = header.format;
    image_field<std::uint8_t>(image, 0x41) = alpha_mode;
    image_field<std::uint8_t>(image, 0x34) = use_alpha != 0;

    for (auto i = static_cast<std::int32_t>(levels - 1u); i >= 0; --i) {
        if (read_surface(surface_array + i, file) != 1) return 0;
    }
    for (Word i = 0; static_cast<std::int32_t>(i) < static_cast<std::int32_t>(skipped); ++i) {
        if (skip_surface(file) != 1) return 0;
    }
    return 1;
}

}
