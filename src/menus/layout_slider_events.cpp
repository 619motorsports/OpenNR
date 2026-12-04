#include "layout_slider.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
using pump_detail::field;
__declspec(noinline) std::uint32_t __fastcall dispatch_slider_event_005fea60(void* control, void*, const std::uint32_t* packet) {
    auto* original = control;
    auto* event = const_cast<std::uint32_t*>(packet);
    const auto kind = field<std::uint32_t>(event, 0);
    if (kind == 0xb0b) {
        if (!field<std::uint8_t>(original, 9) || field<std::uint8_t>(original, 0x1b2)) return 0xf00e;
        const auto orientation = field<std::uint32_t>(original, 0x1b4);
        const auto key = field<std::uint32_t>(event, 4);
        const auto backward = orientation ? 0x2500u : 0x2600u;
        const auto forward = orientation ? 0x2700u : 0x2800u;
        if (key != backward && key != forward) return 0xf00e;
        auto value = field<std::uint32_t>(original, 0x1c4) + (key == backward ? 0xffffffffu : 1u);
        const auto boundary = field<std::uint32_t>(original, key == backward ? 0x1bc : 0x1c0);
        if (key == backward ? static_cast<std::int32_t>(value) <= static_cast<std::int32_t>(boundary)
                            : static_cast<std::int32_t>(value) >= static_cast<std::int32_t>(boundary)) value = boundary;
        field<std::uint32_t>(original, 0x1c4) = value;
        notify_slider_value_005feca0(original, nullptr, value);
        notify_multiline_selection_005fdc00(original, nullptr, field<std::uint32_t>(original, 0x1c4));
        return 0xf00d;
    }
    if (kind != 0xb0c) return 0xf00e;
    const auto flags = field<std::uint32_t>(event, 0x10);
    if (flags & 2u) {
        begin_slider_drag_005fe7b0(original, nullptr);
        move_slider_drag_005fe7d0(original, nullptr, field<std::uint32_t>(event, 4), field<std::uint32_t>(event, 8));
    }
    if (flags & 1u) move_slider_drag_005fe7d0(original, nullptr, field<std::uint32_t>(event, 4), field<std::uint32_t>(event, 8));
    if (flags & 4u) end_slider_drag_005fe960(original, nullptr, field<std::uint32_t>(event, 4), field<std::uint32_t>(event, 8));
    return 0xf00d;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

