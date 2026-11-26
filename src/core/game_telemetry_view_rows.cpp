#include <cstddef>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/main_model_render_selection.h"
#else
#include "background_configuration_file.h"
#include "game_background.h"
#include "game_server_session_transition.h"
#include "network/session_activation.h"

namespace nr2003::network {
void __cdecl remove_remote_recorded_model_005aa420(std::uint32_t);
}
#endif

namespace {
constexpr std::uint32_t row_count = 48;
constexpr std::size_t model_stride = 0x15b8;

struct ViewRow {
    std::uint8_t active;
    std::uint8_t remote;
    std::uint8_t changed;
    std::uint8_t has_second_value;
    std::uint8_t pending_status[2];
    std::uint8_t sent;
    std::uint8_t descriptor[0xaf];
    std::uint8_t foreground[0x18];
};
static_assert(offsetof(ViewRow, sent) == 6);
static_assert(offsetof(ViewRow, descriptor) == 7);
static_assert(sizeof(ViewRow) == 0xce);
static_assert(row_count * sizeof(ViewRow) == 0x26a0);

std::uint32_t read_word(const void* address) {
    std::uint32_t value;
    std::memcpy(&value, address, sizeof value);
    return value;
}

ViewRow& row_at(std::uint8_t* bank, std::uint32_t slot) {
    return *reinterpret_cast<ViewRow*>(bank + slot * sizeof(ViewRow));
}

// 00574330 (Main) / 00573E40 (Server). The teardown copies of these
// entries have internal linkage in game_background.cpp / server_game_main.cpp.
void clear_inactive_remote_rows(std::uint8_t* bank, std::uint8_t& dirty,
                                void (__cdecl* remove_remote)(std::uint32_t)) {
    for (std::uint32_t slot = 0; slot != row_count; ++slot) {
        auto& row = row_at(bank, slot);
        if (row.active || !row.remote) continue;
        row.remote = 0;
        dirty = 1;
        remove_remote(slot);
    }
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl game_background_phase_0055a0b0();
void __cdecl unlink_client_model_00563240(void*);
void __cdecl remove_remote_recorded_model_005a9f30(unsigned);

#if defined(NR2003_SERVER_TELEMETRY_VIEW_REFRESH_BINDINGS)
// These are Server entries, not the same-address or shifted Main providers.
void __cdecl reset_client_model_00562cd0(std::uint32_t);
void __cdecl reset_recorded_model_005a9ed0(std::uint32_t);
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t, void*, void*);
std::int32_t __cdecl context_mode_005c2830(void*);
bool __cdecl is_socket_context_005c2800(const void*);
std::int32_t __cdecl context_state_005c2850(const void*);
#endif

namespace {
constexpr std::uint8_t* cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}
constexpr auto* rows = cell(0x00c717a0);
constexpr auto* first_dirty = cell(0x00c73e40);
constexpr auto* second_dirty = cell(0x00c73e70);

// 00562D80. The notification at 00538E90 is a bare RET.
void remove_client_model_00562d80(std::uint32_t slot) {
    auto* const model = static_cast<std::uint8_t*>(model_render_record_00562a80(slot));
    if (read_word(model + 4)) unlink_client_model_00563240(model);
    cell(0x00c1163a)[slot * model_stride] = 0;
}

#if defined(NR2003_SERVER_TELEMETRY_VIEW_REFRESH_BINDINGS)
// 005A9E70, the same bank used by Server recording and 005A9F30.
void* recorded_model_at_005a9e70(std::uint32_t slot) {
    return cell(0x00e0b2a8) + slot * model_stride;
}

void* background_context() {
    return *reinterpret_cast<void* volatile*>(cell(0x00c07204));
}

void refresh_model(void* model) {
    using Refresh = void (__thiscall*)(void*);
    (*static_cast<Refresh**>(model))[0](model);
}
#endif
} // namespace

// 00573B10 clears all 0x9A8 dwords, including the foreground part of each row.
void __cdecl initialize_background_driver_rows_00573b10() {
    std::memset(rows, 0, row_count * sizeof(ViewRow));
    *first_dirty = 1;
    *second_dirty = 1;
}

