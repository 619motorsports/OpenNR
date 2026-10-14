#include "socket_address.h"
#include "crt_thread.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_socket_address_dependencies() {
    unsigned char saved_fpu[108];
    __asm { lea eax, saved_fpu
        fnsave [eax] }
    const DWORD saved_error = GetLastError();
    assert(core::crt_heap_handle_00faeb68 != nullptr);
    assert(core::crt_tls_index_0075d74c != TLS_OUT_OF_INDEXES);
    assert(TlsGetValue(core::crt_tls_index_0075d74c) != nullptr);
    auto* thread = core::get_thread_data_006cfaf9();
    const auto saved_errno = thread->errno_value;
    const auto saved_dos_errno = thread->dos_errno;
    NetworkIpv4Record saved_ipv4[6];
    NetworkIpxRecord saved_ipx[2];
    std::memcpy(saved_ipv4, ipv4_records_00f48490, sizeof(saved_ipv4));
    std::memcpy(saved_ipx, ipx_records_00f48b98, sizeof(saved_ipx));
    const auto saved_ipv4_count = ipv4_count_00f542d0;
    const auto saved_ipx_count = ipx_count_00f542d8;
    const auto saved_source = socket_received_address_00f48b80;
    const auto store_word = [](std::uint8_t* bytes, unsigned offset, std::uint16_t value) {
        std::memcpy(bytes + offset, &value, 2);
    };
    const auto store_value = [](std::uint8_t* bytes, unsigned offset, std::uint32_t value) {
        std::memcpy(bytes + offset, &value, 4);
    };
    std::uint8_t guarded[20];
    std::uint8_t expected[20];
    auto* decoded = guarded + 2;
    auto* source = reinterpret_cast<std::uint8_t*>(&socket_received_address_00f48b80);
    std::memset(guarded, 0xA5, sizeof(guarded));
    std::memcpy(expected, guarded, sizeof(expected));
    decode_socket_address_005c84b0(decoded, nullptr);
    assert(std::memcmp(guarded, expected, sizeof(expected)) == 0);
    socket_received_address_00f48b80.sa_family = AF_UNSPEC;
    decode_socket_address_005c84b0(decoded, &socket_received_address_00f48b80);
    assert(std::memcmp(guarded, expected, sizeof(expected)) == 0);
    const std::uint16_t ports[] = {0, 1, 0x7FFE, 0xFFFF};
    for (const auto port : ports) {
        std::memset(guarded, 0xA5, sizeof(guarded));
        std::memcpy(expected, guarded, sizeof(expected));
        socket_received_address_00f48b80.sa_family = AF_INET;
        source[2] = static_cast<std::uint8_t>(port >> 8);
        source[3] = static_cast<std::uint8_t>(port);
        source[4] = 192; source[5] = 0; source[6] = 2; source[7] = 255;
        store_value(expected + 2, 0, 0);
        store_value(expected + 2, 4, 0xC00002FF);
        store_word(expected + 2, 14, port);
        decode_socket_address_005c84b0(decoded, &socket_received_address_00f48b80);
        assert(std::memcmp(guarded, expected, sizeof(expected)) == 0);
        std::memset(guarded, 0xA5, sizeof(guarded));
        std::memcpy(expected, guarded, sizeof(expected));
        socket_received_address_00f48b80.sa_family = AF_IPX;
        for (unsigned byte = 0; byte < 10; ++byte) source[2 + byte] = static_cast<std::uint8_t>(0x50 + byte);
        source[12] = static_cast<std::uint8_t>(port >> 8);
        source[13] = static_cast<std::uint8_t>(port);
        store_value(expected + 2, 0, 1);
        std::memcpy(expected + 6, source + 2, 10);
        store_word(expected + 2, 14, port);
        decode_socket_address_005c84b0(decoded, &socket_received_address_00f48b80);
        assert(std::memcmp(guarded, expected, sizeof(expected)) == 0);
    }
    char formatted[64];
    const auto check_format = [&](const std::uint8_t* address, const char* result) {
        std::memset(formatted, '#', sizeof(formatted));
        format_socket_address_005c8410(formatted + 1, address);
        const auto length = std::strlen(result);
        assert(std::strcmp(formatted + 1, result) == 0);
        assert(formatted[0] == '#');
        for (std::size_t index = length + 2; index < sizeof(formatted); ++index)
            assert(formatted[index] == '#');
    };
    check_format(nullptr, "");
    store_value(decoded, 0, 2);
    check_format(decoded, "");
    const char* ipv4_text[] = {"192.0.2.255:0", "192.0.2.255:1", "192.0.2.255:32766", "192.0.2.255:65535"};
    const char* ipx_text[] = {"12345678-9ABCDEF00001:0", "12345678-9ABCDEF00001:1",
                             "12345678-9ABCDEF00001:32766", "12345678-9ABCDEF00001:65535"};
    const std::uint8_t ipx_address[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0, 0, 1};
    for (unsigned index = 0; index < 4; ++index) {
        store_value(decoded, 0, 0);
        store_value(decoded, 4, 0xC00002FF);
        store_word(decoded, 14, ports[index]);
        check_format(decoded, ipv4_text[index]);
        store_value(decoded, 0, 1);
        std::memcpy(decoded + 4, ipx_address, sizeof(ipx_address));
        check_format(decoded, ipx_text[index]);
    }
    store_value(decoded, 0, 0);
    store_value(decoded, 4, 0xFFFFFFFF);
    check_format(decoded, "255.255.255.255:65535");
    store_value(decoded, 4, 0);
    store_word(decoded, 14, 0);
    check_format(decoded, "0.0.0.0:0");
    for (unsigned index = 0; index < 6; ++index) ipv4_records_00f48490[index].address = 0xC0000201 + index;
    ipv4_count_00f542d0 = 6;
    store_value(decoded, 0, 0);
    for (int index = 0; index < 6; ++index) {
        store_value(decoded, 4, ipv4_records_00f48490[index].address);
        std::int32_t found = -1;
        assert(find_socket_adapter_005c5130(&found, decoded) && found == index);
    }
    ipv4_records_00f48490[5].address = ipv4_records_00f48490[0].address;
    store_value(decoded, 4, ipv4_records_00f48490[0].address);
    std::int32_t found = -1;
    assert(find_socket_adapter_005c5130(&found, decoded) && found == 0);
    store_value(decoded, 4, 0xC00002FF);
    found = -1;
    assert(!find_socket_adapter_005c5130(&found, decoded) && found == 0);
    ipv4_count_00f542d0 = 0;
    found = -1;
    assert(!find_socket_adapter_005c5130(&found, decoded) && found == 0);
    ipx_count_00f542d8 = 2;
    for (unsigned index = 0; index < 2; ++index) {
        for (unsigned byte = 0; byte < 10; ++byte)
            ipx_records_00f48b98[index].address[byte] = static_cast<std::uint8_t>(0x10 + index * 0x20 + byte);
    }
    store_value(decoded, 0, 1);
    for (int index = 0; index < 2; ++index) {
        std::memcpy(decoded + 4, ipx_records_00f48b98[index].address, 10);
        found = -1;
        assert(find_socket_adapter_005c5130(&found, decoded) && found == index);
    }
    decoded[13] ^= 1;
    found = -1;
    assert(!find_socket_adapter_005c5130(&found, decoded) && found == 0);
    std::memcpy(ipx_records_00f48b98[1].address, ipx_records_00f48b98[0].address, 10);
    std::memcpy(decoded + 4, ipx_records_00f48b98[0].address, 10);
    found = -1;
    assert(find_socket_adapter_005c5130(&found, decoded) && found == 0);
    ipx_count_00f542d8 = 0;
    found = -1;
    assert(!find_socket_adapter_005c5130(&found, decoded) && found == 0);
    store_value(decoded, 0, 2);
    found = -1;
    assert(!find_socket_adapter_005c5130(&found, decoded) && found == 0);
    std::memcpy(ipv4_records_00f48490, saved_ipv4, sizeof(saved_ipv4));
    std::memcpy(ipx_records_00f48b98, saved_ipx, sizeof(saved_ipx));
    ipv4_count_00f542d0 = saved_ipv4_count;
    ipx_count_00f542d8 = saved_ipx_count;
    socket_received_address_00f48b80 = saved_source;
    thread->errno_value = saved_errno;
    thread->dos_errno = saved_dos_errno;
    SetLastError(saved_error);
    __asm { lea eax, saved_fpu
        frstor [eax] }
}

}
