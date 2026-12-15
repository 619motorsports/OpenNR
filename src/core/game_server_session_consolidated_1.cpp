#include "../platform/ptr32.h"
#include "game_server_phases.h"
#include "../network/session_contexts.h"
#include <intrin.h>
#include "game_server_session_control.h"
#include "../physics/model_wear.h"
#include "game_server_receive.h"
#include "game_main.h"
#include "../network/socket_service.h"
#include "../network/context_protocol.h"
#include "game_server_session_transition.h"
#include "../physics/model_initialize.h"
#include "../network/communication.h"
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
#include "game_server_session_engine.h"
#include "task_clock_math.h"
#include "../physics/pit_lane_query.h"
#include "session_bank_release.h"

// === src/core/game_server_session_state.cpp ===
namespace nr2003::core {

// NR2003.exe 00544D80, 86 bytes. Reload the model after the real close-reason provider.
void __cdecl disconnect_game_server_model_00544d80(std::uint8_t* context) {
    network::close_alternative_context_005c2a20(context);
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto address = reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) + index * 1004u;
    auto* model = reinterpret_cast<volatile std::uintptr_t*>(address);
    if (*model != 0) {
        const auto reason = network::context_close_reason_005c3150(context);
        release_server_model_004f8c80(*model, reason);
        *model = 0;
    }
}

// NR2003.exe 00544D20, 33 bytes.
std::int32_t __cdecl game_server_record_state_00544d20(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    const auto address = reinterpret_cast<std::uintptr_t>(game_server_record_state_00be11a3) + index * 1004u;
    return *reinterpret_cast<volatile std::int32_t*>(address);
}

// NR2003.exe 00509990, eleven bytes; 005099D0, six bytes. Keep the discarded phase query.
std::uint32_t __cdecl game_server_session_index_00509990() {
    game_server_phase_00544e60();
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_index_00bebde9);
}
std::uint32_t __cdecl game_server_session_count_005099d0() {
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_count_00bebd9f);
}

// NR2003.exe 0056E680, 37 bytes. The native initializer leaves all other session bytes untouched.
void __cdecl initialize_game_server_session_0056e680(void* session) {
    if (session == nullptr) return;
    const auto base = reinterpret_cast<std::uintptr_t>(session);
    *reinterpret_cast<volatile std::uint8_t*>(base) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x20) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x40) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(base + 0x67) = 0;
    __stosd(reinterpret_cast<unsigned long*>(base + 0x44), 0, 8);
    *reinterpret_cast<volatile std::uint16_t*>(base + 0x64) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(base + 0x66) = 0;
}

}

// === src/core/game_server_session_control.cpp ===
namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* model(std::uint32_t index) {
    return field<void*>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu));
}
bool permitted(std::uint8_t* context) {
    return (field<std::uint8_t>(model(network::context_index_005c2e10(context)),0x1234)&1u)!=0;
}
std::uint32_t count_range(std::int32_t first,std::int32_t last) {
    return count_server_sessions_004faa30(nr::physics::race_configuration_00544bf0(),first,last);
}
}

// Main 004FAA30, 47 bytes. The configuration word is read again for every session.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __cdecl count_server_sessions_004faa30(void*,std::int32_t first,std::int32_t last) {
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    volatile auto cursor=static_cast<std::uint32_t>(first);
    const volatile auto end=last;
    std::uint32_t count=0;
    while (static_cast<std::int32_t>(cursor)<=end) {
        if (!skip_server_session_0056e7b0(reinterpret_cast<void*>(homes[0]),cursor)) ++count;
        cursor=cursor+1u;
    }
    return count;
}

// Main 004FA890, 126 bytes. Capture the target only after the count query.
__declspec(noinline) void __cdecl receive_server_selection_004fa890(std::uint8_t*,std::uint32_t) {
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if (!permitted(reinterpret_cast<std::uint8_t*>(homes[0])) || game_server_phase_00544e60()!=2
        || game_server_phase_count_00544e90()<1) return;
    const auto count=static_cast<std::int32_t>(game_server_session_count_005099d0());
    const volatile auto target=static_cast<std::int32_t>(homes[1]);
    if (target>=count) return;
    auto current=static_cast<std::int32_t>(game_server_session_index_00509990());
    while (current<target) {
        if (current!=-1) {advance_server_session_00509890();clear_server_phase_pending_00509970();}
        select_server_session_00509630(static_cast<std::uint32_t>(current)+1u);
        current=static_cast<std::int32_t>(game_server_session_index_00509990());
    }
}

// Main 004FA910, 284 bytes. Only the denied counted transition reloads the original context word.
__declspec(noinline) void __cdecl receive_server_mode_004fa910(std::uint8_t*,std::uint32_t) {
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* volatile context=reinterpret_cast<std::uint8_t*>(homes[0]);
    if (!permitted(context) || game_server_phase_00544e60()!=2 || game_server_phase_count_00544e90()<1) return;
    const auto count=static_cast<std::int32_t>(game_server_session_count_005099d0());
    const volatile auto target=static_cast<std::int32_t>(homes[1]);
    if (target>=count) return;
    const auto current=static_cast<std::int32_t>(game_server_session_index_00509990());
    const auto skipped=target<=current ? count_range(target,current) : 0u;
    if (current!=-1) {
        bool change=(field<std::uint8_t>(model(network::context_index_005c2e10(context)),0x1234)&2u)!=0;
        if (!change) change=!(server_configuration_limits_enabled_0056e130()&255u) || target>current;
        if (!change) {
            field(server_session_switch_count_00b63928)=field(server_session_switch_count_00b63928)+skipped;
            const auto limit=server_session_switch_limit_0056e150();
            change=field<std::int32_t>(server_session_switch_count_00b63928)<=limit;
            if (!change) context=reinterpret_cast<std::uint8_t*>(homes[0]);
        }
        if (change) {
            advance_server_session_00509890();clear_server_phase_pending_00509970();advance_server_generation_00544b90();
            select_server_session_00509630(target);game_server_session_index_00509990();return;
        }
    }
    const auto limit=server_session_switch_limit_0056e150();
    const auto total=field(server_session_switch_count_00b63928);
    if (static_cast<std::int32_t>(total)>=limit) {
        field(server_session_switch_count_00b63928)=total-skipped;
        report_server_model_004f9e70(context,2,0x88c,nullptr);
    }
}
#pragma optimize("", on)

