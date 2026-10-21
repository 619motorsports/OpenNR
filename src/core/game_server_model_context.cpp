#include "game_server_model_context.h"
#include "network/session_transfer_match.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include "physics/model_wear.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
void mark(void* bits,void* model) {
    const auto index=field<std::uint32_t>(model,0x5b2);
    field<std::uint32_t>(bits,(index>>5)*4u)|=1u<<(index&31);
}
bool next(volatile std::uint32_t* cursor) {
    return nr::physics::next_model_record_004f5f40(reinterpret_cast<void**>(const_cast<std::uint32_t*>(cursor)));
}
bool unsent(void* bits,void* model) {
    if (field<std::uint8_t>(model,0x1182)==0) return false;
    const auto index=field<std::uint32_t>(model,0x5b2);
    return (field<std::uint32_t>(bits,(index>>5)*4u)&(1u<<(index&31)))==0;
}
std::uint32_t __cdecl snapshot_body(std::uint8_t* packet,volatile std::uint32_t* arguments) {
    auto* context=static_cast<std::uint8_t*>(pointer(arguments[0]));
    if (static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context,0x82,nullptr))) return 0;
    auto* model=pointer(arguments[1]);
    for (std::uint32_t i=0;i<43;++i) field<std::uint32_t>(packet,i*4)=field<std::uint32_t>(model,0x1186+i*4);
    field<std::uint16_t>(packet,172)=field<std::uint16_t>(model,0x1186+172);
    field<std::uint8_t>(packet,174)=field<std::uint8_t>(model,0x1186+174);
    if (network::context_mode_005c2d20(context)!=1) {
        auto* owner=static_cast<std::uint8_t*>(pointer(field<std::uint32_t>(model,0x138f)));
        if (context!=owner && network::valid_context_005c2cf0(owner)) {
            owner=static_cast<std::uint8_t*>(pointer(field<std::uint32_t>(model,0x138f)));
            if (network::context_mode_005c2d20(owner)!=1) {
                const auto first=model_packet_hide_first_00b6e940;
                const auto second=model_packet_hide_second_00b6e941;
                if (first || second) {
                    field<std::uint8_t>(packet,174)&=0xfe;
                    if (second) field<std::uint8_t>(packet,174)&=0xfd;
                }
            }
        }
    }
    return network::submit_context_transfer_005c38b0(context,0x82,175,packet);
}
std::uint32_t __cdecl status_body(std::uint8_t* packet,volatile std::uint32_t* arguments) {
    auto* context=static_cast<std::uint8_t*>(pointer(arguments[0]));
    if (static_cast<std::uint8_t>(network::matching_context_transfer_005c37f0(context,0x43,nullptr))) return 0;
    auto* model=pointer(arguments[1]);
    const auto index=field<std::uint32_t>(model,0x5b2);
    const auto status=field<std::uint32_t>(model,0x1393);
    field<std::uint32_t>(packet)=index;
    field<std::uint32_t>(packet,4)=status;
    return network::submit_context_transfer_005c38b0(context,0x43,8,packet);
}
}

// Main 004FA490..004FA625, 406 bytes. The public context word becomes the live model cursor.
__declspec(noinline) void __cdecl update_server_model_context_004fa490(std::uint8_t*) {
    auto* cursor=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* context=static_cast<std::uint8_t*>(pointer(*cursor));
    const auto index=static_cast<std::uint32_t>(network::context_index_005c2e10(context));
    auto* record=pointer(reinterpret_cast<std::uint32_t>(game_server_records_00be11a7)+index*0x3ecu);
    auto* bits=static_cast<std::uint8_t*>(record)+12;
    if (static_cast<std::uint8_t>(query_model_context_bit_004fdb70(bits,nullptr,48))==0) {
        *cursor=0;
        bool found=false;
        while (next(cursor)) {
            auto* model=pointer(*cursor);
            if (unsent(bits,model)) {
                if (send_server_model_snapshot_004fa630(context,model)) mark(bits,pointer(*cursor));
                found=true;
                break;
            }
        }
        if (!found) {field<std::uint32_t>(bits)=UINT32_MAX;field<std::uint32_t>(bits,4)=UINT32_MAX;}
    }
    if ((field<std::uint32_t>(record,16)&0x10000) && !(field<std::uint32_t>(record,24)&0x10000)) {
        bits=static_cast<std::uint8_t*>(record)+20;
        *cursor=0;
        while (next(cursor)) {
            auto* model=pointer(*cursor);
            if (unsent(bits,model)) {
                if (send_server_model_status_004fa710(context,model)) mark(bits,pointer(*cursor));
                return;
            }
        }
        field<std::uint32_t>(bits)=UINT32_MAX;
        field<std::uint32_t>(bits,4)=UINT32_MAX;
    }
}

// Main 004FA630..004FA70B, 220 bytes. Keep packet+180/+184 at the actual public argument homes.
__declspec(naked) std::uint32_t __cdecl send_server_model_snapshot_004fa630(std::uint8_t*,void*) {
    __asm {
        sub esp,0b0h
        push ebp
        lea eax,[esp+4]
        lea edx,[esp+0b8h]
        push edx
        push eax
        call snapshot_body
        add esp,8
        pop ebp
        add esp,0b0h
        ret
    }
}

// Main 004FA710..004FA75E, 79 bytes. The two payload words precede the real return and arguments.
__declspec(naked) std::uint32_t __cdecl send_server_model_status_004fa710(std::uint8_t*,void*) {
    __asm {
        sub esp,8
        lea eax,[esp]
        lea edx,[esp+0ch]
        push edx
        push eax
        call status_body
        add esp,8
        add esp,8
        ret
    }
}

// Main 004FDB70..004FDB8F, 32 bytes. Only AL replaces the shifted-index return value.
__declspec(naked) std::uint32_t __fastcall query_model_context_bit_004fdb70(const void*,void*,std::uint32_t) {
    __asm {
        mov eax,[esp+4]
        mov edx,ecx
        mov ecx,eax
        push esi
        and ecx,1fh
        mov esi,1
        shl esi,cl
        shr eax,5
        test [edx+eax*4],esi
        setne al
        pop esi
        ret 4
    }
}
}
