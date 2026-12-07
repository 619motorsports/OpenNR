#include "../platform/ptr32.h"
#include "session_queues.h"
#include <intrin.h>

namespace nr2003::network {

// Main 005C2EA0..005C2EB1, 18 bytes. Publish the ring pointer in the original home.
__declspec(noinline) std::int32_t __cdecl context_receive_used_005c2ea0(std::uint8_t* volatile context_home) {
    const auto ring = nr::platform::ptr_to_u32(context_home) + 0x11F9u;
    context_home = reinterpret_cast<std::uint8_t*>(ring);
    return ring_used_005cfcde(context_home);
}

// Main 005C2F70..005C2F8C captures all three homes before the queue call.
__declspec(noinline) void __cdecl read_context_received_005c2f70(std::uint8_t*, std::int32_t, void*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = homes[0];
    const Word count = homes[1];
    const Word output = homes[2];
    ring_read_005cff60(reinterpret_cast<void*>(output), static_cast<std::int32_t>(count),
        reinterpret_cast<void*>(context + 0x11F9u));
}

// Main 005C2F90..005C2FA8 reads the output home after the queue callback.
__declspec(noinline) void __cdecl context_receive_head_005c2f90(std::uint8_t*, void**) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = homes[0];
    void* head = ring_head_005cff66(reinterpret_cast<void*>(context + 0x11F9u));
    const Word output = homes[1];
    *reinterpret_cast<void* volatile*>(output) = head;
}

// Main 005C2FB0..005C2FCC keeps the captured context across the used-count call.
__declspec(noinline) void __cdecl clear_context_received_005c2fb0(std::uint8_t*) {
    using Word = std::uint32_t;
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = home[0];
    const auto used = context_receive_used_005c2ea0(reinterpret_cast<std::uint8_t*>(context));
    ring_advance_tail_005cff6c(reinterpret_cast<void*>(context + 0x11F9u), used);
}

}
