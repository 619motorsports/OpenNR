#include "game_server_chat.h"
#include "crt_formatted_output.h"
#include "crt_scan.h"
#include "crt_locale.h"
#include "network/session_chat.h"
#include "network/session_transfer_submit.h"
#include "network/socket_service.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint32_t low(std::uint32_t value,std::uint8_t byte) {return (value&0xffffff00u)|byte;}
std::uint32_t length(const char* text) {
    std::uint32_t remaining=UINT32_MAX;
    while (remaining) {--remaining;if (!*reinterpret_cast<const volatile std::uint8_t*>(text++)) break;}
    return ~remaining-1u;
}
struct DecodeScratch {char* formats[4];char number[32],format[32];};
static_assert(sizeof(DecodeScratch)==80 && offsetof(DecodeScratch,number)==16 && offsetof(DecodeScratch,format)==48);
std::uint64_t scan_prefix(DecodeScratch* scratch,volatile std::uint32_t* arguments,const char* input) {
    std::uint32_t result;
    char* output;
    __asm {
        mov edi,scratch
        push offset server_chat_scan_pattern_00752310
        lea eax,[edi+30h]
        push eax
        call format_006c4f81
        mov ebx,arguments
        mov esi,[ebx+8]
        mov output,esi
        push esi
        lea eax,[edi+10h]
        push eax
        lea eax,[ebx+10h]
        push eax
        lea eax,[edi+30h]
        push eax
        push input
        call scan_006c4ac9
        add esp,1ch
        mov result,eax
    }
    return (static_cast<std::uint64_t>(reinterpret_cast<std::uint32_t>(output))<<32)|result;
}
std::uint32_t __cdecl decode_body(DecodeScratch* scratch,volatile std::uint32_t* arguments) {
    auto* input=static_cast<char*>(pointer(arguments[4]));
    const auto bytes=length(input);
    const auto capacity=arguments[3];
    if (static_cast<std::int32_t>(bytes)>=static_cast<std::int32_t>(capacity)) return 0;
    const auto scanned=scan_prefix(scratch,arguments,input);
    auto* output=static_cast<char*>(pointer(static_cast<std::uint32_t>(scanned>>32)));
    if (static_cast<std::uint32_t>(scanned)!=3) return 0;
    auto byte=field<std::uint8_t>(scratch->number);
    field<std::uint8_t>(output,capacity-1)=0;
    scratch->formats[0]=network::client_timestamp_format_00723544;
    scratch->formats[1]=network::client_timestamp_format_0072353c;
    scratch->formats[2]=network::client_timestamp_format_00723534;
    scratch->formats[3]=network::client_timestamp_format_0072352c;
    auto* number=scratch->number;
    while (byte && (byte<'0' || byte>'9')) {++number;byte=field<std::uint8_t>(number);}
    byte=field<std::uint8_t>(number);
    std::uint32_t digits=0,value=0;
    while (byte) {
        if (byte<'0' || byte>'9') break;
        ++number;++digits;value=value*10u+byte-'0';byte=field<std::uint8_t>(number);
    }
    if ((!byte || !field<std::uint8_t>(number)) && static_cast<std::int32_t>(digits)>=1 && static_cast<std::int32_t>(digits)<=3) {
        if (digits==1 || (static_cast<std::int32_t>(value)>9 && digits==2) || (static_cast<std::int32_t>(value)>99 && digits==3)) digits=0;
        auto* prefix=pointer(arguments[0]);
        const auto* format=scratch->formats[digits];
        field<std::uint32_t>(prefix,4)=value+digits*1000u;
        field<std::uint32_t>(prefix)=0;
        format_006c4f81(static_cast<char*>(prefix),format,value);
        auto* flags=pointer(arguments[1]);
        const auto decoded_flags=arguments[4];
        field<std::uint32_t>(flags)=decoded_flags;
    } else {
        auto* prefix=pointer(arguments[0]);
        auto* flags=pointer(arguments[1]);
        field<std::uint32_t>(prefix,4)=UINT32_MAX;
        field<std::uint32_t>(prefix)=0;
        field<std::uint32_t>(flags)=arguments[4];
    }
    return 1;
}
using network::format_network_message_00619640;
using network::submit_context_transfer_005c38b0;
struct Reply {std::uint32_t type;char text[80];};
static_assert(sizeof(Reply)==84);
std::uint64_t __cdecl prepare_reply(Reply* reply) {
    field<std::uint32_t>(reply)=1;
    const auto bytes=length(reply->text)+5u;
    const auto context=field<std::uint32_t>(server_chat_context_00e0bed4);
    return (static_cast<std::uint64_t>(context)<<32)|bytes;
}
__declspec(naked) std::uint32_t __cdecl dispatch_command(char*) {
    __asm {
        push dword ptr [esp+4]
        call server_command_registry_005a61a0
        mov ecx,eax
        call ServerCommandRegistry::dispatch_005a6490
        ret
    }
}
std::uint32_t __cdecl accept_body(std::uint32_t raw,char* text) {
    auto* current=text;
    while (field<std::uint8_t>(current)==' ') ++current;
    if (field<std::uint8_t>(current)=='(') {
        do {
            if (!field<std::uint8_t>(current)) break;
            ++current;
        } while (field<std::uint8_t>(current)!=')');
        if (field<std::uint8_t>(current)==')') ++current;
    }
    while (field<std::uint8_t>(current)==' ') ++current;
    if (field<std::uint8_t>(current)!='!') return low(raw,0);
    do {++current;} while (field<std::uint8_t>(current)=='!');
    raw=dispatch_command(current);
    if (raw==1) {
        std::uint32_t offset=0;
        for (;;) {
            const auto byte=field<std::uint8_t>(current,offset);
            field<std::uint8_t>(server_last_command_00e0bd98,offset++)=byte;
            if (!byte) break;
        }
        __asm {
            push 3eeh
            call report_server_chat_error_005a66c0
            add esp,4
            mov raw,eax
        }
    }
    return low(raw,1);
}
struct Key {std::uint32_t text,metadata,bytes;};
static_assert(sizeof(Key)==12);
void lower_pair(std::int32_t initial,const char* second,std::int32_t* first_result,std::int32_t* second_result) {
    __asm {
        push initial
        call lower_char_006c6254
        mov edx,first_result
        mov [edx],eax
        mov ecx,second
        movsx eax,byte ptr [ecx]
        push eax
        call lower_char_006c6254
        mov edx,second_result
        mov [edx],eax
        add esp,8
    }
}
}

