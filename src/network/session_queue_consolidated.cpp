#include "../platform/ptr32.h"
#include "session_queues.h"
#include <intrin.h>

// === src/network/session_queue_primitives.cpp ===
namespace nr2003::network {

// Main 005C2E30..005C2E37 reads the unaligned socket word.
__declspec(noinline) SocketObject* __cdecl context_socket_005c2e30(const std::uint8_t* context) {
    const auto address = nr::platform::ptr_to_u32(context) + 9u;
    return *reinterpret_cast<SocketObject* const volatile*>(address);
}

}

// === src/network/session_queue_send.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

// Main 005C2E40..005C2E94, 85 bytes. Compare captured DWORDs after wrapping addition.
__declspec(noinline) std::int32_t __cdecl context_send_available_005c2e40(std::uint8_t* context) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(context);
    if (context_state_005c2d40(reinterpret_cast<const std::uint8_t*>(self)) != 2) return 0;
    const Word pending = *reinterpret_cast<const volatile Word*>(self + 0x2Eu);
    if (static_cast<std::int32_t>(pending) > 0) return 0;
    const Word bytes = context_send_capacity_005c31a0(reinterpret_cast<std::uint8_t*>(self));
    const Word slots = packet_slots_005c34b0(bytes);
    const Word used = static_cast<Word>(ring_used_005cfcde(reinterpret_cast<void*>(self + 0xA2u)));
    const Word reserved = reserve_context_slots_005c3ec0(reinterpret_cast<std::uint8_t*>(self));
    const Word occupied = used + reserved;
    if (static_cast<std::int32_t>(slots) <= static_cast<std::int32_t>(occupied)) return 0;
    return static_cast<std::int32_t>(slots - occupied);
}

// Main 005C2EC0..005C2F64, 165 bytes. Reload packet and count homes at their native epochs.
#pragma runtime_checks("", off)
#pragma optimize("", off)
__declspec(noinline) void __cdecl enqueue_context_packets_005c2ec0(std::uint8_t*, std::int32_t, const std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word initial_count = homes[1];
    if (static_cast<std::int32_t>(initial_count) <= 0) return;
    const Word context = homes[0];
    Word index = 0;
    do {
        const Word packets = homes[2];
        const Word packet = packets + (index << 4);
        auto* const bytes = reinterpret_cast<const std::uint8_t*>(packet);
        if (packet_type_005c3650(bytes) == 0x20) {
            const Word header = *reinterpret_cast<const volatile std::uint16_t*>(packet);
            const Word extra = (header >> 6) & 0xFu;
            if (context_send_available_005c2e40(reinterpret_cast<std::uint8_t*>(context)) > static_cast<std::int32_t>(extra))
                ring_write_005cff2a(reinterpret_cast<void*>(context + 0xA2u), static_cast<std::int32_t>(extra + 1u), bytes);
            const Word current_header = *reinterpret_cast<const volatile std::uint16_t*>(packet);
            index += ((current_header >> 6) & 0xFu) + 1u;
        } else {
            if (packet_type_005c3650(bytes) != 1 &&
                context_send_available_005c2e40(reinterpret_cast<std::uint8_t*>(context)) >= 1)
                ring_write_005cff2a(reinterpret_cast<void*>(context + 0xA2u), 1, bytes);
            ++index;
        }
    } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(homes[1]));
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
#pragma runtime_checks("", restore)
#pragma optimize("", on)

// === src/network/session_queue_report.cpp ===
namespace nr2003::network {

// Main 005C2FD0..005C2FEE publishes the original capacity home as the type output.
__declspec(noinline) bool __cdecl read_context_report_005c2fd0(std::uint8_t*, char*, unsigned long) {
    auto* homes = reinterpret_cast<volatile unsigned long*>(_AddressOfReturnAddress()) + 1;
    const auto capacity = homes[2];
    const auto output = homes[1];
    const auto context = homes[0];
    auto* type = const_cast<unsigned long*>(homes + 2);
    return message_read_005cfe2e(reinterpret_cast<::messageQueue*>(context + 0x86u), type,
        type, reinterpret_cast<char*>(output), static_cast<std::int32_t>(capacity));
}

}
