#include "race_result_retirement.h"
#include "game_server_session_transition.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "../network/communication.h"
#include "../network/recording_result_state.h"
#include "../network/record_controller_finish.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* model_and_class(std::uint32_t identity,std::uint32_t* classification) {
    void* model;
    std::uint32_t state;
    __asm { push identity
        call nr::physics::get_model_record_004f5970
        mov model,eax
        push identity
        call network::recorded_result_class_00594f10
        mov state,eax
        add esp,8 }
    *classification=state;
    return model;
}
std::uint8_t session_flag(std::uint32_t identity) {
    std::uint8_t flag;
    __asm { push identity
        call server_session_interface_00538ac0
        mov ecx,eax
        call ResultSessionFlags::flag_0053b630
        mov flag,al }
    return flag;
}
}
// Main 0053B630, 14 bytes. The native interface returns AL and removes one argument.
std::uint8_t __thiscall ResultSessionFlags::flag_0053b630(std::uint32_t identity) {
    return field<std::uint8_t>(this,identity+0x338u);
}
// Main 0053DA40, 31 bytes. Capture the destination before its first store.
void __thiscall ResultRaceTotals::copy_0053da40(void* output) {
    auto* destination=output;
    const auto first=field<std::uint32_t>(this,0x9cc);
    field<std::uint32_t>(destination,0x1fa)=first;
    const auto second=field<std::uint32_t>(this,0x9d0);
    field<std::uint32_t>(destination,0x1fe)=second;
}
// Main 0053A3C0, 146 bytes. All 48 identity bytes remain live across callbacks.
void __cdecl retire_result_models_0053a3c0(void* results) {
    auto row=reinterpret_cast<std::uintptr_t>(results)+9u;
    for (std::uint32_t remaining=48;remaining!=0;--remaining,row+=10u) {
        const auto identity=field<std::uint8_t>(reinterpret_cast<void*>(row));
        if (identity==0xff) continue;
        std::uint32_t classification;
        auto* model=model_and_class(identity,&classification);
        if (classification!=0 || field<std::uint8_t>(model,0x1232)!=0 || field<std::uint8_t>(model,0x1233)==0) continue;
        const auto context=field<std::uint32_t>(model,0x138f);
        if (context!=0 && network::context_state_005c2d40(reinterpret_cast<std::uint8_t*>(context))==2) continue;
        if (session_flag(identity)!=0) continue;
        using Packet=void* (__thiscall*)(void*);
        auto* table=field<std::uint8_t*>(model);
        auto* packet=field<Packet>(table,8)(model);
        network::adjust_record_controller_packet_0054b490(packet,nullptr,0x1f);
        table=field<std::uint8_t*>(model);
        using Finish=void (__thiscall*)(void*);
        field<Finish>(table,12)(model);
    }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