// Main 005B6030..005B6189, 346 bytes. The scanner writes flags into the actual fifth public word.
__declspec(naked) std::uint32_t __cdecl decode_server_chat_005b6030(void*,void*,char*,std::int32_t,const char*) {
    __asm {
        sub esp,50h
        push ebx
        push esi
        push edi
        lea eax,[esp+0ch]
        lea edx,[esp+60h]
        push edx
        push eax
        call decode_body
        add esp,8
        pop edi
        pop esi
        pop ebx
        add esp,50h
        ret
    }
}

// Main 005A66C0..005A6709, 74 bytes. Leave the formatter's four public words pending through submit.
__declspec(naked) void __cdecl report_server_chat_error_005a66c0(std::uint32_t) {
    __asm {
        sub esp,54h
        mov eax,[esp+58h]
        push edi
        push 0
        push eax
        lea ecx,[esp+10h]
        push 50h
        push ecx
        call format_network_message_00619640
        lea edi,[esp+14h]
        push edi
        call prepare_reply
        add esp,4
        push edi
        push eax
        push 41h
        push edx
        call submit_context_transfer_005c38b0
        add esp,20h
        pop edi
        add esp,54h
        ret
    }
}

// Main 005A6710..005A6795, 134 bytes. Retain the native upper EAX residue on every AL-only result.
__declspec(naked) std::uint32_t __cdecl accept_server_command_005a6710(char*) {
    __asm {
        push ebx
        push esi
        mov edx,[esp+0ch]
        push edx
        push eax
        call accept_body
        add esp,8
        pop esi
        pop ebx
        ret
    }
}

