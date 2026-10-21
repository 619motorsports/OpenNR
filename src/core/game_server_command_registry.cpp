#include "game_server_command_registry.h"
#include "crt_startup.h"
#include "menus/resource_manager.h"
#include <intrin.h>

namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint32_t address(void* value) {return reinterpret_cast<std::uint32_t>(value);}
void* at(void* base,std::uint32_t offset) {return pointer(address(base)+offset);}
volatile std::uint8_t& pool_guard() {return *reinterpret_cast<volatile std::uint8_t*>(&server_command_pool_guard_00fa8d78);}
std::uint32_t length(char* text) {
    std::uint32_t remaining=UINT32_MAX;
    while (remaining) {--remaining;if (!field<std::uint8_t>(text)) break;text=static_cast<char*>(at(text,1));}
    return ~remaining-1u;
}
struct RebuildScratch {void* output;std::uint32_t key[3];};
static_assert(sizeof(RebuildScratch)==16 && offsetof(RebuildScratch,key)==4);
void* rotate(void* node,std::uint32_t side) {
    const auto other=20-side;
    auto* child=pointer(field(node,side));
    field(node,side)=field(child,other);
    auto* moved=pointer(field(child,other));
    if (moved) field(moved,4)=address(node);
    field(child,4)=field(node,4);
    auto* parent_word=at(node,4);
    auto* parent=pointer(field(parent_word));
    if (field(parent,8)==address(node)) field(parent,8)=address(child);
    else field(parent,12)=address(child);
    field(child,other)=address(node);
    field(parent_word)=address(child);
    return parent_word;
}
}

// Main 005A61A0..005A61F2, 83 bytes. The packed list head begins at byte 21.
ServerCommandRegistry* __cdecl server_command_registry_005a61a0() {
    auto& guard=*reinterpret_cast<volatile std::uint8_t*>(&server_command_guard_00e0bd84);
    const auto initial=guard;
    if (!(initial&1)) {
        guard=initial|1;
        auto* state=server_command_state_00e0bd38;
        field(state)=0;field(state,4)=0;field(state,12)=0;field(state,16)=0;
        field(state,8)=address(state)+4;
        field<std::uint8_t>(state,20)=0;
        field(state,21)=0;
        register_exit_006c4f40(clear_server_commands_005a6200);
    }
    return reinterpret_cast<ServerCommandRegistry*>(server_command_state_00e0bd38);
}

// Main 005A6200..005A6289, 138 bytes. Clear only the native root and count after recycling.
void __cdecl clear_server_commands_005a6200() {
    auto* registry=reinterpret_cast<ServerCommandRegistry*>(server_command_state_00e0bd38);
    auto* node=pointer(field(registry,12));
    if (node) {
        auto* left=pointer(field(node,8));
        if (left) release_server_command_tree_005a6a10(registry,nullptr,left);
        auto* right=pointer(field(node,12));
        field(node,8)=0;
        if (right) release_server_command_tree_005a6a10(registry,nullptr,right);
        field(node,12)=0;
        server_command_pool_005a6b40();
        const auto initial=pool_guard();
        if (!(initial&1)) {
            pool_guard()=initial|1;
            initialize_server_command_pool_005a6bc0(server_command_pool_00fa8d80);
            register_exit_006c4f40(server_command_pool_exit_005a6bb0);
        }
        field(node)=field(server_command_pool_00fa8d80,0xe00);
        field(server_command_pool_00fa8d80,0xe00)=address(node);
    }
    field(registry,12)=0;field(registry)=0;
}

