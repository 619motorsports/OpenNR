#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "socket_handshake.h"
#include "crc32.h"
#include "context_protocol.h"
#include "internet_client_fields.h"
#include "core/series_profiles.h"
#include "core/series_selection.h"
#include <intrin.h>

// === src/network/socket_handshake_receive.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered function requires MSVC x86.
#endif

namespace nr2003::network {
using nr2003::core::format_006c4f81;
using nr2003::core::compare_strings_006c6530;

#pragma runtime_checks("", off)
// Main 005C63A0..005C6B1C. The CRC word also supplies the digit accumulator's upper bits.
__declspec(noinline) void __cdecl socket_receive_phase_005c63a0(SocketObject*) {
    using Word = std::uint32_t;
    struct Workspace {
        Word length;
        int address_length;
        std::uint8_t text[32];
        sockaddr source;
        u_long available;
        char packet[0x308];
    } local;
    NR_ASSERT_LAYOUT_32((sizeof(Workspace) == 0x344), "");
    NR_ASSERT_LAYOUT_32((offsetof(Workspace, source) == 0x28), "");
    NR_ASSERT_LAYOUT_32((offsetof(Workspace, packet) == 0x3C), "");
    auto* const home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word object = *home;
    const Word phase = static_cast<Word>(socket_phase_005c6ba0(reinterpret_cast<SocketObject*>(object)));
    const Word config = nr::platform::ptr_to_u32(packet_config_0075316c);
    if (phase == 2u) {
        const Word initial_data = client_field<Word>(reinterpret_cast<void*>(object), 8);
        const auto mode = client_field<std::uint8_t>(reinterpret_cast<void*>(initial_data), 0xF5);
        if (mode != 0) {
            if (!receive_packet_005c5930(reinterpret_cast<SocketObject*>(object), &local.length)) return;
            const Word data = client_field<Word>(reinterpret_cast<void*>(object), 8);
            if (compare_packet_text_006d8090(reinterpret_cast<const std::uint8_t*>(data + 0x127u), client_identity_007530f8, 25) != 0) return;
            set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 2);
            if (reinterpret_cast<const volatile std::uint8_t&>(connection_log_flag_00f45ed9) != 0)
                report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x409, nullptr);
            return;
        }
        if (!receive_packet_005c5930(reinterpret_cast<SocketObject*>(object), &local.length)) return;
        const Word data = client_field<Word>(reinterpret_cast<void*>(object), 8);
        Word remaining = reinterpret_cast<const volatile Word&>(local.length);
        Word cursor = data + 0x127u;
        Word consumed = 0;
        if (static_cast<std::int32_t>(remaining) > 0) {
            do {
                const auto byte = client_field<std::uint8_t>(reinterpret_cast<void*>(cursor), 0);
                if (byte == 0 || byte == ':') break;
                ++cursor;
                ++consumed;
            } while (static_cast<std::int32_t>(consumed) < static_cast<std::int32_t>(remaining));
            if (static_cast<std::int32_t>(consumed) > 0 &&
                static_cast<std::int32_t>(consumed) < static_cast<std::int32_t>(remaining) &&
                client_field<std::uint8_t>(reinterpret_cast<void*>(cursor), 0) == ':') {
                ++cursor;
                ++consumed;
            }
        }
        remaining -= consumed;
        if (remaining >= 25u && compare_packet_text_006d8090(
                reinterpret_cast<const std::uint8_t*>(cursor), server_identity_007530dc, 25) == 0) return;
        set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 2);
        report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x409, nullptr);
        set_socket_phase_005c6b90(reinterpret_cast<SocketObject*>(object), 1);
        return;
    }
    if (phase == 1u) {
        const Word data = client_field<Word>(reinterpret_cast<void*>(object), 8);
        const SOCKET socket = client_field<Word>(reinterpret_cast<void*>(data), 8);
        if (ioctl_native_socket_006c377c(socket, 0x4004667F, &local.available) == -1) {
            set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 4);
            const Word current_data = client_field<Word>(reinterpret_cast<void*>(object), 8);
            if (client_field<std::uint8_t>(reinterpret_cast<void*>(current_data), 0xF5) != 0 &&
                reinterpret_cast<const volatile std::uint8_t&>(connection_log_flag_00f45ed9) == 0) return;
            const int error = get_native_socket_error_006c3794();
            format_006c4f81(reinterpret_cast<char*>(local.text), poll_error_format_007537c0, error);
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40E, reinterpret_cast<char*>(local.text));
            return;
        }
        if (reinterpret_cast<const volatile Word&>(local.available) == 0) return;
        const Word capacity = client_field<Word>(reinterpret_cast<void*>(config), 4);
        local.address_length = 16;
        const SOCKET current_socket = client_field<Word>(reinterpret_cast<void*>(data), 8);
        local.length = static_cast<Word>(receive_native_datagram_006c37b2(current_socket, local.packet,
            static_cast<int>(capacity), 0, &local.source, &local.address_length));
        if (reinterpret_cast<const volatile Word&>(local.length) == 0xFFFFFFFFu) {
            set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 4);
            const int error = get_native_socket_error_006c3794();
            if (error == 0x2738) {
                report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x3F7, nullptr);
                return;
            }
            const Word current_data = client_field<Word>(reinterpret_cast<void*>(object), 8);
            if (client_field<std::uint8_t>(reinterpret_cast<void*>(current_data), 0xF5) != 0 &&
                reinterpret_cast<const volatile std::uint8_t&>(connection_log_flag_00f45ed9) == 0) return;
            format_006c4f81(reinterpret_cast<char*>(local.text), bind_error_format_007537bc, error);
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40E, reinterpret_cast<char*>(local.text));
            return;
        }
        const Word crc = accept_packet_crc_005c5a00(reinterpret_cast<const std::uint8_t*>(local.packet), &local.length);
        const auto mode = client_field<std::uint8_t>(reinterpret_cast<void*>(data), 0xF5);
        if ((crc & 0xFFu) == 0) {
            if (mode == 0 || reinterpret_cast<const volatile std::uint8_t&>(connection_log_flag_00f45ed9) != 0)
                report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x3FA, nullptr);
            return;
        }
        if (mode != 0) {
            const Word first = client_field<Word>(&local.source, 0);
            client_field<Word>(reinterpret_cast<void*>(data), 0xD8) = first;
            const Word second = client_field<Word>(&local.source, 4);
            client_field<Word>(reinterpret_cast<void*>(data), 0xDC) = second;
            const Word third = client_field<Word>(&local.source, 8);
            client_field<Word>(reinterpret_cast<void*>(data), 0xE0) = third;
            const Word fourth = client_field<Word>(&local.source, 12);
            client_field<Word>(reinterpret_cast<void*>(data), 0xE4) = fourth;
            set_native_socket_error_006c37ac(0);
            const SOCKET connected_socket = client_field<Word>(reinterpret_cast<void*>(data), 8);
            if (connect_native_socket_006c37d0(connected_socket, reinterpret_cast<const sockaddr*>(data + 0xD8u), 16) == -1 &&
                get_native_socket_error_006c3794() != 0x2733) {
                if (reinterpret_cast<const volatile std::uint8_t&>(connection_log_flag_00f45ed9) == 0) return;
                const int error = get_native_socket_error_006c3794();
                format_006c4f81(reinterpret_cast<char*>(local.text), connect_error_format_007537ac, error);
                report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40E, reinterpret_cast<char*>(local.text));
                return;
            }
            decode_socket_address_005c84b0(local.text, reinterpret_cast<const sockaddr*>(data + 0xD8u));
            format_socket_address_005c8410(reinterpret_cast<char*>(data + 0xF7u), local.text);
            set_socket_phase_005c6b90(reinterpret_cast<SocketObject*>(object), 2);
            return;
        }
        Word accumulator = 0;
        Word cursor = nr::platform::ptr_to_u32(local.packet);
        Word consumed = 0;
        const Word high = crc & 0xFFFF0000u;
        for (;;) {
            const auto byte = client_field<std::uint8_t>(reinterpret_cast<void*>(cursor), 0);
            if (byte == 0 || byte == ':') break;
            if (byte >= '0' && byte <= '9') accumulator = accumulator * 10u + (high | byte) - '0';
            ++cursor;
            ++consumed;
        }
        if (static_cast<std::int32_t>(consumed) > 0 &&
            static_cast<std::int32_t>(consumed) < static_cast<std::int32_t>(reinterpret_cast<const volatile Word&>(local.length)) &&
            client_field<std::uint8_t>(reinterpret_cast<void*>(cursor), 0) == ':') ++cursor;
        if (compare_strings_006c6530(reinterpret_cast<const char*>(cursor), full_reply_007537b0) == 0) {
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x463, nullptr);
            set_socket_error_005c3170(reinterpret_cast<SocketObject*>(object), 0x463);
            set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 4);
            return;
        }
        const auto native_short = reinterpret_cast<u_short (WSAAPI*)(Word)>(&network_native_short_006c37ca);
        const Word family = client_field<std::uint16_t>(&local.source, 0);
        if (family == 2u) client_field<std::uint16_t>(&local.source, 2) = native_short(accumulator);
        else if (family == 6u) client_field<std::uint16_t>(&local.source, 12) = native_short(accumulator);
        const Word bytes = reinterpret_cast<const volatile Word&>(local.address_length);
        Word source = nr::platform::ptr_to_u32(&local.source);
        Word output = data + 0xD8u;
        for (Word words = bytes >> 2; words != 0; --words) {
            const Word value = client_field<Word>(reinterpret_cast<void*>(source), 0);
            client_field<Word>(reinterpret_cast<void*>(output), 0) = value;
            source += 4u;
            output += 4u;
        }
        for (Word tail = bytes & 3u; tail != 0; --tail) {
            const auto value = client_field<std::uint8_t>(reinterpret_cast<void*>(source), 0);
            client_field<std::uint8_t>(reinterpret_cast<void*>(output), 0) = value;
            ++source;
            ++output;
        }
        set_native_socket_error_006c37ac(0);
        const SOCKET connected_socket = client_field<Word>(reinterpret_cast<void*>(data), 8);
        if (connect_native_socket_006c37d0(connected_socket, reinterpret_cast<const sockaddr*>(data + 0xD8u), 16) == -1 &&
            get_native_socket_error_006c3794() != 0x2733) {
            const int error = get_native_socket_error_006c3794();
            format_006c4f81(reinterpret_cast<char*>(local.text), reply_error_format_007537b8, error);
            const Word current_object = *home;
            report_socket_005c2ff0(reinterpret_cast<SocketObject*>(current_object), 0x40E, reinterpret_cast<char*>(local.text));
            set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(current_object), 4);
            return;
        }
        const Word current_object = *home;
        set_socket_phase_005c6b90(reinterpret_cast<SocketObject*>(current_object), 2);
        const Word current_data = client_field<Word>(reinterpret_cast<void*>(current_object), 8);
        client_field<Word>(reinterpret_cast<void*>(current_data), 0xEC) = 0;
        return;
    }
    if (phase != 0u) return;
    const Word initial_data = client_field<Word>(reinterpret_cast<void*>(object), 8);
    if (client_field<std::uint8_t>(reinterpret_cast<void*>(initial_data), 0xF5) == 0 ||
        !socket_list_open_005c6ec0() || !poll_socket_handshake_005c6f30() ||
        advance_socket_handshake_005c70b0(reinterpret_cast<SocketObject*>(object)) == 0) return;
    const Word data = client_field<Word>(reinterpret_cast<void*>(object), 8);
    client_field<Word>(local.text, 0) = 0;
    const Word family = client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xB8);
    client_field<Word>(local.text, 4) = 0;
    client_field<Word>(local.text, 8) = 0;
    client_field<std::uint16_t>(local.text, 12) = 0;
    if (family == 2u) {
        const Word address = client_field<Word>(reinterpret_cast<void*>(data), 0xBC);
        client_field<Word>(local.text, 0) = 0;
        client_field<Word>(local.text, 4) = host_native_long_006c37c4(address);
    } else if (family == 6u) {
        const Word network = client_field<Word>(reinterpret_cast<void*>(data), 0xBA);
        client_field<Word>(local.text, 4) = network;
        client_field<Word>(local.text, 0) = 1;
        const Word node = client_field<Word>(reinterpret_cast<void*>(data), 0xBE);
        client_field<Word>(local.text, 8) = node;
        const auto tail = client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xC2);
        client_field<std::uint16_t>(local.text, 12) = tail;
    }
    if (!find_socket_adapter_005c5130(reinterpret_cast<std::int32_t*>(&local.length), local.text)) {
        set_socket_error_005c3170(reinterpret_cast<SocketObject*>(object), 0x40D);
        set_socket_state_005c6b70(reinterpret_cast<SocketObject*>(object), 4);
        report_socket_005c2ff0(reinterpret_cast<SocketObject*>(object), 0x40D, nullptr);
        return;
    }
    const Word type = client_field<Word>(local.text, 0);
    bool high_config = true;
    if (type == 0u) {
        const Word index = reinterpret_cast<const volatile Word&>(local.length);
        const Word address = nr::platform::ptr_to_u32(ipv4_records_00f48490) + index * 281u + 4u;
        high_config = client_field<Word>(reinterpret_cast<void*>(address), 0) != 0;
    } else if (type == 1u) {
        const Word index = reinterpret_cast<const volatile Word&>(local.length);
        const Word address = nr::platform::ptr_to_u32(ipx_records_00f48b98) + index * 299u + 10u;
        high_config = client_field<Word>(reinterpret_cast<void*>(address), 0) != 0;
    }
    const Word config_offset = high_config ? 16u : 0u;
    if (!high_config) set_packet_count_005c3670(reinterpret_cast<std::uint8_t*>(data + 0xA4u), 17);
    const Word mode = client_field<std::uint8_t>(reinterpret_cast<void*>(config), config_offset);
    const Word first = client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA4);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA4) = static_cast<std::uint16_t>((first & ~0xF00u) | ((mode << 8) & 0xF00u));
    const Word second = client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA6);
    const Word limit = client_field<Word>(reinterpret_cast<void*>(config), config_offset + 8u);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA6) = static_cast<std::uint16_t>(((second & 0xF2F0u) ^ (mode & 15u)) | 0x200u);
    const Word count = client_field<Word>(reinterpret_cast<void*>(config), config_offset + 4u);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA8) = static_cast<std::uint16_t>(count);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xAC) = static_cast<std::uint16_t>(count);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xB0) = 0x304;
    const Word current_first = client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA4);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA4) = static_cast<std::uint16_t>((current_first & 0xFFFu) | (limit << 12));
    const Word current_second = client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA6);
    if (!high_config) object = *home;
    const Word next_second = (current_second & 0xF0Fu) ^ ((limit & 15u) << 4);
    const Word last = client_field<Word>(reinterpret_cast<void*>(config), config_offset + 12u);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xA6) = static_cast<std::uint16_t>(next_second | 0x2000u);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xAA) = static_cast<std::uint16_t>(last);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xAE) = static_cast<std::uint16_t>(last);
    client_field<std::uint16_t>(reinterpret_cast<void*>(data), 0xB2) = 0x304;
    set_socket_phase_005c6b90(reinterpret_cast<SocketObject*>(object), 1);
}
#pragma runtime_checks("", restore)
}
#pragma runtime_checks("", restore)

// === src/network/socket_handshake_data.cpp ===
namespace nr2003::network {

char connect_error_format_007537ac[3] = "%d";
char full_reply_007537b0[5] = "FULL";
char reply_error_format_007537b8[3] = "%d";
char bind_error_format_007537bc[3] = "%d";
char poll_error_format_007537c0[3] = "%d";

}
