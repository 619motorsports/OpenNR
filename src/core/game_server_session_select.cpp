#include "game_server_session_transition.h"
#include "../physics/model_initialize.h"
#include "../physics/model_wear.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_frame.h"
#include "../physics/track_surface_population.h"
#include "background_configuration_file.h"
#include "game_background.h"
#include "interface_startup.h"
#include "network/communication.h"
#include "network/record_controller_phase.h"
#include "network/recording_events.h"
#include "network/recording_lifecycle.h"
#include "network/session_activation.h"
#include "network/session_transition.h"
#include "physics/pit_lane_query.h"
#include "../network/socket_service.h"
#include <intrin.h>

namespace nr2003::core {
extern std::uint8_t reset_race_recording_00c534d0;
extern std::uint8_t track_session_active_00bd1194;

// Main 0055AA40 and 00569270. Reset the transition rate and consume the request.
static void reset_background_race_request() {
    auto* transition = reinterpret_cast<std::uint8_t*>(network::default_session_transition_0055a610());
    server_packet_field<float>(transition, 0) = 1.0f;
    set_game_background_request_0055a5b0(0);
}

// Main 00567140. The hooks at 0057DD70 and 0040EE40 return immediately.
void __cdecl finalize_background_race_00567140() {
    if (game_background_phase_0055a5a0() == 4
        && (game_background_request_0055a5c0() == 1 || game_background_request_0055a5c0() == 2))
        reset_background_race_request();

    // 00524900 / 00521BB0.
    static_cast<volatile std::uint8_t&>(track_session_active_00bd1194) = 0;
    finalize_background_interfaces_00539230();
    if (network::recording_active_00501480()) network::stop_recording_00501b30();
    if (static_cast<std::uint8_t>(nr::physics::check_default_model_00502460()))
        network::set_recording_mode_00502b50(1);
    if (static_cast<std::uint8_t>(nr::physics::default_model_ready_00500800())
        && static_cast<volatile std::uint8_t&>(reset_race_recording_00c534d0))
        network::reset_recording_005014a0();

    // 005669F0 / 00566A20. Scan the 48 client rows in address order.
    auto* row = server_model_interfaces_00c12030;
    for (unsigned i = 0; i != 48; ++i, row += 0x15b8) {
        if (server_packet_field<std::uint8_t>(row, 0x59a) && server_packet_field<std::uint32_t>(row, 4))
            network::unlink_client_model_00563730(row);
    }
    if (network::context_mode_005c2d20(game_background_context_00c08194) != 1)
        reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->end_session_00578630();

    if (game_background_request_0055a5c0() == 3) {
        set_game_background_request_0055a5b0(0);
        stop_recording_session_models_00550a10();
        if (static_cast<std::uint8_t>(nr::physics::default_model_ready_00500800())) {
            network::default_session_transition_0055a610()->set_linked_00568d10(0, 0, 0.0f);
            network::change_recording_playback_005024a0(20.0f, 0, 1);
        }
    }
    initialize_session_packets_00551800();
    // 0055A720.
    static_cast<volatile std::int32_t&>(network::record_controller_stage_00c067e0) = 0;
}

static void reset_session_auxiliary(std::int32_t* rate_home=nullptr) {
    auto rate = network::task_rate_005f7c50();
    if (!rate_home) rate_home=&rate;
    *rate_home=rate;
    using nr::physics::model_task_rate_00b32e1c;
    using nr::physics::model_task_step_00b32e18;
    using nr::physics::track_one_006e97d8;
    __asm {
        mov eax,rate_home
        fild dword ptr [eax]
        fstp model_task_rate_00b32e1c
        fld track_one_006e97d8
        fdiv model_task_rate_00b32e1c
        fstp model_task_step_00b32e18
    }
    for (std::uint32_t model = 0; model < 48; ++model) {
        auto* record = nr::physics::model_aux_records_00b32e20[model];
        nr::physics::initialize_model_aux_0059fa90(record);
        server_packet_field<std::uint32_t>(record, 0x270) = model;
        server_packet_field<std::uint32_t>(record, 0x328) = 5000;
    }
    initialize_session_packets_00551800();
}

// NR2003.exe 00509890, 223 bytes.
void __cdecl advance_server_session_00509890() {
    game_server_phase_00544e60();
    if (game_server_phase_count_00544e90() >= 2 && game_server_phase_count_00544e90() <= 3) {
        finish_server_phase_two_005467e0();
        *reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) = 1;
    }
    update_session_track_0050f2e0();
    end_session_interfaces_00538d20();
    void* cursor = nullptr;
    while (nr::physics::next_enabled_model_004f5f70(&cursor)) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        if (server_packet_field<std::uint32_t>(model, 4) != 0) unlink_session_model_004f60c0(model);
    }
    reset_session_auxiliary();
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->end_session_00578630();
    set_server_model_mode_00509bd0(0);
}

