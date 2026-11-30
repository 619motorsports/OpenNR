#include "context_protected.h"
#include "context_protocol_internal.h"
#include "core/game_main.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using network::context_store;

// Server 005F5380 reads only the first cdecl word.
void __cdecl initialize_protected_lock_005f5380(void* lock, ...) {
    InitializeCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

void __cdecl destroy_protected_lock_005f5390(void* lock) {
    DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// 005F53A0 and 005F53B0 forward their only argument to Win32.
void __cdecl lock_protected_005f53a0(void* lock) {
    EnterCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
}

void __cdecl unlock_protected_005f53b0(void* lock) {
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
}

constexpr auto read_timestamp = rdtsc_005cf80c;
#define REFILL_KEY refill_key_004f63d0
#else
namespace nr2003::network {
constexpr auto read_timestamp = core::rdtsc_005cfcfc;
#define REFILL_KEY refill_key_004f68c0
#endif

// Main 004F68C0 and Server 004F63D0 use the low word for each byte tail.
void __fastcall REFILL_KEY(void*, void*, void* destination, std::uint32_t bytes) {
    auto* output = static_cast<std::uint8_t*>(destination);
    if (static_cast<std::int32_t>(bytes) >= 4) {
        auto words = bytes >> 2;
        bytes -= words * 4;
        do {
            context_store(output, 0, static_cast<std::uint32_t>(read_timestamp()));
            output += 4;
        } while (--words != 0);
    }
    while (bytes != 0) {
        *output++ = static_cast<std::uint8_t>(read_timestamp());
        --bytes;
    }
}

}