// Main 004FAA60, 92 bytes; 004FAAC0, 82 bytes. Both paths repeat the native phase query.
void __cdecl receive_server_advance_004faa60(std::uint8_t* context) {
    if (!permitted(context)) return;
    if (game_server_phase_00544e60()==2 && game_server_phase_count_00544e90()==1) {advance_server_phase_three_005464e0();return;}
    if (game_server_phase_00544e60()==2 && game_server_phase_count_00544e90()==2) wait_server_phase_00546820();
}
void __cdecl receive_server_restart_004faac0(std::uint8_t* context) {
    if (!permitted(context)) return;
    if (game_server_phase_00544e60()==3) {restart_server_clock_005465e0();return;}
    if (game_server_phase_00544e60()==2 && game_server_phase_count_00544e90()==3) resume_server_phase_00546830();
}
// Main 004FAB20, 76 bytes; 004FAB70, 67 bytes.
void __cdecl receive_server_resume_004fab20(std::uint8_t* context) {
    if (permitted(context) && game_server_phase_00544e60()==2 && game_server_phase_count_00544e90()==1
        && (server_contexts_idle_004f7ed0()&255u)) resume_server_clock_00546750();
}
void __cdecl receive_server_finish_004fab70(std::uint8_t* context) {
    if (permitted(context) && game_server_phase_00544e60()==2 && game_server_phase_count_00544e90()>1) finish_server_phase_two_005467e0();
}
}
#pragma optimize("", on)

// === src/core/game_server_session_requests.cpp ===
#include "game_server_session_control.h"
#include "../network/socket_service.h"
#include "../network/session_contexts.h"

#pragma runtime_checks("", off)
namespace nr2003::core {
using network::next_socket_context_005c2d60;
using network::next_state_context_005c2db0;
using network::context_mode_005c2d20;
using network::context_index_005c2e10;
using network::server_count_005f7cc0;

// Main 004F7ED0, 74 bytes. The iterator result and final cursor are separate tests.
std::uint32_t __cdecl server_contexts_idle_004f7ed0() {
    std::uint8_t* volatile context=nullptr;
    auto** iterator=const_cast<std::uint8_t**>(&context);
    while (next_socket_context_005c2d60(iterator)) {
        if (context_mode_005c2d20(context)!=1) break;
    }
    return context==nullptr;
}

// Main 00546750, 130 bytes. Tick subtraction and record offsets wrap as DWORDs.
void __cdecl resume_server_clock_00546750() {
    const auto ticks=server_ticks_00509a60();
    const auto count=static_cast<std::uint32_t>(server_count_005f7cc0());
    const auto shift=ticks-count;
    const auto base=reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20);
    for (std::uint32_t index=0;index<48;++index) {
        auto* auxiliary=reinterpret_cast<ServerSessionAuxiliary*>(base+index*0x32cu);
        auxiliary->shift_ticks_005a0b20(shift);
    }
    set_server_phase_count_00544ea0(2);
    std::uint8_t* volatile context=nullptr;
    auto** iterator=const_cast<std::uint8_t**>(&context);
    while (next_state_context_005c2db0(iterator)) {
        const auto index=static_cast<std::uint32_t>(context_index_005c2e10(context));
        const auto record=reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu-0x187u;
        *reinterpret_cast<volatile std::uint8_t*>(record)=1;
    }
}
}
#pragma runtime_checks("", restore)

// === src/core/game_server_session_queries.cpp ===
namespace nr2003::core {
// NR2003.exe 005099A0, 11 bytes.
std::uint32_t __cdecl game_server_session_mode_005099a0() {
    game_server_phase_00544e60();
    return *reinterpret_cast<volatile std::uint32_t*>(game_server_session_00bebd38 + 0xB5);
}

// NR2003.exe 00544EA0, 10 bytes.
void __cdecl set_server_phase_count_00544ea0(std::uint32_t count) {
    *reinterpret_cast<volatile std::uint32_t*>(game_server_phase_count_00bebd34) = count;
}

// NR2003.exe 005464E0, 28 bytes.
void __cdecl advance_server_phase_three_005464e0() {
    const auto count = network::server_count_005f7cc0();
    *reinterpret_cast<volatile std::int32_t*>(game_server_packet_count_00bebca8) = count;
    set_game_server_phase_00544e70(3);
    set_server_phase_count_00544ea0(1);
}

// NR2003.exe 00509A70, 55 bytes.
void __cdecl update_server_race_phase_00509a70() {
    const auto rate = network::task_rate_005f7c50();
    if (*reinterpret_cast<volatile std::int32_t*>(game_server_session_00bebd38 + 0xBD) <= rate) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) == 0) return;
    *reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) = 0;
    if (game_server_phase_00544e60() == 2 && game_server_phase_count_00544e90() == 1)
        advance_server_phase_three_005464e0();
}

// NR2003.exe 0056E2B0, 36 bytes.
std::uint32_t __cdecl mode_0056e2b0() {
    return *reinterpret_cast<volatile std::uint8_t*>(server_mode_blocked_00c5f419) == 0
        && (*reinterpret_cast<volatile std::uint8_t*>(server_mode_first_00c5f425) != 0
            || *reinterpret_cast<volatile std::uint8_t*>(server_mode_second_00c5d37e) != 0);
}

