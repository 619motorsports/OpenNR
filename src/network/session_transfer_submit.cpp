#include "session_transfer_submit.h"
#include "socket_startup.h"

namespace nr2003::network {
namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

// NR2003.exe 005C4140, 21 bytes. Only AL changes in the native context-pointer return.
std::uint32_t __cdecl next_context_transfer_tag_005c4140(std::uint8_t* context) {
    const auto previous = field<std::uint8_t>(context, 0x5DE);
    const auto next = static_cast<std::uint8_t>(previous + 1u);
    field<std::uint8_t>(context, 0x5DE) = next;
    return (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context)) & 0xFFFFFF00u) | next;
}

// NR2003.exe 005C38B0, 255 bytes. The native copy uses forward DWORDs followed by the remaining bytes.
std::uint32_t __cdecl submit_context_transfer_005c38b0(std::uint8_t* context, std::uint8_t flags,
    std::uint32_t bytes, const void* input) {
    if (bytes > 0x100)
        return 0;
    auto* queue = context + 0xB6;
    auto* record = static_cast<std::uint8_t*>(::ringbufHead(queue));
    if (record == nullptr)
        return 0;
    field<void*>(record, 0x14) = nullptr;
    if (bytes != 0) {
        for (std::uint32_t index = 0; index != 5; ++index) {
            if (field<std::uint32_t>(context, 0x1CA + index * 0x104) == 0) {
                auto* buffer = context + 0xCA + index * 0x104;
                field<std::uint32_t>(context, 0x1CA + index * 0x104) = 1;
                field<void*>(record, 0x14) = buffer;
                break;
            }
        }
    }
    // MSVC otherwise forwards the preceding store instead of the native payload reload.
    auto* volatile payload_address = reinterpret_cast<void* volatile*>(record + 0x14);
    auto* destination = static_cast<std::uint8_t*>(*payload_address);
    if (destination == nullptr && bytes != 0)
        return 0;
    if (bytes != 0) {
        const auto* source = static_cast<const std::uint8_t*>(input);
        for (auto count = bytes >> 2; count != 0; --count) {
            const auto word = *reinterpret_cast<const volatile std::uint32_t*>(source);
            *reinterpret_cast<volatile std::uint32_t*>(destination) = word;
            source += 4;
            destination += 4;
        }
        for (auto count = bytes & 3; count != 0; --count) {
            const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(source);
            *reinterpret_cast<volatile std::uint8_t*>(destination) = byte;
            ++source;
            ++destination;
        }
    }
    field<std::uint32_t>(record, 0) = bytes;
    field<std::uint32_t>(record, 4) = 0;
    field<std::uint32_t>(record, 8) = 0;
    field<std::uint32_t>(record, 12) = 0;
    field<std::uint32_t>(record, 16) = 0;
    field<std::uint32_t>(record, 24) = 0;
    const auto now = interrupt_count_005f7cd0();
    const auto current_flags = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    field<std::uint32_t>(record, 28) = static_cast<std::uint32_t>(now);
    field<std::uint8_t>(record, 0x20) = 0;
    field<std::uint8_t>(record, 0x21) = current_flags;
    const auto tag = next_context_transfer_tag_005c4140(context);
    field<std::uint8_t>(record, 0x22) = static_cast<std::uint8_t>(tag);
    const auto pending = field<std::int32_t>(context, 0x2A);
    field<std::uint8_t>(record, 0x23) = 1;
    if (pending <= 0)
        field<std::int32_t>(context, 0x2A) = 1;
    ::ringbufAdvanceHead(queue, 1);
    return 1;
}

}