// Main 005A6490..005A6530, 161 bytes. The handler receives the live public text after lookup callbacks.
__declspec(noinline) std::uint32_t __thiscall ServerCommandRegistry::dispatch_005a6490(char*) {
    auto* argument=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* registry=this;
    if (field<std::uint8_t>(registry,0x14)) rebuild_server_commands_005a63e0(registry);
    auto* text=static_cast<char*>(pointer(*argument));
    Key key{reinterpret_cast<std::uint32_t>(text),0,0};
    const auto bytes=length(text);
    auto* node=pointer(field<std::uint32_t>(registry,12));
    key.bytes=bytes;
    void* selected=nullptr;
    while (node) {
        auto* candidate=reinterpret_cast<ServerCommandKey*>(static_cast<char*>(node)+16);
        const auto result=candidate->less_005a6540(reinterpret_cast<ServerCommandKey*>(&key));
        if (static_cast<std::uint8_t>(result)) node=pointer(field<std::uint32_t>(node,12));
        else {selected=node;node=pointer(field<std::uint32_t>(node,8));}
    }
    if (selected) {
        const auto result=reinterpret_cast<ServerCommandKey*>(&key)->less_005a6540(reinterpret_cast<ServerCommandKey*>(static_cast<char*>(selected)+16));
        if (static_cast<std::uint8_t>(result)) selected=nullptr;
    }
    auto* sentinel=static_cast<char*>(static_cast<void*>(registry))+4;
    if (!selected) selected=sentinel;
    if (selected==sentinel) return 0;
    auto* handler=pointer(field<std::uint32_t>(selected,20));
    auto* incoming=static_cast<char*>(pointer(*argument));
    auto* table=field<void*>(handler);
    using Callback=std::uint32_t (__fastcall*)(void*,void*,char*);
    return field<Callback>(table)(handler,nullptr,incoming);
}

// Main 005A6540..005A65DB, 156 bytes. Lowercase calls keep their actual two-word pending packet.
std::uint32_t __thiscall ServerCommandKey::less_005a6540(const ServerCommandKey* right) {
    auto raw=reinterpret_cast<std::uint32_t>(right);
    const auto metadata=field<std::uint32_t>(this,4);
    auto* second=static_cast<char*>(pointer(field<std::uint32_t>(const_cast<ServerCommandKey*>(right))));
    auto* first=static_cast<char*>(pointer(field<std::uint32_t>(this)));
    auto remaining=metadata?field<std::uint32_t>(this,8):field<std::uint32_t>(const_cast<ServerCommandKey*>(right),8);
    while (remaining) {
        const auto byte=field<std::uint8_t>(second);
        raw=low(raw,byte);
        if (!byte || !field<std::uint8_t>(first)) return low(raw,field<std::uint8_t>(second)?1:0);
        if ((byte==' ' || byte=='\t') && field<std::uint8_t>(first)==' ') {
            for (;;) {
                const auto next=field<std::uint8_t>(second,1);raw=low(raw,next);
                if (next!=' ' && next!='\t') break;
                ++second;
            }
        } else {
            std::int32_t initial,comparison;
            lower_pair(static_cast<std::int8_t>(byte),first,&initial,&comparison);
            raw=static_cast<std::uint32_t>(comparison);
            if (comparison<initial) return low(raw,1);
            lower_pair(field<std::int8_t>(second),first,&initial,&comparison);
            raw=static_cast<std::uint32_t>(comparison);
            if (comparison>initial) return low(raw,0);
        }
        ++second;++first;--remaining;
    }
    return low(raw,0);
}
}
