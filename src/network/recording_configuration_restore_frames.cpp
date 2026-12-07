#include "../platform/ptr32.h"
#include "core/background_configuration_file.h"
#include <intrin.h>
#include "core/game_background.h"
#include "core/game_server_configuration.h"
#include "core/game_server_model_updates.h"
#include "core/game_server_session_configure.h"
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

// Main 005631C0..00563263, 164 bytes. Retain the captured index and raw field stores.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) void __cdecl reset_client_model_005631c0(std::uint32_t) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = home[0];
    auto* prior = nr2003::core::server_model_interface_00562f70(index);
    if (*reinterpret_cast<const volatile Word*>(prior + 4u) != 0) unlink_client_model_00563730(prior);
    const Word offset = index * 0x15b8u;
    const Word model = nr::platform::ptr_to_u32(nr2003::core::server_model_interfaces_00c12030) + offset;
    *reinterpret_cast<volatile std::uint8_t*>(nr::platform::ptr_to_u32(client_model_view_00c125ca) + offset) = 1;
    reset_model_packet_00563080(reinterpret_cast<void*>(model), 1);
    for (Word field = 0; field != 4; ++field)
        *reinterpret_cast<volatile Word*>(model + 0x120bu + field * 4u) = 0;
    for (Word field = 0; field != 4; ++field)
        *reinterpret_cast<volatile Word*>(model + 0x11fbu + field * 4u) = 0;
    for (Word field = 0; field != 4; ++field) {
        *reinterpret_cast<volatile Word*>(model + 0x121bu + field * 4u) = 0x3f800000u;
        *reinterpret_cast<volatile Word*>(model + 0x122bu + field * 4u) = 0;
    }
    reset_background_model_interfaces_005392c0(index);
    clear_recorded_references_005632f0(reinterpret_cast<void*>(model));
}
#pragma optimize("", on)
}

// Main 005AA360..005AA37C, 29 bytes. The scaled index is consumed by the returned address.
namespace nr2003::network {
#pragma optimize("gty", on)
__declspec(noinline) void* __cdecl recorded_model_at_005aa360(std::uint32_t) {
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const std::uint32_t index = home[0];
    volatile std::uint32_t scaled = index * 695u;
    return reinterpret_cast<void*>(nr::platform::ptr_to_u32(recording_models_00e0c238) + scaled * 8u);
}
#pragma optimize("", on)
}

// Main 005AA3C0..005AA411, 82 bytes. Reset the original captured model index.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) void __cdecl reset_recorded_model_005aa3c0(std::uint32_t) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = home[0];
    auto* prior = recorded_model_at_005aa360(index);
    if (*reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(prior) + 4u) != 0)
        unlink_recorded_model_005aa570(prior);
    const Word offset = index * 0x15b8u;
    const Word model = nr::platform::ptr_to_u32(recording_models_00e0c238) + offset;
    *reinterpret_cast<volatile std::uint8_t*>(nr::platform::ptr_to_u32(client_remote_model_view_00e0c7d2) + offset) = 1;
    reset_model_packet_00563080(reinterpret_cast<void*>(model), 1);
    clear_recorded_references_005632f0(reinterpret_cast<void*>(model));
}
#pragma optimize("", on)
}

// Main 00563080..005630FA, 123 bytes. Read the flag BYTE before the model home.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) void __cdecl reset_model_packet_00563080(void*, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto initialize = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    const Word model = homes[0];
    if (initialize != 0) {
        set_model_reference_00563070(reinterpret_cast<void*>(model));
        auto* packet = nr2003::core::server_model_packet_00592db0(reinterpret_cast<std::uint8_t*>(model));
        const Word identity = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
        reinterpret_cast<nr2003::core::ServerSessionPacket*>(packet)->construct_0054b3c0(identity);
    }
    const Word identity = *reinterpret_cast<const volatile Word*>(model + 0x5b2u);
    *reinterpret_cast<volatile Word*>(model + 0x148fu) = 0;
    *reinterpret_cast<volatile Word*>(model + 0x1487u) = 0;
    *reinterpret_cast<volatile Word*>(model + 0x148bu) = 0;
    const Word selected = static_cast<Word>(nr2003::core::selected_server_model_0055ab00());
    if (identity == selected) {
        const Word render = *reinterpret_cast<const volatile Word*>(model_render_packet_00c7e75c);
        if (render != 0) {
            auto* packet = nr2003::core::server_model_packet_00592db0(reinterpret_cast<std::uint8_t*>(model));
            nr2003::core::write_session_model_packet_0054b0d0(packet, reinterpret_cast<void*>(render), 1);
        }
    }
}
#pragma optimize("", on)
}

// Main 005392C0..0053937C, 189 bytes. Keep each getter and virtual table read live.
namespace nr2003::network {
#pragma optimize("gt", on)
__declspec(noinline) void __cdecl reset_background_model_interfaces_005392c0(std::uint32_t) {
    using Word = std::uint32_t;
    using Reset = void (__fastcall*)(void*, void*, Word);
    if (nr2003::core::game_background_phase_0055a5a0() != 4) return;
    void* const first = nr2003::core::background_first_object_00538b00();
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word index = home[0];
    {
        void* const object = first;
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    {
        void* const object = nr2003::core::background_second_object_00538b10();
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    {
        void* const object = client_race_interface_00538b30();
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    {
        void* const object = nr2003::core::background_model_interface_00538b40();
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    {
        void* const object = nr2003::core::server_background_interface_00538b20();
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    {
        void* const object = record_controller_receiver_00538b50();
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    {
        void* const object = nr2003::core::background_auxiliary_interface_00538b60();
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    for (Word current = 0; current != 2; ++current) {
    {
        void* const object = nr2003::core::background_player_interface_00538b80(current);
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    }
    for (Word current = 0; current != 2; ++current) {
    {
        void* const object = nr2003::core::background_named_interface_00538b70(current);
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    }
    for (Word current = 0; current != 26; ++current) {
    {
        void* const object = nr2003::core::background_record_interface_00538b90(current);
        const Word table = *reinterpret_cast<const volatile Word*>(object);
        (*reinterpret_cast<Reset const volatile*>(table + 0x14u))(object, reinterpret_cast<void*>(table), index);
    }
    }
}
#pragma optimize("", on)
}

// Main 00563070..0056307E, 15 bytes. Return the captured original pointer.
namespace nr2003::network {
#pragma optimize("", off)
__declspec(noinline) void* __cdecl set_model_reference_00563070(void*) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word model = home[0];
    *reinterpret_cast<volatile Word*>(model + 0x15b4u) = 0;
    return reinterpret_cast<void*>(model);
}
#pragma optimize("", on)
}

#pragma runtime_checks("", restore)
