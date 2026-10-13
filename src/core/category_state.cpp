#include "series_selection.h"

namespace nr2003 {
namespace core {

CategoryState category_state_00d9568c{category_table_006f6d8c, 0};

std::int32_t __thiscall CategoryState::set_category_005995a0(std::int32_t value) {
    using Validate = std::uint8_t (__thiscall*)(CategoryState*, std::int32_t);
    if (reinterpret_cast<Validate>(table[0x1C / 4])(this, value) != 0) {
        category = value;
        return 1;
    }
    return 0;
}

std::int32_t __thiscall CategoryState::valid_category_005996f0(std::int32_t value) {
    return value >= 0 && value < 4 ? 1 : 0;
}

}
}
