#pragma once
#include "../platform/msvc_alias.h"

#include <cstddef>
#include <cstdint>
#include <type_traits>

extern "C" {
void __cdecl ringbufInit(void*, int, int, void*);
int __cdecl ringbufUsed(void*);
void __cdecl ringbufAdvanceTail(void*, int);
void __cdecl ringbufAdvanceHead(void*, int);
void __cdecl ringbufRead(void* output, int count, void* descriptor);
void* __cdecl ringbufTail(void*);
void* __cdecl ringbufHead(void*);
void* __cdecl ringbufPeekNFromTail(void*, int);
int __cdecl ringbufAvail(void*);
void __cdecl ringbufWrite(void*, int, const void*);
}

static_assert(std::is_same_v<decltype(&ringbufInit), void(__cdecl*)(void*, int, int, void*)>);
static_assert(std::is_same_v<decltype(&ringbufUsed), int(__cdecl*)(void*)>);
static_assert(std::is_same_v<decltype(&ringbufAdvanceTail), void(__cdecl*)(void*, int)>);
static_assert(std::is_same_v<decltype(&ringbufAdvanceHead), void(__cdecl*)(void*, int)>);
static_assert(std::is_same_v<decltype(&ringbufRead), void(__cdecl*)(void*, int, void*)>);
static_assert(std::is_same_v<decltype(&ringbufTail), void*(__cdecl*)(void*)>);
static_assert(std::is_same_v<decltype(&ringbufHead), void*(__cdecl*)(void*)>);
static_assert(std::is_same_v<decltype(&ringbufPeekNFromTail), void*(__cdecl*)(void*, int)>);
static_assert(std::is_same_v<decltype(&ringbufAvail), int(__cdecl*)(void*)>);
static_assert(std::is_same_v<decltype(&ringbufWrite), void(__cdecl*)(void*, int, const void*)>);

namespace nr2003::network {

#pragma pack(push, 1)
struct RtsRingDescriptor {
    std::int32_t head;
    std::int32_t tail;
    std::int32_t capacity;
    std::int32_t item_size;
    void* storage;
};

// The game queues keep their cursors and overflow byte in shared memory.
struct SharedRingDescriptor {
    using Delete = SharedRingDescriptor* (__thiscall*)(SharedRingDescriptor*, unsigned);
    const Delete* methods;
    std::int32_t capacity, item_size;
    void* data_event;
    void* overflow_event;
    std::uint8_t* storage;
    volatile std::int32_t* head;
    const volatile std::int32_t* tail;
    volatile std::uint8_t* overflow;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(RtsRingDescriptor) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsRingDescriptor, head) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsRingDescriptor, tail) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsRingDescriptor, capacity) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsRingDescriptor, item_size) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(RtsRingDescriptor, storage) == 16), "");
NR_ASSERT_LAYOUT_32((sizeof(SharedRingDescriptor) == 0x24 && offsetof(SharedRingDescriptor, head) == 0x18 &&
              offsetof(SharedRingDescriptor, overflow) == 0x20), "");

std::int32_t __cdecl ring_used_indices_10012df0(std::int32_t, std::int32_t, std::int32_t);
std::int32_t __cdecl ring_available_indices_10012e30(std::int32_t, std::int32_t, std::int32_t);
void __cdecl ring_copy_memory_10012e50(void*, void*, std::int32_t,
    const void*, const void*, std::int32_t, std::int32_t);
bool check_rts_ring();

}
