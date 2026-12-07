#pragma once

#include <cstdint>

#if defined(_WIN32) && (!defined(_MSC_VER) || defined(__clang__) || !defined(_M_IX86))
#error These controls require the MSVC x86 inline assembler.
#endif

namespace nr2003::menus {
struct LayoutCursor;

extern void* const layout_text_control_sprite_table_006f93c8[37];
extern void* const layout_text_control_table_006f9460[38];
extern void* const layout_decimal_control_table_006f9570[38];

void* __fastcall initialize_layout_control_00600170(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t);
void* __fastcall initialize_layout_control_00601bf0(void*, void*, LayoutCursor*);
void __fastcall dispose_layout_text_control_00600680(void*, void*);
void __fastcall trim_layout_text_sprite_005ffc90(void*, void*);
void __fastcall set_layout_text_sprite_cursor_00600020(void*, void*, std::int32_t);
std::int32_t __fastcall hit_layout_text_sprite_006000a0(void*, void*, std::int32_t, std::int32_t);
void __fastcall enable_layout_text_control_sprite_cursor_006000e0(void*, void*);
void __fastcall disable_layout_text_control_sprite_cursor_006000f0(void*, void*);
std::uint8_t** __fastcall find_layout_text_control_key_00602d70(void*, void*, std::uint8_t**, const std::uint8_t*);
std::uint8_t** __fastcall layout_text_control_byte_vector_end_00602e60(void*, void*, std::uint8_t**);

// The sprite methods occupy +04, +54, +78 and +90 of 006F93C8.
void* __fastcall destroy_layout_text_control_sprite_00602b80(void*, void*, std::uint32_t);
void __fastcall draw_layout_text_control_sprite_005ffcf0(void*, void*, std::int32_t, std::int32_t);
std::uint32_t __fastcall set_layout_text_control_sprite_color_00602b70(void*, void*, std::uint32_t);
void __fastcall reflow_layout_text_control_sprite_005ffc00(void*, void*);

// Outer methods in their relative order in 006F9460.
void* __fastcall destroy_layout_text_control_00602bb0(void*, void*, std::uint32_t);
std::uint32_t __fastcall dispatch_layout_text_control_00600c00(void*, void*, void*);
std::uint32_t __fastcall focus_layout_text_control_00600df0(void*, void*);
void __fastcall unfocus_layout_text_control_00600ee0(void*, void*, void*);
std::uint8_t __fastcall layout_text_control_flag_ce_00602ad0(void*, void*);
std::uint8_t __fastcall layout_text_control_flag_cf_00602ae0(void*, void*);
std::uint32_t __fastcall bind_layout_text_control_00602b50(void*, void*, std::uint32_t);
void __fastcall configure_layout_text_control_00601970(void*, void*);
void __fastcall forward_layout_text_control_00602b10(void*, void*, const char*);
std::int32_t __fastcall read_layout_text_control_number_00602b30(void*, void*, std::int32_t*);
char* __fastcall read_layout_text_control_00602b20(void*, void*, char**);
void __fastcall update_layout_text_control_color_00600d80(void*, void*);
void __fastcall update_disabled_layout_text_control_color_00600d40(void*, void*);
char* __fastcall layout_text_control_text_00602af0(void*, void*);
char* __fastcall layout_text_control_edit_text_00602b00(void*, void*);
void __fastcall set_layout_text_control_wide_00600940(void*, void*, const std::uint16_t*);
void __fastcall set_layout_text_control_006008b0(void*, void*, const char*);
void __fastcall replace_layout_text_control_wide_00600ac0(void*, void*, const std::uint16_t*);
void __fastcall replace_layout_text_control_00600a10(void*, void*, const char*);
void __fastcall notify_layout_text_control_00600bd0(void*, void*);
std::uint32_t __fastcall insert_layout_text_control_byte_00601830(void*, void*, std::uint32_t);
std::uint32_t __fastcall erase_layout_text_control_byte_006018f0(void*, void*, std::int32_t);

// Decimal overrides: +04, +74 and +80 of 006F9570.
void* __fastcall destroy_layout_decimal_control_00602d20(void*, void*, std::uint32_t);
char* __fastcall layout_decimal_control_text_00601de0(void*, void*);
void __fastcall set_layout_decimal_control_text_00601d20(void*, void*, const char*);
} // namespace nr2003::menus