// NR2003.exe 00539840, 14 bytes.
std::uint8_t __thiscall ServerModelStatus::session_flag_00539840(std::int32_t session) {
    return *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this)
        + 0x1274u + static_cast<std::uint32_t>(session));
}
}

namespace nr::physics {
// NR2003.exe 005099B0, 19 bytes. The native session stride is eight bytes.
std::int32_t __cdecl race_mode_005099b0() {
    nr2003::core::game_server_phase_00544e60();
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(nr2003::core::game_server_session_index_00bebde9);
    return *reinterpret_cast<volatile std::int16_t*>(reinterpret_cast<std::uintptr_t>(nr2003::core::game_server_session_00bebd38)
        + 0x6Bu + index * 8u);
}
}

// === src/core/game_server_session_contexts.cpp ===
namespace nr2003::core {
// NR2003.exe 00544C50, 32 bytes.
void __cdecl reset_server_context_phase_00544c50(std::uint8_t* context) {
    if (game_server_record_state_00544d20(context) == 3) set_game_server_record_state_00544c20(context, 2);
}

// NR2003.exe 00544C70, 114 bytes. Both context-index queries repeat for every model.
void __cdecl reset_server_context_models_00544c70(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    server_record_field<std::uint32_t>(index, -0x18F) = 0;
    server_record_field<std::uint32_t>(index, -0x18B) = 0;
    for (std::int32_t model = 0; model < 48; ++model) {
        const auto first = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(first, -0x186 + model * 4) = 0xFFFFFFFF;
        const auto second = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        server_record_field<std::uint32_t>(second, -0xC6 + model * 4) = 0xFFFFFFFF;
    }
}

// NR2003.exe 00544CF0, 48 bytes. Preserve the two DWORD stores for the native negative-five timestamp.
void __cdecl reset_server_context_time_00544cf0(std::uint8_t* context) {
    const auto index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    server_record_field<std::uint32_t>(index, -0x18F) = 0;
    server_record_field<std::uint32_t>(index, -0x18B) = 0xC0140000;
}

// NR2003.exe 00509BD0, 27 bytes.
void __cdecl set_server_model_mode_00509bd0(std::uint32_t mode) {
    game_server_phase_00544e60();
    server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xB9) = mode;
    visit_server_state_contexts_00544de0(reset_server_context_time_00544cf0);
}

// NR2003.exe 00509A00, 19 bytes.
std::int32_t __cdecl server_session_laps_00509a00() {
    game_server_phase_00544e60();
    const auto index = *reinterpret_cast<volatile std::uint32_t*>(game_server_session_index_00bebde9);
    return *reinterpret_cast<volatile std::int16_t*>(reinterpret_cast<std::uintptr_t>(game_server_session_00bebd38)
        + 0x6Du + index * 8u);
}

// NR2003.exe 00509A50, 12 bytes; 00509A60, 11 bytes.
void __cdecl increment_server_ticks_00509a50() {
    game_server_phase_00544e60();
    auto& ticks = server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xBD);
    ticks = ticks + 1u;
}
std::uint32_t __cdecl server_ticks_00509a60() {
    game_server_phase_00544e60();
    return server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xBD);
}
}

// === src/core/game_server_session_models.cpp ===
namespace nr2003::core {
// NR2003.exe 0055AB00, six bytes; 00562F70, 29 bytes; 00592DB0, ten bytes; 00538AD0, six bytes.
std::int32_t __cdecl selected_server_model_0055ab00() {
    return *reinterpret_cast<volatile std::int32_t*>(server_selected_model_00c06926);
}
std::uint8_t* __cdecl server_model_interface_00562f70(std::uint32_t model) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(server_model_interfaces_00c12030) + model * 0x15B8u);
}
std::uint8_t* __cdecl server_model_packet_00592db0(std::uint8_t* model) {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(model) + 0x1493u);
}
void* __cdecl server_simulation_interface_00538ad0() {
    return *reinterpret_cast<void* volatile*>(server_simulation_interface_00be0e30);
}

// NR2003.exe 00547EE0, 52 bytes. The packet-type setter precedes the two payload reads.
void __cdecl initialize_server_model_packet_00547ee0(std::uint8_t* packet, std::uint32_t model) {
    server_packet_field<std::uint32_t>(packet, 0) = 0;
    server_packet_field<std::uint32_t>(packet, 4) = 0;
    server_packet_field<std::uint32_t>(packet, 8) = 0;
    server_packet_field<std::uint32_t>(packet, 12) = 0;
    network::set_packet_count_005c3670(packet, 0x10);
    const auto previous = server_packet_field<std::uint32_t>(packet, 4);
    const auto current_model = *reinterpret_cast<volatile std::uint32_t*>(&model);
    server_packet_field<std::uint32_t>(packet, 4) = ((previous ^ current_model) & 0x7F) ^ previous;
}

// NR2003.exe 0054B3C0, 28 bytes.
void __thiscall ServerSessionPacket::construct_0054b3c0(std::uint32_t model) {
    initialize_server_model_packet_00547ee0(reinterpret_cast<std::uint8_t*>(this), model);
    initialize_fields_0054b410();
}

// NR2003.exe 0053D5F0, 20 bytes. EAX retains the output pointer; only its first byte receives a store.
std::uint8_t* __thiscall ServerRaceFlags::read_flag_0053d5f0(std::uint8_t* output, std::int32_t model) {
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this)
        + 0xCBu + static_cast<std::uint32_t>(model));
    *static_cast<volatile std::uint8_t*>(output) = flag;
    return output;
}

