#include "discovery_api.h"
#include "discovery_ticks.h"
#include "rts_ring.h"
#include <intrin.h>

namespace nr2003::network {

// NR2003.exe 005CD240..005CD281, 66 bytes. Normal cdecl entry has DF clear.
__declspec(noinline) std::uint32_t __cdecl set_discovery_payload_005cd240(const void*, std::uint32_t) {
    const auto* home = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto bytes = home[1];
    if (bytes >= 0xFF) return 0;
    if (bytes != 0) {
        const auto source = home[0];
        const auto destination = reinterpret_cast<std::uintptr_t>(discovery_payload_00f5a408) + 1u;
        std::uint32_t offset = 0;
        for (; offset != (bytes & ~3u); offset += 4u) {
            *reinterpret_cast<volatile std::uint32_t*>(destination + offset) =
                *reinterpret_cast<const volatile std::uint32_t*>(source + offset);
        }
        for (; offset != bytes; ++offset) {
            *reinterpret_cast<volatile std::uint8_t*>(destination + offset) =
                *reinterpret_cast<const volatile std::uint8_t*>(source + offset);
        }
    }
    *static_cast<volatile std::uint8_t*>(discovery_payload_00f5a408) = 0x73;
    discovery_payload_size_00f5a380 = static_cast<std::int32_t>(bytes + 1u);
    return 1;
}

// NR2003.exe 005CD2C0..005CD33E, 127 bytes.
__declspec(noinline) std::uint32_t __cdecl queue_discovery_request_005cd2c0(
    const void* volatile input_first, const void* volatile input_second, std::uint32_t port) {
    volatile std::uint32_t scratch[9];
    if (::ringbufAvail(discovery_request_queue_00f5a3f4) <= 0)
        return 0;
    const auto* first = static_cast<const volatile std::uint32_t*>(input_first);
    scratch[0] = first[0];
    scratch[1] = first[1];
    scratch[2] = first[2];
    const auto last_first = first[3];
    const auto* second = static_cast<const volatile std::uint32_t*>(input_second);
    scratch[3] = last_first;
    scratch[4] = second[0];
    scratch[5] = second[1];
    scratch[6] = second[2];
    const auto last_second = second[3];
    const auto current_port = *reinterpret_cast<volatile std::uint16_t*>(&port);
    scratch[7] = last_second;
    *reinterpret_cast<volatile std::uint16_t*>(&scratch[8]) = current_port;
    ::ringbufWrite(discovery_request_queue_00f5a3f4, 1, const_cast<const std::uint32_t*>(scratch));
    return 1;
}

// NR2003.exe 005CD370..005CD3EA, 123 bytes. Only AL is a result.
__declspec(noinline) std::uint8_t __cdecl read_discovery_response_005cd370(
    void* volatile input_buffer, std::int32_t* volatile input_length,
    void* volatile input_first, void* volatile input_second, std::int32_t maximum) {
    if (::ringbufUsed(discovery_server_queue_00f5a508) <= 0x24)
        return 0;
    ::ringbufRead(input_first, 16, discovery_server_queue_00f5a508);
    ::ringbufRead(input_second, 16, discovery_server_queue_00f5a508);
    std::int32_t* volatile captured_length = input_length;
    ::ringbufRead(captured_length, 4, discovery_server_queue_00f5a508);
    const auto bytes = *reinterpret_cast<volatile std::int32_t*>(captured_length);
    const auto current_maximum = *reinterpret_cast<volatile std::int32_t*>(&maximum);
    if (bytes <= current_maximum) {
        ::ringbufRead(input_buffer, bytes, discovery_server_queue_00f5a508);
        return 1;
    }
    ::ringbufAdvanceTail(discovery_server_queue_00f5a508, bytes);
    return 0;
}

}
