#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "game_server_command_list.h"
#include "crt_startup.h"
#include "menus/bff_tree.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "network/server_context_lifecycle.h"
#else
#include "network/session_transfer_submit.h"
#endif
#include <cstddef>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
using core::copy_n_006c4b00;
#else
namespace nr2003::core {
using network::submit_context_transfer_005c38b0;
#endif
namespace {
#if defined(NR2003_SERVER_FOREGROUND)
// Server 007506E8..007506EA; the following byte is alignment.
char command_separator_007506e8[3] = ", ";
constexpr auto& separator = command_separator_007506e8;
constexpr auto get_registry = server_command_registry_005a5cb0;
constexpr auto emit_text = report_server_command_text_005a6180;
#else
constexpr auto& separator = command_separator_00751680;
constexpr auto get_registry = server_command_registry_005a61a0;
constexpr auto emit_text = report_server_command_text_005a6670;
#endif

template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint32_t address(const void* value) {return nr::platform::ptr_to_u32(value);}
std::uint32_t length(const char* text) {
    std::uint32_t remaining=UINT32_MAX;
    while (remaining) {--remaining;if (!*reinterpret_cast<const volatile std::uint8_t*>(text++)) break;}
    return ~remaining-1u;
}
struct ListScratch {std::uint32_t separator_bytes;char* append;char text[80];};
NR_ASSERT_LAYOUT_32((sizeof(ListScratch)==88 && offsetof(ListScratch,text)==8), "");
std::uint32_t __cdecl list_body(ListScratch* scratch) {
    scratch->separator_bytes=length(separator);
    auto* registry=get_registry();
    auto* root=static_cast<menus::ResourceNodeBase*>(pointer(field(registry,12)));
    auto* node=root?menus::bff_minimum_0045b2b0(root):reinterpret_cast<menus::ResourceNodeBase*>(address(registry)+4);
    auto* sentinel=reinterpret_cast<menus::ResourceNodeBase*>(address(get_registry())+4);
    scratch->text[0]=0;
    while (node!=sentinel) {
        const auto used=length(scratch->text);
        auto* handler=pointer(field(node,20));
        auto* name=static_cast<char*>(pointer(field(handler,8)));
        const auto bytes=length(name);
        if (bytes+1u>=80) emit_text(name);
        else if (bytes+used+scratch->separator_bytes+1u>80) {
            emit_text(scratch->text);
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
                const auto pair=field<std::uint16_t>(separator);
                const auto last=field<std::uint8_t>(separator,2);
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
    if (field<std::uint8_t>(scratch->text)) emit_text(scratch->text);
    return 1;
}
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 004FDB60..004FDB65, six bytes.
std::uint32_t __fastcall invoke_server_command_004fdb60(void* command, void*, char*) {
    using Callback = std::uint32_t (__cdecl*)();
    return reinterpret_cast<Callback>(field(command, 0x0c))();
}

// Main 005A6130..005A6139, ten bytes.
std::int32_t __cdecl start_list_command_005a6130() {
    initialize_list_command_005a6140();
    return register_list_command_exit_005a6170();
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
#endif

// Main 005A6290..005A63D0 / Server 005A5DA0..005A5EE0.
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __cdecl list_server_commands_005a5da0() {
    ListScratch scratch{};
    return static_cast<std::int32_t>(list_body(&scratch));
}
#else
std::uint32_t __cdecl list_server_commands_005a6290() {
    ListScratch scratch{};
    return list_body(&scratch);
}
#endif

// Main 005A6670..005A66BC / Server 005A6180..005A61CC.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl report_server_command_text_005a6180(const char* text) {
#else
void __cdecl report_server_command_text_005a6670(const char* text) {
#endif
    struct CommandTextPacket {
        std::uint32_t kind;
        char text[80];
    } packet;
    copy_n_006c4b00(packet.text, text, 0x4fu);
    packet.text[0x4f] = '\0';
    packet.kind = 1u;
    const auto packet_length = length(packet.text) + 5u;
#if defined(NR2003_SERVER_FOREGROUND)
    auto* const context = *reinterpret_cast<std::uint8_t* const*>(server_zero_state_00760000 + 0x6aaf44u);
    submit_context_transfer_005c33c0(context, 0x41u, packet_length, &packet);
#else
    submit_context_transfer_005c38b0(server_chat_context_00e0bed4, 0x41u, packet_length, &packet);
#endif
}
}
