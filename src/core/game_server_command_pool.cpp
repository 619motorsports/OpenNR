#include "../platform/ptr32.h"
#include "game_server_command_registry.h"
#include "crt_startup.h"

namespace nr2003::core {
namespace {
volatile std::uint32_t& word(void* base,std::uint32_t offset=0) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(base)+offset);
}
volatile std::uint8_t& guard() {return *reinterpret_cast<volatile std::uint8_t*>(&server_command_pool_guard_00fa8d78);}
void* pointer(std::uint32_t value) {return reinterpret_cast<void*>(value);}
std::uint32_t address(void* value) {return nr::platform::ptr_to_u32(value);}
}

// Main 005A6B20..005A6B31, 18 bytes. All three public allocation words are unused.
void* __fastcall allocate_server_command_node_005a6b20(void* head,void*,std::uint32_t,std::uint32_t,const char*) {
    auto* node=pointer(word(head));
    if (!node) return nullptr;
    word(head)=word(node);
    return node;
}

// Main 005A6B40..005A6BAA, 107 bytes. The guard precedes every pool write and exit registration.
void* __cdecl server_command_pool_005a6b40() {
    const auto initial=guard();
    if (!(initial&1)) {
        guard()=initial|1;
        auto* pool=server_command_pool_00fa8d80;
        word(pool,0xe04)=address(pool);
        word(pool,0xe08)=0xe00;
        word(pool,0xe0c)=28;
        auto current=address(pool);
        std::uint32_t stride=28;
        do {
            word(pointer(current))=current+stride;
            stride=word(pool,0xe0c);
            current+=stride;
        } while (current<address(pool)+0xe00);
        word(pointer(current-stride))=0;
        word(pool,0xe00)=word(pool,0xe04);
        register_exit_006c4f40(server_command_pool_exit_005a6bb0);
    }
    return server_command_pool_00fa8d80;
}

// Main 005A6BB0, one-byte RET. This distinct exit target has no side effects.
void __cdecl server_command_pool_exit_005a6bb0() {}

// Main 005A6BC0..005A6C01, 66 bytes. Preserve the native unsigned end test and fresh stride reads.
void* __fastcall initialize_server_command_pool_005a6bc0(void* pool) {
    const auto end=address(pool)+0xe00;
    auto current=address(pool);
    word(pointer(end),4)=current;
    word(pointer(end),8)=0xe00;
    word(pointer(end),12)=28;
    std::uint32_t stride=28;
    if (current<end) {
        do {
            word(pointer(current))=current+stride;
            stride=word(pointer(end),12);
            current+=stride;
        } while (current<end);
    }
    const auto final_stride=word(pointer(end),12);
    word(pointer(current-final_stride))=0;
    word(pointer(end))=word(pointer(end),4);
    return pool;
}

// Main 005A6C10..005A6C3E, 47 bytes. The receiver points to the four-word pool header.
void* __fastcall reset_server_command_pool_005a6c10(void* head) {
    auto current=word(head,4);
    const auto end=current+word(head,8);
    if (current<end) {
        auto stride=word(head,12);
        do {
            word(pointer(current))=current+stride;
            stride=word(head,12);
            current+=stride;
        } while (current<end);
    }
    const auto stride=word(head,12);
    word(pointer(current-stride))=0;
    const auto first=word(head,4);
    word(head)=first;
    return pointer(first);
}
}
