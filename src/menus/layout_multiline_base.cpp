#include "layout_multiline.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_radio_group.h"
#include "layout_slider.h"
#include "resource_objects.h"
#include "view_tables.h"
#include "window_dialog_commands.h"
#include "../core/task_thread.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 00609AF0..00609BCF.
void* __fastcall initialize_layout_values_00609af0(
    void* control,
    void*,
    const char* name,
    std::uint32_t kind,
    std::uint32_t flags,
    std::uint32_t x,
    std::uint32_t y,
    std::uint32_t message) {
    field<std::uint32_t>(control, 0x1A1) = 0;
    field<std::uint32_t>(control, 0x1A5) = 0;
    field<std::uint8_t>(control, 0x8F) = 1;
    field<std::uint8_t>(control, 0x90) = 1;
    field<void* const*>(control, 0) = layout_control_table_006f9a30;
    field<void*>(control, 0x12) = nullptr;
    field<void*>(control, 0xE) = nullptr;
    field<void*>(control, 0xA) = nullptr;
    field<std::uint8_t>(control, 8) = 0;
    field<std::uint8_t>(control, 9) = 0;
    field<void*>(control, 4) = nullptr;
    core::copy_n_006c4b00(static_cast<char*>(control) + 0x91, name, 0xFF);
    field<std::uint32_t>(control, 0x195) = flags;
    field<std::uint32_t>(control, 0x191) = kind;
    field<std::uint32_t>(control, 0x1A5) = y;
    field<std::uint32_t>(control, 0x7F) = 0xBF800000u;
    field<std::uint32_t>(control, 0x83) = 0xBF800000u;
    field<std::uint32_t>(control, 0x87) = 0xBF800000u;
    field<std::uint32_t>(control, 0x8B) = 0xBF800000u;
    field<std::uint32_t>(control, 0x199) = 0;
    field<std::uint32_t>(control, 0x19D) = message;
    field<std::uint32_t>(control, 0x1A1) = x;
    field<std::uint32_t>(control, 0x1A9) = 0;
    field<std::uint32_t>(control, 0x17) = 0;
    field<std::uint32_t>(control, 0x1B) = 0;
    field<std::uint32_t>(control, 0x1F) = 0;
    field<std::uint32_t>(control, 0x23) = 0;
    field<std::uint32_t>(control, 0x27) = 0;
    field<std::uint32_t>(control, 0x2B) = 0;
    field<std::uint32_t>(control, 0x2F) = 0;
    field<std::uint32_t>(control, 0x33) = 0;
    field<std::uint32_t>(control, 0x37) = 0;
    field<std::uint32_t>(control, 0x43) = 0;
    field<std::uint32_t>(control, 0x47) = 0;
    field<std::uint32_t>(control, 0x4B) = 0;
    field<std::uint32_t>(control, 0x4F) = 0;
    field<std::uint32_t>(control, 0x53) = 0;
    field<std::uint32_t>(control, 0x57) = 0;
    field<std::uint32_t>(control, 0x5B) = 0;
    return control;
}

// NR2003.exe 005FDB60..005FDBA8.
void* __fastcall initialize_multiline_base_005fdb60(
    void* control,
    void*,
    const char* name,
    std::uint32_t kind,
    std::uint32_t flags,
    std::uint32_t x,
    std::uint32_t y,
    std::uint32_t message) {
    initialize_layout_values_00609af0(control, nullptr, name, kind, flags, x, y, message);
    field<std::uint8_t>(control, 0x8F) = 1;
    field<std::uint8_t>(control, 0x1AD) = 0;
    field<void*>(control, 0x1AE) = nullptr;
    field<void* const*>(control, 0) = layout_multiline_base_table_006f9010;
    return control;
}

// NR2003.exe 00609E80..00609E86.
std::uint32_t __fastcall layout_control_kind_00609e80(void* control, void*) {
    return field<std::uint32_t>(control, 0x191);
}

// NR2003.exe 005FF900..005FF922 (end exclusive).
void* __fastcall destroy_multiline_base_005ff900(void* control, void*, std::uint32_t flags) {
    dispose_multiline_base_005fdbe0(control, nullptr);
    if ((flags & 1u) != 0 && control != nullptr) {
        mem_free_005cfccc(control);
    }
    return control;
}

void* const layout_multiline_base_table_006f9010[36] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_multiline_base_005ff900),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(release_layout_focus_00609ce0),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(read_multiline_selection_005fdad0),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_multiline_control_005fd9e0),
    reinterpret_cast<void*>(disable_multiline_control_005fd9f0),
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
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
};

// NR2003.exe 00609EA0..00609EA6.
std::uint32_t __fastcall layout_control_identifier_00609ea0(void* child, void*) {
    return field<std::uint32_t>(child, 0x199);
}

// NR2003.exe 00609E70..00609E77.
void __fastcall invalidate_layout_child_00609e70(void* control, void* incoming_edx) {
    void* const receiver = field<void*>(control, 0x12);
    auto* const table = *static_cast<void* const* const*>(receiver);
    using Invalidate = void (__fastcall*)(void*, void*);
    reinterpret_cast<Invalidate>(table[0x08 / 4])(receiver, incoming_edx);
}
}
