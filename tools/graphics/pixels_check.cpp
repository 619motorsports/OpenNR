#include "graphics/pixels.h"

#include <cassert>
#include <cstring>

int main() {
    std::uint8_t storage[16];
    nr::graphics::PixelSurface surface{{}, 7, storage};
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
}
