#include "main_bitmap.h"
#include "pixels.h"

#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>

namespace nr2003::menus {

void check_main_bitmap_pixels() {
    using Write = void (__fastcall*)(void*, void*, std::uint32_t, std::int32_t, std::int32_t);
    const Write writers[] = {
        write_bitmap_rgb565_005d54f0, write_bitmap_argb1555_005d5540, write_bitmap_argb4444_005d55a0,
        write_bitmap_rgb_005d7720, write_bitmap_bgra_005d54c0, write_bitmap_intensity_005d74e0,
        write_bitmap_alpha_005d5600
    };
    for (std::uint32_t format = 3; format <= 9; ++format) {
        for (unsigned channel = 0; channel < 4; ++channel) {
            for (std::uint32_t value = 0; value < 256; ++value) {
                const auto color = (0x7fc18346u & ~(255u << (channel * 8))) | (value << (channel * 8));
                std::array<std::uint8_t, 64> reference;
                reference.fill(0xa5);
                auto direct = reference;
                auto dispatched = reference;
                nr::graphics::PixelSurface original{format, 3, 2, 17, reference.data() + 1, 34};
                auto leaf = original;
                auto generic = original;
                leaf.pixels = direct.data() + 1;
                generic.pixels = dispatched.data() + 1;
                original.write_color(color, 1, 1);
                writers[format - 3](&leaf, nullptr, color, 1, 1);
                write_bitmap_color_005d7500(&generic, nullptr, color, 1, 1);
                assert(direct == reference);
                assert(dispatched == reference);
            }
        }
    }
    const auto reference_copy = [](std::uint8_t* output, const std::uint8_t* input) {
        output[0] = input[0];
        output[1] = input[1];
        const auto alpha = input[3];
        output[2] = input[2];
        output[3] = alpha;
    };
    for (unsigned source = 0; source < 5; ++source) {
        for (unsigned destination = 0; destination < 5; ++destination) {
            std::array<std::uint8_t, 8> actual{3, 19, 31, 47, 71, 89, 113, 137};
            auto expected = actual;
            reference_copy(expected.data() + destination, expected.data() + source);
            [[maybe_unused]] auto* const copied = reinterpret_cast<BitmapColorView*>(actual.data() + destination)->copy_bitmap_color_00446e70(actual.data() + source);
            assert(copied == actual.data() + destination);
            assert(actual == expected);
        }
    }
}

}
