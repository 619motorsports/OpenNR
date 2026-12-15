#include "../platform/ptr32.h"
#include "game_server_command_registry.h"
#include "crt_startup.h"
#include "menus/resource_manager.h"
#include <intrin.h>
#include "game_server_command_list.h"
#include "menus/resource_objects.h"

// === src/core/game_server_command_registry.cpp ===
namespace nr2003::core {
namespace {
template<class T=std::uint32_t> volatile T& field(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
void* pointer(std::uint32_t value) {return nr::platform::u32_to_ptr<void>(value);}
std::uint32_t address(void* value) {return nr::platform::ptr_to_u32(value);}
void* at(void* base,std::uint32_t offset) {return static_cast<std::uint8_t*>(base)+offset;}
volatile std::uint8_t& pool_guard() {return *reinterpret_cast<volatile std::uint8_t*>(&server_command_pool_guard_00fa8d78);}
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
        field(state,8)=address(at(state,4));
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

// Main 005A63E0..005A6482. Keep the native provider calls and descriptor writes in order.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall rebuild_server_commands_005a63e0(ServerCommandRegistry* registry) {
    using Word = std::uint32_t;
#ifndef _WIN32
    auto* node = pointer(field(registry, 12u));
    if (node != nullptr) {
        auto* left = pointer(field(node, 8u));
        if (left != nullptr) release_server_command_tree_005a6a10(registry, nullptr, left);
        auto* right = pointer(field(node, 12u));
        field(node, 8u) = 0;
        if (right != nullptr) release_server_command_tree_005a6a10(registry, nullptr, right);
        field(node, 12u) = 0;
        server_command_pool_005a6b40();
        auto* pool = server_command_pool_005a6b40();
        field(node) = field(pool, 0xe00u);
        field(pool, 0xe00u) = address(node);
        field(registry) = field(registry) - 1u;
    }
    field(registry, 12u) = 0;
    auto* current_registry = server_command_registry_005a61a0();
    auto* command = pointer(field(current_registry, 21u));
    volatile Word scratch[4];
    auto* const packet = const_cast<Word*>(scratch);
    while (command != nullptr) {
        const Word text = field(command, 8u);
        scratch[1] = text;
        scratch[2] = address(command);
        scratch[3] = 0;
        auto* cursor = static_cast<const volatile std::uint8_t*>(pointer(text));
        Word remaining = 0xffffffffu;
        while (remaining != 0) {
            const auto byte = *cursor++;
            --remaining;
            if (byte == 0) break;
        }
        scratch[3] = ~remaining - 1u;
        insert_server_command_005a67a0(registry, nullptr, reinterpret_cast<void**>(packet), packet + 1);
        command = pointer(field(command, 4u));
    }
    field<std::uint8_t>(registry, 20u) = 0;
#else
    const Word self = nr::platform::ptr_to_u32(registry);
    // Keep these genuine native calls separate under Release optimization.
    decltype(&release_server_command_tree_005a6a10) const volatile release = release_server_command_tree_005a6a10;
    decltype(&server_command_pool_005a6b40) const volatile get_pool = server_command_pool_005a6b40;
    decltype(&server_command_registry_005a61a0) const volatile get_registry = server_command_registry_005a61a0;
    decltype(&insert_server_command_005a67a0) const volatile insert = insert_server_command_005a67a0;
    const Word node = *reinterpret_cast<const volatile Word*>(self + 12u);
    if (node != 0) {
        const Word left = *reinterpret_cast<const volatile Word*>(node + 8u);
        if (left != 0) release(registry, nullptr, reinterpret_cast<void*>(left));
        const Word right = *reinterpret_cast<const volatile Word*>(node + 12u);
        *reinterpret_cast<volatile Word*>(node + 8u) = 0;
        if (right != 0) release(registry, nullptr, reinterpret_cast<void*>(right));
        *reinterpret_cast<volatile Word*>(node + 12u) = 0;
        get_pool();
        const Word pool = nr::platform::ptr_to_u32(get_pool());
        const Word head = *reinterpret_cast<const volatile Word*>(pool + 0xe00u);
        *reinterpret_cast<volatile Word*>(node) = head;
        *reinterpret_cast<volatile Word*>(pool + 0xe00u) = node;
        const Word count = *reinterpret_cast<const volatile Word*>(self);
        *reinterpret_cast<volatile Word*>(self) = count - 1u;
    }
    *reinterpret_cast<volatile Word*>(self + 12u) = 0;
    const Word current_registry = nr::platform::ptr_to_u32(get_registry());
    Word command = *reinterpret_cast<const volatile Word*>(current_registry + 21u);
    volatile Word scratch[4];
    auto* const packet = const_cast<Word*>(scratch);
    while (command != 0) {
        const Word text = *reinterpret_cast<const volatile Word*>(command + 8u);
        scratch[1] = text;
        scratch[2] = command;
        scratch[3] = 0;
        Word cursor = text;
        Word remaining = 0xffffffffu;
        while (remaining != 0) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            cursor += 1u;
            --remaining;
            if (byte == 0) break;
        }
        scratch[3] = ~remaining - 1u;
        insert(registry, nullptr, reinterpret_cast<void**>(packet), packet + 1);
        command = *reinterpret_cast<const volatile Word*>(command + 4u);
    }
    *reinterpret_cast<volatile std::uint8_t*>(self + 20u) = 0;
#endif
}
#pragma runtime_checks("", restore)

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
__declspec(noinline) void** __fastcall insert_server_command_005a67a0(ServerCommandRegistry* registry,void*,void** out_arg,const void* key_arg) {
#ifdef _WIN32
    (void)out_arg;
    (void)key_arg;
    auto* arguments=static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress())+1;
    auto get_output = [&]() -> void** { return static_cast<void**>(pointer(arguments[0])); };
    auto get_key = [&]() -> void* { return pointer(arguments[1]); };
#else
    auto get_output = [&]() -> void** { return out_arg; };
    auto get_key = [&]() -> void* { return const_cast<void*>(key_arg); };
#endif
    auto* pool=server_command_pool_005a6b40();
    auto* inserted=allocate_server_command_node_005a6b20(at(pool,0xe00),nullptr,28,1,menus::node_allocation_name_0073473c);
    if (!inserted) {
        auto* output=get_output();
        field(output)=address(at(registry,4));
        return output;
    }
    menus::initialize_node_base_0045b1f0(static_cast<menus::ResourceNodeBase*>(inserted));
    auto* key=get_key();
    field(inserted,16)=field(key);field(inserted,20)=field(key,4);field(inserted,24)=field(key,8);
    auto* parent=at(registry,4);
    auto* node=pointer(field(registry,12));
    bool left=true;
    while (node) {
        parent=node;
        auto* incoming=reinterpret_cast<ServerCommandKey*>(get_key());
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
    auto* output=get_output();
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
            auto* cursor=static_cast<std::uint8_t*>(static_cast<void*>(server_command_pool_00fa8d80));
            auto* end=cursor+0xe00;
            std::uint32_t stride=28;
            do {
                auto* next=cursor+stride;
                field(cursor)=(next<end)?address(next):0;
                stride=field(server_command_pool_00fa8d80,0xe0c);
                cursor+=stride;
            } while (cursor<end);
            field(server_command_pool_00fa8d80,0xe00)=field(server_command_pool_00fa8d80,0xe04);
            register_exit_006c4f40(server_command_pool_exit_005a6bb0);
        }
    }
    field(node)=field(server_command_pool_00fa8d80,0xe00);
    field(server_command_pool_00fa8d80,0xe00)=address(node);
    field(registry)=field(registry)-1u;
}
}
#pragma runtime_checks("", restore)

// === src/core/game_server_command_list_data.cpp ===
namespace nr2003::core {
void* const list_command_table_006f3e80[1]={reinterpret_cast<void*>(invoke_server_command_004fdb60)};
void* const base_command_table_006f3e84[1]={reinterpret_cast<void*>(menus::pure_call_006c4ac0)};
char list_command_name_00751670[14]="list_commands";
char command_separator_00751680[3]=", ";
}