// NR2003.exe 00509B60, 102 bytes.
std::int32_t __cdecl game_server_model_mode_00509b60(std::int32_t model) {
    game_server_phase_00544e60();
    if (model != -1 && nr::physics::race_mode_005099b0() == 5
        && server_packet_field<std::int32_t>(game_server_session_00bebd38, 0xB9) < 5) {
        auto flag = static_cast<std::uint32_t>(model);
        auto* race = static_cast<ServerRaceFlags*>(nr::physics::race_interface_00538ae0());
        race->read_flag_0053d5f0(reinterpret_cast<std::uint8_t*>(&flag), model);
        if ((flag & 2) == 0) {
            auto* status = nr::physics::model_interface_00538ab0();
            auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(status), 0);
            using Records = nr::physics::ModelLapRecords* (__fastcall*)(void*);
            const auto get_records = server_packet_field<Records>(table, 0x30);
            const auto count = get_records(status)->lap_count_005443c0(model);
            if (count != server_session_laps_00509a00())
                return server_packet_field<std::int32_t>(game_server_session_00bebd38, 0xB9);
        }
        return 5;
    }
    return server_packet_field<std::int32_t>(game_server_session_00bebd38, 0xB9);
}

// NR2003.exe 005A0B20, 56 bytes. Reload the second field before the first result store.
void __thiscall ServerSessionAuxiliary::shift_ticks_005a0b20(std::uint32_t delta) {
    auto* bytes = reinterpret_cast<std::uint8_t*>(this);
    const auto first = network::count10_005cebb0(server_packet_field<std::uint32_t>(bytes, 0x314) + delta);
    const auto second = server_packet_field<std::uint32_t>(bytes, 0x318);
    server_packet_field<std::uint32_t>(bytes, 0x314) = first;
    const auto shifted = network::count10_005cebb0(second + delta);
    server_packet_field<std::uint32_t>(bytes, 0x318) = shifted;
}

// NR2003.exe 005467E0, 60 bytes.
void __cdecl finish_server_phase_two_005467e0() {
    set_server_phase_count_00544ea0(1);
    const auto ticks = server_ticks_00509a60();
    const auto count = static_cast<std::uint32_t>(network::server_count_005f7cc0());
    const auto delta = count - ticks;
    for (std::uint32_t model = 0; model < 48; ++model) {
        auto* record = reinterpret_cast<ServerSessionAuxiliary*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)
            + model * 0x32Cu);
        record->shift_ticks_005a0b20(delta);
    }
}
}

// === src/core/game_server_session_select.cpp ===
namespace nr2003::core {
extern std::uint8_t reset_race_recording_00c534d0;
extern std::uint8_t track_session_active_00bd1194;

// Main 0055AA40 and 00569270. Reset the transition rate and consume the request.
static void reset_background_race_request() {
    network::default_session_transition_0055a610()->set_replay_rate_00569270(0x3f800000u);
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

static void reset_session_auxiliary() {
    const auto rate = network::task_rate_005f7c50();
    nr::physics::model_task_rate_00b32e1c = static_cast<float>(rate);
    nr::physics::model_task_step_00b32e18 = static_cast<float>(
        static_cast<double>(nr::physics::track_one_006e97d8) /
        nr::physics::model_task_rate_00b32e1c);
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
void __cdecl select_server_session_00509630(std::uint32_t session) {
    if (session == 0) *reinterpret_cast<volatile std::uint8_t*>(server_phase_pending_00b8f1f0) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(game_server_session_index_00bebde9) = session;
    const auto mode = game_server_mode_00544bb0();
    server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xB5) = mode;
    server_packet_field<std::uint32_t>(game_server_session_00bebd38, 0xBD) = 0;
    set_server_model_mode_00509bd0(0);
    visit_server_state_contexts_00544de0(reset_server_context_phase_00544c50);
    visit_server_state_contexts_00544de0(reset_server_context_models_00544c70);
    reset_session_auxiliary();
    for (std::uint32_t model = 0; model < 48; ++model) {
        auto* record = nr::physics::model_records_00acca30[model];
        if (server_packet_field<std::uint8_t>(record, 0x59A) == 0
            && server_packet_field<std::uint8_t>(record, 0x1182) == 0) continue;
        const auto index = server_packet_field<std::uint32_t>(record, 0x5B2);
        std::uint32_t packet[26];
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
            initialize_server_model_packet_00547ee0(server_model_packet_00592db0(selected), model);
        }
    }
    void* cursor = nullptr;
    auto more = nr::physics::next_enabled_model_004f5f70(&cursor);
    while (more) {
        auto* model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        auto* table = server_packet_field<std::uint8_t*>(model, 0);
        using Initialize = void (__fastcall*)(void*);
        const auto initialize = server_packet_field<Initialize>(table, 0);
        initialize(model);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
        auto* auxiliary = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)
            + 0xCCu + index * 0x32Cu);
        copy_session_model_00433cb0(index, model + 0x58e, auxiliary);
        model = *reinterpret_cast<std::uint8_t* volatile*>(&cursor);
        const float scale = server_packet_field<float>(model, 0x586);
        auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
        const auto unit_word = server_packet_field<std::uint32_t>(configuration, 0x50);
        const float multiplier = static_cast<float>((unit_word & 3u) + 1u);
        const float track_len = nr::physics::track_length_00516e1a();
        const float surface_milli = *reinterpret_cast<const float*>(&nr::physics::surface_milli_006ea67c);
        server_packet_field<std::uint32_t>(model, 0x550) = 0;
        server_packet_field<float>(model, 0x54C) = static_cast<float>(
            static_cast<double>(track_len) * multiplier * scale * surface_milli);
        more = nr::physics::next_enabled_model_004f5f70(&cursor);
    }
    reinterpret_cast<ServerModelBank*>(server_model_bank_00c74e20)->begin_session_00578610();
    const auto session_mode = *reinterpret_cast<volatile std::int16_t*>(reinterpret_cast<std::uintptr_t>(game_server_session_00bebd38)
        + 0x6Bu + session * 8u);
    if (session_mode == 5) server_packet_field<std::uint8_t>(server_model_bank_00c74e20, 0x995C) = 1;
    server_simulation_interface_00538ad0();
    const auto sequence = game_server_sequence_00544be0();
    reinterpret_cast<ServerSessionEngine*>(server_session_engine_00e0ba38)
        ->begin_session_005a4100(session, sequence, server_session_track_00be0d90);
    begin_session_interfaces_00538cc0();
    begin_session_track_0050f1c0();
    auto* configuration = static_cast<std::uint8_t*>(nr::physics::race_configuration_00544bf0());
    const auto last = server_packet_field<std::uint32_t>(configuration, 0x67) - 1u;
    if (static_cast<std::int32_t>(session) < static_cast<std::int32_t>(last)) {
        const auto skipped = skip_server_session_0056e7b0(
            nr::physics::race_configuration_00544bf0(), session);
        if (skipped != 0) {
            advance_server_session_00509890();
            select_server_session_00509630(session + 1u);
        }
    }
}
}

