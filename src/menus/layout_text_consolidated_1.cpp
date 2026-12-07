#include "../platform/msvc_alias.h"
#include "layout_controls.h"
#include "bff_metrics.h"
#include "layout_text_methods.h"
#include "view_tables.h"
#include "layout_text_control_internal.h"
#include "layout_button_shared.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"

// === src/menus/layout_text_sprite.cpp ===
namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 006153B0..006153F3.
__declspec(noinline) std::uint32_t __fastcall set_layout_text_id_006153b0(void* sprite, void*, std::uint32_t identifier) {
    std::uint16_t text[4096];
    auto result = translate_layout_text_005f9730(layout_text_catalog_00f72794, nullptr, identifier, text, 0xFFF);
    if (result == 1) {
        result = reinterpret_cast<std::uint32_t(__thiscall*)(void*, const std::uint16_t*)>(
            field<void**>(sprite, 0)[0x68 / 4])(sprite, text);
    }
    return result;
}

// NR2003.exe 00615520..006155CE.
__declspec(noinline) std::uint32_t __fastcall auto_size_layout_text_00615520(void* sprite, void*) {
    auto* font = field<BffResource*>(sprite, 0x4F);
    if (!font) return 0;
    auto width = field<std::int32_t>(sprite, 0x67);
    bool measure = (width == 0);
    if (!measure && field<std::uint32_t>(sprite, 0x5F) == 2) {
        measure = field<const std::uint16_t*>(sprite, 0x47) != nullptr;
    }
    if (measure) {
        const auto mode = field<std::uint32_t>(sprite, 0x5F);
        const auto* text = field<const std::uint16_t*>(sprite, 0x47);
        width = text_width_005fa4d0(font, nullptr, text, 0, mode == 0 ? 1u : 0u);
    }
    const auto bottom = field<std::uint32_t>(font, 0x10);
    const auto top = field<std::uint32_t>(font, 0xC);
    const auto required = static_cast<std::int32_t>(bottom + top + 1u);
    if (required > field<std::int32_t>(sprite, 0x63)) {
        field<std::int32_t>(sprite, 0x63) = required;
    }
    const auto height = field<std::uint32_t>(sprite, 0x63);
    auto* table = field<void**>(sprite, 0);
    reinterpret_cast<void(__thiscall*)(void*, std::int32_t, std::uint32_t)>(
        table[0x24 / 4])(sprite, width, height);
    using MoveFn = std::uint32_t(__thiscall*)(void*, std::uint32_t, std::uint32_t);
    const auto mode = field<std::uint32_t>(sprite, 0x5F);
    if (mode == 0) {
        const auto y = field<std::uint32_t>(sprite, 0x5B);
        const auto x = field<std::uint32_t>(sprite, 0x57);
        return reinterpret_cast<MoveFn>(field<void**>(sprite, 0)[0x1C / 4])(sprite, x, y);
    } else if (mode == 1) {
        const auto x = field<std::uint32_t>(sprite, 0x57) - static_cast<std::uint32_t>(width) + 1u;
        const auto y = field<std::uint32_t>(sprite, 0x5B);
        return reinterpret_cast<MoveFn>(field<void**>(sprite, 0)[0x1C / 4])(sprite, x, y);
    } else if (mode == 2) {
        const auto y = field<std::uint32_t>(sprite, 0x5B);
        const auto half = width / 2;
        const auto x = field<std::uint32_t>(sprite, 0x57) - static_cast<std::uint32_t>(half);
        return reinterpret_cast<MoveFn>(field<void**>(sprite, 0)[0x1C / 4])(sprite, x, y);
    }
    return mode - 2u;
}

