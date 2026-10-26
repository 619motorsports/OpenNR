#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {

// RTS 1001D5B2..1001D6AC, 251 bytes. Keep the late header-home read after the BYTE snapshot.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) std::int32_t __cdecl rts_profile_commit_small_group_1001d5b2(void*) {
    using Word = std::uint32_t;
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word initial_header = home[0];
    const Word heap = *reinterpret_cast<const volatile Word*>(initial_header + 16u);
    Word bitmap = *reinterpret_cast<const volatile Word*>(initial_header + 8u);
    Word group = 0;
    while (static_cast<std::int32_t>(bitmap) >= 0) {
        bitmap <<= 1;
        ++group;
    }
    const Word bins = heap + group * 516u + 324u;
    Word head = bins;
    Word remaining = 63;
    do {
        *reinterpret_cast<volatile Word*>(head + 8u) = head;
        *reinterpret_cast<volatile Word*>(head + 4u) = head;
        head += 8u;
        --remaining;
    } while (remaining != 0);
    const Word memory = *reinterpret_cast<const volatile Word*>(initial_header + 12u);
    const Word base = (group << 15u) + memory;
    if (VirtualAlloc(reinterpret_cast<void*>(base), 0x8000u, 0x1000u, 4) == nullptr) return -1;
    const Word last = base + 0x7000u;
    if (base <= last) {
        Word current = base + 16u;
        do {
            *reinterpret_cast<volatile Word*>(current - 8u) |= 0xffffffffu;
            *reinterpret_cast<volatile Word*>(current + 0xfecu) |= 0xffffffffu;
            *reinterpret_cast<volatile Word*>(current - 4u) = 0xff0u;
            *reinterpret_cast<volatile Word*>(current) = current + 0xffcu;
            *reinterpret_cast<volatile Word*>(current + 4u) = current - 0x1004u;
            *reinterpret_cast<volatile Word*>(current + 0xfe8u) = 0xff0u;
            current += 0x1000u;
        } while (current - 16u <= last);
    }
    const Word final_head = bins + 0x1f8u;
    const Word first_block = base + 12u;
    *reinterpret_cast<volatile Word*>(final_head + 4u) = first_block;
    *reinterpret_cast<volatile Word*>(first_block + 8u) = final_head;
    const Word last_block = last + 12u;
    *reinterpret_cast<volatile Word*>(final_head + 8u) = last_block;
    *reinterpret_cast<volatile Word*>(last_block + 4u) = final_head;
    *reinterpret_cast<volatile Word*>(heap + group * 4u + 68u) &= 0u;
    *reinterpret_cast<volatile Word*>(heap + group * 4u + 196u) = 1u;
    const auto previous = *reinterpret_cast<const volatile std::uint8_t*>(heap + 67u);
    const Word header = home[0];
    *reinterpret_cast<volatile std::uint8_t*>(heap + 67u) = static_cast<std::uint8_t>(previous + 1u);
    if (previous == 0) *reinterpret_cast<volatile Word*>(header + 4u) |= 1u;
    *reinterpret_cast<volatile Word*>(header + 8u) &= ~(0x80000000u >> (group & 31u));
    return static_cast<std::int32_t>(group);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