// === src/core/game_server_session_engine_values.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 005A5820, 88 bytes. Capture all four words before any aliased output write.
__declspec(noinline) void* __fastcall session_xor_bytes_005a5820(void*,void*,void* out_arg,const void* left_arg,const void* right_arg,std::uint32_t count_arg) {
#ifndef _WIN32
    auto* out = static_cast<std::uint8_t*>(out_arg);
    const auto* left = static_cast<const std::uint8_t*>(left_arg);
    const auto* right = static_cast<const std::uint8_t*>(right_arg);
    for (std::uint32_t i = 0; i < count_arg; ++i) {
        out[i] = static_cast<std::uint8_t>(left[i] ^ right[i]);
    }
    return out + count_arg;
#else
    (void)out_arg; (void)left_arg; (void)right_arg; (void)count_arg;
    auto* homes=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    volatile auto right=homes[2];
    volatile auto left=homes[1];
    volatile auto remaining=homes[3];
    volatile auto output=homes[0];
    if (static_cast<std::int32_t>(remaining)>=4) {
        auto words=remaining>>2;
        remaining=remaining-words*4u;
        do {
            const auto a=*reinterpret_cast<volatile std::uint32_t*>(left);
            const auto b=*reinterpret_cast<volatile std::uint32_t*>(right);
            left=left+4u;
            *reinterpret_cast<volatile std::uint32_t*>(output)=a^b;
            output=output+4u;
            right=right+4u;
        } while (--words);
    }
    while (remaining) {
        const auto a=*reinterpret_cast<volatile std::uint8_t*>(left);
        const auto b=*reinterpret_cast<volatile std::uint8_t*>(right);
        *reinterpret_cast<volatile std::uint8_t*>(output)=a^b;
        output=output+1u;
        right=right+1u;
        left=left+1u;
        remaining=remaining-1u;
    }
    return reinterpret_cast<void*>(output);
#endif
}
}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/game_server_session_advance.cpp ===
#include "game_server_session_advance_internal.h"
#include <cstring>

namespace nr2003::core {
using namespace session_advance_detail;

namespace {
U read_advance_protected_u32(void* object, U base_offset) {
    auto* lock_address = reinterpret_cast<std::uint8_t*>(object) + base_offset + 0xc;
    network::lock_protected_005f5890(lock_address);
    auto* key = word<U*>(object, base_offset + 8);
    auto* encoded = word<U*>(object, base_offset);
    const U result = word(encoded) ^ word(key);
    network::unlock_protected_005f58a0(lock_address);
    return result;
}
} // namespace

// Main 005A4CC0, 491 bytes.
void __thiscall ServerStepEngine::advance_005a4cc0(U session, double time_val, void* track) {
    auto* const object = reinterpret_cast<std::uint8_t*>(this);
    if (read_advance_protected_u32(object, 0x128) == 1)
        return;

    const auto saved_rand = static_cast<U>(random_integer_005f5670(word(object, 0x2b8)));
    U mode = read_advance_protected_u32(object, 0xb0);
    const U mode_float_bits = read_advance_protected_u32(object, 0xdc);
    float mode_float = 0.0f;
    std::memcpy(&mode_float, &mode_float_bits, sizeof(mode_float));

    const auto seed_base = static_cast<std::int32_t>(word(object, 0x154) + mode);
    const auto seed = static_cast<std::int32_t>(static_cast<double>(seed_base) + mode_float);
    seed_random_005f5650(seed, word(object, 0x2b8));

    std::uint64_t time_bits = 0;
    std::memcpy(&time_bits, &time_val, sizeof(time_bits));
    const auto time_low = static_cast<U>(time_bits & 0xffffffffu);
    const auto time_high = static_cast<U>(time_bits >> 32);
    update_session_direction_005a4690(object, nullptr, session, time_low, time_high);
    update_session_level_005a4b10(object, nullptr, session, time_low, time_high,
                                  nr::platform::ptr_to_u32(track));

    mode = read_advance_protected_u32(object, 0xb0);
    bool biased = false;
    if (static_cast<std::int32_t>(mode) < 2)
        biased = (read_advance_protected_u32(object, 0x2bc) == 0);

    float adjusted_level = word<float>(object, 0x108);
    if (biased) {
        adjusted_level = static_cast<float>(
            static_cast<double>(adjusted_level) +
            *reinterpret_cast<const volatile float*>(session_engine_level_bias_006f6f84));
    }
    word<float>(object, 0x10c) = adjusted_level;

    U amp_bits = 0;
    network::lock_protected_005f5890(object + 0xc);
    network::xor_bytes_00425e80(object, nullptr, &amp_bits, word<U*>(object), word<U*>(object, 8), 4);
    network::unlock_protected_005f58a0(object + 0xc);

    auto* const second_record = object + 0x2c;
    U raw_pressure_bits = 0;
    network::lock_protected_005f5890(second_record + 0xc);
    network::xor_bytes_00425e80(second_record, nullptr, &raw_pressure_bits,
                                word<U*>(second_record), word<U*>(second_record, 8), 4);
    network::unlock_protected_005f58a0(second_record + 0xc);

    float raw_pressure = 0.0f;
    std::memcpy(&raw_pressure, &raw_pressure_bits, sizeof(raw_pressure));
    const float scaled_pressure = static_cast<float>(
        static_cast<double>(raw_pressure) *
        *reinterpret_cast<const volatile float*>(session_engine_response_input_006f6f7c));
    U pressure_bits = 0;
    std::memcpy(&pressure_bits, &scaled_pressure, sizeof(pressure_bits));
    const U level_bits = word(object, 0x10c);

    const auto response_fn =
        reinterpret_cast<double(__cdecl*)(U, U, U)>(&session_engine_response_005a3ba0);
    word<float>(object, 0x124) =
        static_cast<float>(response_fn(level_bits, pressure_bits, amp_bits));
    seed_random_005f5650(static_cast<std::int32_t>(saved_rand), word(object, 0x2b8));
}
}

