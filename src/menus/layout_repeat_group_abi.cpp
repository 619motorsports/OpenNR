#include "layout_repeat_group.h"
#include "../core/crt_formatted_output.h"

namespace nr2003::menus {
using pump_detail::field;
using Word = std::uint32_t;
using Signed = std::int32_t;

const char layout_repeat_group_format_00755e74[] = "%d";

// 005FF4F0. The record can force a negative step even when the button is set.
Word __fastcall set_repeat_button_step_005ff4f0(void* button, void*, Word step) {
    auto* const record = field<void*>(button, 0xe);
    if ((record && !field<Word>(record, 0x441)) || !field<Word>(button, 0x1cb))
        step = 0u - step;
    field<Word>(button, 0x1ba) = step;
    return step;
}

// 005FF7E0. Apply the two signed bounds in order, even if they are reversed.
Word __fastcall refresh_repeat_group_label_005ff7e0(void* group, void*) {
    auto& value = field<Signed>(group, 0x9c1);
    const auto minimum = field<Signed>(group, 0x9b9);
    if (value < minimum) value = minimum;
    const auto maximum = field<Signed>(group, 0x9bd);
    if (value > maximum) value = maximum;
    char text[80];
    const auto chars = static_cast<Word>(core::format_006c4f81(text, layout_repeat_group_format_00755e74, value));
    if (auto* child = field<void*>(group, 0x9c5)) {
        if (auto* label = field<void*>(field<void*>(child, 0x1ae), 0))
            return profile_detail::invoke<Word>(label, 0x6c, static_cast<const char*>(text));
    }
    return chars;
}

Word __fastcall bind_repeat_group_child_005ff880(void* group, void*, void* child) {
    auto result = bind_multiline_group_child_005fddc0(group, nullptr, child);
    if (!(result & 0xffu)) return result;
    result = layout_control_kind_00609e80(child, nullptr);
    if (result == 13) {
        result = field<Word>(group, 0x9b5);
        if (result) result = set_repeat_button_step_005ff4f0(child, nullptr, result);
    }
    return (result & 0xffffff00u) | 1u;
}

// 005FFBC0 has no geometry effect or result.
void __fastcall ignore_repeat_group_geometry_005ffbc0(void*, void*, Word, Word, Word, Word) {}

void* __fastcall destroy_repeat_group_005ffbd0(void* group, void*, Word flags) {
    dispose_layout_group_0060a0b0(group, nullptr);
    if ((flags & 1u) && group) mem_free_005cfccc(group);
    return group;
}
}
