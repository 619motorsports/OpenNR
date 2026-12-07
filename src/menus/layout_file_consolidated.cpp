#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "layout_file_list_selection.h"
#include "application_profile.h"
#include <intrin.h>
#include "layout_file_list_animation.h"
#include "audio_backend_two.h"
#include "layout_button_shared.h"
#include "layout_control_state.h"
#include "layout_file_list_input.h"
#include "layout_file_list_interface.h"
#include "layout_file_list_construction.h"
#include "layout_file_list_lifecycle.h"
#include "layout_multiline.h"
#include "layout_multiline_events.h"
#include "layout_multiline_interaction.h"
#include "layout_radio_group.h"
#include "layout_row_drawing.h"
#include "layout_row_list_construction.h"
#include "layout_row_pointer_events.h"
#include "layout_row_visibility.h"
#include "layout_scroll_notifications.h"
#include "layout_scroll_group.h"
#include "view_object_initialize.h"
#include "view_tables.h"
#include "window_dialog_commands.h"

// === src/menus/layout_file_list_selection.cpp ===
namespace nr2003::menus {
// Preserve partial results and published range and observer argument homes.
#pragma runtime_checks("", off)
// Main 00605A30..00605A74. The callback keeps the native EDX value and upper result bytes.
__declspec(noinline) std::uint32_t __fastcall select_file_list_row_00605a30(void* list, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word requested = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word previous = *reinterpret_cast<const volatile Word*>(self + 0x57u);
    if (requested != previous && static_cast<std::int32_t>(requested) <
        static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0x6Fu))) {
        *reinterpret_cast<volatile Word*>(self + 0x57u) = requested;
        *reinterpret_cast<volatile Word*>(self + 0x5Bu) = requested;
        Word carrier = previous;
        if (static_cast<std::int32_t>(requested) >= 0) {
            const Word first = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
            if (static_cast<std::int32_t>(requested) < static_cast<std::int32_t>(first))
                *reinterpret_cast<volatile Word*>(self + 0x5Fu) = requested;
            carrier = *reinterpret_cast<const volatile Word*>(self + 0x63u);
            const Word current = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
            const Word end = current + carrier;
            if (static_cast<std::int32_t>(requested) >= static_cast<std::int32_t>(end))
                *reinterpret_cast<volatile Word*>(self + 0x5Fu) = requested - carrier + 1u;
        }
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        using Invalidate = Word (__fastcall*)(void*, Word);
        volatile Word result = reinterpret_cast<Invalidate>(method)(list, carrier);
        *reinterpret_cast<volatile std::uint8_t*>(&result) = 1;
        return result;
    }
    volatile Word result = requested;
    auto* const low = reinterpret_cast<volatile std::uint8_t*>(&result);
    *low ^= *low;
    return result;
}
#pragma runtime_checks("", restore)
// Main 00605FD0..0060601F. Read the parent again after selection, then retain the captured observer span.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall notify_file_list_observers_00605fd0(void* list, void* inherited_edx) {
    using Word = std::uint32_t;
    using Notify = Word (__fastcall*)(void*, void*, Word, Word, Word);
    using Observe = Word (__fastcall*)(void*, void*);
    const Word self = nr::platform::ptr_to_u32(list);
    if (*reinterpret_cast<const volatile Word*>(self + 0xau) != 0) {
        const Word selected = static_cast<Word>(file_list_child_selection_00606840(list, inherited_edx));
        const Word encoded = 0xfffffffeu - selected;
        const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xau);
        const Word table = *reinterpret_cast<const volatile Word*>(parent);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x40u);
        reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(parent), reinterpret_cast<void*>(table), self, 0xaaa4001u, encoded);
    }
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x1f8u);
    Word result = *reinterpret_cast<const volatile Word*>(self + 0x1ecu);
    const Word end = cursor + result * 4u;
    while (cursor != end) {
        const Word observer = *reinterpret_cast<const volatile Word*>(cursor);
        const Word table = *reinterpret_cast<const volatile Word*>(observer);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 4u);
        result = reinterpret_cast<Observe>(method)(reinterpret_cast<void*>(observer), reinterpret_cast<void*>(table));
        cursor += 4u;
    }
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00606020..00606060 reads the upper returned range word first.
__declspec(noinline) std::uint32_t __fastcall refresh_file_list_range_00606020(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xAu);
    if (parent == 0) return parent;
    struct RangeWords { Word first; Word last; } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(RangeWords) == 8), "");
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word range_method = *reinterpret_cast<const volatile Word*>(table + 0x84u);
    using Range = Word* (__thiscall*)(void*, Word*);
    const Word returned = nr::platform::ptr_to_u32(reinterpret_cast<Range>(range_method)(list, reinterpret_cast<Word*>(&scratch)));
    const Word last = *reinterpret_cast<const volatile Word*>(returned + 4u);
    const Word first = *reinterpret_cast<const volatile Word*>(returned);
    notify_multiline_range_005fdc20(list, nullptr, first, last);
    const Word next_table = *reinterpret_cast<const volatile Word*>(self);
    const Word selection_method = *reinterpret_cast<const volatile Word*>(next_table + 0x80u);
    using Selection = Word (__thiscall*)(void*);
    const Word row = reinterpret_cast<Selection>(selection_method)(list);
    return notify_multiline_selection_005fdc00(list, nullptr, row);
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00606850..00606911. Capture the encoded selection before publishing the mode word.
__declspec(noinline) std::uint32_t __fastcall set_file_list_selection_00606850(void* control, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word requested = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    *reinterpret_cast<volatile Word*>(self + 0x1BBu) = 0;
    if (static_cast<std::int32_t>(requested) >= 0x10000) {
        const Word nested = requested & 0xFFFFu;
        const Word parent = (requested >> 16) - 1u;
        const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
        const Word list = *reinterpret_cast<const volatile Word*>(slot);
        select_file_list_row_00605a30(reinterpret_cast<void*>(list), nullptr, parent);
        Word candidate;
        if (static_cast<std::int32_t>(parent) >= 0 &&
            static_cast<std::int32_t>(parent) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(list + 0xAFu))) {
            const Word buffer = *reinterpret_cast<const volatile Word*>(list + 0xBBu);
            candidate = buffer + parent * 4u;
        } else {
            const Word count = *reinterpret_cast<const volatile Word*>(list + 0xAFu);
            const Word buffer = *reinterpret_cast<const volatile Word*>(list + 0xBBu);
            candidate = buffer + count * 4u;
        }
        const Word count = *reinterpret_cast<const volatile Word*>(list + 0xAFu);
        const Word buffer = *reinterpret_cast<const volatile Word*>(list + 0xBBu);
        if (candidate != buffer + count * 4u) {
            const Word child = *reinterpret_cast<const volatile Word*>(candidate);
            if (child) select_file_list_row_00605a30(reinterpret_cast<void*>(child), nullptr, nested);
        }
        *reinterpret_cast<volatile Word*>(self + 0x1BBu) = 1;
    } else {
        const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
        const Word list = *reinterpret_cast<const volatile Word*>(slot);
        select_file_list_row_00605a30(reinterpret_cast<void*>(list), nullptr, requested);
    }
    refresh_file_list_range_00606020(control, nullptr);
    return notify_file_list_observers_00605fd0(control, nullptr);
}
#pragma optimize("", off)
// Main 006070B0..006070BA. The child receives the captured formal value, without a private-address contract.
__declspec(noinline) std::uint32_t __fastcall set_scroll_list_selection_006070b0(void* group, void*, std::uint32_t) {
    const auto child = *reinterpret_cast<const volatile std::uint32_t*>(nr::platform::ptr_to_u32(group) + 0x9C9u);
    const auto requested = *(reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1);
    return set_file_list_selection_00606850(reinterpret_cast<void*>(child), nullptr, requested);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/menus/layout_file_list_animation_data.cpp ===
namespace nr2003::menus {
const float file_list_animation_step_006f9754 = 0.0069444445f;
const float file_list_animation_low_006f9758 = 0.200000003f;
const float file_list_animation_bias_006f975c = 0.111111112f;
const float file_list_animation_high_006f9760 = 0.800000012f;
}

// === src/menus/layout_file_list_interface_tables.cpp ===
namespace nr2003::menus {
void* const layout_row_list_table_006f9768[28] = {
    reinterpret_cast<void*>(&view_resource_ready_005fc800),
    reinterpret_cast<void*>(&destroy_row_list_006072c0),
    reinterpret_cast<void*>(&invalidate_view_resource_006150b0),
    reinterpret_cast<void*>(&set_view_resource_order_006151b0),
    reinterpret_cast<void*>(&view_resource_order_005fc7d0),
    reinterpret_cast<void*>(&hide_row_list_00604fd0),
    reinterpret_cast<void*>(&show_row_list_00605000),
    reinterpret_cast<void*>(&move_view_resource_006150d0),
    reinterpret_cast<void*>(&view_resource_notify_005fc7e0),
    reinterpret_cast<void*>(&resize_view_resource_00615140),
    reinterpret_cast<void*>(&view_resource_live_005fc7f0),
    reinterpret_cast<void*>(&view_resource_entry_11_005fc820),
    reinterpret_cast<void*>(&view_resource_entry_12_005fc810),
    reinterpret_cast<void*>(&view_resource_entry_13_005fc830),
    reinterpret_cast<void*>(&view_resource_entry_14_005fc850),
    reinterpret_cast<void*>(&view_resource_entry_15_005fc840),
    reinterpret_cast<void*>(&view_resource_entry_16_005fc860),
    reinterpret_cast<void*>(&view_resource_entry_17_005fc870),
    reinterpret_cast<void*>(&view_resource_entry_18_005fc880),
    reinterpret_cast<void*>(&view_resource_entry_19_005fc890),
    reinterpret_cast<void*>(&view_resource_entry_20_005fc8a0),
    reinterpret_cast<void*>(&draw_row_list_006050d0),
    reinterpret_cast<void*>(&view_resource_contains_005fc8b0),
    reinterpret_cast<void*>(&attach_view_resource_registry_00615220),
    reinterpret_cast<void*>(&view_resource_entry_24_005fc8f0),
    reinterpret_cast<void*>(&view_resource_entry_25_005fc900),
    reinterpret_cast<void*>(&hit_row_list_00605a80),
    reinterpret_cast<void*>(&hover_row_list_00605c30),
};
void* const layout_file_list_link_table_006f97dc[1] = {
    reinterpret_cast<void*>(&mark_file_list_link_00607300),
};
void* const layout_file_list_table_006f97e0[36] = {
    reinterpret_cast<void*>(&layout_control_ready_005fdab0),
    reinterpret_cast<void*>(&destroy_file_list_00607310),
    reinterpret_cast<void*>(&dispatch_file_list_input_006060b0),
    reinterpret_cast<void*>(&enter_layout_group_005fd960),
    reinterpret_cast<void*>(&leave_layout_group_005fd970),
    reinterpret_cast<void*>(&acquire_layout_focus_00609cb0),
    reinterpret_cast<void*>(&release_layout_focus_00609ce0),
    reinterpret_cast<void*>(&layout_control_false_005fd980),
    reinterpret_cast<void*>(&layout_control_false_005fd990),
    reinterpret_cast<void*>(&bind_file_list_view_00606070),
    reinterpret_cast<void*>(&apply_control_child_configuration_00609d40),
    reinterpret_cast<void*>(&forward_multiline_selection_005fdac0),
    reinterpret_cast<void*>(&dialog_control_noop_005fd9a0),
    reinterpret_cast<void*>(&read_multiline_selection_005fdad0),
    reinterpret_cast<void*>(&default_layout_selection_005fd9b0),
    reinterpret_cast<void*>(&set_layout_selection_005fd9c0),
    reinterpret_cast<void*>(&layout_selection_005fd9d0),
    reinterpret_cast<void*>(&enable_multiline_control_005fd9e0),
    reinterpret_cast<void*>(&disable_multiline_control_005fd9f0),
    reinterpret_cast<void*>(&clear_layout_control_state_00609e20),
    reinterpret_cast<void*>(&set_layout_control_state_00609e40),
    reinterpret_cast<void*>(&multiline_state_005fda00),
    reinterpret_cast<void*>(&layout_control_focus_byte_005fda10),
    reinterpret_cast<void*>(&get_file_list_state_006072f0),
    reinterpret_cast<void*>(&advance_file_list_visibility_00606a30),
    reinterpret_cast<void*>(&layout_control_rectangle_00609eb0),
    reinterpret_cast<void*>(&layout_child_bounds_00609f30),
    reinterpret_cast<void*>(&offset_multiline_control_005fda40),
    reinterpret_cast<void*>(&invalidate_layout_child_00609e70),
    reinterpret_cast<void*>(&set_file_list_first_row_00606920),
    reinterpret_cast<void*>(&offset_file_list_child_rows_00606940),
    reinterpret_cast<void*>(&file_list_unused_00606950),
    reinterpret_cast<void*>(&get_file_list_first_row_00606960),
    reinterpret_cast<void*>(&get_file_list_row_range_00606970),
    reinterpret_cast<void*>(&fix_multiline_selection_005fdaf0),
    reinterpret_cast<void*>(&reject_file_list_action_00605f70),
};
void* const layout_file_list_link_base_table_006f9870[1] = {
    reinterpret_cast<void*>(&pure_call_006c4ac0),
};
void* const layout_scroll_group_link_table_006f9874[2] = {
    reinterpret_cast<void*>(&enable_scroll_link_00606ca0),
    reinterpret_cast<void*>(&disable_scroll_link_00606cf0),
};
extern const float row_scrollbar_width_006f97d8 = 17.0f;
}
