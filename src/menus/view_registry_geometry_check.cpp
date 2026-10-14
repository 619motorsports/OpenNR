#include "view_registry_geometry.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_view_registry_geometry() {
    alignas(4) std::uint8_t saved_fpu[108];
    __asm {
        lea eax, saved_fpu
        fnsave [eax]
    }
    std::uint32_t aspect_bits = 0;
    std::memcpy(&aspect_bits, &registry_aspect_limit_006f8e34, 4);
    assert(aspect_bits == 0x3FAB851F);
    struct Case { std::int32_t left, top, right, bottom, expected_right; };
    const Case cases[] = {
        {10, 20, 110, 120, 110},
        {0, 0, 134, 100, 134},
        {0, 0, 136, 100, 133},
        {10, 20, 610, 320, 410},
        {10, 20, 611, 320, 410},
        {0, 0, -134, 100, -134},
        {0, 0, -135, -100, -133}
    };
    struct Storage { std::uint8_t before; ViewRegistry registry; std::uint8_t after; } storage{};
    storage.before = 0xA5;
    storage.after = 0x5A;
    storage.registry.flag_10 = 0xFE;
    storage.registry.flag_241f = 0xFF;
    storage.registry.value_2424 = 0xDEADBEEF;
    for (const auto& input : cases) {
        auto expected = storage.registry;
        expected.rectangle[0] = input.left;
        expected.rectangle[1] = input.top;
        expected.rectangle[2] = input.expected_right;
        expected.rectangle[3] = input.bottom;
        set_registry_rectangle_00610a70(&storage.registry, nullptr,
            input.left, input.top, input.right, input.bottom);
        assert(std::memcmp(&storage.registry, &expected, sizeof(expected)) == 0);
        assert(storage.before == 0xA5 && storage.after == 0x5A);
    }
    __asm {
        lea eax, saved_fpu
        frstor [eax]
    }
}

}
