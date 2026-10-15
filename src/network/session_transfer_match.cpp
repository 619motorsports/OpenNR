#include "session_transfer_match.h"
#include "rts_ring.h"

namespace nr2003::network {

// NR2003.exe 005C37F0, 88 bytes. The successful return changes only AL.
std::uint32_t __cdecl matching_context_transfer_005c37f0(std::uint8_t* context,
    std::uint8_t identifier, const void* filter) {
    auto* queue = context + 0xB6;
    std::uint32_t index = 0;
    auto* record = static_cast<std::uint8_t*>(::ringbufPeekNFromTail(queue, 0));
    if (record == nullptr) return 0;
    const auto* current_filter = *reinterpret_cast<const void* volatile*>(&filter);
    const auto current_identifier = *reinterpret_cast<volatile std::uint8_t*>(&identifier);
    do {
        if (*reinterpret_cast<volatile std::uint8_t*>(record + 0x21) == current_identifier) {
            const auto internal = *reinterpret_cast<volatile std::uint8_t*>(record + 0x23);
            if (internal != 0 || current_filter == nullptr ||
                *reinterpret_cast<void* volatile*>(record + 0x14) == current_filter) {
                return (reinterpret_cast<std::uint32_t>(record) & 0xFFFFFF00u) | 1;
            }
        }
        ++index;
        record = static_cast<std::uint8_t*>(::ringbufPeekNFromTail(queue, static_cast<std::int32_t>(index)));
    } while (record != nullptr);
    return 0;
}

// NR2003.exe 005C3850, 28 bytes. The signed predicate replaces only AL.
std::uint32_t __cdecl context_has_transfers_005c3850(std::uint8_t* context) {
    const auto used = ::ringbufUsed(context + 0xB6);
    return (static_cast<std::uint32_t>(used) & 0xFFFFFF00u) | static_cast<std::uint32_t>(used > 0);
}

}
