#include "game_server_session_control.h"
#include "../network/socket_service.h"

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
}
// Main 00544B90, 27 bytes. Publish the increment before its unsigned range check.
std::uint32_t __cdecl advance_server_generation_00544b90() {
    const auto next=field(game_server_active_0074c86c)+1u;
    field(game_server_active_0074c86c)=next;
    if (next<=15u) return next;
    field(game_server_active_0074c86c)=1;return 1;
}
// Main 0056E150, 17 bytes. A nonnegative limit receives no store.
std::int32_t __cdecl server_session_switch_limit_0056e150() {
    const auto value=field<std::int32_t>(server_session_switch_limit_0074ee88);
    if (value>=0) return value;
    field(server_session_switch_limit_0074ee88)=0;return 0;
}
// Main 005A1980, 15 bytes. Native code defines the complete EAX predicate.
std::uint32_t __fastcall ServerSessionControlModel::active_005a1980() {return field<std::int32_t>(this,0x5b6)<=10;}
// Main 005A1920, 87 bytes. Read both old words before the native stores that follow them.
void __thiscall ServerSessionControlModel::shift_ticks_005a1920(std::uint32_t delta) {
    const auto value=network::count10_005cebb0(field(this,0x5bf)+delta);
    const auto first=field<std::uint16_t>(this,0x603);
    const auto changed=((value*2u)^first)&0x7feu;
    field(this,0x5bf)=value;
    const auto second=field<std::uint16_t>(this,0x5c5);
    field<std::uint16_t>(this,0x603)=static_cast<std::uint16_t>(changed^first);
    field<std::uint16_t>(this,0x5c5)=static_cast<std::uint16_t>(((second^value)&0x3ffu)^second);
}
// Main 00546590, 73 bytes. The model is read again after its active predicate.
void __cdecl restart_server_model_clock_00546590(std::uint8_t* context) {
    const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* record=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu);
    auto* model=field<ServerSessionControlModel*>(record);
    if (!model || !model->active_005a1980()) return;
    const auto delta=field(game_server_packet_value_00be1010);
    field<ServerSessionControlModel*>(record)->shift_ticks_005a1920(delta);
}
// Main 005465E0, 104 bytes. Capture the clock delta across both phase providers.
void __cdecl restart_server_clock_005465e0() {
    const auto now=static_cast<std::uint32_t>(network::server_count_005f7cc0());
    const auto delta=now+1u-field(game_server_packet_count_00bebca8);
    field(game_server_packet_value_00be1010)=delta;
    __asm {
        push 2
        call set_game_server_phase_00544e70
        push 1
        call set_server_phase_count_00544ea0
        add esp,8
    }
    for (std::uint32_t index=0;index<48;++index)
        reinterpret_cast<ServerSessionAuxiliary*>(nr::physics::model_aux_records_00b32e20[index])->shift_ticks_005a0b20(delta);
    __asm {
        push offset set_server_pending_packet_00546500
        call visit_server_state_contexts_00544de0
        push offset restart_server_model_clock_00546590
        call visit_server_state_contexts_00544de0
        add esp,8
    }
}
// Main 00546820, nine bytes; 00546830, nine bytes.
__declspec(naked) void __cdecl wait_server_phase_00546820() {
    __asm {push 3
        call set_server_phase_count_00544ea0
        pop ecx
        ret}
}
__declspec(naked) void __cdecl resume_server_phase_00546830() {
    __asm {push 2
        call set_server_phase_count_00544ea0
        pop ecx
        ret}
}
}
