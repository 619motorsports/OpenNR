#include "../platform/ptr32.h"
#include "session_transfer_queries.h"
#include "session_transfer_match.h"
#include "rts_ring.h"
#include "session_transfer_accept.h"

// === src/network/session_transfer_queries.cpp ===
namespace nr2003::network {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// NR2003.exe 005C39B0, 161 bytes. The callback's flag word retains the count's upper three bytes.
std::uint32_t __cdecl context_transfer_pending_005c39b0(std::uint8_t* context) {
    auto* queue = context + 0xB6;
    auto* record = static_cast<std::uint8_t*>(::ringbufTail(queue));
    if (record != nullptr) {
        const auto count = field<std::uint32_t>(record, 0);
        const auto completed = field<std::uint32_t>(record, 12);
        if (completed == count && field<std::uint8_t>(record, 0x20) != 0) {
            if (field<std::uint8_t>(record, 0x23) != 0) {
                auto* buffer = field<void*>(record, 0x14);
                auto* candidate = context + 0xCA;
                for (std::uint32_t index = 0; index != 5; ++index, candidate += 0x104) {
                    if (candidate == buffer) {
                        field<std::uint32_t>(context, 0x1CA + index * 0x104) = 0;
                        break;
                    }
                }
            } else {
                using Callback = void (__cdecl*)(std::uint8_t*, std::uint32_t, std::uint32_t, void*);
                auto callback = field<Callback>(record, 0x18);
                if (callback != nullptr) {
                    auto* payload = field<void*>(record, 0x14);
                    const auto flag = field<std::uint8_t>(record, 0x21);
                    callback(context, (count & 0xFFFFFF00u) | flag, count, payload);
                }
            }
            ring_advance_tail_005cff6c(queue, 1);
        }
    }
    const auto state = field<std::uint32_t>(context, 0x11F1);
    return state == 2 || state == 3 ? 1 : 0;
}

// NR2003.exe 005C3A60, 80 bytes. Native AL changes do not clear the upper return bytes.
std::uint32_t __cdecl query_context_transfer_005c3a60(std::uint8_t* context,
    std::uint8_t* identifier, std::uint32_t* word) {
    if (field<std::uint32_t>(context, 0x11F1) == 1 &&
        field<std::uint8_t>(context, 0x5EB) == 0 && field<std::uint8_t>(context, 0x5EC) == 0) {
        const auto id = field<std::uint8_t>(context, 0x11F5);
        const auto value = field<std::uint32_t>(context, 0x5DF);
        *reinterpret_cast<volatile std::uint8_t*>(identifier) = id;
        *reinterpret_cast<volatile std::uint32_t*>(word) = value;
        return (value & 0xFFFFFF00u) | 1;
    }
    *reinterpret_cast<volatile std::uint32_t*>(word) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(identifier) = 0;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(word)) & 0xFFFFFF00u;
}

// NR2003.exe 005C3AE0, 65 bytes. Output writes can alias later source fields.
std::uint32_t __cdecl take_context_transfer_005c3ae0(std::uint8_t* context,
    std::uint8_t* identifier, std::uint32_t* word, std::uint32_t* size) {
    const auto upper = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context)) & 0xFFFFFF00u;
    if (field<std::uint32_t>(context, 0x11F1) != 3)
        return upper;
    const auto id = field<std::uint8_t>(context, 0x11F5);
    field<std::uint32_t>(context, 0x11F1) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(identifier) = id;
    const auto value = field<std::uint32_t>(context, 0x5DF);
    *reinterpret_cast<volatile std::uint32_t*>(word) = value;
    const auto length = field<std::uint32_t>(context, 0x5E7);
    *reinterpret_cast<volatile std::uint32_t*>(size) = length;
    return upper | 1;
}

// NR2003.exe 005C3150, 11 bytes.
std::uint32_t __cdecl context_close_reason_005c3150(std::uint8_t* context) {
    return field<std::uint32_t>(context, 0x1289);
}

}

// === src/network/session_transfer_match.cpp ===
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
                return (nr::platform::ptr_to_u32(record) & 0xFFFFFF00u) | 1;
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

// === src/network/session_transfer_accept.cpp ===
namespace nr2003::network {

// NR2003.exe 005C3AB0, 22 bytes. EAX retains the captured context pointer.
std::uint8_t* __cdecl accept_context_transfer_005c3ab0(std::uint8_t* context, void* destination) {
    *reinterpret_cast<void* volatile*>(context + 0x5E7) = destination;
    *reinterpret_cast<volatile std::uint8_t*>(context + 0x5EB) = 1;
    return context;
}

// NR2003.exe 005C3AD0, 12 bytes.
std::uint8_t* __cdecl reject_context_transfer_005c3ad0(std::uint8_t* context) {
    *reinterpret_cast<volatile std::uint8_t*>(context + 0x5EC) = 1;
    return context;
}

}
