#include "game_server_session_control.h"
#include "../physics/model_wear.h"
#include <intrin.h>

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
    std::uint32_t result;
    // The range remains pending through the configuration getter.
    __asm {
        push last
        push first
        call nr::physics::race_configuration_00544bf0
        push eax
        call count_server_sessions_004faa30
        add esp,0ch
        mov result,eax
    }
    return result;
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
        auto* destination=context;
        const auto replacement=total-skipped;
        __asm {
            push 0
            push 88ch
            push 2
            push destination
            mov eax,replacement
            mov dword ptr [server_session_switch_count_00b63928],eax
            call report_server_model_004f9e70
            add esp,10h
        }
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
