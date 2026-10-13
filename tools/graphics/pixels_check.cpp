#include "graphics/pixels.h"

#include <cassert>
#include <cstring>

int main() {
    std::uint8_t storage[16];
    nr::graphics::PixelSurface surface{3, 2, 2, 7, storage, sizeof(storage)};
    std::uint8_t output[4];
    for (std::uint32_t value = 0; value != 65536; ++value) {
        std::memset(storage, 0x55, sizeof(storage));
        const auto pixel = static_cast<std::uint16_t>(value);
        std::memcpy(storage + 9, &pixel, sizeof(pixel));
        assert(surface.read_rgb565(output, 1, 1) == output);
        assert(output[0] == (value % 32) * 8 + (value % 32) / 4);
        assert(output[1] == ((value / 32) % 64) * 4 + ((value / 32) % 64) / 16);
        assert(output[2] == (value / 2048) * 8 + (value / 2048) / 4);
        assert(output[3] == 255);
        const std::uint32_t color = output[0] | (std::uint32_t{output[1]} << 8)
            | (std::uint32_t{output[2]} << 16) | (std::uint32_t{output[3]} << 24);
        surface.write_rgb565(color, 1, 1);
        std::uint16_t actual;
        std::memcpy(&actual, storage + 9, sizeof(actual));
        assert(actual == pixel);
        for (unsigned i = 0; i != sizeof(storage); ++i) {
            if (i != 9 && i != 10) assert(storage[i] == 0x55);
        }
    }
    surface.write_rgb565(0x01f90707, 0, 0);
    std::uint16_t actual;
    std::memcpy(&actual, storage, sizeof(actual));
    assert(actual == 0xf820);

    for (std::uint32_t format = 3; format <= 5; ++format) {
        surface.format = format;
        for (std::uint32_t value = 0; value != 65536; ++value) {
            std::memset(storage, 0x55, sizeof(storage));
            const auto pixel = static_cast<std::uint16_t>(value);
            std::memcpy(storage + 9, &pixel, sizeof(pixel));
            assert(surface.read_color(output, 1, 1) == output);
            if (format == 3) {
                assert(output[0] == (value % 32) * 8 + (value % 32) / 4);
                assert(output[1] == ((value / 32) % 64) * 4 + ((value / 32) % 64) / 16);
                assert(output[2] == (value / 2048) * 8 + (value / 2048) / 4);
                assert(output[3] == 255);
            } else if (format == 4) {
                for (unsigned channel = 0; channel != 3; ++channel) {
                    const auto component = (value >> (channel * 5)) & 31;
                    assert(output[channel] == component * 8 + component / 4);
                }
                assert(output[3] == (value / 32768) * 255);
            } else {
                for (unsigned channel = 0; channel != 4; ++channel) {
                    assert(output[channel] == ((value >> (channel * 4)) & 15) * 17);
                }
            }
            const std::uint32_t color = output[0] | (std::uint32_t{output[1]} << 8)
                | (std::uint32_t{output[2]} << 16) | (std::uint32_t{output[3]} << 24);
            surface.write_color(color, 1, 1);
            std::memcpy(&actual, storage + 9, sizeof(actual));
            assert(actual == value);
            for (unsigned i = 0; i != sizeof(storage); ++i) {
                if (i != 9 && i != 10) assert(storage[i] == 0x55);
            }
        }
    }

    for (std::uint32_t format = 6; format <= 9; ++format) {
        surface.format = format;
        for (std::uint32_t value = 0; value != 256; ++value) {
            std::memset(storage, 0x55, sizeof(storage));
            const std::uint32_t color = value | ((255 - value) << 8) | ((value ^ 0x5a) << 16)
                | ((value ^ 0xa5) << 24);
            const auto size = format == 6 ? 3U : format == 7 ? 4U : 1U;
            const auto offset = surface.stride + size;
            surface.write_color(color, 1, 1);
            assert(surface.read_color(output, 1, 1) == output);
            if (format == 6 || format == 7) {
                assert(output[0] == value);
                assert(output[1] == 255 - value);
                assert(output[2] == (value ^ 0x5a));
                assert(output[3] == (format == 6 ? 255 : value ^ 0xa5));
                assert(storage[offset] == (format == 6 ? value ^ 0x5a : value));
                assert(storage[offset + 1] == 255 - value);
                assert(storage[offset + 2] == (format == 6 ? value : value ^ 0x5a));
            } else {
                assert(storage[offset] == (format == 8 ? value ^ 0x5a : value ^ 0xa5));
                for (unsigned channel = 0; channel != 3; ++channel) {
                    assert(output[channel] == (format == 8 ? value ^ 0x5a : 255));
                }
                assert(output[3] == (format == 8 ? 255 : value ^ 0xa5));
            }
            for (unsigned i = 0; i != sizeof(storage); ++i) {
                if (i < offset || i >= offset + size) assert(storage[i] == 0x55);
            }
        }
    }

    surface.format = 4;
    surface.write_color(0x7fff0707, 0, 0);
    std::memcpy(&actual, storage, sizeof(actual));
    assert(actual == 0x7c00);
    surface.write_color(0x80ff0707, 0, 0);
    std::memcpy(&actual, storage, sizeof(actual));
    assert(actual == 0xfc00);
    surface.format = 5;
    surface.write_color(0x8f7f6f5f, 0, 0);
    std::memcpy(&actual, storage, sizeof(actual));
    assert(actual == 0x8765);

    surface.pixels = nullptr;
    const std::uint32_t unsupported[] = {0, 1, 2, 10, 11, 12, 17, 0xffffffff};
    for (const auto format : unsupported) {
        surface.format = format;
        surface.write_color(0xffffffff, -1, -1);
        assert(surface.read_color(output, -1, -1) == output);
        assert(output[0] == 0 && output[1] == 0 && output[2] == 0 && output[3] == 255);
    }
}
