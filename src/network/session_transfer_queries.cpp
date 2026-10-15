#include "session_transfer_queries.h"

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
