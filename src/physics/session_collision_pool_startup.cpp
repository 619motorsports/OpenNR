#include "../platform/ptr32.h"
#include "session_collision_helpers.h"
#include "core/game_server_session_transition.h"
#include "core/crt_startup.h"

namespace nr2003::physics {
namespace {
using U=CollisionWord;
volatile U& word(void* p,U offset=0) {
    return *reinterpret_cast<volatile U*>(reinterpret_cast<std::uintptr_t>(p)+offset);
}
}

// Main 00577AF0, 69 bytes. The native stride remains a fresh descriptor read.
__declspec(noinline) void* __cdecl initialize_collision_pool_00577af0() {
#ifndef _WIN32
    auto* base = collision_link_pool_00d27b10;
    auto* cursor = base + 16;
    U stride = 0x5b;
    word(base, 4) = nr::platform::ptr_to_u32(cursor);
    word(base, 8) = 0xddd0;
    word(base, 12) = stride;
    auto* const end = base + 0xdde0;
    do {
        auto* const next = cursor + stride;
        word(cursor) = nr::platform::ptr_to_u32(next);
        stride = word(base, 12);
        cursor += stride;
    } while (cursor < end);
    cursor -= stride;
    word(cursor) = 0;
    const U first = word(base, 4);
    word(base) = first;
    return nr::platform::u32_to_ptr<void>(first);
#else
    U cursor=nr::platform::ptr_to_u32(collision_link_pool_00d27b10)+16;
    U stride=0x5b;
    word(collision_link_pool_00d27b10,4)=cursor;
    word(collision_link_pool_00d27b10,8)=0xddd0;
    word(collision_link_pool_00d27b10,12)=stride;
    const U end=nr::platform::ptr_to_u32(collision_link_pool_00d27b10)+0xdde0;
    do {
        const U next=cursor+stride;
        word(reinterpret_cast<void*>(cursor))=next;
        stride=word(collision_link_pool_00d27b10,12);
        cursor+=stride;
    } while (cursor<end);
    cursor-=stride;
    word(reinterpret_cast<void*>(cursor))=0;
    const U first=word(collision_link_pool_00d27b10,4);
    word(collision_link_pool_00d27b10)=first;
    return reinterpret_cast<void*>(first);
#endif
}

// Main 00577B50 is a genuine one-byte RET0 callback.
__declspec(noinline) void __cdecl destroy_collision_pool_00577b50() {}

// Main 00577B40, 12 bytes.
__declspec(noinline) std::int32_t __cdecl register_collision_pool_exit_00577b40() {
    return core::register_exit_006c4f40(destroy_collision_pool_00577b50);
}

// Main 00577AE0, ten bytes.
__declspec(noinline) std::int32_t __cdecl initialize_collision_pool_storage_00577ae0() {
    initialize_collision_pool_00577af0();
    return register_collision_pool_exit_00577b40();
}

// Main 00577B70, eleven bytes. C7E788 is bank+9968, not a new owner.
__declspec(noinline) void __cdecl publish_collision_pool_pointer_00577b70() {
    word(core::server_model_bank_00c74e20,0x9968)=nr::platform::ptr_to_u32(collision_link_pool_00d27b10);
}

// Main 00577B60, five bytes.
__declspec(noinline) void __cdecl publish_collision_pool_00577b60() {
    publish_collision_pool_pointer_00577b70();
}
}
