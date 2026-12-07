#include "../platform/ptr32.h"
#include "layout_scroll_interface.h"
#include "layout_radio_group.h"
#include "layout_selection_group.h"
#include "layout_file_list_selection.h"
#include "layout_scroll_notifications.h"
#include <intrin.h>
#include "audio_backend_two.h"
#include "layout_button_shared.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_scroll_group.h"
#include "window_dialog_commands.h"
#include "application_profile.h"
#include "layout_scroll_values.h"

// === src/menus/layout_scroll_interface.cpp ===
namespace nr2003::menus {
// Public packets, partial EAX results, and native tail receivers remain observable.
// Main 00607360..00607381 reads the original delete flag only after disposal.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void* __fastcall destroy_scroll_group_00607360(void* group, void*, std::uint32_t) {
    const auto address = nr::platform::ptr_to_u32(group);
    const auto* const flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    dispose_layout_group_0060a0b0(group, nullptr);
    if ((*flag & 1u) != 0 && address != 0) mem_free_005cfccc(reinterpret_cast<void*>(address));
    return reinterpret_cast<void*>(address);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// Main 006072A0..006072B7. Read the table before the child, then pass the native packet.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall configure_scroll_group_child_006072a0(void* group, void*) {
    using Word = std::uint32_t;
    using Configure = Word (__fastcall*)(void*, void*, Word, Word, Word);
    const Word self = nr::platform::ptr_to_u32(group);
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word child = *reinterpret_cast<const volatile Word*>(self + 0x1adu);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x90u);
    return reinterpret_cast<Configure>(method)(group, nullptr, child, 0, 0);
}

// Main 00607350..00607354. Both compiler configurations retain the original tail transfer.
__declspec(noinline) std::uint32_t __fastcall forward_scroll_group_selection_00607350(void* group, void* inherited_edx, std::uint32_t selection) {
    return set_scroll_list_selection_006070b0(group, inherited_edx, selection);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
std::int32_t __fastcall read_scroll_group_selection_00607160(void* group, void*, std::int32_t* output) {
    const auto value = file_list_selection_006070a0(group, nullptr);
    *static_cast<volatile std::int32_t*>(output) = value;
    return value;
}
// Main 00607210..0060721F.
std::uint32_t __fastcall clear_scroll_group_if_enabled_00607210(void* group, void* edx) {
    const auto flag = pump_detail::field<std::uint8_t>(group, 0x9cf);
    if (flag != 0) return flag;
    return clear_file_list_group_state_00607200(group, edx);
}
// Main 00607250..0060725F.
std::uint32_t __fastcall enable_scroll_group_if_enabled_00607250(void* group, void* edx) {
    const auto flag = pump_detail::field<std::uint8_t>(group, 0x9cf);
    if (flag != 0) return flag;
    return enable_scroll_group_state_00607220(group, edx);
}
// Main 00607120..00607156 forwards only the configured sender's event.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall forward_scroll_group_event_00607120(
    void* group, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Notify = Word (__fastcall*)(void*, Word, Word, Word, Word);
    const Word self = nr::platform::ptr_to_u32(group);
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word sender = homes[1];
    const Word configured = *reinterpret_cast<const volatile Word*>(self + 0x9c9u);
    if (sender != configured) return self;
    const Word payload = homes[3];
    const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xau);
    const Word table = *reinterpret_cast<const volatile Word*>(parent);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x40u);
    const Word event = static_cast<std::int32_t>(payload) < 0 ? 0xaaa4001u : 0xaaa4000u;
    return reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(parent), payload, self, event, payload);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// Main 00607340..00607342.
