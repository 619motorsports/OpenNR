#include "../platform/ptr32.h"
#include "core/background_configuration_file.h"
#include <intrin.h>
#include "core/game_background.h"
#include "core/game_server_configuration.h"
#include "core/game_server_model_updates.h"
#include "core/game_server_session_configure.h"
#include "core/interface_startup.h"
#include "core/game_server_session_step.h"
#include "core/player_directory.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/task_scheduler.h"
#include "graphics/main_model_render_update.h"
#include "network/communication.h"
#include "network/recording_playback_reset.h"
#include "network/recording_result_state.h"
#include "network/record_controller_finish.h"
#include "network/session_activation.h"
#include "network/session_transfer_external.h"
#include "physics/rts_piff_read.h"
#include "physics/rts_piff_read_chunk.h"
#include "physics/track_path_file.h"
#include "physics/model_damage_totals.h"

#pragma runtime_checks("", off)

// Main 0059CDD0..0059CE3E, 111 bytes. Keep header stores and output-home captures in order.
namespace nr2003::core {
// Main 00DA3850..00DA386B, bounded 28-byte header published by this provider.
extern std::uint32_t local_background_header_00da3850[7];

#pragma optimize("", off)
__declspec(noinline) void __cdecl publish_local_background_header_0059cdd0(void**, std::uint32_t*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    volatile Word* header = local_background_header_00da3850;
    const Word players = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9adc);
    const Word flags = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ad8);
    header[1] = players;
    const Word drivers = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ae4);
    const Word opponents = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ae0);
    header[0] = flags;
    header[3] = drivers;
    const Word output = homes[0];
    header[2] = opponents;
    const Word size_output = homes[1];
    header[4] = nr::platform::ptr_to_u32(background_configuration_view_00da9ae8);
    header[5] = nr::platform::ptr_to_u32(background_configuration_view_00da9b95);
    header[6] = nr::platform::ptr_to_u32(background_configuration_view_00da9b95) + drivers * 175u;
    *reinterpret_cast<volatile Word*>(output) = nr::platform::ptr_to_u32(local_background_header_00da3850);
    *reinterpret_cast<volatile Word*>(size_output) = 28;
}
#pragma optimize("", on)
}

// Main 0059CE40..0059CE78, 57 bytes. The pointer store precedes count and size-home reads.
namespace nr2003::core {
#pragma optimize("", off)
__declspec(noinline) void __cdecl publish_remote_background_payload_0059ce40(void**, std::uint32_t*) {
    using Word = std::uint32_t;
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = homes[0];
    *reinterpret_cast<volatile Word*>(output) = nr::platform::ptr_to_u32(background_configuration_view_00da9ad8);
    const Word players = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9adc);
    const Word drivers = *reinterpret_cast<const volatile Word*>(background_configuration_view_00da9ae4);
    const Word size = drivers * 175u + players * 520u + 189u;
    const Word size_output = homes[1];
    *reinterpret_cast<volatile Word*>(size_output) = size;
}
#pragma optimize("", on)
}

namespace nr2003::core {
// Main 004FA350..004FA3A5. Keep the original context home as the writable apply flag.
__declspec(noinline) void __cdecl receive_server_status_004fa350(std::uint8_t*, void*) {
    using Word = std::uint32_t;
    if (game_server_phase_00544e60() != 1) return;
    auto* const homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* const context = reinterpret_cast<std::uint8_t*>(homes[0]);
    const Word index = static_cast<Word>(network::context_index_005c2e10(context));
    const Word slot = nr::platform::ptr_to_u32(game_server_records_00be11a7) + index * 0x3ecu;
    const Word model = *reinterpret_cast<const volatile Word*>(slot);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(model + 0x1234u) & 1u) == 0) return;
    const Word payload = homes[1];
    homes[0] = 1;
    const Word configuration = *reinterpret_cast<const volatile Word*>(payload + 16u);
    apply_server_configuration_004f9780(reinterpret_cast<void*>(configuration), const_cast<Word*>(homes));
    apply_received_server_configuration_004f9990();
}

// Main 004F9990..004F99AE. Retain the reset, phase change, and session application order.
__declspec(noinline) void __cdecl apply_received_server_configuration_004f9990() {
    clear_server_model_preparation_004facb0();
    set_game_server_phase_00544e70(2);
    reinterpret_cast<ServerSessionConfiguration*>(server_session_engine_00e0ba38)->apply_005a3c00(game_server_session_00bebd38);
}

// Main 004FACB0..004FACBC. Clear the cursor before the delay.
__declspec(noinline) void __cdecl clear_server_model_preparation_004facb0() {
    *reinterpret_cast<volatile std::uint32_t*>(server_model_prepare_cursor_00b6e948) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(server_model_prepare_delay_00b6e94c) = 0;
}

// Main 00538B40..00538B45.
__declspec(noinline) void* __cdecl background_model_interface_00538b40() {
    return *reinterpret_cast<void* const volatile*>(startup_interface_slot_00be0e48);
}

// Main 00538B60..00538B65.
__declspec(noinline) void* __cdecl background_auxiliary_interface_00538b60() {
    return *reinterpret_cast<void* const volatile*>(startup_interface_slot_00be0e60);
}

// Main 00538B70..00538B7D. Read the original index home before the table pointer.
__declspec(noinline) void* __cdecl background_named_interface_00538b70(std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = *home;
    const Word table = *reinterpret_cast<const volatile Word*>(startup_interface_slot_00be0e50);
    return *reinterpret_cast<void* const volatile*>(table + index * 4u);
}

// Main 00538B80..00538B8D. Read the original index home before the table pointer.
__declspec(noinline) void* __cdecl background_player_interface_00538b80(std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = *home;
    const Word table = *reinterpret_cast<const volatile Word*>(startup_interface_slot_00be0e54);
    return *reinterpret_cast<void* const volatile*>(table + index * 4u);
}

// Main 00538B90..00538B9D. Read the original index home before the table pointer.
__declspec(noinline) void* __cdecl background_record_interface_00538b90(std::uint32_t) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = *home;
    const Word table = *reinterpret_cast<const volatile Word*>(startup_interface_slot_00be0e5c);
    return *reinterpret_cast<void* const volatile*>(table + index * 4u);
}
}
#pragma runtime_checks("", restore)
