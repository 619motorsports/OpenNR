#include "menu_flag.h"

namespace nr2003 {
namespace menus {

void set_byte_00489120(std::uint8_t* menu) {
    menu[0x59] = 1;
}

}
}