// NR2003.exe: [006FA528,006FA5BC), zero padding at 006FA5BC, next table 006FA5C0; vptr operands 006152A0 and 00615308.
void* const layout_text_sprite_table_006fa528[37] = {
    reinterpret_cast<void*>(layout_text_ready_00602a70),
    reinterpret_cast<void*>(destroy_layout_text_00616f80),
    reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(set_view_resource_order_006151b0),
    reinterpret_cast<void*>(view_resource_order_005fc7d0),
    reinterpret_cast<void*>(hide_view_resource_006151e0),
    reinterpret_cast<void*>(show_view_resource_00615200),
    reinterpret_cast<void*>(move_view_resource_006150d0),
    reinterpret_cast<void*>(move_layout_text_origin_00602a30),
    reinterpret_cast<void*>(resize_view_resource_00615140),
    reinterpret_cast<void*>(view_resource_live_005fc7f0),
    reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(draw_layout_text_00615340),
    reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(view_resource_entry_25_005fc900),
    reinterpret_cast<void*>(replace_layout_text_00615450),
    reinterpret_cast<void*>(set_layout_byte_text_00615400),
    reinterpret_cast<void*>(set_layout_text_id_006153b0),
    reinterpret_cast<void*>(set_layout_font_006154f0),
    reinterpret_cast<void*>(set_layout_text_color_00616f60),
    reinterpret_cast<void*>(get_layout_text_origin_006029f0),
    reinterpret_cast<void*>(set_layout_text_origin_00602a10),
    reinterpret_cast<void*>(set_layout_text_width_00602a60),
    reinterpret_cast<void*>(layout_text_fits_006155d0),
    reinterpret_cast<void*>(layout_integer_fits_00615600),
    reinterpret_cast<void*>(auto_size_layout_text_00615520),
};
}

