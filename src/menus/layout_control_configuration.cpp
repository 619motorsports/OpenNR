#include "layout_control_state.h"

namespace nr2003::menus {
using pump_detail::field;
using profile_detail::invoke;

// NR2003.exe 00609D40..00609E15.
std::uint32_t __fastcall apply_control_child_configuration_00609d40(void* control, void*) {
    auto* child = field<void*>(control, 0x12);
    if (!child) return 0;

    invoke<void>(child, 0x0C, field<std::uint32_t>(control, 0x195));

    invoke<void>(
        child, 0x3C,
        field<std::uint32_t>(control, 0x4B),
        field<std::uint32_t>(control, 0x4F),
        field<float>(control, 0x7F),
        field<float>(control, 0x83),
        field<float>(control, 0x87),
        field<float>(control, 0x8B),
        field<std::uint32_t>(control, 0x53),
        field<std::uint32_t>(control, 0x57),
        field<std::uint32_t>(control, 0x5B),
        field<std::uint32_t>(control, 0x5F),
        field<std::uint32_t>(control, 0x63),
        field<std::uint32_t>(control, 0x67),
        field<std::uint32_t>(control, 0x6B),
        field<std::uint32_t>(control, 0x6F),
        field<std::uint32_t>(control, 0x73),
        field<std::uint32_t>(control, 0x77),
        field<std::uint32_t>(control, 0x7B));

    return invoke<std::uint32_t>(
        child, 0x30,
        field<std::uint32_t>(control, 0x27),
        field<std::uint32_t>(control, 0x2B),
        field<std::uint32_t>(control, 0x2F),
        field<std::uint32_t>(control, 0x33),
        field<std::uint32_t>(control, 0x37),
        field<std::uint32_t>(control, 0x3B),
        field<std::uint32_t>(control, 0x3F),
        field<std::uint32_t>(control, 0x43),
        field<std::uint32_t>(control, 0x47));
}
}
