#include "view_manager.h"

#include <cassert>
#include <cstring>
#include <initializer_list>

namespace nr2003::menus {

void check_view_primitives() {
    struct { std::uint8_t before; ViewManager view; std::uint8_t after; } storage;
    std::memset(&storage, 0xA5, sizeof(storage));
    assert(initialize_view_0060ec90(&storage.view, nullptr) == &storage.view);
    unsigned char expected[0x3A]{};
    expected[0x10] = 1;
    const float one = 1.0f;
    for (unsigned offset : {0x16u, 0x1Au, 0x1Eu, 0x22u})
        std::memcpy(expected + offset, &one, sizeof(one));
    assert(std::memcmp(&storage.view, expected, sizeof(expected)) == 0);
    assert(storage.before == 0xA5 && storage.after == 0xA5);
    storage.view.ready = 0xFE;
    assert(view_ready_0060eed0(&storage.view, nullptr) == 0xFE);
    storage.view.value_00 = 0xFEDCBA98;
    assert(view_value_0060ef00(&storage.view, nullptr) == 0xFEDCBA98);
    mark_view_dirty_0060eee0(&storage.view, nullptr);
    assert(storage.view.dirty == 1);
    ViewManager unchanged = storage.view;
    view_noop_0060eef0(&storage.view, nullptr, 0xFFFFFFFF);
    assert(std::memcmp(&storage.view, &unchanged, sizeof(unchanged)) == 0);
    const auto saved = view_flag_00f72884;
    view_flag_00f72884 = 0x81;
    assert(view_flag_0060ef10() == 0x81);
    view_flag_00f72884 = saved;
}

}
