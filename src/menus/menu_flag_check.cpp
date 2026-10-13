#include "menu_flag.h"

#include <array>
#include <cassert>

namespace nr2003 {
namespace menus {

void check_set_byte_00489120() {
    std::array<std::uint8_t, 0x6A> menu;
    menu.fill(0xA5);
    set_byte_00489120(menu.data());
    for (std::size_t i = 0; i < menu.size(); ++i) {
        assert(menu[i] == (i == 0x59 ? 1 : 0xA5));
    }
    menu[0x59] = 0;
    set_byte_00489120(menu.data());
    assert(menu[0x59] == 1);
}

}
}
