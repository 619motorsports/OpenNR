#include "lap_time_menu.h"
#include "menu_column_commands.h"
#include "layout_column_row_selection.h"
#include "layout_column_row_insert.h"
#include "layout_column_cells.h"
#include "layout_controls.h"
#include "layout_text_methods.h"
#include "layout_multiline.h"
#include "window_dialogs.h"
#include "../core/crt_formatted_output.h"

namespace nr2003::menus {

namespace {

using VCallVoidFn = std::uint32_t(__thiscall*)(void*);
using VCallU32Fn = std::uint32_t(__thiscall*)(void*, std::uint32_t);

template <typename T>
inline T& field_at(void* base, std::uintptr_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

inline const std::uintptr_t* vtable_of(void* obj) {
    return *reinterpret_cast<const std::uintptr_t* const*>(obj);
}

#pragma pack(push, 4)
struct MenuSnapshotRow {
    std::uint32_t lap_index;
    double lap_time;
};
struct MenuLapSnapshot {
    std::int32_t count;
    double best_time;
    MenuSnapshotRow rows[512];
};
#pragma pack(pop)

inline double read_double(const void* ptr) {
    return *reinterpret_cast<const double*>(ptr);
}

} // namespace

// Main 0048C850..0048C8FD.
std::uint32_t __fastcall initialize_lap_time_menu_0048c850(void* receiver, void*, void* dialog) {
    auto* base = static_cast<std::uint8_t*>(receiver);
    if (!find_lap_time_columns_005fbd30(dialog, nullptr, reinterpret_cast<void**>(base + 0x0D),
            reinterpret_cast<const char*>(lap_time_view_0073c0dc))) return 0;
    if (!find_lap_time_group_005fbce0(dialog, nullptr, reinterpret_cast<void**>(base + 0x11),
            reinterpret_cast<const char*>(lap_time_view_0073c0e8))) return 0;
    if (!find_dialog_button_005fbdd0(dialog, nullptr, reinterpret_cast<void**>(base + 0x19),
            reinterpret_cast<const char*>(lap_time_view_0073c0f4))) return 0;
    if (!find_dialog_file_list_005fc260(dialog, nullptr, reinterpret_cast<void**>(base + 0x15),
            reinterpret_cast<const char*>(lap_time_view_0073c104))) return 0;
    if (!find_dialog_title_005fbf80(dialog, nullptr, reinterpret_cast<void**>(base + 0x04),
            reinterpret_cast<const char*>(lap_time_view_0073c0c8))) return 0;

    void* toggle_button = field_at<void*>(receiver, 0x19);
    const std::uint32_t title_id = (lap_time_display_mode_00443140() != 0) ? 0x49B4u : 0x49B3u;
    set_lap_time_title_0060bfa0(toggle_button, nullptr, title_id);

    reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x08 / 4])(receiver);
    reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x10 / 4])(receiver);
    return 1u;
}

// Main 0048CB90..0048CD3A.
std::uint32_t __fastcall update_lap_time_menu_0048cb90(void* receiver, void*, void* snapshot_ptr) {
    void* columns = field_at<void*>(receiver, 0x0D);
    if (!columns) return 0;

    const auto* snapshot = static_cast<const MenuLapSnapshot*>(snapshot_ptr);
    const std::int32_t count = snapshot->count;
    if (count < 0 || count >= 512) return 0;

    std::uint16_t text_buf[20]{};
    text_buf[0] = *reinterpret_cast<const std::uint16_t*>(lap_time_view_008c5f36);

    const std::int32_t existing_rows = column_control_row_count_006090a0(columns, nullptr);
    const std::int32_t total_rows = (count > existing_rows) ? count : existing_rows;
    const double invalid_ref = read_double(lap_time_view_006ea4b8);
    const double max_ref = read_double(lap_time_view_006f0ee8);

    for (std::int32_t row = 0; row < total_rows; ++row) {
        void* current_columns = field_at<void*>(receiver, 0x0D);
        if (row >= column_control_row_count_006090a0(current_columns, nullptr)) {
            append_column_control_row_00608f60(current_columns, nullptr);
        }

        if (row < count && snapshot->rows[row].lap_index < 512u) {
            set_lap_time_number_0048cd80(receiver, nullptr, row, snapshot->rows[row].lap_index + 1u);
            const double lap_time = snapshot->rows[row].lap_time;
            if (lap_time != invalid_ref && lap_time != max_ref) {
                if (lap_time_display_mode_00443140() == 0) {
                    format_lap_duration_00434cf0(text_buf, 20, lap_time, 3);
                } else {
                    const double track_len = static_cast<double>(*reinterpret_cast<const float*>(lap_time_view_00bddf2c));
                    format_lap_speed_00435150(text_buf, 20, track_len / lap_time, 3, 1, 0u);
                }
            } else {
                core::format_wide_006c5990(text_buf, reinterpret_cast<const std::uint16_t*>(lap_time_view_0073c114));
            }
            set_lap_time_text_0048cdc0(receiver, nullptr, row, text_buf);

            if (lap_time != invalid_ref && lap_time <= snapshot->best_time) {
                enable_menu_column_row_0048ce50(receiver, nullptr, row);
            } else {
                disable_menu_column_row_0048ce80(receiver, nullptr, row);
            }
        } else {
            clear_menu_column_row_0048cde0(receiver, nullptr, row);
        }
    }
    return 0;
}

