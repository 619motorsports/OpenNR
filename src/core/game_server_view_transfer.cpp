#include "game_server_view_transfer.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)

namespace nr2003::core {
namespace {
std::uintptr_t record_address(std::uint32_t index) {
    return reinterpret_cast<std::uintptr_t>(game_server_view_records_00f78b84)
        + index * 796u - 0x10cu;
}
template<class T> T volatile& field(std::uintptr_t record, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(record + offset);
}
void forward_copy(std::uintptr_t output, std::uintptr_t input, std::uint32_t bytes) {
    auto words = bytes >> 2;
    while (words-- != 0) {
        *reinterpret_cast<volatile std::uint32_t*>(output) =
            *reinterpret_cast<volatile const std::uint32_t*>(input);
        output += 4;
        input += 4;
    }
    auto tail = bytes & 3u;
    while (tail-- != 0) {
        *reinterpret_cast<volatile std::uint8_t*>(output) =
            *reinterpret_cast<volatile const std::uint8_t*>(input);
        ++output;
        ++input;
    }
}
}

// Main 00625E40, 74 bytes. Native callers consume AL.
bool __cdecl server_view_transfer_pending_00625e40(std::int32_t index) {
    const auto record = record_address(static_cast<std::uint32_t>(index));
    const auto queued = field<std::int32_t>(record, 0x108);
    const auto acknowledged = field<std::int32_t>(record, 0x10c);
    if (queued > acknowledged) return true;
    const auto descriptor = field<std::uintptr_t>(record, 0);
    const auto busy = field<std::uint32_t>(descriptor, 0x2180);
    if (busy != 0) return true;
    return field<std::int32_t>(record, 0x218) > 0;
}

// Main 00625E90, 108 bytes. Read the original homes after the active-view query.
std::uint8_t __cdecl queue_server_view_request_00625e90(std::int32_t, std::int32_t, const void*) {
    auto* homes = reinterpret_cast<volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    if (!game_server_view_active_0061f420()) return 0;
    const auto bytes = static_cast<std::uint32_t>(homes[1]);
    if (static_cast<std::int32_t>(bytes) <= 0 || bytes > 256u) return 0;
    const auto record = record_address(static_cast<std::uint32_t>(homes[0]));
    const auto source = homes[2];
    forward_copy(record + 8u, source, bytes);
    const auto next = *reinterpret_cast<volatile std::uint32_t*>(game_server_view_sequence_00f99a6c) + 1u;
    field<std::uint32_t>(record, 4) = bytes;
    field<std::uint32_t>(record, 0x108) = next;
    *reinterpret_cast<volatile std::uint32_t*>(game_server_view_sequence_00f99a6c) = next;
    return 1;
}

// Main 00625F30, 63 bytes. The original copy has no size check.
void __cdecl copy_server_view_received_00625f30(std::int32_t index, std::uint32_t bytes, const void* input) {
    const auto record = record_address(static_cast<std::uint32_t>(index));
    forward_copy(record + 0x114u, reinterpret_cast<std::uintptr_t>(input), bytes);
    field<std::uint32_t>(record, 0x110) = bytes;
}

// Main 00625F70, 118 bytes. Each output can change a later public argument.
std::uint8_t __cdecl read_server_view_transfer_00625f70(void**, std::int32_t*, std::uint8_t*, std::int32_t) {
    auto* homes = reinterpret_cast<volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const auto record = record_address(static_cast<std::uint32_t>(homes[3]));
    if (field<std::uint32_t>(record, 0x108) != 0) return 0;
    const auto ready = field<std::uint32_t>(record, 0x214);
    if (ready == 0) return 0;
    auto* data = reinterpret_cast<volatile std::uintptr_t*>(homes[0]);
    const bool error = ready == 2;
    *data = record + 0x21cu;
    auto* count = reinterpret_cast<volatile std::int32_t*>(homes[1]);
    const auto bytes = field<std::int32_t>(record, 0x218);
    *count = bytes;
    auto* failure = reinterpret_cast<volatile std::uint8_t*>(homes[2]);
    *failure = static_cast<std::uint8_t>(error);
    if (error || bytes == 0) {
        field<std::uint32_t>(record, 0x214) = 0;
        const auto descriptor = field<std::uintptr_t>(record, 0);
        field<std::uint32_t>(descriptor, 0x2180) = 0;
    }
    return 1;
}

// Main 00625FF0, 56 bytes. Capture the descriptor before both record stores.
bool __cdecl finish_server_view_transfer_00625ff0(std::int32_t index) {
    const auto record = record_address(static_cast<std::uint32_t>(index));
    const auto descriptor = field<std::uintptr_t>(record, 0);
    field<std::uint32_t>(record, 0x214) = 0;
    field<std::uint32_t>(record, 0x218) = 0;
    return field<std::uint32_t>(descriptor, 0x2180) == 0;
}
}
