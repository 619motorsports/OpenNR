#include "rts_ptr32_compat.h"
#include "rts_profile_heap_startup.h"

namespace nr::physics {

// RTS 1001DDC5..1001DF08, 324 bytes. Retain the cached reservation entry and live page limit.
__declspec(noinline) void* __cdecl rts_profile_initialize_old_region_1001ddc5() {
    using Word = std::uint32_t;
    const Word sentinel = nr::physics::rts_ptr_to_u32(rts_profile_old_region_1002cf20);
    Word node;
    if (*reinterpret_cast<const volatile Word*>(sentinel + 0x10u) == 0xFFFFFFFFu) {
        node = sentinel;
    } else {
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        node = nr::physics::rts_ptr_to_u32(HeapAlloc(heap, 0, 0x2020u));
        if (node == 0) return nullptr;
    }
    auto volatile allocate = VirtualAlloc;
    const Word memory = nr::physics::rts_ptr_to_u32(allocate(nullptr, 0x400000u, 0x2000u, 4));
    if (memory != 0) {
        if (allocate(reinterpret_cast<void*>(memory), 0x10000u, 0x1000u, 4) != nullptr) {
            if (node == sentinel) {
                if (*reinterpret_cast<const volatile Word*>(sentinel) == 0)
                    *reinterpret_cast<volatile Word*>(sentinel) = sentinel;
                if (*reinterpret_cast<const volatile Word*>(sentinel + 4u) == 0)
                    *reinterpret_cast<volatile Word*>(sentinel + 4u) = sentinel;
            } else {
                *reinterpret_cast<volatile Word*>(node) = sentinel;
                const Word previous = *reinterpret_cast<const volatile Word*>(sentinel + 4u);
                *reinterpret_cast<volatile Word*>(node + 4u) = previous;
                *reinterpret_cast<volatile Word*>(sentinel + 4u) = node;
                const Word current_previous = *reinterpret_cast<const volatile Word*>(node + 4u);
                *reinterpret_cast<volatile Word*>(current_previous) = node;
            }
            *reinterpret_cast<volatile Word*>(node + 0x14u) = memory + 0x400000u;
            *reinterpret_cast<volatile Word*>(node + 0xCu) = node + 0x98u;
            *reinterpret_cast<volatile Word*>(node + 0x10u) = memory;
            *reinterpret_cast<volatile Word*>(node + 8u) = node + 0x18u;
            for (Word index = 0; index < 0x400u; ++index) {
                *reinterpret_cast<volatile Word*>(node + 0x18u + index * 8u) = index < 0x10u ? 0xF0u : 0xFFFFFFFFu;
                *reinterpret_cast<volatile Word*>(node + 0x1Cu + index * 8u) = 0xF1u;
            }
            rts_profile_fill_bytes_1001e930(reinterpret_cast<void*>(memory), 0, 0x10000u);
            Word page = memory;
            while (page < *reinterpret_cast<const volatile Word*>(node + 0x10u) + 0x10000u) {
                auto* flag = reinterpret_cast<volatile std::uint8_t*>(page + 0xF8u);
                const auto original = *flag;
                *flag = static_cast<std::uint8_t>(original | 0xFFu);
                *reinterpret_cast<volatile Word*>(page) = page + 8u;
                *reinterpret_cast<volatile Word*>(page + 4u) = 0xF0u;
                page += 0x1000u;
            }
            return reinterpret_cast<void*>(node);
        }
        VirtualFree(reinterpret_cast<void*>(memory), 0, 0x8000u);
    }
    if (node != sentinel) {
        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
        HeapFree(heap, 0, reinterpret_cast<void*>(node));
    }
    return nullptr;
}

}
