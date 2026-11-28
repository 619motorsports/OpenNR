#include "crt_descriptor_state.h"

#pragma runtime_checks("", off)
// Prevent tail-call setup from overwriting the original stream argument.
#pragma optimize("", off)
namespace nr2003::core {

// Main 006C7C8C..006C7CBA. The upper static-stream address is inclusive.
__declspec(noinline) void __cdecl crt_lock_stream_006c7c8c(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    const auto base = reinterpret_cast<std::uint32_t>(crt_static_streams_0075cc90);
    if (address >= base && address <= base + 0x260u)
        crt_lock_006d0236(static_cast<std::int32_t>(((address - base) >> 5) + 28u));
    else EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + 32u));
}

// Main 006C7CDE..006C7D0C. Retain the same unaligned-address selection as entry.
__declspec(noinline) void __cdecl crt_unlock_stream_006c7cde(CrtStream* stream) {
    const auto address = reinterpret_cast<std::uint32_t>(stream);
    const auto base = reinterpret_cast<std::uint32_t>(crt_static_streams_0075cc90);
    if (address >= base && address <= base + 0x260u)
        crt_unlock_006d0297(static_cast<std::int32_t>(((address - base) >> 5) + 28u));
    else LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(address + 32u));
}

}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
