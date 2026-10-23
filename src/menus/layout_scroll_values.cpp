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