// === src/core/game_server_session_float_initialize.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_initialize.h"
#include "protected_integer_lifecycle_internal.h"
#include "game_main.h"
#include "network/context_protocol.h"

namespace nr2003::core {
using integer_lifecycle_detail::acquire;
using integer_lifecycle_detail::release;
using integer_lifecycle_detail::allocate_cell;
using integer_lifecycle_detail::free_cell;
using integer_lifecycle_detail::load_cell;
using integer_lifecycle_detail::store_cell;

// Main 004F6320, 564 bytes. Keep the observed second lock-call word.
void* __fastcall initialize_session_float_record_004f6320(void* object) {
    if (!*static_cast<volatile std::uint8_t*>(&network::protected_pool_ready_00f7212a)) {
        network::initialize_protected_pool_004f6a80(&network::protected_pool_00f6eafc,nullptr,network::protected_pool_storage_00f70918,0x1800,5);
        network::protected_pool_ready_00f7212a=1;
        network::protected_mask_00f72118=static_cast<U>(rdtsc_005cfcfc());
    }
    auto* pool=&network::protected_pool_00f6eafc;
    auto count=word<std::int32_t>(pool,4);
    store_cell(object,8,allocate_cell(pool,count));
    count=word<std::int32_t>(pool,4);
    store_cell(object,0,allocate_cell(pool,count));
    count=word<std::int32_t>(pool,4);
    auto* check=allocate_cell(pool,count);
    auto* key=load_cell(object,8);
    store_cell(object,4,check);
    word(key)=static_cast<U>(rdtsc_005cfcfc());
    key=load_cell(object,8);
    auto* encoded=load_cell(object,0);
    word(encoded)=word<U>(key);
    encoded=load_cell(object,0);
    const U mask=*static_cast<volatile U*>(&network::protected_mask_00f72118);
    check=load_cell(object,4);
    const U value=word<U>(encoded);
    auto* lock_address=reinterpret_cast<std::uint8_t*>(object)+0xc;
    const U secondary=value^mask;
    word(check)=secondary;
    network::initialize_protected_lock_005f5870(lock_address,0x20u);
    return object;
}

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/game_server_session_float_release.cpp ===
#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_shutdown.h"
#include "protected_integer_lifecycle_internal.h"

namespace nr2003::core {
using integer_lifecycle_detail::acquire;
using integer_lifecycle_detail::release;
using integer_lifecycle_detail::allocate_cell;
using integer_lifecycle_detail::free_cell;
using integer_lifecycle_detail::load_cell;

// Main 0054F880, 717 bytes. Each returned cell can change the next receiver field.
void __fastcall destroy_session_float_record_0054f880(void* object) {
    auto* pool=&network::protected_pool_00f6eafc;
    auto count=word<std::int32_t>(pool,4);
    auto* cell=load_cell(object,8);
    free_cell(pool,cell,0x600,count);
    count=word<std::int32_t>(pool,4);
    cell=load_cell(object,0);
    free_cell(pool,cell,0x600,count);
    count=word<std::int32_t>(pool,4);
    cell=load_cell(object,4);
    free_cell(pool,cell,0x600,count);
    network::destroy_protected_lock_005f5880(reinterpret_cast<std::uint8_t*>(object)+0xc);
}

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/game_server_session_timing.cpp ===
namespace nr2003::core {
const double server_tick_scale_006ed6d0 = 0.4;
const double server_tick_scale_006f54c8 = 0.65;

// NR2003.exe 005462B0, 254 bytes. The final interval is added twice in the native stop comparison.
void __cdecl update_server_phase_two_005462b0() {
    const auto phase = game_server_phase_count_00544e90();
    if (phase == 1) {
        step_server_session_00545e80();
        return;
    }
    if (phase != 2) return;
    const auto active = static_cast<std::uint8_t>(nr::physics::check_default_model_00502460());
    const auto cycles = static_cast<std::int64_t>(task_cpu_rate_005f7fb0());
    const double rounded_cycles = static_cast<double>(cycles);
    const auto rate = network::task_rate_005f7c50();
    const double factor = active ? server_tick_scale_006ed6d0 : server_tick_scale_006f54c8;
    const auto budget = static_cast<std::uint64_t>(
        static_cast<std::int64_t>((rounded_cycles / static_cast<double>(rate)) * factor));
    std::uint64_t elapsed = 0;
    if (budget != 0) {
        for (;;) {
            const auto before = rdtsc_005cfcfc();
            step_server_session_00545e80();
            const auto after = rdtsc_005cfcfc();
            const auto delta = after - before;
            elapsed += delta;
            if (elapsed + delta >= budget) break;
        }
    }
    if (nr::physics::race_mode_005099b0() == 7 && game_server_model_mode_00509b60(-1) == 6)
        finish_server_phase_two_005467e0();
}
}

// === src/core/game_server_session_bank.cpp ===
#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
// NR2003.exe 00577860, 51 bytes. Capture the sibling before each recursive release.
void __thiscall ServerSessionPayload::release_00577860() {
    session_bank_detail::release_payload(reinterpret_cast<std::uint8_t*>(this), server_model_bank_00c74e20);
}

// NR2003.exe 00577AD0, 16 bytes.
void* __cdecl recycle_session_payload_00577ad0(ServerSessionPayload* payload) {
    return session_bank_detail::recycle(server_model_bank_00c74e20, 0x9980,
        reinterpret_cast<std::uint8_t*>(payload));
}

// NR2003.exe 00578610, 25 bytes.
void __thiscall ServerModelBank::begin_session_00578610() {
    auto* bank = reinterpret_cast<std::uint8_t*>(this);
    server_packet_field<std::uint32_t>(bank, 0x6C14) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(server_bank_counter_00d358f4) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(server_bank_flag_00cb72f8) = 0;
    server_packet_field<std::uint8_t>(bank, 0x995C) = 0;
}

// NR2003.exe 00578550, 16 bytes. The pool descriptor is inside the existing bank view.
void __cdecl recycle_session_link_00578550(std::uint8_t* link) {
    session_bank_detail::recycle(server_model_bank_00c74e20, 0x9974, link);
}

// NR2003.exe 00578630, 206 bytes. Callbacks can change the active bank and list fields.
void __thiscall ServerModelBank::end_session_00578630() {
    session_bank_detail::end_session(reinterpret_cast<std::uint8_t*>(this), server_model_bank_00c74e20);
}

// NR2003.exe 00577EE0, 184 bytes.
void __thiscall ServerSessionLink::release_00577ee0() {
    session_bank_detail::release_link(reinterpret_cast<std::uint8_t*>(this), server_model_bank_00c74e20);
}
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
// Main 00577830, 35 bytes. Capture both public words before the first store.
ServerSessionPayload* __thiscall ServerSessionPayload::construct_00577830(std::uint32_t,std::uint32_t) {
    auto* home=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto second=home[1],first=home[0];
    auto* object=reinterpret_cast<std::uint8_t*>(this);
    server_packet_field<std::uint32_t>(object,0)=first;
    server_packet_field<std::uint32_t>(object,4)=second;
    server_packet_field<std::uint32_t>(object,8)=0;
    server_packet_field<std::uint32_t>(object,16)=0;
    server_packet_field<std::uint32_t>(object,12)=0;
    server_packet_field<std::uint32_t>(object,44)=0;
    server_packet_field<std::uint32_t>(object,40)=0;
    return this;
}

// Main 00577AB0, 20 bytes. The pool descriptor remains an existing bank view.
ServerSessionPayload* __cdecl allocate_session_payload_00577ab0(std::uint32_t) {
    auto* pool=server_packet_field<std::uint8_t*>(server_model_bank_00c74e20,0x9980);
    auto* result=server_packet_field<std::uint8_t*>(pool,0);
    if(result) {
        auto* next=server_packet_field<std::uint8_t*>(result,0);
        server_packet_field<std::uint8_t*>(pool,0)=next;
    }
    return reinterpret_cast<ServerSessionPayload*>(result);
}

// Main 00577A80, 38 bytes. Read the public words after allocation.
ServerSessionPayload* __cdecl create_session_payload_00577a80(std::uint32_t,std::uint32_t) {
    auto* home=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* result=allocate_session_payload_00577ab0(0x30);
    if(result) {
        const auto second=home[1],first=home[0];
        result=result->construct_00577830(first,second);
        if(result)return result;
    }
    return nullptr;
}

// Main 00578530, 20 bytes. The size argument does not affect the native pool.
ServerSessionLink* __cdecl allocate_session_link_00578530(std::uint32_t) {
    auto* pool=server_packet_field<std::uint8_t*>(server_model_bank_00c74e20,0x9974);
    auto* result=server_packet_field<std::uint8_t*>(pool,0);
    if(result) {
        auto* next=server_packet_field<std::uint8_t*>(result,0);
        server_packet_field<std::uint8_t*>(pool,0)=next;
    }
    return reinterpret_cast<ServerSessionLink*>(result);
}

// Main 00577E40, 153 bytes. Reload owners after each publication.
ServerSessionLink* __thiscall ServerSessionLink::construct_00577e40(
    std::uint32_t,std::uint32_t,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* object=reinterpret_cast<std::uint8_t*>(this);
    const U second=home[1],first=home[0];
    server_packet_field<U>(object,4)=second;
    const U payload=home[2];
    server_packet_field<U>(object,0)=first;
    server_packet_field<U>(object,0x3a)=payload;
    auto* owner=reinterpret_cast<std::uint8_t*>(first);
    const U first_count=server_packet_field<U>(owner,0x3c)+1u;
    server_packet_field<U>(owner,0x3c)=first_count;
    owner=server_packet_field<std::uint8_t*>(object,0);
    server_packet_field<std::uint8_t*>(object,0x46)=owner+0x10;
    auto* next=server_packet_field<std::uint8_t*>(owner,0x10);
    if(next) {
        if(owner==server_packet_field<std::uint8_t*>(next,0))
            server_packet_field<std::uint8_t*>(next,0x46)=object+0x42;
        else if(owner==server_packet_field<std::uint8_t*>(next,4))
            server_packet_field<std::uint8_t*>(next,0x4e)=object+0x42;
    }
    owner=server_packet_field<std::uint8_t*>(object,0);
    next=server_packet_field<std::uint8_t*>(owner,0x10);
    server_packet_field<std::uint8_t*>(object,0x42)=next;
    server_packet_field<std::uint8_t*>(owner,0x10)=object;
    owner=server_packet_field<std::uint8_t*>(object,4);
    const U second_count=server_packet_field<U>(owner,0x3c)+1u;
    server_packet_field<U>(owner,0x3c)=second_count;
    owner=server_packet_field<std::uint8_t*>(object,4);
    server_packet_field<std::uint8_t*>(object,0x4e)=owner+0x10;
    next=server_packet_field<std::uint8_t*>(owner,0x10);
    if(next) {
        if(owner==server_packet_field<std::uint8_t*>(next,4))
            server_packet_field<std::uint8_t*>(next,0x4e)=object+0x4a;
        else if(owner==server_packet_field<std::uint8_t*>(next,0))
            server_packet_field<std::uint8_t*>(next,0x46)=object+0x4a;
    }
    owner=server_packet_field<std::uint8_t*>(object,4);
    next=server_packet_field<std::uint8_t*>(owner,0x10);
    server_packet_field<std::uint8_t*>(object,0x4a)=next;
    server_packet_field<std::uint8_t*>(owner,0x10)=object;
    return this;
}

// Main 00578450, 212 bytes. Existing pairs update their frame and return zero.
std::uint32_t __cdecl create_physical_contact_link_00578450(
    std::uint32_t,std::uint32_t,std::uint32_t) {
    using U=std::uint32_t;
    auto* home=reinterpret_cast<volatile U*>(_AddressOfReturnAddress())+1;
    auto* first=reinterpret_cast<std::uint8_t*>(home[0]);
    auto* second=reinterpret_cast<std::uint8_t*>(home[1]);
    auto* link=server_packet_field<std::uint8_t*>(first,0x10);
    while(link) {
        auto* right=server_packet_field<std::uint8_t*>(link,4);
        if((right==second&&server_packet_field<std::uint8_t*>(link,0)==first)||
           (right==first&&server_packet_field<std::uint8_t*>(link,0)==second)) {
            server_packet_field<U>(link,0x3e)=home[2];
            return 0;
        }
        if(first==server_packet_field<std::uint8_t*>(link,0))
            link=server_packet_field<std::uint8_t*>(link,0x42);
        else if(first==right)
            link=server_packet_field<std::uint8_t*>(link,0x4a);
        else break;
    }
    link=server_packet_field<std::uint8_t*>(second,0x10);
    while(link) {
        auto* right=server_packet_field<std::uint8_t*>(link,4);
        if((right==second&&server_packet_field<std::uint8_t*>(link,0)==first)||
           (right==first&&server_packet_field<std::uint8_t*>(link,0)==second)) {
            server_packet_field<U>(link,0x3e)=home[2];
            return 0;
        }
        if(second==right)
            link=server_packet_field<std::uint8_t*>(link,0x4a);
        else if(second==server_packet_field<std::uint8_t*>(link,0))
            link=server_packet_field<std::uint8_t*>(link,0x42);
        else break;
    }
    const U second_data=server_packet_field<U>(second,8);
    const U first_data=server_packet_field<U>(first,4);
    auto* payload=create_session_payload_00577a80(first_data,second_data);
    if(payload) {
        auto* result=allocate_session_link_00578530(0x52);
        if(result) {
            result=result->construct_00577e40(nr::platform::ptr_to_u32(first),nr::platform::ptr_to_u32(second),nr::platform::ptr_to_u32(payload));
            if(result) {
                server_packet_field<U>(reinterpret_cast<std::uint8_t*>(result),0x3e)=home[2];
                return nr::platform::ptr_to_u32(result);
            }
        }
        payload->release_00577860();
        recycle_session_payload_00577ad0(payload);
    }
    return 0;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/core/game_server_session_interfaces.cpp ===
namespace nr2003::core {
// NR2003.exe .data word 0074C6F4, initialized to 0xffffffff.
volatile std::uint32_t server_interface_session_0074c6f4 = 0xffffffffu;

// NR2003.exe 00538AC0, six bytes; 00538AF0, fourteen bytes.
void* __cdecl server_session_interface_00538ac0() {
    return *reinterpret_cast<void* volatile*>(server_session_interface_00be0e2c);
}
void* __cdecl server_named_interface_00538af0(std::uint32_t index) {
    auto* table = *reinterpret_cast<std::uint8_t* volatile*>(server_named_interfaces_00be0e58);
    return server_packet_field<void*>(table, index * 4u);
}

static void session_interface_callback(void* object, std::uint32_t offset) {
    auto* table = server_packet_field<std::uint8_t*>(static_cast<std::uint8_t*>(object), 0);
    using Callback = void (__fastcall*)(void*);
    server_packet_field<Callback>(table, offset)(object);
}

// NR2003.exe 00538CC0, 95 bytes. Preserve callback order before the final mode and session queries.
void __cdecl begin_session_interfaces_00538cc0() {
    session_interface_callback(nr::physics::model_interface_00538ab0(), 8);
    session_interface_callback(server_session_interface_00538ac0(), 8);
    session_interface_callback(nr::physics::race_interface_00538ae0(), 8);
    session_interface_callback(server_simulation_interface_00538ad0(), 8);
    for (std::uint32_t index = 0; index < 26; ++index)
        session_interface_callback(server_named_interface_00538af0(index), 8);
    const auto mode = game_server_session_mode_005099a0();
    *reinterpret_cast<volatile std::uint32_t*>(server_interface_mode_00be0e64) = mode;
    const auto session = game_server_session_index_00509990();
    server_interface_session_0074c6f4 = session;
}

// NR2003.exe 00538D20, 74 bytes.
void __cdecl end_session_interfaces_00538d20() {
    for (std::uint32_t index = 0; index < 26; ++index)
        session_interface_callback(server_named_interface_00538af0(index), 12);
    session_interface_callback(server_simulation_interface_00538ad0(), 12);
    session_interface_callback(nr::physics::race_interface_00538ae0(), 12);
    session_interface_callback(server_session_interface_00538ac0(), 12);
    session_interface_callback(nr::physics::model_interface_00538ab0(), 12);
}
}
