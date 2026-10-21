#include "game_server_model_release.h"
#include "game_server_session_transition.h"
#include "network/communication.h"
#include "physics/model_wear.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void released(void* object,std::uint32_t identity) {
    auto* table=field<void*>(object);
    using Callback=void (__fastcall*)(void*,void*,std::uint32_t);
    field<Callback>(table,0x1c)(object,nullptr,identity);
}
}

// Main 004F8C80..004F8D89, 266 bytes. The actual reason word becomes the live context cursor.
__declspec(noinline) void __cdecl release_server_model_004f8c80(std::uintptr_t,std::uint32_t) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* model=reinterpret_cast<void*>(arguments[0]);
    const auto reason=arguments[1];
    if (reason) field<std::uint32_t>(model,0x1393)=reason;
    auto* cursor=arguments+1;
    *cursor=0;
    while (network::next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(const_cast<std::uint32_t*>(cursor)))) {
        auto* context=reinterpret_cast<std::uint8_t*>(*cursor);
        if (network::context_state_005c2d40(context)!=2) continue;
        context=reinterpret_cast<std::uint8_t*>(*cursor);
        const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        auto* record=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu);
        if (field<void*>(record)==model) continue;
        auto bit=field<std::uint32_t>(model,0x5b2);
        field<std::uint32_t>(record,20+(bit>>5)*4u)&=~(1u<<(bit&31));
        field<std::uint32_t>(record,24)&=0xfffeffffu;
        bit=field<std::uint32_t>(model,0x5b2);
        if (!(field<std::uint32_t>(record,12+(bit>>5)*4u)&(1u<<(bit&31))))
            field<std::uint32_t>(record,12+(bit>>5)*4u)|=1u<<(bit&31);
    }
    clear_server_model_004f5ef0(model);
}

// Main 004F5EF0..004F5F39, 74 bytes. Sample the index before the interface query.
void __cdecl clear_server_model_004f5ef0(void* model) {
    auto* original=model;
    if (field<std::uint32_t>(original,4)) unlink_session_model_004f60c0(original);
    notify_model_release_00538de0(field<std::uint32_t>(original,0x122e));
    const auto index=field<std::uint32_t>(original,0x5b2);
    auto* status=static_cast<ServerModelStatus*>(nr::physics::model_interface_00538ab0());
    status->release_index_0053a550(index);
    field<std::uint8_t>(original,0x59a)=0;
    field<std::uint32_t>(original,0x138f)=0;
}

// Main 00538DE0..00538E49, 106 bytes. Capture the public identity only after the first interface query.
__declspec(noinline) void __cdecl notify_model_release_00538de0(std::uint32_t) {
    auto* argument=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    if (game_server_phase_00544e60()!=2 || game_server_phase_count_00544e90()<1) return;
    auto* first=nr::physics::model_interface_00538ab0();
    const auto identity=*argument;
    released(first,identity);
    released(server_session_interface_00538ac0(),identity);
    released(nr::physics::race_interface_00538ae0(),identity);
    released(server_simulation_interface_00538ad0(),identity);
    for (std::uint32_t index=0;index<26;++index) released(server_named_interface_00538af0(index),identity);
}

// Main 0053A550..0053A57C, 45 bytes. Keep the captured input index across the possible alias store.
void __thiscall ServerModelStatus::release_index_0053a550(std::uint32_t index) {
    const auto offset=0x28e76+index*4u;
    const auto slot=field<std::int32_t>(this,offset);
    if (slot>=0 && slot<100) field<std::uint32_t>(this,0x28f36+static_cast<std::uint32_t>(slot)*4u)=0x7f;
    field<std::uint32_t>(this,offset)=0x7ffffffe;
}
}
