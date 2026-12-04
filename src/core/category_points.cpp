#include "series_selection.h"


#if defined(NR2003_SERVER_FOREGROUND)
#define CATEGORY_PROFILE(main, server) server
namespace nr2003::server {
#else
#define CATEGORY_PROFILE(main, server) main
namespace nr2003::core {
#endif

std::int32_t CATEGORY_PROFILE(category_points_00750e58, category_points_0074fec0)[4][50] = {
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
std::int32_t CATEGORY_PROFILE(category_bonus_00751178, category_bonus_007501e0)[4] = {5, 5, 5, 5};
std::int32_t CATEGORY_PROFILE(category_flag_bonus_00751188, category_flag_bonus_007501f0)[4] = {5, 5, 5, 5};
std::int32_t CATEGORY_PROFILE(category_values_00751198, category_values_00750200)[4] = {43, 43, 43, 43};

#undef CATEGORY_PROFILE


#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __thiscall CategoryState::points_00599140(std::int32_t value,
                                                     std::int32_t position,
                                                     std::int32_t bonus, std::int32_t flag) {
    if (static_cast<std::uint8_t>((this->*methods->valid_category)(value)) == 0 ||
        static_cast<std::uint8_t>((this->*methods->valid_position)(position)) == 0) {
        return 0;
    }
    std::uint32_t result = static_cast<std::uint32_t>(
        (this->*methods->position_points)(value, position));
    result += static_cast<std::uint32_t>((this->*methods->bonus_points)(value, bonus));
    result += static_cast<std::uint32_t>((this->*methods->flag_points)(value, flag));
    return static_cast<std::int32_t>(result);
}

std::int32_t __thiscall CategoryState::current_points_00599120(std::int32_t position,
                                                             std::int32_t bonus,
                                                             std::int32_t flag) {
    const volatile CategoryState* const state = this;
    const volatile CategoryMethods* const dispatch = state->methods;
    const auto value = state->category;
    const auto target = dispatch->points;
    return (this->*target)(value, position, bonus, flag);
}

std::int32_t __thiscall CategoryState::value_005990f0(std::int32_t value) {
    return static_cast<std::uint8_t>((this->*methods->valid_category)(value)) != 0
        ? category_values_00750200[value] : -1;
}

std::int32_t __thiscall CategoryState::current_value_005990e0() {
    const volatile CategoryState* const state = this;
    const auto value = state->category;
    const volatile CategoryMethods* const dispatch = state->methods;
    const auto target = dispatch->value;
    return (this->*target)(value);
}

std::int32_t __thiscall CategoryState::position_points_005991a0(std::int32_t value,
                                                              std::int32_t position) {
    return category_points_0074fec0[value][position];
}

std::int32_t __thiscall CategoryState::bonus_points_005991c0(std::int32_t value,
                                                           std::int32_t bonus) {
    return bonus != 0 ? category_bonus_007501e0[value] : 0;
}

std::int32_t __thiscall CategoryState::flag_points_005991e0(std::int32_t value,
                                                          std::int32_t flag) {
    return static_cast<std::uint8_t>(flag) != 0 ? category_flag_bonus_007501f0[value] : 0;
}

std::int32_t __thiscall CategoryState::valid_category_00599200(std::int32_t value) {
    return value >= 0 && value < 4 ? 1 : 0;
}

std::int32_t __thiscall CategoryState::valid_position_00599220(std::int32_t position) {
    return position >= 0 && position < 50 ? 1 : 0;
}
#else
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
#endif

}