// === src/menus/layout_text_control_tables.cpp ===
namespace nr2003::menus {
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

// Main .rdata [006F93C8, 006F945C); installed at 00600501.
void* const layout_text_control_sprite_table_006f93c8[37] = {
    /*00*/ reinterpret_cast<void*>(layout_text_ready_00602a70),
    /*04*/ reinterpret_cast<void*>(destroy_layout_text_control_sprite_00602b80),
    /*08*/ reinterpret_cast<void*>(invalidate_view_resource_006150b0),
    /*0C*/ reinterpret_cast<void*>(set_view_resource_order_006151b0),
    /*10*/ reinterpret_cast<void*>(view_resource_order_005fc7d0),
    /*14*/ reinterpret_cast<void*>(hide_view_resource_006151e0),
    /*18*/ reinterpret_cast<void*>(show_view_resource_00615200),
    /*1C*/ reinterpret_cast<void*>(move_view_resource_006150d0),
    /*20*/ reinterpret_cast<void*>(move_layout_text_origin_00602a30),
    /*24*/ reinterpret_cast<void*>(resize_view_resource_00615140),
    /*28*/ reinterpret_cast<void*>(view_resource_live_005fc7f0),
    /*2C*/ reinterpret_cast<void*>(view_resource_entry_11_005fc820),
    /*30*/ reinterpret_cast<void*>(view_resource_entry_12_005fc810),
    /*34*/ reinterpret_cast<void*>(view_resource_entry_13_005fc830),
    /*38*/ reinterpret_cast<void*>(view_resource_entry_14_005fc850),
    /*3C*/ reinterpret_cast<void*>(view_resource_entry_15_005fc840),
    /*40*/ reinterpret_cast<void*>(view_resource_entry_16_005fc860),
    /*44*/ reinterpret_cast<void*>(view_resource_entry_17_005fc870),
    /*48*/ reinterpret_cast<void*>(view_resource_entry_18_005fc880),
    /*4C*/ reinterpret_cast<void*>(view_resource_entry_19_005fc890),
    /*50*/ reinterpret_cast<void*>(view_resource_entry_20_005fc8a0),
    /*54*/ reinterpret_cast<void*>(draw_layout_text_control_sprite_005ffcf0),
    /*58*/ reinterpret_cast<void*>(view_resource_contains_005fc8b0),
    /*5C*/ reinterpret_cast<void*>(attach_view_resource_registry_00615220),
    /*60*/ reinterpret_cast<void*>(view_resource_entry_24_005fc8f0),
    /*64*/ reinterpret_cast<void*>(view_resource_entry_25_005fc900),
    /*68*/ reinterpret_cast<void*>(replace_layout_text_00615450),
    /*6C*/ reinterpret_cast<void*>(set_layout_byte_text_00615400),
    /*70*/ reinterpret_cast<void*>(set_layout_text_id_006153b0),
    /*74*/ reinterpret_cast<void*>(set_layout_font_006154f0),
    /*78*/ reinterpret_cast<void*>(set_layout_text_control_sprite_color_00602b70),
    /*7C*/ reinterpret_cast<void*>(get_layout_text_origin_006029f0),
    /*80*/ reinterpret_cast<void*>(set_layout_text_origin_00602a10),
    /*84*/ reinterpret_cast<void*>(set_layout_text_width_00602a60),
    /*88*/ reinterpret_cast<void*>(layout_text_fits_006155d0),
    /*8C*/ reinterpret_cast<void*>(layout_integer_fits_00615600),
    /*90*/ reinterpret_cast<void*>(reflow_layout_text_control_sprite_005ffc00),
};
NR_ASSERT_LAYOUT_32((sizeof(layout_text_control_sprite_table_006f93c8) == 0x94), "");

// Main .rdata [006F9460, 006F94F8); installed at 00600390 and 0060068D.
void* const layout_text_control_table_006f9460[38] = {
    /*00*/ reinterpret_cast<void*>(layout_control_ready_005fdab0),
    /*04*/ reinterpret_cast<void*>(destroy_layout_text_control_00602bb0),
    /*08*/ reinterpret_cast<void*>(dispatch_layout_text_control_00600c00),
    /*0C*/ reinterpret_cast<void*>(enter_layout_group_005fd960),
    /*10*/ reinterpret_cast<void*>(leave_layout_group_005fd970),
    /*14*/ reinterpret_cast<void*>(focus_layout_text_control_00600df0),
    /*18*/ reinterpret_cast<void*>(unfocus_layout_text_control_00600ee0),
    /*1C*/ reinterpret_cast<void*>(layout_text_control_flag_ce_00602ad0),
    /*20*/ reinterpret_cast<void*>(layout_text_control_flag_cf_00602ae0),
    /*24*/ reinterpret_cast<void*>(bind_layout_text_control_00602b50),
    /*28*/ reinterpret_cast<void*>(configure_layout_text_control_00601970),
    /*2C*/ reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    /*30*/ reinterpret_cast<void*>(forward_layout_text_control_00602b10),
    /*34*/ reinterpret_cast<void*>(read_layout_text_control_number_00602b30),
    /*38*/ reinterpret_cast<void*>(read_layout_text_control_00602b20),
    /*3C*/ reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    /*40*/ reinterpret_cast<void*>(layout_selection_005fd9d0),
    /*44*/ reinterpret_cast<void*>(update_layout_text_control_color_00600d80),
    /*48*/ reinterpret_cast<void*>(update_disabled_layout_text_control_color_00600d40),
    /*4C*/ reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    /*50*/ reinterpret_cast<void*>(set_layout_control_state_00609e40),
    /*54*/ reinterpret_cast<void*>(multiline_state_005fda00),
    /*58*/ reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    /*5C*/ reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    /*60*/ reinterpret_cast<void*>(multiline_focus_event_005fda30),
    /*64*/ reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    /*68*/ reinterpret_cast<void*>(layout_child_bounds_00609f30),
    /*6C*/ reinterpret_cast<void*>(offset_multiline_control_005fda40),
    /*70*/ reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    /*74*/ reinterpret_cast<void*>(layout_text_control_text_00602af0),
    /*78*/ reinterpret_cast<void*>(layout_text_control_edit_text_00602b00),
    /*7C*/ reinterpret_cast<void*>(set_layout_text_control_wide_00600940),
    /*80*/ reinterpret_cast<void*>(set_layout_text_control_006008b0),
    /*84*/ reinterpret_cast<void*>(replace_layout_text_control_wide_00600ac0),
    /*88*/ reinterpret_cast<void*>(replace_layout_text_control_00600a10),
    /*8C*/ reinterpret_cast<void*>(notify_layout_text_control_00600bd0),
    /*90*/ reinterpret_cast<void*>(insert_layout_text_control_byte_00601830),
    /*94*/ reinterpret_cast<void*>(erase_layout_text_control_byte_006018f0),
};
NR_ASSERT_LAYOUT_32((sizeof(layout_text_control_table_006f9460) == 0x98), "");

// Main .rdata [006F9570, 006F9608). The decimal control overrides three slots.
void* const layout_decimal_control_table_006f9570[38] = {
    /*00*/ reinterpret_cast<void*>(layout_control_ready_005fdab0),
    /*04*/ reinterpret_cast<void*>(destroy_layout_decimal_control_00602d20),
    /*08*/ reinterpret_cast<void*>(dispatch_layout_text_control_00600c00),
    /*0C*/ reinterpret_cast<void*>(enter_layout_group_005fd960),
    /*10*/ reinterpret_cast<void*>(leave_layout_group_005fd970),
    /*14*/ reinterpret_cast<void*>(focus_layout_text_control_00600df0),
    /*18*/ reinterpret_cast<void*>(unfocus_layout_text_control_00600ee0),
    /*1C*/ reinterpret_cast<void*>(layout_text_control_flag_ce_00602ad0),
    /*20*/ reinterpret_cast<void*>(layout_text_control_flag_cf_00602ae0),
    /*24*/ reinterpret_cast<void*>(bind_layout_text_control_00602b50),
    /*28*/ reinterpret_cast<void*>(configure_layout_text_control_00601970),
    /*2C*/ reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    /*30*/ reinterpret_cast<void*>(forward_layout_text_control_00602b10),
    /*34*/ reinterpret_cast<void*>(read_layout_text_control_number_00602b30),
    /*38*/ reinterpret_cast<void*>(read_layout_text_control_00602b20),
    /*3C*/ reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    /*40*/ reinterpret_cast<void*>(layout_selection_005fd9d0),
    /*44*/ reinterpret_cast<void*>(update_layout_text_control_color_00600d80),
    /*48*/ reinterpret_cast<void*>(update_disabled_layout_text_control_color_00600d40),
    /*4C*/ reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    /*50*/ reinterpret_cast<void*>(set_layout_control_state_00609e40),
    /*54*/ reinterpret_cast<void*>(multiline_state_005fda00),
    /*58*/ reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    /*5C*/ reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    /*60*/ reinterpret_cast<void*>(multiline_focus_event_005fda30),
    /*64*/ reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    /*68*/ reinterpret_cast<void*>(layout_child_bounds_00609f30),
    /*6C*/ reinterpret_cast<void*>(offset_multiline_control_005fda40),
    /*70*/ reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    /*74*/ reinterpret_cast<void*>(layout_decimal_control_text_00601de0),
    /*78*/ reinterpret_cast<void*>(layout_text_control_edit_text_00602b00),
    /*7C*/ reinterpret_cast<void*>(set_layout_text_control_wide_00600940),
    /*80*/ reinterpret_cast<void*>(set_layout_decimal_control_text_00601d20),
    /*84*/ reinterpret_cast<void*>(replace_layout_text_control_wide_00600ac0),
    /*88*/ reinterpret_cast<void*>(replace_layout_text_control_00600a10),
    /*8C*/ reinterpret_cast<void*>(notify_layout_text_control_00600bd0),
    /*90*/ reinterpret_cast<void*>(insert_layout_text_control_byte_00601830),
    /*94*/ reinterpret_cast<void*>(erase_layout_text_control_byte_006018f0),
};
NR_ASSERT_LAYOUT_32((sizeof(layout_decimal_control_table_006f9570) == 0x98), "");
} // namespace nr2003::menus
