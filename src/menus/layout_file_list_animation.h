#pragma once
#include <cstdint>
namespace nr2003::menus {
extern const float file_list_animation_step_006f9754;
extern const float file_list_animation_low_006f9758;
extern const float file_list_animation_bias_006f975c;
extern const float file_list_animation_high_006f9760;
std::uint32_t __fastcall advance_file_list_visibility_00606a30(void*, void*, std::uint32_t);
std::uint32_t __fastcall clip_row_list_children_00605d60(void*, void*, const std::uint32_t*);
}