// NR2003.exe 00509630, 603 bytes. Model callbacks retain their native receivers and reloads.
// The outer frame keeps the cursor and packet at their native return-relative addresses.
#pragma runtime_checks("", off)
#pragma optimize("", off)
static void __fastcall select_session_body(std::uint8_t* frame,volatile std::uint32_t* homes) {
    const auto session=homes[0];
    if (session == 0) *reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(game_server_session_index_00bebde9) = session;
    const auto mode = game_server_mode_00544bb0();
    server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xB5) = mode;
    server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xBD) = 0;
    __asm {
        push 0
        call set_server_model_mode_00509bd0
        push offset reset_server_context_phase_00544c50
        call visit_server_state_contexts_00544de0
        push offset reset_server_context_models_00544c70
        call visit_server_state_contexts_00544de0
        add esp,0ch
    }
    reset_session_auxiliary(reinterpret_cast<std::int32_t*>(frame+0x14));
    for (std::uint32_t model = 0; model < 48; ++model) {
        auto* record = nr::physics::model_records_00acca30[model];
        if (server_packet_field<std::uint8_t>(record, 0x59A) == 0
            && server_packet_field<std::uint8_t>(record, 0x1182) == 0) continue;
        const auto index = server_packet_field<std::uint32_t>(record, 0x5B2);
        auto* packet=reinterpret_cast<std::uint32_t*>(frame+0x24);
        reinterpret_cast<ServerSessionPacket*>(packet)->construct_0054b3c0(index);
        __movsd(reinterpret_cast<unsigned long*>(record + 0x1327), reinterpret_cast<const unsigned long*>(packet), 26);
        const auto timestamp = network::interrupt_count_005f7cd0();
        server_packet_field<std::uint32_t>(record, 0x1323) = timestamp;
        server_packet_field<std::uint32_t>(record, 0x131B) = 0;
        server_packet_field<std::uint32_t>(record, 0x131F) = 0;
        server_packet_field<std::uint32_t>(record, 0x131B) = 0xFFFFFFFF;
        server_packet_field<std::uint32_t>(record, 0x131F) = 0xFFFFFFFF;
        if (static_cast<std::int32_t>(model) == selected_server_model_0055ab00()) {
            auto* selected = server_model_interface_00562f70(model);
            __asm {
                push model
                push selected
                call server_model_packet_00592db0
                add esp,4
                push eax
                call initialize_server_model_packet_00547ee0
                add esp,8
            }
        }
    }
    auto* cursor=reinterpret_cast<void**>(frame+0x10);
    *reinterpret_cast<void* volatile*>(cursor)=nullptr;
    auto more=nr::physics::next_enabled_model_004f5f70(cursor);
    while (more) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        auto* table = server_packet_field<std::uint8_t*>(model, 0);
        using Initialize = void (__fastcall*)(void*);
        const auto initialize = server_packet_field<Initialize>(table, 0);
        initialize(model);
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        auto* auxiliary = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)
            + 0xCCu + index * 0x32Cu);
        auto* descriptor=model+0x58e;
        __asm {
            push auxiliary
            push descriptor
            push index
            call copy_session_model_00433cb0
        }
        model = *reinterpret_cast<std::uint8_t* volatile*>(cursor);
        auto* scale=reinterpret_cast<std::uint32_t*>(frame+0x18);
        *reinterpret_cast<volatile std::uint32_t*>(scale)=server_packet_field<std::uint32_t>(model, 0x586);
        auto* output = model + 0x54C;
        auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
        const auto unit_word=server_packet_field<std::uint32_t>(configuration,0x50);
        auto* units=reinterpret_cast<volatile std::uint32_t*>(frame+0x1c);
        units[1]=0;
        units[0]=(unit_word&3u)+1u;
        auto* multiplier=reinterpret_cast<float*>(frame+0x14);
        __asm {
            mov eax,units
            fild qword ptr [eax]
            mov eax,multiplier
            fstp dword ptr [eax]
        }
        using nr::physics::track_length_00516e1a;
        using nr::physics::surface_milli_006ea67c;
        __asm {
            call track_length_00516e1a
            mov eax,multiplier
            fmul dword ptr [eax]
            mov edx, output
            mov dword ptr [edx + 4], 0
            push cursor
            mov eax,scale
            fmul dword ptr [eax]
            fmul dword ptr [surface_milli_006ea67c]
            fstp dword ptr [edx]
            call nr::physics::next_enabled_model_004f5f70
            add esp,10h
            mov more,al
        }
    }
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->begin_session_00578610();
    const volatile auto current_session = homes[0];
    const auto session_mode = *reinterpret_cast<volatile std::int16_t*>(reinterpret_cast<std::uintptr_t>(game_server_session_00bebd38)
        + 0x6Bu + current_session * 8u);
    if (session_mode == 5) server_packet_field<std::uint8_t>(server_model_bank_00c74e20, 0x995C) = 1;
    server_simulation_interface_00538ad0();
    __asm {
        push offset server_session_track_00be0d90
        call game_server_sequence_00544be0
        push eax
        push current_session
        mov ecx,offset server_session_engine_00e0ba38
        call ServerSessionEngine::begin_session_005a4100
    }
    begin_session_interfaces_00538cc0();
    begin_session_track_0050f1c0();
    auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    const auto last = server_packet_field<std::uint32_t>(configuration, 0x67) - 1u;
    if (static_cast<std::int32_t>(current_session) < static_cast<std::int32_t>(last)) {
        std::uint8_t skipped;
        __asm {
            push current_session
            call nr::physics::race_configuration_00544bf0
            push eax
            call skip_server_session_0056e7b0
            add esp,8
            mov skipped,al
        }
        if (skipped != 0) {
            advance_server_session_00509890();
            select_server_session_00509630(current_session + 1u);
        }
    }
}
#pragma optimize("", on)

__declspec(naked) void __cdecl select_server_session_00509630(std::uint32_t) {
    __asm {
        sub esp,7ch
        push ebx
        push ebp
        push esi
        push edi
        lea edx,[esp+90h]
        mov ecx,esp
        call select_session_body
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,7ch
        ret
    }
}
}