// Main 005A63E0..005A6482, 163 bytes. The descriptor scratch retains its native key order.
static void __cdecl rebuild_body(ServerCommandRegistry* registry,RebuildScratch* scratch) {
    auto* node=pointer(field(registry,12));
    if (node) {
        auto* left=pointer(field(node,8));
        if (left) release_server_command_tree_005a6a10(registry,nullptr,left);
        auto* right=pointer(field(node,12));
        field(node,8)=0;
        if (right) release_server_command_tree_005a6a10(registry,nullptr,right);
        field(node,12)=0;
        server_command_pool_005a6b40();
        auto* pool=server_command_pool_005a6b40();
        field(node)=field(pool,0xe00);
        field(pool,0xe00)=address(node);
        field(registry)=field(registry)-1u;
    }
    field(registry,12)=0;
    auto* command=pointer(field(server_command_registry_005a61a0(),21));
    while (command) {
        scratch->key[0]=field(command,8);
        scratch->key[1]=address(command);
        scratch->key[2]=0;
        scratch->key[2]=length(static_cast<char*>(pointer(scratch->key[0])));
        insert_server_command_005a67a0(registry,nullptr,&scratch->output,scratch->key);
        command=pointer(field(command,4));
    }
    field<std::uint8_t>(registry,20)=0;
}

__declspec(naked) void __fastcall rebuild_server_commands_005a63e0(ServerCommandRegistry*) {
    __asm {
        sub esp,10h
        push ebx
        push ebp
        push esi
        lea eax,[esp+0ch]
        push eax
        push ecx
        call rebuild_body
        add esp,8
        pop esi
        pop ebp
        pop ebx
        add esp,10h
        ret
    }
}

// Main 005A65E0..005A6600, 33 bytes. Each getter remains a separate native call.
void __fastcall attach_server_command_005a65e0(void* command) {
    field(command,4)=field(server_command_registry_005a61a0(),21);
    field(server_command_registry_005a61a0(),21)=address(command);
    field<std::uint8_t>(server_command_registry_005a61a0(),20)=1;
}

// Main 005A6610..005A6662, 83 bytes. Capture a removed head's successor before the getter.
void __fastcall detach_server_command_005a6610(void* command) {
    auto* current=pointer(field(server_command_registry_005a61a0(),21));
    void* previous=nullptr;
    while (current && current!=command) {previous=current;current=pointer(field(current,4));}
    if (!current) return;
    if (previous) field(previous,4)=field(command,4);
    else {
        const auto next=field(command,4);
        field(server_command_registry_005a61a0(),21)=next;
    }
    field<std::uint8_t>(server_command_registry_005a61a0(),20)=1;
}

