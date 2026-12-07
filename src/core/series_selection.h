#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>

namespace nr2003 {
namespace core {

struct CategoryState {
  void **table;
  std::int32_t category;
  CategoryState *__thiscall initialize_00599560(std::int32_t value);
  void __thiscall reset_table_00599590();
  std::int32_t __thiscall set_category_005995a0(std::int32_t category);
  std::int32_t __thiscall valid_category_005996f0(std::int32_t category);
  std::int32_t __thiscall points_00599630(std::int32_t value,
                                          std::int32_t position,
                                          std::int32_t bonus,
                                          std::int32_t flag);
  std::int32_t __thiscall current_points_00599610(std::int32_t position,
                                                  std::int32_t bonus,
                                                  std::int32_t flag);
  std::int32_t __thiscall value_005995e0(std::int32_t value);
  std::int32_t __thiscall current_value_005995d0();
  std::int32_t __thiscall position_points_00599690(std::int32_t value,
                                                   std::int32_t position);
  std::int32_t __thiscall bonus_points_005996b0(std::int32_t value,
                                                std::int32_t bonus);
  std::int32_t __thiscall flag_points_005996d0(std::int32_t value,
                                               std::int32_t flag);
  std::int32_t __thiscall valid_position_00599710(std::int32_t position);
};

NR_ASSERT_LAYOUT_32((sizeof(CategoryState) == 8), "Category state prefix size");
NR_ASSERT_LAYOUT_32((offsetof(CategoryState, category) == 4), "Category value offset");
extern void *category_table_006f6d8c[9];
extern CategoryState category_state_00d9568c;
extern std::int32_t category_points_00750e58[4][50];
extern std::int32_t category_bonus_00751178[4];
extern std::int32_t category_flag_bonus_00751188[4];
extern std::int32_t category_values_00751198[4];
void __cdecl initialize_category_00599520();
void __cdecl initialize_category_state_00599530();
std::int32_t __cdecl register_category_cleanup_00599540();
void __cdecl cleanup_category_state_00599550();
void check_category_points();
void __cdecl clear_cars_0056c870();
std::int32_t __cdecl select_series_0056c050(std::int32_t index);
std::int32_t __cdecl find_series_directory_0056c190(const char *directory,
                                                    std::int32_t *index);
std::int32_t __cdecl compare_strings_006c6530(const char *left,
                                              const char *right);

} // namespace core
} // namespace nr2003

namespace nr2003::server {

struct CategoryMethods;

struct CategoryState {
  const CategoryMethods *methods;
  std::int32_t category;

  std::int32_t __thiscall points_00599140(std::int32_t value,
                                          std::int32_t position,
                                          std::int32_t bonus,
                                          std::int32_t flag);
  std::int32_t __thiscall current_points_00599120(std::int32_t position,
                                                  std::int32_t bonus,
                                                  std::int32_t flag);
  std::int32_t __thiscall value_005990f0(std::int32_t value);
  std::int32_t __thiscall current_value_005990e0();
  std::int32_t __thiscall position_points_005991a0(std::int32_t value,
                                                   std::int32_t position);
  std::int32_t __thiscall bonus_points_005991c0(std::int32_t value,
                                                std::int32_t bonus);
  std::int32_t __thiscall flag_points_005991e0(std::int32_t value,
                                               std::int32_t flag);
  std::int32_t __thiscall valid_category_00599200(std::int32_t category);
  std::int32_t __thiscall valid_position_00599220(std::int32_t position);
  CategoryState *__thiscall initialize_00599070(std::int32_t value);
  void __thiscall reset_table_005990a0();
};

struct CategoryMethods {
  decltype(&CategoryState::points_00599140) points;
  decltype(&CategoryState::current_points_00599120) current_points;
  decltype(&CategoryState::value_005990f0) value;
  decltype(&CategoryState::current_value_005990e0) current_value;
  decltype(&CategoryState::position_points_005991a0) position_points;
  decltype(&CategoryState::bonus_points_005991c0) bonus_points;
  decltype(&CategoryState::flag_points_005991e0) flag_points;
  decltype(&CategoryState::valid_category_00599200) valid_category;
  decltype(&CategoryState::valid_position_00599220) valid_position;
};

NR_ASSERT_LAYOUT_32((sizeof(CategoryState) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(CategoryState, category) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(CategoryMethods) == 9 * sizeof(void *)), "");
NR_ASSERT_LAYOUT_32((offsetof(CategoryMethods, valid_category) == 0x1c), "");

} // namespace nr2003::server
