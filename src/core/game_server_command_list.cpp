#include "game_server_command_list.h"
#include "crt_startup.h"
#include "menus/bff_tree.h"
#include "network/session_transfer_submit.h"
#include <cstddef>

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint32_t address(const void* value) {return reinterpret_cast<std::uint32_t>(value);}
std::uint32_t length(const char* text) {
    std::uint32_t remaining=UINT32_MAX;
    while (remaining) {--remaining;if (!*reinterpret_cast<const volatile std::uint8_t*>(text++)) break;}
    return ~remaining-1u;
}
struct ListScratch {std::uint32_t separator_bytes;char* append;char text[80];};
static_assert(sizeof(ListScratch)==88 && offsetof(ListScratch,text)==8);
std::uint32_t __cdecl list_body(ListScratch* scratch) {
    scratch->separator_bytes=length(command_separator_00751680);
    auto* registry=server_command_registry_005a61a0();
    auto* root=static_cast<menus::ResourceNodeBase*>(pointer(field(registry,12)));
    auto* node=root?menus::bff_minimum_0045b2b0(root):reinterpret_cast<menus::ResourceNodeBase*>(address(registry)+4);
    auto* sentinel=reinterpret_cast<menus::ResourceNodeBase*>(address(server_command_registry_005a61a0())+4);
    scratch->text[0]=0;
    while (node!=sentinel) {
        const auto used=length(scratch->text);
        auto* handler=pointer(field(node,20));
        auto* name=static_cast<char*>(pointer(field(handler,8)));
        const auto bytes=length(name);
        if (bytes+1u>=80) report_server_command_text_005a6670(name);
        else if (bytes+used+scratch->separator_bytes+1u>80) {
            report_server_command_text_005a6670(scratch->text);
            handler=pointer(field(node,20));
            name=static_cast<char*>(pointer(field(handler,8)));
            std::uint32_t offset=0;
            for (;;) {
                const auto byte=field<std::uint8_t>(name,offset);
                field<std::uint8_t>(scratch->text,offset++)=byte;
                if (!byte) break;
            }
        } else {
            if (static_cast<std::int32_t>(used)>0) {
                auto* end=scratch->text+length(scratch->text);
                const auto pair=field<std::uint16_t>(command_separator_00751680);
                const auto last=field<std::uint8_t>(command_separator_00751680,2);
                field<std::uint16_t>(end)=pair;
                field<std::uint8_t>(end,2)=last;
            }
            handler=pointer(field(node,20));
            scratch->append=scratch->text;
            name=static_cast<char*>(pointer(field(handler,8)));
            auto remaining=length(name)+1u;
            auto* output=scratch->append+length(scratch->append);
            while (remaining>=4) {
                field(output)=field(name);
                output+=4;name+=4;remaining-=4;
            }
            while (remaining--) *reinterpret_cast<volatile char*>(output++)=*reinterpret_cast<volatile char*>(name++);
        }
        node=menus::bff_successor_0045b280(node);
    }
    if (field<std::uint8_t>(scratch->text)) report_server_command_text_005a6670(scratch->text);
    return 1;
}
struct Reply {std::uint32_t type;char text[80];};
static_assert(sizeof(Reply)==84);
std::uint64_t __cdecl finish_reply(Reply* reply) {
    field<std::uint8_t>(reply->text,79)=0;
    field(reply)=1;
    const auto bytes=length(reply->text)+5u;
    const auto context=field(server_chat_context_00e0bed4);
    return (static_cast<std::uint64_t>(context)<<32)|bytes;
}
using network::submit_context_transfer_005c38b0;
}

// Main 004FDB60..004FDB65, six bytes. Keep the ignored public text pending through the no-argument callback.
__declspec(naked) std::uint32_t __fastcall invoke_server_command_004fdb60(void*,void*,char*) {
    __asm { call dword ptr [ecx+0ch]
        ret 4 }
}

// Main 005A6130..005A6139, ten bytes. The entry returns the actual exit-registration result.
__declspec(naked) std::int32_t __cdecl start_list_command_005a6130() {
    __asm { call initialize_list_command_005a6140
        jmp register_list_command_exit_005a6170 }
}

// Main 005A6140..005A6167, 40 bytes. Preserve the existing next word until the actual attach method updates it.
void __cdecl initialize_list_command_005a6140() {
    auto* command=list_command_descriptor_00e0bd70;
    field(command,8)=address(list_command_name_00751670);
    field(command,12)=address(reinterpret_cast<void*>(list_server_commands_005a6290));
    field(command)=address(list_command_table_006f3e80);
    attach_server_command_005a65e0(command);
}

// Main 005A6170..005A617B, twelve bytes.
std::int32_t __cdecl register_list_command_exit_005a6170() {
    return register_exit_006c4f40(finalize_list_command_005a6180);
}

// Main 005A6180..005A619D, 30 bytes. The name is captured before the base table is published.
void __cdecl finalize_list_command_005a6180() {
    auto* command=list_command_descriptor_00e0bd70;
    const auto name=field(command,8);
    field(command)=address(base_command_table_006f3e84);
    if (name) detach_server_command_005a6610(command);
}

// Main 005A6290..005A63D0, 321 bytes. Keep the complete scratch area adjacent to the real return packet.
__declspec(naked) std::uint32_t __cdecl list_server_commands_005a6290() {
    __asm {
        sub esp,58h
        push ebx
        push ebp
        push edi
        lea eax,[esp+0ch]
        push eax
        call list_body
        add esp,4
        pop edi
        pop ebp
        pop ebx
        add esp,58h
        ret
    }
}

// Main 005A6670..005A66BC, 77 bytes. Leave the three copy arguments pending through submit.
__declspec(naked) void __cdecl report_server_command_text_005a6670(const char*) {
    __asm {
        sub esp,54h
        mov eax,[esp+58h]
        push edi
        push 4fh
        lea ecx,[esp+0ch]
        push eax
        push ecx
        call copy_n_006c4b00
        lea edi,[esp+10h]
        push edi
        call finish_reply
        add esp,4
        push edi
        push eax
        push 41h
        push edx
        call submit_context_transfer_005c38b0
        add esp,1ch
        pop edi
        add esp,54h
        ret
    }
}
}
