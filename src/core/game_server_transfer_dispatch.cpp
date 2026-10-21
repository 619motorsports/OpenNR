#include "game_server_transfer_dispatch.h"
#include "game_server_model_prepare.h"
#include "game_server_session_transition.h"
#include "network/communication.h"
#include "network/server_activation.h"
#include "network/session_chat.h"
#include "network/session_transfer_submit.h"
#include "physics/model_wear.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint8_t* context(std::uint32_t value) {return static_cast<std::uint8_t*>(pointer(value));}
struct Scratch {
    std::uint32_t cursor,error,model,text,number,number_high,flags,output;
    char decoded[256],formatted[256];
};
static_assert(sizeof(Scratch)==0x220);
static_assert(offsetof(Scratch,decoded)==32 && offsetof(Scratch,formatted)==288);
using Event=void (__fastcall*)(void*,void*,std::uint32_t);
using network::context_index_005c2e10;
using network::submit_context_transfer_005c38b0;

// Preserve the full native identifier word at the byte-consuming provider's public home.
__declspec(naked) std::uint32_t __cdecl submit_word(std::uint8_t*,std::uint32_t,std::uint32_t,const void*) {
    __asm {jmp submit_context_transfer_005c38b0}
}

// Keep the CF payload pending through the index query as the second virtual argument.
__declspec(naked) void __cdecl event_cf(void*,void*,std::uint8_t*,std::uint32_t) {
    __asm {
        push esi
        push edi
        mov esi,[esp+0ch]
        mov edi,[esp+10h]
        mov eax,[esp+14h]
        push dword ptr [esp+18h]
        push eax
        call context_index_005c2e10
        add esp,4
        imul eax,eax,3ech
        lea edx,game_server_records_00be11a7
        mov eax,[edx+eax]
        push dword ptr [eax+122eh]
        mov ecx,esi
        call dword ptr [edi+3ch]
        pop edi
        pop esi
        ret
    }
}