#if defined(NR2003_SERVER_TELEMETRY_VIEW_REFRESH_BINDINGS)
// 00573B30. 005B57C0 passes a decoded message to 005B5CA0. That dispatcher
// calls here at 005B5F45 for 0x80 and at 005B61C7 for each 0xAF-byte row of 0x82.
void __cdecl refresh_background_driver_00573b30(const void* descriptor) {
    const auto* const input = static_cast<const std::uint8_t*>(descriptor);
    const auto slot = [input] { return read_word(input + 0xa8); };
    const auto initial_slot = slot();
    const auto phase = game_background_phase_0055a0b0();
    const auto request = read_word(cell(0x00c05844)); // 0055A0D0.
    auto& row = row_at(rows, initial_slot);
    const bool matched = row.active && read_word(row.descriptor + 0xa4) == read_word(input + 0xa4);

    if (matched && (read_word(row.descriptor + 0x90) != read_word(input + 0x90) ||
                    read_word(row.descriptor + 0x94) != read_word(input + 0x94) ||
                    read_word(row.descriptor + 0x9c) != read_word(input + 0x9c))) {
        row.changed = 1;
        row.has_second_value = read_word(input + 0x94) != 0;
        row.pending_status[0] = 0;
        row.pending_status[1] = 0;
    }
    std::memcpy(row.descriptor, input, sizeof row.descriptor);
    auto* const model = static_cast<std::uint8_t*>(model_render_record_00562a80(slot()));
    model[0x59b] = input[0xac];

    bool copy = false;
    if (matched) {
        if (phase > 1) {
            const auto current_slot = slot();
            const auto selected = selected_model_index_0055a610();
            if (!(current_slot == selected && (phase == 4 || phase == 5) && request == 3)) {
                refresh_model(model_render_record_00562a80(current_slot));
                refresh_model(recorded_model_at_005a9e70(slot()));
                copy = context_mode_005c2830(background_context()) != 1;
            }
        }
    } else {
        if (phase > 1) reset_client_model_00562cd0(slot());
        reset_recorded_model_005a9ed0(slot());
        row.has_second_value = read_word(input + 0x94) != 0;
        row.changed = 1;
        row.pending_status[0] = 0;
        row.pending_status[1] = 0;
        row.active = 1;
        row.remote = 1;
        if (phase > 1) refresh_model(model_render_record_00562a80(slot()));
        refresh_model(recorded_model_at_005a9e70(slot()));
        copy = is_socket_context_005c2800(background_context()) &&
               context_state_005c2850(background_context()) == 2 &&
               context_mode_005c2830(background_context()) != 1;
    }

    if (copy) {
        auto* const current = static_cast<std::uint8_t*>(model_render_record_00562a80(slot()));
        const auto copy_slot = slot();
        copy_session_model_00433cb0(copy_slot, current + 0x58e, cell(0x00c078e4) + copy_slot * 0x32cu);
    }
    row.sent = 0;
    *first_dirty = 1;
    *second_dirty = 1;
}
#endif

// 00573DF0. The 0x43 case of 005B5CA0 calls here at 005B5ECF.
void __cdecl remove_background_driver_00573df0(std::uint32_t slot) {
    remove_client_model_00562d80(slot);
    *first_dirty = 1;
    auto& row = row_at(rows, slot);
    row.active = 0;
    if (game_background_phase_0055a0b0() != 4)
        clear_inactive_remote_rows(rows, *first_dirty, remove_remote_recorded_model_005a9f30);
    row.sent = 0;
    *second_dirty = 1;
}
} // namespace nr2003::server
#else
namespace nr2003::core {
namespace {
// 00563270. The notification at 00539380 is a bare RET.
void remove_client_model_00563270(std::uint32_t slot) {
    auto* const model = static_cast<std::uint8_t*>(server_model_interface_00562f70(slot));
    if (read_word(model + 4)) network::unlink_client_model_00563730(model);
    network::client_model_view_00c125ca[slot * model_stride] = 0;
}
} // namespace

// Main's 005B5CA0 is a thunk, not the Server dispatcher at that address.
// Main 005B5CB0 passes decoded messages to 005B6190 at 005B5D1F.
// The dispatcher calls 00574020 at 005B6435 (0x80) and 005B66B7 (0x82).
// Its 0x43 case calls this entry, 005742E0, at 005B63BF.
void __cdecl remove_background_driver_005742e0(std::uint32_t slot) {
    using namespace network;
    remove_client_model_00563270(slot);
    *client_view_first_flag_00c74dd0 = 1;
    auto& row = row_at(client_model_records_00c72730, slot);
    row.active = 0;
    if (game_background_phase_0055a5a0() != 4)
        clear_inactive_remote_rows(client_model_records_00c72730, *client_view_first_flag_00c74dd0,
                                   remove_remote_recorded_model_005aa420);
    row.sent = 0;
    *client_view_second_flag_00c74e00 = 1;
}
} // namespace nr2003::core
#endif
