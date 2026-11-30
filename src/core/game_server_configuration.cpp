#include "game_server_configuration.h"
#include "../network/socket_startup.h"
#include "../network/communication.h"
#include "../network/socket_service.h"
#include <intrin.h>

namespace nr2003::core {

// Main .rdata [006F3E64, 006F3E7C). The catalog publishes track types 0 through 5.
#pragma section(".rdata", read)
__declspec(allocate(".rdata")) const float configuration_duration_weights_006f3e64[]{
    19.0f, 29.0f, 29.0f, 45.0f, 45.0f, 72.0f,
};

namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint8_t* context(std::uint32_t value) {return reinterpret_cast<std::uint8_t*>(value);}
std::uint32_t* writable(volatile std::uint32_t* home) {return const_cast<std::uint32_t*>(home);}
void copy_configuration(void* source) {
    for (std::uint32_t offset=0;offset<172;offset+=4)
        field(game_server_session_00bebd38,offset)=field(source,offset);
    field<std::uint8_t>(game_server_session_00bebd38,172)=field<std::uint8_t>(source,172);
}
void duration_sum(void* configuration,std::uint32_t kind,volatile std::uint32_t* home) {
    const auto count=field<std::int32_t>(configuration,0x67);
    const auto row=reinterpret_cast<std::uintptr_t>(configuration)+0x6fu;
    using nr::physics::track_zero_006ea454;
    // Keep the sum in ST(0) until the native final binary32 store.
    __asm {
        mov edx,home
        fld dword ptr [track_zero_006ea454]
        fst dword ptr [edx]
        mov esi,count
        test esi,esi
        jle empty_sum
        mov ecx,row
        mov eax,kind
    next_row:
        cmp word ptr [ecx-4],4
        jne advance_row
        cmp dword ptr [ecx],4913a800h
        je lap_duration
        fadd dword ptr [ecx]
        jmp advance_row
    lap_duration:
        movsx edi,word ptr [ecx-2]
        cmp edi,7fffh
        je advance_row
        mov [edx],edi
        fild dword ptr [edx]
        fmul dword ptr [configuration_duration_weights_006f3e64+eax*4]
        faddp st(1),st(0)
    advance_row:
        add ecx,8
        dec esi
        jne next_row
        fstp dword ptr [edx]
        jmp sum_done
    empty_sum:
        fstp st(0)
    sum_done:
    }
}
using network::format_network_message_00619640;
using network::submit_context_transfer_005c38b0;
}

// Main 004F9780..004F9838, 185 bytes. The iterator uses the actual first public word.
__declspec(noinline) void __cdecl apply_server_configuration_004f9780(void*,std::uint32_t*) {
    auto* homes=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* output=pointer(homes[1]);
    auto* configuration=pointer(homes[0]);
    if (!field(output)) {
        copy_configuration(configuration);
        field(game_server_session_00bebd38,0x40)=next_server_sequence_00544bc0();
    } else {
        if (field(game_server_session_00bebd38,0x40)==field(configuration,0x40)) {
            homes[0]=0;
            auto** cursor=reinterpret_cast<std::uint8_t**>(writable(homes));
            while (network::next_state_context_005c2db0(cursor)) {
                if (network::context_state_005c2d40(context(homes[0]))==2) {
                    const auto index=network::context_index_005c2e10(context(homes[0]));
                    field<std::uint8_t>(game_server_records_00be11a7,index*1004u+5u)=1;
                }
            }
        }
        copy_configuration(configuration);
    }
    field(game_server_session_00bebd38,0xad)=field(output);
}

// Main 004F9E70..004F9EBB, 76 bytes. Formatter arguments remain pending through submission.
__declspec(naked) std::uint32_t __cdecl report_server_model_004f9e70(std::uint8_t*,std::uint32_t,std::uint32_t,const char*) {
    __asm {
        sub esp,54h
        mov eax,[esp+5ch]
        mov ecx,[esp+64h]
        mov edx,[esp+60h]
        push edi
        mov [esp+4],eax
        push ecx
        push edx
        lea eax,[esp+10h]
        push 50h
        push eax
        call format_network_message_00619640
        lea ecx,[esp+14h]
        lea edi,[esp+18h]
        push ecx
        or ecx,-1
        xor eax,eax
        mov edx,[esp+70h]
        repne scasb
        not ecx
        add ecx,4
        push ecx
        push 41h
        push edx
        call submit_context_transfer_005c38b0
        add esp,20h
        pop edi
        add esp,54h
        ret
    }
}

// Main 004F9EC0..004F9F93, 212 bytes. Both actual public words become native scratch homes.
__declspec(noinline) std::uint32_t __cdecl validate_server_configuration_004f9ec0(void*,std::uint32_t*) {
    auto* homes=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* output=pointer(homes[1]);
    field(output)=0;
    const auto limit=server_slot_limit_0056e1b0();
    auto* configuration=pointer(homes[0]);
    if (limit) {
        const auto current_limit=server_slot_limit_0056e1b0();
        if (field<std::int32_t>(configuration,0x60)>current_limit) {
            field(output)=0x88d;return 0;
        }
    }
    if (!server_duration_limit_0056e190()) return 1;
    const auto kind=configuration_track_kind_00595670(configuration);
    duration_sum(configuration,kind,homes+1);
    homes[0]=static_cast<std::uint32_t>(server_duration_limit_0056e190())*60u;
    std::uint32_t status;
    __asm {
        mov ecx,homes
        fild dword ptr [ecx]
        fcomp dword ptr [ecx+4]
        fnstsw ax
        movzx eax,ax
        mov status,eax
    }
    if (status&0x100u) {field(output)=0x88e;return 0;}
    return 1;
}

// Main 004F9FA0..004FA068, 201 bytes. The legacy chat name identifies a configuration request.
__declspec(noinline) void __cdecl receive_server_chat_004f9fa0(std::uint8_t*,void*) {
    auto* homes=reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* sender=context(homes[0]);
    auto index=network::context_index_005c2e10(sender);
    auto* record=pointer(field(game_server_records_00be11a7,index*1004u));
    if (!(field<std::uint8_t>(record,0x1234)&1)) return;
    auto* configuration=pointer(homes[1]);
    if (static_cast<std::int32_t>(configuration_track_index_005954d0(configuration))<0) {
        report_server_model_004f9e70(sender,2,0x890,static_cast<const char*>(configuration));
    } else {
        index=network::context_index_005c2e10(sender);
        record=pointer(field(game_server_records_00be11a7,index*1004u));
        if (!(field<std::uint8_t>(record,0x1234)&2)
            && server_configuration_limits_enabled_0056e130()
            && !validate_server_configuration_004f9ec0(configuration,writable(homes))) {
            report_server_model_004f9e70(sender,2,homes[0],nullptr);
        } else {
            if (game_server_phase_00544e60()!=1) return;
            homes[0]=0;
            apply_server_configuration_004f9780(configuration,writable(homes));
            return;
        }
    }
    field(game_server_session_00bebd38,0x40)=next_server_sequence_00544bc0();
}
}