std::uint32_t __fastcall ignore_scroll_group_word_00607340(void*, void*, std::uint32_t) {
    return 0;
}
// Main 00607170..006071F2. Keep early range words and late child state in their native order.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall propagate_scroll_group_range_00607170(void* group, void* inherited_edx, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Propagate = std::uint64_t (__fastcall*)(void*, void*, void*, Word, Word);
    using Notify = std::uint64_t (__fastcall*)(void*, void*);
    union Registers {
        std::uint64_t value;
        struct { Word eax, edx; } words;
    } output;
    const Word self = nr::platform::ptr_to_u32(group);
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = homes[0];
    const Word first = homes[1];
    const Word last = homes[2];
    // shortcut: This checked MSVC x86 carrier captures EDX; recheck compiler or flag changes.
    output.value = reinterpret_cast<Propagate>(&propagate_multiline_range_005fdf00)(group, inherited_edx, reinterpret_cast<void*>(context), first, last);
    Word result = output.words.eax;
    Word live_edx = output.words.edx;
    const bool equal = first == last;
    bool visit = equal;
    if (!equal) {
        const Word flag = *reinterpret_cast<const volatile std::uint8_t*>(self + 0x9cdu);
        result = (result & 0xffffff00u) | flag;
        visit = flag != 0;
    }
    if (visit) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5adu);
        result = count;
        if (static_cast<std::int32_t>(count) > 1) {
            Word child_slot = self + 0x1b1u;
            Word remaining = count - 1u;
            do {
                const Word child = *reinterpret_cast<const volatile Word*>(child_slot);
                const Word table = *reinterpret_cast<const volatile Word*>(child);
                const Word method = *reinterpret_cast<const volatile Word*>(table + (equal ? 0x4cu : 0x50u));
                output.value = reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(equal ? table : live_edx));
                result = output.words.eax;
                live_edx = output.words.edx;
                child_slot += 4u;
            } while (--remaining != 0);
        }
    }
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x9ceu) = equal;
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/menus/layout_scroll_interface_tables.cpp ===
namespace nr2003::menus {
void* const layout_scroll_group_table_006f9880[37] = {
    reinterpret_cast<void*>(&layout_control_ready_005fdab0),
    reinterpret_cast<void*>(&destroy_scroll_group_00607360),
    reinterpret_cast<void*>(&unhandled_layout_group_event_005ff930),
    reinterpret_cast<void*>(&enter_layout_group_005fd960),
    reinterpret_cast<void*>(&leave_layout_group_005fd970),
    reinterpret_cast<void*>(&acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(&release_layout_focus_00609ce0),
    reinterpret_cast<void*>(&layout_control_false_005fd980),
    reinterpret_cast<void*>(&layout_control_false_005fd990),
    reinterpret_cast<void*>(&bind_layout_event_view_00609d10),
    reinterpret_cast<void*>(&configure_scroll_group_child_006072a0),
    reinterpret_cast<void*>(&forward_scroll_group_selection_00607350),
    reinterpret_cast<void*>(&dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(&read_scroll_group_selection_00607160),
    reinterpret_cast<void*>(&default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(&set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(&layout_selection_005fd9d0),
    reinterpret_cast<void*>(&enable_layout_group_0060a1a0),
    reinterpret_cast<void*>(&disable_layout_group_0060a1d0),
    reinterpret_cast<void*>(&clear_scroll_group_if_enabled_00607210),
    reinterpret_cast<void*>(&enable_scroll_group_if_enabled_00607250),
    reinterpret_cast<void*>(&multiline_state_005fda00),
    reinterpret_cast<void*>(&layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(&layout_group_has_focus_children_0060a430),
    reinterpret_cast<void*>(&dispatch_layout_group_focus_0060a440),
    reinterpret_cast<void*>(&layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(&layout_group_bounds_0060a200),
    reinterpret_cast<void*>(&offset_layout_group_0060a350),
    reinterpret_cast<void*>(&invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(&layout_group_views_bound_0060a390),
    reinterpret_cast<void*>(&forward_scroll_group_event_00607120),
    reinterpret_cast<void*>(&ignore_scroll_group_word_00607340),
    reinterpret_cast<void*>(&bind_multiline_group_child_005fddc0),
    reinterpret_cast<void*>(&multiline_group_selection_005ff970),
    reinterpret_cast<void*>(&clamp_multiline_group_selection_005ff980),
    reinterpret_cast<void*>(&compare_multiline_group_selection_005ff9b0),
    reinterpret_cast<void*>(&propagate_scroll_group_range_00607170),
};
void* const layout_scroll_group_link_base_table_006f9914[2] = {
    reinterpret_cast<void*>(&pure_call_006c4ac0),
    reinterpret_cast<void*>(&pure_call_006c4ac0),
};
}

// === src/menus/layout_scroll_notifications.cpp ===
namespace nr2003::menus {
// Main 00606CA0..00606CEB.
std::uint32_t __fastcall enable_scroll_link_00606ca0(void* link, void*, std::uint32_t suppressed) {
    if (const auto flag = static_cast<std::uint8_t>(suppressed); flag != 0) {
        return flag;
    }
    auto* const group = static_cast<std::uint8_t*>(link) - 0x9c5;
    activate_scroll_parent_00607260(group, nullptr);
    enable_scroll_group_state_00607220(group, nullptr);
    focus_scroll_first_child_00607050(group, nullptr);
    const auto count = pump_detail::field<std::int32_t>(group, 0x5ad);
    std::uint32_t result = static_cast<std::uint32_t>(count);
    if (count > 1) {
        auto* const children = reinterpret_cast<void**>(group + 0x1b1);
        for (std::int32_t i = 0; i < count - 1; ++i) {
            void* const child = children[i];
            auto* const vtable = pump_detail::field<void* const*>(child, 0);
            using Notify = std::uint32_t (__thiscall*)(void*);
            result = reinterpret_cast<Notify>(vtable[0x50 / 4])(child);
        }
    }
    return result;
}
// Main 00606CF0..00606D37.
std::uint32_t __fastcall disable_scroll_link_00606cf0(void* link, void*, std::uint32_t active) {
    if (static_cast<std::uint8_t>(active) == 0) {
        return 0;
    }
    auto* const group = static_cast<std::uint8_t*>(link) - 0x9c5;
    clear_file_list_group_state_00607200(group, nullptr);
    const auto count = pump_detail::field<std::int32_t>(group, 0x5ad);
    if (count > 1) {
        auto* const children = reinterpret_cast<void**>(group + 0x1b1);
        for (std::int32_t i = 0; i < count - 1; ++i) {
            void* const child = children[i];
            auto* const vtable = pump_detail::field<void* const*>(child, 0);
            using Notify = std::uint32_t (__thiscall*)(void*);
            reinterpret_cast<Notify>(vtable[0x4c / 4])(child);
        }
    }
    return refresh_file_list_parent_00607280(group, nullptr);
}
// Main 00607050..00607063.
std::uint32_t __fastcall focus_scroll_first_child_00607050(void* group, void*) {
    void* const parent = pump_detail::field<void*>(group, 0x0a);
    void* const first_child = pump_detail::field<void*>(group, 0x1ad);
    auto* const vtable = pump_detail::field<void* const*>(parent, 0);
    using FocusChild = std::uint32_t (__thiscall*)(void*, void*);
    return reinterpret_cast<FocusChild>(vtable[0x50 / 4])(parent, first_child);
}
// Main 00607220..0060724A.
std::uint32_t __fastcall enable_scroll_group_state_00607220(void* group, void* edx) {
    const auto single_child_mode = pump_detail::field<std::uint8_t>(group, 0x9ce);
    pump_detail::field<std::uint8_t>(group, 0x9cd) = 1;
    if (single_child_mode != 0) {
        set_layout_control_state_00609e40(group, edx);
        void* const first_child = pump_detail::field<void*>(group, 0x1ad);
        auto* const vtable = pump_detail::field<void* const*>(first_child, 0);
        using EnableChild = std::uint32_t (__thiscall*)(void*);
        return reinterpret_cast<EnableChild>(vtable[0x50 / 4])(first_child);
    }
    return set_layout_group_state_0060a170(group, edx);
}
// Main 00607260..00607275.
std::uint32_t __fastcall activate_scroll_parent_00607260(void* group, void*) {
    void* const parent = pump_detail::field<void*>(group, 0x0a);
    if (!parent) return 0;
    void* const view = pump_detail::field<void*>(parent, 0x3d);
    if (!view) return 0;
    auto* const vtable = pump_detail::field<void* const*>(view, 0);
    using Activate = std::uint32_t (__thiscall*)(void*);
    return reinterpret_cast<Activate>(vtable[0x10 / 4])(view);
}
}

// === src/menus/layout_scroll_values.cpp ===
#pragma runtime_checks("", off)
#include "layout_scroll_values.h"
namespace nr2003::menus {
using pump_detail::field;
// Native 00606EF0..00606F56.
__declspec(noinline) void* __fastcall initialize_scroll_values_00606ef0(void* group, void*, const char* name, std::uint32_t kind, std::uint32_t flags, std::uint32_t x, std::uint32_t y, std::uint32_t message) {
    struct Capture { void* group; }; volatile Capture saved;
    saved.group = group;
    initialize_multiline_group_values_005fdd00(saved.group, nullptr, name, kind, flags, x, y, message);
    field<void* const*>(saved.group, 0x9C5) = layout_scroll_group_link_base_table_006f9914;
    field<std::uint8_t>(saved.group, 0x9CE) = 0;
    field<std::uint8_t>(saved.group, 0x9CF) = 0;
    field<void* const*>(saved.group, 0) = layout_scroll_group_table_006f9880;
    field<void* const*>(saved.group, 0x9C5) = layout_scroll_group_link_table_006f9874;
    field<std::uint32_t>(saved.group, 0x9B5) = 1;
    field<std::uint8_t>(saved.group, 0x9CD) = 1;
    return saved.group;
}
}
#pragma runtime_checks("", restore)

// === src/menus/layout_scroll_values_abi.cpp ===
namespace nr2003::menus {
// Main 00606F60..00607027.
std::uint32_t __fastcall append_scroll_child_00606f60(void* group, void*, void* child) {
    void* slider = nullptr;
    std::int32_t step = pump_detail::field<std::int32_t>(group, 0x9b5);
    if (step <= 0) step = 1;
    if (child != nullptr) {
        auto* const vtable = pump_detail::field<void* const*>(group, 0);
        using BindChild = std::uint32_t (__thiscall*)(void*, void*);
        if (static_cast<std::uint8_t>(reinterpret_cast<BindChild>(vtable[0x80 / 4])(group, child)) != 0) {
            if (layout_control_kind_00609e80(child, nullptr) == 12u) {
                slider = child;
            }
            const std::uint32_t kind = layout_control_kind_00609e80(child, nullptr);
            if (kind == 12u) {
                set_slider_step_005fece0(child, nullptr, static_cast<std::uint32_t>(step));
            } else if (kind == 13u) {
                set_repeat_button_step_005ff4f0(child, nullptr, static_cast<std::uint32_t>(step));
            }
        } else {
            append_layout_group_child_0060a3c0(group, nullptr, child);
        }
    }
    if (layout_control_kind_00609e80(child, nullptr) == 16u) {
        pump_detail::field<void*>(group, 0x9c9) = child;
        bind_layout_group_event_0060a0f0(group, nullptr, child, 0x0aaa4000u);
        bind_layout_group_event_0060a0f0(group, nullptr, pump_detail::field<void*>(group, 0x9c9), 0x0aaa4001u);
        attach_scroll_slider_006063e0(pump_detail::field<void*>(group, 0x9c9), nullptr, slider);
    }
    pump_detail::field<std::uint8_t>(group, 0x9cd) = 1;
    pump_detail::field<std::uint8_t>(group, 0x9ce) = 0;
    pump_detail::field<std::uint8_t>(group, 0x9cf) = 0;
    return 0;
}
}