void __cdecl dispatch_body(Scratch* scratch,volatile std::uint32_t* arguments) {
    const auto identifier=arguments[1];
    const auto code=identifier&255u;
    if (code>0xd3) return;
    const auto size=arguments[2];
    auto* payload=pointer(arguments[3]);
    switch (code) {
    case 0: receive_server_offer_004fa070(context(arguments[0]),pointer(arguments[3]));return;
    case 1: receive_server_ready_004fa2c0(context(arguments[0]));return;
    case 2:
        if (network::context_mode_005c2d20(context(arguments[0]))==1)
            receive_server_model_004f8e00(pointer(arguments[3]));
        return;
    case 3: receive_server_model_request_004f81c0(&scratch->output,context(arguments[0]),pointer(arguments[3]));return;
    case 4: receive_server_model_update_004f8b40(context(arguments[0]),pointer(arguments[3]));return;
    case 5: network::attach_server_transports_004fa790(context(arguments[0]),pointer(arguments[3]));return;
    case 6: receive_server_selection_004fa890(context(arguments[0]),field<std::uint32_t>(pointer(arguments[3])));return;
    case 7: receive_server_advance_004faa60(context(arguments[0]));return;
    case 8: receive_server_restart_004faac0(context(arguments[0]));return;
    case 9: receive_server_resume_004fab20(context(arguments[0]));return;
    case 10: receive_server_finish_004fab70(context(arguments[0]));return;
    case 11: receive_server_status_004fa350(context(arguments[0]),pointer(arguments[3]));return;
    case 13: copy_server_model_options_00544c00(pointer(arguments[3]));return;
    case 14: receive_server_mode_004fa910(context(arguments[0]),field<std::uint32_t>(pointer(arguments[3])));return;
    case 0x40: {
        field<std::uint32_t>(&scratch->number_high)=UINT32_MAX;
        field<std::uint32_t>(&scratch->number)=0;
        if (!decode_server_chat_005b6030(&scratch->number,&scratch->flags,scratch->decoded,256,static_cast<char*>(payload))) return;
        field<std::uint32_t>(server_chat_context_00e0bed4)=arguments[0];
        if (static_cast<std::uint8_t>(accept_server_command_005a6710(scratch->decoded))) return;
        if (static_cast<std::uint8_t>(intercept_server_chat_005af770(size,payload))) return;
        auto* text=scratch->decoded;
        for (;;) {
            const auto byte=field<std::uint8_t>(text);
            if (byte!=' ' && byte!='\t') break;
            ++text;
        }
        if (field<std::uint8_t>(text)=='/') {
            if (!find_server_chat_target_004fb0a0(&scratch->model,&scratch->text,&scratch->error,text+1,1)) {
                report_server_chat_error_005a66c0(field<std::uint32_t>(&scratch->error));return;
            }
            const auto flags=field<std::uint32_t>(&scratch->flags)|16u;
            auto* message=static_cast<const char*>(pointer(field<std::uint32_t>(&scratch->text)));
            if (!network::format_client_text_005b5fc0(scratch->formatted,256,reinterpret_cast<char*>(&scratch->number),flags,message)) return;
            const auto send_identifier=arguments[1];
            std::uint32_t remaining=UINT32_MAX;
            auto* scan=scratch->formatted;
            while (remaining) {--remaining;if (!field<std::uint8_t>(scan++)) break;}
            auto* model=pointer(field<std::uint32_t>(&scratch->model));
            auto* owner=context(field<std::uint32_t>(model,0x138f));
            submit_word(owner,send_identifier,~remaining,scratch->formatted);
            return;
        }
        [[fallthrough]];
    }
    case 0x41: {
        const auto broadcast_identifier=arguments[1];
        field<std::uint32_t>(&scratch->cursor)=0;
        while (network::next_state_context_005c2db0(reinterpret_cast<std::uint8_t**>(&scratch->cursor))) {
            auto* current=context(field<std::uint32_t>(&scratch->cursor));
            if (current!=context(arguments[0]) && network::context_state_005c2d40(current)==2)
                submit_word(context(field<std::uint32_t>(&scratch->cursor)),broadcast_identifier,size,payload);
        }
        return;
    }
    case 0x42: receive_server_chat_004f9fa0(context(arguments[0]),pointer(arguments[3]));return;
    case 0x45: receive_server_model_data_004f8800(context(arguments[0]),arguments[2],pointer(arguments[3]));return;
    case 0xcc: case 0xcd: case 0xce: case 0xcf: {
        auto* object=server_simulation_interface_00538ad0();
        const auto extra=code==0xcf?arguments[3]:0;
        auto* current=context(arguments[0]);
        auto* table=field<void*>(object);
        if (code==0xcf) {event_cf(object,table,current,extra);return;}
        const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(current));
        auto* record=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7)+index*0x3ecu);
        auto* model=field<void*>(record);
        const auto identity=field<std::uint32_t>(model,0x122e);
        field<Event>(table,0x30+(code-0xcc)*4u)(object,nullptr,identity);
        return;
    }
    case 0xd0: {
        auto* packet=pointer(arguments[3]);
        const auto high=field<std::uint32_t>(packet,4);
        const auto low=field<std::uint32_t>(packet);
        const auto index=static_cast<std::int32_t>(field<std::int16_t>(packet,8));
        auto* object=static_cast<ServerTransferModel*>(nr::physics::model_interface_00538ab0());
        object->receive_time_0053b270(index,low,high);
        return;
    }
    case 0xd1: {
        auto* packet=pointer(arguments[3]);
        static_cast<ModelDamageReceiver*>(server_simulation_interface_00538ad0())->receive_0053eed0(packet);return;
    }
    case 0xd3: receive_server_recording_0059bfa0(context(arguments[0]));return;
    default: return;
    }
}
}

// Main 005A74F0..005A7A58, 1,385 bytes. Keep the exposed 544-byte scratch area next to the real arguments.
__declspec(naked) void __cdecl dispatch_server_transfer_005a74f0(std::uint8_t*,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {
        sub esp,220h
        push ebx
        push ebp
        push esi
        push edi
        lea eax,[esp+10h]
        lea edx,[esp+234h]
        push edx
        push eax
        call dispatch_body
        add esp,8
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,220h
        ret
    }
}

// Main 00544C00..00544C14, 21 bytes. The native copy advances forward through overlapping input.
void __cdecl copy_server_model_options_00544c00(const void* source) {
    __movsd(reinterpret_cast<unsigned long*>(server_model_options_00bebcc8),static_cast<const unsigned long*>(source),24);
}

// Main 0053B270..0053B294, 37 bytes. The time words stay in their actual public homes until after the clock call.
__declspec(noinline) void __thiscall ServerTransferModel::receive_time_0053b270(std::int32_t,std::uint32_t,std::uint32_t) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    const auto index=arguments[0];
    field<std::uint8_t>(this,0x290c6+index)=1;
    auto* input=const_cast<std::uint32_t*>(arguments+1);
    auto* output=reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(this)+0x290f6+index*8u);
    using nr::physics::model_time_00509a20;
    __asm {
        call model_time_00509a20
        mov eax,input
        fsub qword ptr [eax]
        mov eax,output
        fstp qword ptr [eax]
    }
}
}
