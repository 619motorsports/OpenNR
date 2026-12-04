#include "menu_column_commands.h"
#include "layout_column_row_selection.h"
#include "layout_column_cells.h"
#include "layout_column_style.h"

namespace nr2003::menus {

// Main 0048CDE0.
std::uint32_t __fastcall clear_menu_column_row_0048cde0(void* self, void*, std::int32_t row) {
    auto* column = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(self) + 0x0d);
    if (column == nullptr || row < 0) return 0;
    if (row >= static_cast<std::int32_t>(column_control_row_count_006090a0(column, nullptr))) return 0;
    set_column_cell_default_00608e50(column, nullptr, row, 0, menu_column_blank_first_0073c124);
    set_column_cell_default_00608e50(column, nullptr, row, 1, menu_column_blank_second_0073c128);
    return 0;
}

// Main 0048CE20.
std::uint32_t __fastcall clear_menu_column_rows_0048ce20(void* self, void*) {
    auto* column = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(self) + 0x0d);
    if (column == nullptr) return 0;
    std::int32_t count = static_cast<std::int32_t>(column_control_row_count_006090a0(column, nullptr));
    for (std::int32_t i = 0; i < count; ++i) {
        clear_menu_column_row_0048cde0(self, nullptr, i);
        column = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(self) + 0x0d);
        count = static_cast<std::int32_t>(column_control_row_count_006090a0(column, nullptr));
    }
    return 0;
}

// Main 0048CE50.
std::uint32_t __fastcall enable_menu_column_row_0048ce50(void* self, void*, std::int32_t row) {
    auto* column = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(self) + 0x0d);
    if (column == nullptr || row < 0) return 0;
    if (row >= static_cast<std::int32_t>(column_control_row_count_006090a0(column, nullptr))) return 0;
    set_column_style_00608840(column, nullptr, row, -1, 1);
    return 0;
}

// Main 0048CE80.
std::uint32_t __fastcall disable_menu_column_row_0048ce80(void* self, void*, std::int32_t row) {
    auto* column = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(self) + 0x0d);
    if (column == nullptr || row < 0) return 0;
    if (row >= static_cast<std::int32_t>(column_control_row_count_006090a0(column, nullptr))) return 0;
    set_column_style_00608840(column, nullptr, row, -1, 0);
    return 0;
}

}