// Main 0048CD80..0048CDBB.
std::uint32_t __fastcall set_lap_time_number_0048cd80(
    void* receiver, void*, std::int32_t row, std::uint32_t lap_number) {
    void* columns = field_at<void*>(receiver, 0x0D);
    if (!columns) return 0;

    std::uint16_t buffer[8];
    core::format_wide_006c5990(buffer, reinterpret_cast<const std::uint16_t*>(lap_time_view_0073c11c), lap_number);
    return set_column_cell_default_00608e50(columns, nullptr, row, 0, buffer);
}

// Main 0048CDC0..0048CDDA.
std::uint32_t __fastcall set_lap_time_text_0048cdc0(
    void* receiver, void*, std::int32_t row, const std::uint16_t* text) {
    void* columns = field_at<void*>(receiver, 0x0D);
    if (!columns) return 0;
    return set_column_cell_default_00608e50(columns, nullptr, row, 1, text);
}

// Main 004E2FD0..004E3008.
std::uint32_t __fastcall reset_lap_time_menu_004e2fd0(void* receiver, void*) {
    clear_menu_column_rows_0048ce20(receiver, nullptr);
    if (void* columns = field_at<void*>(receiver, 0x0D)) {
        while (column_control_row_count_006090a0(columns, nullptr) > 0) {
            remove_column_control_row_00608f80(columns, nullptr, 0);
        }
    }
    field_at<std::uint8_t>(receiver, 0x2076) = 0;
    return 0;
}

// Main 005FBCE0..005FBD27.
std::uint8_t __fastcall find_lap_time_group_005fbce0(
    void* dialog, void*, void** output, const char* name) {
    void* record = find_layout_record_0060e070(field_at<void*>(dialog, 0x29), name);
    if (record != nullptr) {
        if (void* control = field_at<void*>(record, 0x46D)) {
            if (layout_control_kind_00609e80(control, nullptr) == 0x16u) {
                *output = control;
                return 1u;
            }
        }
    }
    *output = nullptr;
    return 0;
}

// Main 005FBD30..005FBD77.
std::uint8_t __fastcall find_lap_time_columns_005fbd30(
    void* dialog, void*, void** output, const char* name) {
    void* record = find_layout_record_0060e070(field_at<void*>(dialog, 0x29), name);
    if (record != nullptr) {
        if (void* control = field_at<void*>(record, 0x46D)) {
            if (layout_control_kind_00609e80(control, nullptr) == 0x13u) {
                *output = control;
                return 1u;
            }
        }
    }
    *output = nullptr;
    return 0;
}

// Main 0060BFA0..0060BFAA.
std::uint32_t __fastcall set_lap_time_title_0060bfa0(void* button, void*, std::uint32_t resource_id) {
    void* label = field_at<void*>(button, 0x1FA);
    return reinterpret_cast<VCallU32Fn>(vtable_of(label)[0x74 / 4])(label, resource_id);
}

// Main 004E2F40..004E2F67.
std::uint32_t __fastcall hide_lap_time_menu_004e2f40(void* receiver, void*) {
    if (void* heading = field_at<void*>(receiver, 0x04)) {
        reinterpret_cast<VCallVoidFn>(vtable_of(heading)[0x4C / 4])(heading);
    }
    if (void* group = field_at<void*>(receiver, 0x11)) {
        reinterpret_cast<VCallVoidFn>(vtable_of(group)[0x4C / 4])(group);
    }
    const auto result = reinterpret_cast<VCallVoidFn>(vtable_of(receiver)[0x08 / 4])(receiver);
    field_at<std::uint8_t>(receiver, 0x0C) = 0;
    return result;
}

} // namespace nr2003::menus
