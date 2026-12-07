#include "rts_ptr32_compat.h"
#include "rts_custom_memory.h"
#ifdef _WIN32
#include <intrin.h>

#if !defined(__clang__) || !defined(_M_IX86)
#error These entries require the Clang i686 caller-frame profile.
#endif
#endif

#ifdef __clang__
#define NR_RTS_MUSTTAIL [[clang::musttail]]
#else
#define NR_RTS_MUSTTAIL
#endif

namespace nr::physics {
namespace {
using Word = std::uint32_t;
constexpr Word stack_marker = 0xbeeff00d;

void dispatch_conventional(volatile Word* packet, volatile Word* homes) {
    static_cast<RtsMemoryDispatch volatile&>(rts_memory_dispatch_1002bba0)(
        rts_memory_operation_1000c110, reinterpret_cast<void**>(const_cast<Word*>(homes)),
        const_cast<Word*>(packet));
}
}

// RTS 1000C730. Conventional free does not call the unavailable handler.
void __cdecl rts_free_conventional_1000c730(void*) {
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_direct_enabled_1002bb9c)() != 0) {
        NR_RTS_MUSTTAIL return rts_memory_release_direct_1000c2f0(reinterpret_cast<void*>(homes[0]));
    }
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_dispatch_enabled_1002bb98)() == 0) return;
    volatile Word packet[7];
    packet[1] = homes[0];
    packet[0] = 9;
    packet[2] = 0;
    packet[3] = 0;
    packet[4] = 0;
    packet[5] = 0;
    packet[6] = 0;
    dispatch_conventional(packet, homes);
}

// RTS 1000C7A0. The dispatcher writes status into the first argument word.
std::int32_t __cdecl rts_alloc_conventional_1000c7a0(void**, Word, Word, Word) {
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_direct_enabled_1002bb9c)() != 0) {
        const auto output = homes[0];
        const auto bytes = homes[1];
        const auto third = homes[2];
        const auto fourth = homes[3];
        NR_RTS_MUSTTAIL return rts_memory_allocate_extended_direct_1000c310(
            reinterpret_cast<void**>(output), bytes, third, fourth);
    }
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_dispatch_enabled_1002bb98)() == 0) return 0;
    volatile Word packet[7];
    const auto output = homes[0];
    const auto bytes = homes[1];
    const auto third = homes[2];
    packet[1] = output;
    const auto fourth = homes[3];
    packet[2] = bytes;
    packet[3] = third;
    packet[4] = fourth;
    packet[0] = 8;
    packet[5] = 0;
    packet[6] = 0;
    dispatch_conventional(packet, homes);
    return static_cast<std::int32_t>(homes[0]);
}

// RTS 10005160. Mark the stack below the original return address.
extern "C" void __cdecl rts_test_stack_usage_begin_10005160(const char*, Word) {
    const auto* entry = static_cast<const volatile Word*>(_AddressOfReturnAddress());
    auto count = static_cast<Word>(static_cast<std::int32_t>(entry[2]) >> 2);
    auto cursor = (nr::physics::rts_ptr_to_u32(entry) - 0x47u) & ~3u;
    while (count != 0) {
        *reinterpret_cast<volatile Word*>(cursor) = stack_marker;
        cursor -= 4;
        --count;
    }
}

// RTS 10005190. The original size word holds the live scan address.
extern "C" void __cdecl rts_test_stack_usage_end_10005190(const char*, Word) {
    auto* size = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 2;
    auto count = static_cast<Word>(static_cast<std::int32_t>(*size) >> 2);
    auto cursor = ((nr::physics::rts_ptr_to_u32(size) - 0x43u) & ~3u) - count * 4u + 4u;
    *size = cursor;
    while (count != 0 && *reinterpret_cast<const volatile Word*>(cursor) == stack_marker) {
        cursor += 4;
        *size = cursor;
        --count;
    }
}

} // namespace nr::physics
