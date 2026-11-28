#include "session_activation.h"
#include "session_queues.h"
#include "recording_lifecycle.h"
#include "core/game_server_session_transition.h"
#include "graphics/main_model_render_selection.h"
#include "physics/pit_lane_query.h"

namespace nr2003::network {

// NR2003.exe 005BADB0, 208 bytes in two native ranges. The input word becomes the transport pointer.
__declspec(noinline) void __cdecl activate_client_session_005badb0(void*) {
    struct Capture { std::uint8_t* config; SocketObject* volatile* incoming; } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.config, eax
        lea eax, [ebp + 8]
        mov dword ptr captured.incoming, eax
    }
    copy_client_config_0055aad0(captured.config + 0x98);
    if (create_client_transport_005c34f0(const_cast<SocketObject**>(captured.incoming), captured.config) == 0) return;
    if (acquire_primary_context_005c2860(const_cast<std::uint8_t**>(&core::game_background_context_00c08194)) == 0) {
        release_client_transport_005c3550(*captured.incoming);
        return;
    }
    reset_client_view_00574000();
    initialize_client_models_00563100();
    initialize_remote_client_models_005aa340();
    reset_client_transitions_0055ac30();
    // These four calls reuse the native pending argument packet and x87 results.
    __asm {
        mov ebx, dword ptr captured.incoming
        mov eax, dword ptr [ebx]
        push eax
        push eax
        call context_start_second_005c34e0
        mov edx, dword ptr [ebx]
        fstp dword ptr [esp]
        push edx
        call context_start_first_005c34d0
        mov eax, core::game_background_context_00c08194
        fstp dword ptr [esp]
        push eax
        call start_primary_session_005c28d0
        push 2
        call core::set_game_background_phase_0055a4f0
        add esp, 14h
    }
    if (core::game_server_view_active_0061f420()
        && context_mode_005c2d20(core::game_background_context_00c08194) != 1) {
        if (!core::game_server_view_active_0061f420()) return;
        const auto revision = *static_cast<volatile std::uint32_t*>(&client_view_revision_00f78618) + 1u;
        *static_cast<volatile std::uint32_t*>(&client_view_revision_00f78618) = revision;
        *static_cast<volatile std::uint32_t*>(&client_pending_revision_00f78170) = revision;
        return;
    }
    core::set_game_background_request_0055a5b0(2);
}

// Keep this caller outside the compiled file that reads its physical argument homes.
// NR2003.exe 005BB2F0..005BB339, 74 original bytes.
__declspec(noinline) void __cdecl deactivate_recording_session_005bb2f0() {
    core::set_game_background_request_0055a5b0(0);
    core::stop_recording_session_models_00550a10();
    if (model_frame_enabled_00551880() != 0) core::initialize_session_packets_00551800();
    if (static_cast<std::uint8_t>(nr::physics::default_model_ready_00500800()) == 0) return;
    default_session_transition_0055a610()->set_linked_00568d10(0, 0, 0.0f);
    change_recording_playback_005024a0(20.0f, 0, 1);
}

}