// Main 005A67A0..005A6A01, 610 bytes. Read both actual public words after comparator callbacks.
__declspec(noinline) void** __fastcall insert_server_command_005a67a0(ServerCommandRegistry* registry,void*,void**,const void*) {
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto* pool=server_command_pool_005a6b40();
    auto* inserted=allocate_server_command_node_005a6b20(at(pool,0xe00),nullptr,28,1,menus::node_allocation_name_0073473c);
    if (!inserted) {
        auto* output=static_cast<void**>(pointer(arguments[0]));
        field(output)=address(registry)+4;
        return output;
    }
    menus::initialize_node_base_0045b1f0(static_cast<menus::ResourceNodeBase*>(inserted));
    auto* key=pointer(arguments[1]);
    field(inserted,16)=field(key);field(inserted,20)=field(key,4);field(inserted,24)=field(key,8);
    auto* parent=at(registry,4);
    auto* node=pointer(field(registry,12));
    bool left=true;
    while (node) {
        parent=node;
        auto* incoming=reinterpret_cast<ServerCommandKey*>(pointer(arguments[1]));
        left=static_cast<std::uint8_t>(incoming->less_005a6540(reinterpret_cast<ServerCommandKey*>(at(node,16))))!=0;
        node=pointer(field(node,left?8:12));
    }
    field(inserted,4)=address(parent);
    field(parent,left?8:12)=address(inserted);
    field(inserted)=1;
    auto* sentinel=at(registry,4);
    auto* current=inserted;
    auto* parent_word=at(inserted,4);
    parent=pointer(field(parent_word));
    while (parent!=sentinel) {
        parent=pointer(field(parent_word));
        if (field(parent)!=1) break;
        auto* grandparent=pointer(field(parent,4));
        auto* uncle=pointer(field(grandparent,8));
        if (parent==uncle) {
            uncle=pointer(field(grandparent,12));
            if (uncle && field(uncle)==1) {
                field(parent)=0;field(uncle)=0;
                auto* fresh_parent=pointer(field(parent_word));
                field(pointer(field(fresh_parent,4)))=1;
                fresh_parent=pointer(field(parent_word));
                current=pointer(field(fresh_parent,4));
            } else {
                if (current==pointer(field(parent,12))) {
                    current=parent;parent_word=rotate(current,12);
                }
                field(pointer(field(parent_word)))=0;
                auto* fresh_parent=pointer(field(parent_word));
                field(pointer(field(fresh_parent,4)))=1;
                fresh_parent=pointer(field(parent_word));
                rotate(pointer(field(fresh_parent,4)),8);
            }
        } else {
            if (uncle && field(uncle)==1) {
                field(parent)=0;field(uncle)=0;
                auto* fresh_parent=pointer(field(parent_word));
                field(pointer(field(fresh_parent,4)))=1;
                fresh_parent=pointer(field(parent_word));
                current=pointer(field(fresh_parent,4));
            } else {
                if (current==pointer(field(parent,8))) {
                    current=parent;parent_word=rotate(current,8);
                }
                field(pointer(field(parent_word)))=0;
                auto* fresh_parent=pointer(field(parent_word));
                field(pointer(field(fresh_parent,4)))=1;
                fresh_parent=pointer(field(parent_word));
                rotate(pointer(field(fresh_parent,4)),12);
            }
        }
        parent_word=at(current,4);parent=pointer(field(parent_word));
    }
    field(pointer(field(registry,12)))=0;
    field(registry)=field(registry)+1u;
    auto* output=static_cast<void**>(pointer(arguments[0]));
    field(output)=address(inserted);
    return output;
}

// Main 005A6A10..005A6B18, 265 bytes. Recheck the pool guard after the first exit-registration callback.
void __fastcall release_server_command_tree_005a6a10(ServerCommandRegistry* registry,void*,void* node) {
    if (!node) return;
    auto* left=pointer(field(node,8));
    if (left) release_server_command_tree_005a6a10(registry,nullptr,left);
    auto* right=pointer(field(node,12));
    field(node,8)=0;
    if (right) release_server_command_tree_005a6a10(registry,nullptr,right);
    field(node,12)=0;
    auto initial=pool_guard();
    if (!(initial&1)) {
        field(server_command_pool_00fa8d80,0xe04)=address(server_command_pool_00fa8d80);
        pool_guard()=initial|1;
        field(server_command_pool_00fa8d80,0xe08)=0xe00;
        field(server_command_pool_00fa8d80,0xe0c)=28;
        reset_server_command_pool_005a6c10(at(server_command_pool_00fa8d80,0xe00));
        register_exit_006c4f40(server_command_pool_exit_005a6bb0);
        initial=pool_guard();
        if (!(initial&1)) {
            pool_guard()=initial|1;
            field(server_command_pool_00fa8d80,0xe04)=address(server_command_pool_00fa8d80);
            field(server_command_pool_00fa8d80,0xe08)=0xe00;
            field(server_command_pool_00fa8d80,0xe0c)=28;
            auto current=address(server_command_pool_00fa8d80);
            std::uint32_t stride=28;
            do {
                field(pointer(current))=current+stride;
                stride=field(server_command_pool_00fa8d80,0xe0c);
                current+=stride;
            } while (current<address(server_command_pool_00fa8d80)+0xe00);
            field(pointer(current-stride))=0;
            field(server_command_pool_00fa8d80,0xe00)=field(server_command_pool_00fa8d80,0xe04);
            register_exit_006c4f40(server_command_pool_exit_005a6bb0);
        }
    }
    field(node)=field(server_command_pool_00fa8d80,0xe00);
    field(server_command_pool_00fa8d80,0xe00)=address(node);
    field(registry)=field(registry)-1u;
}
}
