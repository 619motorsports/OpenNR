#include "game_server_model_activation.h"
#include "game_server_model_prepare.h"
#include "../physics/model_initialize.h"
#include "../physics/model_wear.h"
#include "../network/socket_startup.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* auxiliary(std::uint32_t identity) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(nr::physics::model_aux_records_00b32e20)+identity*0x32cu);
}
void activation_callback(void* object,std::uint32_t identity) {
    auto* table=field<std::uint8_t*>(object);
    using Callback=void (__fastcall*)(void*,void*,std::uint32_t);
    field<Callback>(table,0x14)(object,nullptr,identity);
}
void __cdecl activate_body(void* model,std::uint32_t mode,ServerSessionPacket* scratch) {
    auto& serial=field(server_model_serial_00b3c674);
    if (!(mode&0xffu)) {
        const auto next=serial+1u;
        serial=next;
        field(model,0x122a)=next;
    } else {
        const auto saved=field(model,0x122a),current=serial;
        if (static_cast<std::int32_t>(current)<static_cast<std::int32_t>(saved)) serial=saved;
    }
    const auto identity=field(model,0x5b2);
    field(model,0x122e)=identity;
    scratch->construct_0054b3c0(identity);
    __movsd(reinterpret_cast<unsigned long*>(reinterpret_cast<std::uintptr_t>(model)+0x1327u),
        reinterpret_cast<const unsigned long*>(scratch),26);
    field(model,0x1323)=static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
    field(model,0x131b)=0;
    field(model,0x131f)=0;
    field(model,0x131b)=UINT32_MAX;
    field(model,0x131f)=UINT32_MAX;
    const auto ready=field<std::uint8_t>(model,0x1232);
    field<std::uint8_t>(model,0x59a)=1;
    field<std::uint8_t>(model,0x59b)=ready;
    field<std::uint8_t>(model,0x1182)=1;
    field<std::uint8_t>(model,0x1183)=0;
    field(model,0x138f)=0;
    reinterpret_cast<ModelPreparation*>(model)->set_state_005a1730();
    auto* table=field<std::uint8_t*>(model);
    using Activate=void (__fastcall*)(void*);
    field<Activate>(table)(model);
    notify_model_activation_00538d70(field(model,0x5b2));
    const auto index=field(model,0x5b2);
    auto* record=auxiliary(index);
    nr::physics::initialize_model_aux_0059fa90(record);
    field(record,0x270)=index;
    const auto current=field(model,0x5b2);
    copy_session_model_00433cb0(current,reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(model)+0x58eu),
        reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(auxiliary(current))+0xccu));
    if ((game_server_phase_00544e60()==2 && game_server_phase_count_00544e90()>=1)
        || game_server_phase_00544e60()>=3)
        reinterpret_cast<SessionTrackModel*>(model)->prepare_00529c70(model);
}
}

// Main 004F5AB0..004F5BF4, 325 bytes. The constructor fills the real 104-byte scratch below the return address.
__declspec(naked) void __cdecl activate_server_model_004f5ab0(void*,std::uint32_t) {
    __asm {
        movzx eax,byte ptr [esp+8]
        sub esp,68h
        push ebx
        push ebp
        mov ebp,[esp+74h]
        push esi
        push edi
        lea edx,[esp+10h]
        push edx
        push eax
        push ebp
        call activate_body
        add esp,0ch
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,68h
        ret
    }
}

// Main 00538D70..00538DD9, 106 bytes. Sample the public identity only after the first interface query.
__declspec(noinline) void __cdecl notify_model_activation_00538d70(std::uint32_t) {
    auto* home=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if (game_server_phase_00544e60()!=2 || game_server_phase_count_00544e90()<1) return;
    auto* first=nr::physics::model_interface_00538ab0();
    const auto identity=*home;
    activation_callback(first,identity);
    activation_callback(server_session_interface_00538ac0(),identity);
    activation_callback(nr::physics::race_interface_00538ae0(),identity);
    activation_callback(server_simulation_interface_00538ad0(),identity);
    for (std::uint32_t index=0;index<26;++index) activation_callback(server_named_interface_00538af0(index),identity);
}
}
