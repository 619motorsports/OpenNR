#include "session_queues.h"
#include <intrin.h>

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
