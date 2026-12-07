#include "../platform/ptr32.h"
#include "layout_selection_group.h"
#include <intrin.h>
#include "core/task_state_exchange.h"
#include "button_audio_input.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "resource_objects.h"
#include "window_dialog_commands.h"

// === src/menus/layout_selection_group.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;

// Main0061B270..0061B45D keeps the original cursor and each captured child record.
void* __fastcall initialize_layout_control_0061b270(void* group, void*, LayoutCursor* cursor) {
    struct Capture { void* group; LayoutCursor* cursor; void* record; void* child; }; volatile Capture saved;
    saved.group = group;
    saved.cursor = cursor;
    initialize_layout_group_0060a010(saved.group, nullptr, saved.cursor);
    saved.record = field<void*>(saved.cursor, 4);
    field<void* const*>(saved.group, 0) = layout_selection_group_table_006fa9f0;
    field<std::uint32_t>(saved.group, 0x9b6) = 0;
    const auto present = field<std::uint8_t>(saved.record, 0);
    field<std::uint32_t>(saved.group, 0x9ba) = 0;
    field<std::uint32_t>(saved.group, 0x9be) = 0;
    if (!present) return saved.group;
    saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.record, 0) || !saved.record) return saved.group;
    field<void*>(saved.cursor, 4) = saved.record;
    if (!create_layout_resource_0060d680(saved.cursor)) return saved.group;
    saved.child = field<void*>(saved.record, 0x46d);
    if (layout_control_kind_00609e80(saved.child, nullptr) != 5) return saved.group;
    append_selection_group_child_0061b510(saved.group, nullptr, saved.child);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa0000);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa0003);
    field<void*>(saved.group, 0x9b6) = saved.child;
    saved.record = field<void*>(saved.cursor, 4);
    if (!field<std::uint8_t>(saved.record, 0)) return saved.group;
    saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.record, 0) || !saved.record) return saved.group;
    field<void*>(saved.cursor, 4) = saved.record;
    if (!create_layout_resource_0060d680(saved.cursor)) return saved.group;
    saved.child = field<void*>(saved.record, 0x46d);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa1001);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa1003);
    if (layout_control_kind_00609e80(saved.child, nullptr) != 0) return saved.group;
    field<void*>(saved.group, 0x9be) = saved.child;
    append_selection_group_child_0061b510(saved.group, nullptr, saved.child);
    saved.record = field<void*>(saved.cursor, 4);
    if (!field<std::uint8_t>(saved.record, 0)) return saved.group;
    saved.record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(saved.record) + 0x471u);
    if (!field<std::uint8_t>(saved.record, 0) || !saved.record) return saved.group;
    field<void*>(saved.cursor, 4) = saved.record;
    if (!create_layout_resource_0060d680(saved.cursor)) return saved.group;
    saved.child = field<void*>(saved.record, 0x46d);
    if (layout_control_kind_00609e80(saved.child, nullptr) != 15) return saved.group;
    append_selection_group_child_0061b510(saved.group, nullptr, saved.child);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa4000);
    bind_layout_group_event_0060a0f0(saved.group, nullptr, saved.child, 0x0aaa4001);
    auto* inner = field<void*>(saved.child, 0x9c9);
    field<void*>(saved.group, 0x9ba) = saved.child;
    if (inner) bind_file_list_text_control_00606400(inner, nullptr, field<void*>(saved.group, 0x9b6));
    field<std::uint8_t>(saved.child, 0x9cf) = 1;
    inner = field<void*>(saved.child, 0x9c9);
    if (inner) {
        field<std::uint8_t>(inner, 0x1d3) = 1;
        field<void*>(inner, 0x1d8) = static_cast<std::uint8_t*>(saved.child) + 0x9c5;
    }
    field<std::uint8_t>(saved.group, 0x9b5) = 0;
    if (saved.child) {
        clear_file_list_group_state_00607200(saved.child, nullptr);
        refresh_file_list_parent_00607280(saved.child, nullptr);
    }
    return saved.group;
}
std::int32_t __fastcall file_list_child_selection_00606840(void* list, void*) {
    auto* slot = field<void*>(list, 0x1b7);
    auto* rows = field<void*>(slot, 0);
    return field<std::int32_t>(rows, 0x57);
}
__declspec(noinline) void* __fastcall destroy_selection_group_0061b630(void* group, void*, std::uint32_t) {
    struct Capture { void* group; volatile std::uint32_t* flags; }; volatile Capture saved;
    saved.group = group;
    saved.flags = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    dispose_layout_group_0060a0b0(saved.group, nullptr);
    if ((*reinterpret_cast<volatile std::uint8_t*>(saved.flags) & 1u) && saved.group) mem_free_005cfccc(saved.group);
    return saved.group;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/menus/layout_selection_group_abi.cpp ===
namespace nr2003::menus {

// Main 0061B460..0061B4AC.
std::uint32_t __fastcall close_selection_group_0061b460(void* group, void*) {
    if (pump_detail::field<std::uint8_t>(group, 0x9b5) == 0) return 0;
    pump_detail::field<std::uint8_t>(group, 0x9b5) = 0;
    if (void* const button = pump_detail::field<void*>(group, 0x9be)) {
        enable_dialog_action_0060b400(button, nullptr);
    }
    if (void* const scroll_group = pump_detail::field<void*>(group, 0x9ba)) {
        if (void* const list = pump_detail::field<void*>(scroll_group, 0x9c9)) {
            pump_detail::field<std::uint8_t>(list, 0x1d5) = 1;
            pump_detail::field<std::uint8_t>(list, 0x1d4) = 1;
            pump_detail::field<std::uint8_t>(list, 0x1d6) = 1;
            return nr::platform::ptr_to_u32(list);
        }
    }
    return 0;
}

// Main 0061B4B0..0061B4FD.
std::uint32_t __fastcall open_selection_group_0061b4b0(void* group, void*) {
    if (const auto open = pump_detail::field<std::uint8_t>(group, 0x9b5); open != 0) {
        return open;
    }
    pump_detail::field<std::uint8_t>(group, 0x9b5) = 1;
    if (void* const button = pump_detail::field<void*>(group, 0x9be)) {
        press_button_control_0060b360(button, nullptr);
    }
    if (void* const scroll_group = pump_detail::field<void*>(group, 0x9ba)) {
        if (void* const list = pump_detail::field<void*>(scroll_group, 0x9c9)) {
            pump_detail::field<std::uint8_t>(list, 0x1d5) = 0;
            pump_detail::field<std::uint8_t>(list, 0x1d4) = 1;
            pump_detail::field<std::uint8_t>(list, 0x1d6) = 1;
            return nr::platform::ptr_to_u32(list);
        }
    }
    return 0;
}

// Main 0061B500..0061B507.
std::uint32_t __fastcall close_selection_group_word_0061b500(void* group, void* edx, std::uint32_t) {
    return close_selection_group_0061b460(group, edx);
}

// Main 0061B510..0061B52D.
std::uint32_t __fastcall append_selection_group_child_0061b510(void* group, void*, void* child) {
    append_layout_group_child_0060a3c0(group, nullptr, child);
    return bind_layout_group_event_0060a0f0(group, nullptr, child, 0x0aaa1001u);
}

// Main 0061B530..0061B537.
std::uint32_t __fastcall selection_group_reply_0061b530(void*, void*, std::uint32_t) {
    return 0xf00eu;
}

// Main 0061B540..0061B615.
std::uint32_t __fastcall handle_selection_group_event_0061b540(
    void* group, void*, void*, void* sender, void*, std::uint32_t payload) {
    auto* const vtable = pump_detail::field<void* const*>(group, 0);
    using Ready = std::uint32_t (__thiscall*)(void*);
    if (static_cast<std::uint8_t>(reinterpret_cast<Ready>(vtable[0x74 / 4])(group)) == 0) {
        return 0;
    }
    void* const list_group = pump_detail::field<void*>(group, 0x9ba);
    if (sender == list_group) {
        const std::int32_t selection = file_list_selection_006070a0(list_group, nullptr);
        const auto text = file_list_text_00607030(list_group, nullptr, selection);
        void* const text_ctrl = pump_detail::field<void*>(group, 0x9b6);
        void* const slot = pump_detail::field<void*>(text_ctrl, 0x1ae);
        void* const sprite = pump_detail::field<void*>(slot, 0);
        if (static_cast<std::int32_t>(payload) >= 0) {
            if (sprite != nullptr) {
                auto* const sv = pump_detail::field<void* const*>(sprite, 0);
                using SetText = std::uint32_t (__thiscall*)(void*, decltype(text));
                reinterpret_cast<SetText>(sv[0x68 / 4])(sprite, text);
            }
            void* const parent = pump_detail::field<void*>(group, 0x0a);
            auto* const pv = pump_detail::field<void* const*>(parent, 0);
            using Notify = std::uint32_t (__thiscall*)(void*, void*, std::uint32_t, std::uint32_t);
            reinterpret_cast<Notify>(pv[0x40 / 4])(parent, group, 0x0aaa4000u, payload);
            return close_selection_group_0061b460(group, nullptr);
        }
        if (sprite != nullptr) {
            auto* const sv = pump_detail::field<void* const*>(sprite, 0);
            using SetText = std::uint32_t (__thiscall*)(void*, decltype(text));
            return reinterpret_cast<SetText>(sv[0x68 / 4])(sprite, text);
        }
        return 0;
    }
    if (void* const button = pump_detail::field<void*>(group, 0x9be); sender == button) {
        const auto flags = pump_detail::field<std::uint32_t>(button, 0x1ae);
        if (((flags >> 2) & 1u) == 0) {
            return close_selection_group_0061b460(group, nullptr);
        }
        return open_selection_group_0061b4b0(group, nullptr);
    }
    if (sender == pump_detail::field<void*>(group, 0x9b6)) {
        if (payload != 0x0aaa0003u) {
            return close_selection_group_0061b460(group, nullptr);
        }
        open_selection_group_0061b4b0(group, nullptr);
        return focus_file_list_control_006070c0(pump_detail::field<void*>(group, 0x9ba), nullptr);
    }
    return 0;
}

// Main 0061B620.
std::uint32_t __fastcall selection_group_noop_0061b620(void*, void*) {
    return 0;
}

// Main 00606400..00606413.
std::uint32_t __fastcall bind_file_list_text_control_00606400(void* list, void*, void* text_control) {
    auto* const slot = pump_detail::field<void*>(list, 0x1b7);
    auto* const rows = pump_detail::field<void*>(slot, 0);
    pump_detail::field<void*>(rows, 0xab) = text_control;
    return nr::platform::ptr_to_u32(slot);
}

// Main 006070A0..006070AA.
std::int32_t __fastcall file_list_selection_006070a0(void* scroll_group, void* edx) {
    return file_list_child_selection_00606840(pump_detail::field<void*>(scroll_group, 0x9c9), edx);
}

// Main 006070C0..0060711E.
std::uint32_t __fastcall focus_file_list_control_006070c0(void* scroll_group, void*) {
    void* const parent = pump_detail::field<void*>(scroll_group, 0x0a);
    void* const list = pump_detail::field<void*>(scroll_group, 0x9c9);
    auto* const pv = pump_detail::field<void* const*>(parent, 0);
    using FocusChild = std::uint32_t (__thiscall*)(void*, void*);
    reinterpret_cast<FocusChild>(pv[0x50 / 4])(parent, list);

    std::uint32_t event[5]{};
    event[0] = 0x0b0cu;
    event[1] = scaled_pointer_x_00619ab0(&core::game_foreground_view_00f75168, nullptr);
    event[2] = scaled_pointer_y_00619af0(&core::game_foreground_view_00f75168, nullptr);
    event[4] = 2u;

    auto* const lv = pump_detail::field<void* const*>(list, 0);
    using DispatchEvent = std::uint32_t (__thiscall*)(void*, std::uint32_t*);
    return reinterpret_cast<DispatchEvent>(lv[0x08 / 4])(list, event);
}

// Main 00607200..0060720B.
std::uint32_t __fastcall clear_file_list_group_state_00607200(void* group, void* edx) {
    pump_detail::field<std::uint8_t>(group, 0x9cd) = 0;
    return clear_layout_group_state_0060a140(group, edx);
}

// Main 00607280..00607295.
std::uint32_t __fastcall refresh_file_list_parent_00607280(void* group, void*) {
    void* const parent = pump_detail::field<void*>(group, 0x0a);
    if (!parent) return 0;
    void* const view = pump_detail::field<void*>(parent, 0x3d);
    if (!view) return 0;
    auto* const vtable = pump_detail::field<void* const*>(view, 0);
    using Refresh = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Refresh>(vtable[0x0c / 4])(view);
}
}

// === src/menus/layout_selection_group_table.cpp ===
namespace nr2003::menus {
void* const layout_selection_group_table_006fa9f0[32] = {
    reinterpret_cast<void*>(layout_control_ready_005fdab0),
    reinterpret_cast<void*>(destroy_selection_group_0061b630),
    reinterpret_cast<void*>(selection_group_reply_0061b530),
    reinterpret_cast<void*>(enter_layout_group_005fd960),
    reinterpret_cast<void*>(leave_layout_group_005fd970),
    reinterpret_cast<void*>(selection_group_noop_0061b620),
    reinterpret_cast<void*>(close_selection_group_word_0061b500),
    reinterpret_cast<void*>(layout_control_false_005fd980),
    reinterpret_cast<void*>(layout_control_false_005fd990),
    reinterpret_cast<void*>(bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(ignore_layout_control_word_00602a80),
    reinterpret_cast<void*>(dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(clear_button_payload_00602a90),
    reinterpret_cast<void*>(default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(layout_selection_005fd9d0),
    reinterpret_cast<void*>(enable_layout_group_0060a1a0),
    reinterpret_cast<void*>(disable_layout_group_0060a1d0),
    reinterpret_cast<void*>(clear_layout_group_state_0060a140),
    reinterpret_cast<void*>(set_layout_group_state_0060a170),
    reinterpret_cast<void*>(multiline_state_005fda00),
    reinterpret_cast<void*>(layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(layout_group_has_focus_children_0060a430),
    reinterpret_cast<void*>(dispatch_layout_group_focus_0060a440),
    reinterpret_cast<void*>(layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(layout_group_bounds_0060a200),
    reinterpret_cast<void*>(offset_layout_group_0060a350),
    reinterpret_cast<void*>(invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(layout_group_views_bound_0060a390),
    reinterpret_cast<void*>(handle_selection_group_event_0061b540),
    reinterpret_cast<void*>(append_selection_group_child_0061b510),
};
}
