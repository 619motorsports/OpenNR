#include "../platform/ptr32.h"
#include "layout_button_shared.h"
#include "core/crt_startup.h"
#include "button_audio_input.h"
#include "layout_control_lifetime.h"
#include "layout_control_state.h"
#include "layout_control_list.h"
#include "layout_multiline_events.h"
#include "layout_layered_state.h"
#include "window_dialog_events.h"
#include "window_dialog_commands.h"
#include "resource_objects.h"

// === src/menus/layout_button_shared.cpp ===
namespace nr2003::menus {
using pump_detail::field;

// Main 005FDAB0, 005FD980, 005FD990, 00602A80, 005FDA10.
std::uint32_t __fastcall layout_control_ready_005fdab0(void*, void*) {
    return 1;
}
std::uint32_t __fastcall layout_control_false_005fd980(void*, void*) {
    return 0;
}
std::uint32_t __fastcall layout_control_false_005fd990(void*, void*) {
    return 0;
}
std::uint32_t __fastcall ignore_layout_control_word_00602a80(void*, void*, std::uint32_t) {
    return 0;
}
std::uint32_t __fastcall layout_control_focus_byte_005fda10(void* control, void*) {
    return field<std::uint8_t>(control, 0x90);
}

std::uint32_t* __fastcall default_layout_selection_005fd9b0(void*, void*, std::uint32_t* output) {
    field<std::uint32_t>(output, 0) = nr::platform::ptr_to_u32(layout_default_selection_008ce020);
    return output;
}
std::uint32_t __fastcall set_layout_selection_005fd9c0(void* control, void*, std::uint32_t selection) {
    field<std::uint32_t>(control, 0x19d) = selection;
    return selection;
}
std::uint32_t __fastcall layout_selection_005fd9d0(void* control, void*) {
    return field<std::uint32_t>(control, 0x19d);
}

void* __fastcall layout_child_bounds_00609f30(void* control, void*) {
    auto& initialized = static_cast<volatile std::uint8_t&>(layout_bounds_initialized_00f727e8);
    const auto previous = initialized;
    if (!(previous & 1u)) {
        initialized = previous | 1u;
        for (std::uint32_t i = 0; i != 4; ++i) field<std::uint32_t>(layout_bounds_scratch_00f727ec, i * 4) = 0;
        core::register_exit_006c4f40(finalize_layout_bounds_00609fa0);
    }
    std::uint32_t* output = layout_bounds_scratch_00f727ec;
    auto* table = field<const volatile std::uintptr_t*>(control, 0);
    reinterpret_cast<void(__thiscall*)(void*, std::uint32_t*)>(table[0x64 / 4])(control, output);
    auto* child = field<void*>(control, 0x12);
    return child ? static_cast<void*>(static_cast<char*>(child) + 8) : static_cast<void*>(output);
}
void __cdecl finalize_layout_bounds_00609fa0() {}
}

// === src/menus/layout_button_tables.cpp ===
namespace nr2003::menus {
void* const layout_button_list_table_006f9cf8[33] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_button_list_0060d2d0),
    reinterpret_cast<void*>(dispatch_button_input_0060b1a0),
    reinterpret_cast<void*>(enter_button_pointer_0060b230),
    reinterpret_cast<void*>(leave_button_pointer_0060b2a0),
    reinterpret_cast<void*>(acquire_button_control_focus_0060b200),
    reinterpret_cast<void*>(release_button_control_focus_0060b210),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_button_control_view_0060adc0),
    reinterpret_cast<void*>(refresh_button_control_0060adf0),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_button_control_0060ad80),
    reinterpret_cast<void*>(disable_button_control_0060ad50),
    reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(set_layout_control_state_00609e40),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    reinterpret_cast<void*>(multiline_focus_event_005fda30),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_child_bounds_00609f30),
    reinterpret_cast<void*>(offset_multiline_control_005fda40),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(set_control_list_parameter_0060d160),
    reinterpret_cast<void*>(append_control_list_value_0060d170),
    reinterpret_cast<void*>(remove_control_list_value_0060d250),
    reinterpret_cast<void*>(pure_call_006c4ac0),
};
void* const layout_button_table_006f9d80[33] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_bitmap_button_0060d330),
    reinterpret_cast<void*>(dispatch_button_input_0060b1a0),
    reinterpret_cast<void*>(enter_button_pointer_0060b230),
    reinterpret_cast<void*>(leave_button_pointer_0060b2a0),
    reinterpret_cast<void*>(acquire_button_control_focus_0060b200),
    reinterpret_cast<void*>(release_button_control_focus_0060b210),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_button_control_view_0060adc0),
    reinterpret_cast<void*>(refresh_button_control_0060adf0),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_button_control_0060ad80),
    reinterpret_cast<void*>(disable_button_control_0060ad50),
    reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(set_layout_control_state_00609e40),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    reinterpret_cast<void*>(multiline_focus_event_005fda30),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_child_bounds_00609f30),
    reinterpret_cast<void*>(offset_multiline_control_005fda40),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(set_control_list_parameter_0060d160),
    reinterpret_cast<void*>(append_control_list_value_0060d170),
    reinterpret_cast<void*>(remove_control_list_value_0060d250),
    reinterpret_cast<void*>(apply_dialog_button_state_0060b8f0),
};
void* const layout_label_button_table_006f9e08[33] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_layout_label_button_0060d360),
    reinterpret_cast<void*>(dispatch_button_input_0060b1a0),
    reinterpret_cast<void*>(enter_button_pointer_0060b230),
    reinterpret_cast<void*>(leave_button_pointer_0060b2a0),
    reinterpret_cast<void*>(acquire_button_control_focus_0060b200),
    reinterpret_cast<void*>(release_button_control_focus_0060b210),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_button_control_view_0060adc0),
    reinterpret_cast<void*>(refresh_button_control_0060adf0),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_button_control_0060ad80),
    reinterpret_cast<void*>(disable_button_control_0060ad50),
    reinterpret_cast<void*>(clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(set_layout_control_state_00609e40),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(multiline_has_focus_children_005fda20),
    reinterpret_cast<void*>(multiline_focus_event_005fda30),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_child_bounds_00609f30),
    reinterpret_cast<void*>(offset_multiline_control_005fda40),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(set_control_list_parameter_0060d160),
    reinterpret_cast<void*>(append_control_list_value_0060d170),
    reinterpret_cast<void*>(remove_control_list_value_0060d250),
    reinterpret_cast<void*>(apply_label_button_state_0060be20),
};
}
