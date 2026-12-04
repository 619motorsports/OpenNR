#pragma once

#include "profile_layout.h"

namespace nr2003::menus {
extern void *const layout_layered_text_sprite_table_006fa700[30];
extern void *const layout_control_table_006f9a30[29];
extern void *const layout_button_base_table_006f94f8[];
extern void *const layout_button_list_table_006f9cf8[33];
extern void *const layout_button_table_006f9d80[33];
extern void *const layout_label_button_table_006f9e08[33];
extern void *const layout_text_control_table_006fa130[32];
extern void *const layout_rectangle_control_table_006fa230[31];
extern void *const layout_bitmap_control_table_006fa2b0[36];
extern void *const layout_empty_control_table_006fa340[31];
extern void *const layout_text_sprite_table_006fa528[37];
extern void *const layout_rectangle_sprite_table_006fa5c0[28];
extern void *const layout_bitmap_sprite_table_006fa698[26];
extern void *const layout_empty_sprite_table_006fa0c8[26];
extern const char layout_sound_directory_00756498[];
extern const char layout_second_sound_directory_007564a0[];
extern const char layout_font_directory_007565bc[];
extern const std::uint32_t layout_font_suffix_007565c4[];
extern const std::uint8_t layout_font_suffix_tail_007565c8[];
extern const char layout_text_sprite_name_0075660c[];
extern const char layout_rectangle_sprite_name_00756620[];
extern const char layout_bitmap_sprite_name_0075662c[];
extern const char layout_scaled_bitmap_sprite_name_0075663c[];
extern const char layout_color_format_00755e44[];
extern const char layout_missing_text_00755dec[];
extern std::uint8_t layout_missing_text_enabled_00f72795[];

void *__fastcall initialize_layout_base_00609880(void *, void *,
                                                 LayoutCursor *);
void *__fastcall initialize_layout_button_base_0061abf0(void *, void *,
                                                        LayoutCursor *);
void *__fastcall initialize_layout_button_list_0060ac10(void *, void *,
                                                        LayoutCursor *);
void *__fastcall initialize_layout_control_0060b460(void *, void *,
                                                    LayoutCursor *);
void *__fastcall initialize_layout_control_00613bb0(void *, void *,
                                                    LayoutCursor *);
void *__fastcall initialize_layout_control_00613e10(void *, void *,
                                                    LayoutCursor *);
void *__fastcall initialize_layout_control_00613f50(void *, void *,
                                                    LayoutCursor *,
                                                    std::uint32_t);
void *__fastcall initialize_layout_control_006143c0(void *, void *,
                                                    LayoutCursor *);
void __fastcall apply_layout_text_color_00613d00(void *, void *);
void __fastcall enable_layout_identity_00609c90(void *, void *, std::uint32_t);
void *__fastcall initialize_layout_text_sprite_00615260(
    void *, void *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, const char *);
void *__fastcall
initialize_layout_rectangle_sprite_00615640(void *, void *, std::uint32_t,
                                            std::uint32_t, std::uint32_t,
                                            std::uint32_t, std::uint32_t);
void *__fastcall
initialize_layout_bitmap_sprite_00615880(void *, void *, std::uint32_t,
                                         std::uint32_t, std::uint32_t,
                                         std::uint32_t, void *);
void *__fastcall initialize_layout_scaled_bitmap_sprite_00615940(
    void *, void *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    void *, std::uint32_t, std::uint32_t);
void *__fastcall initialize_layout_empty_sprite_00613980(
    void *, void *, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
void *__fastcall load_layout_font_00612040(ResourceManager *, void *,
                                           const char *);
std::uint32_t __fastcall set_layout_text_id_006153b0(void *, void *,
                                                     std::uint32_t);
std::uint32_t __fastcall auto_size_layout_text_00615520(void *, void *);
void *__cdecl parse_layout_color_005fa970(void *, const char *);
// Method-only view, not the native object layout.
struct LayoutRectangleView {
  void *__thiscall initialize_layout_rectangle_00486b00(std::uint32_t,
                                                        std::uint32_t,
                                                        std::uint32_t,
                                                        std::uint32_t);
};
std::uint32_t __fastcall translate_layout_text_005f9730(void *, void *,
                                                        std::uint32_t,
                                                        std::uint16_t *,
                                                        std::uint32_t);
} // namespace nr2003::menus
