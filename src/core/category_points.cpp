#include "series_selection.h"

#include "method_address.h"

namespace nr2003::core {

std::int32_t category_points_00750e58[4][50] = {
    {175, 170, 165, 160, 155, 150, 146, 142, 138, 134, 130, 127, 124, 121, 118, 115, 112,
     109, 106, 103, 100, 97, 94, 91, 88, 85, 82, 79, 76, 73, 70, 67, 64, 61, 58, 55,
     52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 22, 19, 16, 13},
    {175, 170, 165, 160, 155, 150, 146, 142, 138, 134, 130, 127, 124, 121, 118, 115, 112,
     109, 106, 103, 100, 97, 94, 91, 88, 85, 82, 79, 76, 73, 70, 67, 64, 61, 58, 55,
     52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 22, 19, 16, 13},
    {175, 170, 165, 160, 155, 150, 146, 142, 138, 134, 130, 127, 124, 121, 118, 115, 112,
     109, 106, 103, 100, 97, 94, 91, 88, 85, 82, 79, 76, 73, 70, 67, 64, 61, 58, 55,
     52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 22, 19, 16, 13},
    {175, 170, 165, 160, 155, 150, 146, 142, 138, 134, 130, 127, 124, 121, 118, 115, 112,
     109, 106, 103, 100, 97, 94, 91, 88, 85, 82, 79, 76, 73, 70, 67, 64, 61, 58, 55,
     52, 49, 46, 43, 40, 37, 34, 31, 28, 25, 22, 19, 16, 13}
};
std::int32_t category_bonus_00751178[4] = {5, 5, 5, 5};
std::int32_t category_flag_bonus_00751188[4] = {5, 5, 5, 5};
std::int32_t category_values_00751198[4] = {43, 43, 43, 43};

void* category_table_006f6d8c[9] = {
    method_address(&CategoryState::points_00599630),
    method_address(&CategoryState::current_points_00599610),
    method_address(&CategoryState::value_005995e0),
    method_address(&CategoryState::current_value_005995d0),
    method_address(&CategoryState::position_points_00599690),
    method_address(&CategoryState::bonus_points_005996b0),
    method_address(&CategoryState::flag_points_005996d0),
    method_address(&CategoryState::valid_category_005996f0),
    method_address(&CategoryState::valid_position_00599710)
};

std::int32_t __thiscall CategoryState::points_00599630(std::int32_t value, std::int32_t position,
                                                     std::int32_t bonus, std::int32_t flag) {
    using Validate = std::uint8_t (__thiscall*)(CategoryState*, std::int32_t);
    using Points = std::int32_t (__thiscall*)(CategoryState*, std::int32_t, std::int32_t);
    if (reinterpret_cast<Validate>(table[7])(this, value) == 0 ||
        reinterpret_cast<Validate>(table[8])(this, position) == 0) {
        return 0;
    }
    std::uint32_t result = static_cast<std::uint32_t>(
        reinterpret_cast<Points>(table[4])(this, value, position));
    result += static_cast<std::uint32_t>(reinterpret_cast<Points>(table[5])(this, value, bonus));
    result += static_cast<std::uint32_t>(reinterpret_cast<Points>(table[6])(this, value, flag));
    return static_cast<std::int32_t>(result);
}

std::int32_t __thiscall CategoryState::current_points_00599610(std::int32_t position,
                                                              std::int32_t bonus, std::int32_t flag) {
    using Points = std::int32_t (__thiscall*)(CategoryState*, std::int32_t, std::int32_t,
                                             std::int32_t, std::int32_t);
    return reinterpret_cast<Points>(table[0])(this, category, position, bonus, flag);
}

std::int32_t __thiscall CategoryState::value_005995e0(std::int32_t value) {
    using Validate = std::uint8_t (__thiscall*)(CategoryState*, std::int32_t);
    return reinterpret_cast<Validate>(table[7])(this, value) != 0 ? category_values_00751198[value] : -1;
}

std::int32_t __thiscall CategoryState::current_value_005995d0() {
    using Value = std::int32_t (__thiscall*)(CategoryState*, std::int32_t);
    return reinterpret_cast<Value>(table[2])(this, category);
}

std::int32_t __thiscall CategoryState::position_points_00599690(std::int32_t value,
                                                              std::int32_t position) {
    return category_points_00750e58[value][position];
}

std::int32_t __thiscall CategoryState::bonus_points_005996b0(std::int32_t value,
                                                          std::int32_t bonus) {
    return bonus != 0 ? category_bonus_00751178[value] : 0;
}

std::int32_t __thiscall CategoryState::flag_points_005996d0(std::int32_t value,
                                                         std::int32_t flag) {
    return static_cast<std::uint8_t>(flag) != 0 ? category_flag_bonus_00751188[value] : 0;
}

std::int32_t __thiscall CategoryState::valid_position_00599710(std::int32_t position) {
    return position >= 0 && position < 50 ? 1 : 0;
}

}
