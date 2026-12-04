#include "context_protected.h"

#if !defined(NR2003_SERVER_FOREGROUND)
#include "context_protocol_internal.h"
#include "core/game_main.h"

namespace nr2003::network {
constexpr auto read_timestamp = core::rdtsc_005cfcfc;

// Main 004F68C0 uses the low timestamp byte for each tail byte.
void __fastcall refill_key_004f68c0(void*, void*, void* destination, std::uint32_t bytes) {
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
#endif
