#include "../platform/msvc_alias.h"
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "address_enumeration.h"
#include "server_context_protocol.h"
#include "socket_packets.h"
#include "rts_ring.h"
#include "core/x87_integer.h"
#include "runtime/winsock_legacy.h"

#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t socket_contexts_00f0c708[44][0x128d];
extern float discovery_send_frequency_00752bc4;

void* __cdecl primary_context_005c2860();
std::int32_t __cdecl context_state_005c2850(const void* context);
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl background_count_005f77c0();
std::int32_t __cdecl task_get_rate_005f7760();
std::uint16_t __cdecl socket_port_005c7b00();
std::int32_t __cdecl parse_ipv4_005c7b60(std::uint32_t*, const char*, std::uint16_t*);

// Effective send interval, distinct from the profile input at 00752BC4.
// The stock discovery configuration routine at 005CC530 updates this word.
volatile float discovery_interval_00752bbc = 4.0f;
volatile float discovery_request_interval_00752bc0 = 10.0f;

struct DiscoverySocket {
    SOCKET handle;
    sockaddr address;
};
NR_ASSERT_LAYOUT_32((sizeof(sockaddr) == 16 && sizeof(DiscoverySocket) == 20), "");
NR_ASSERT_LAYOUT_32((offsetof(DiscoverySocket, address) == 4), "");

namespace {

constexpr std::uint8_t* image_bytes(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

template<class T>
volatile T& image_value(std::uint32_t address) {
    return *reinterpret_cast<volatile T*>(image_bytes(address));
}

template<class T>
T read_packed(const std::uint8_t* bytes, std::size_t offset) {
    T value;
    std::memcpy(&value, bytes + offset, sizeof value);
    return value;
}

template<class T>
void write_packed(std::uint8_t* bytes, std::size_t offset, T value) {
    std::memcpy(bytes + offset, &value, sizeof value);
}

using network::SocketObject;
NR_ASSERT_LAYOUT_32((offsetof(SocketObject, dispatch) == 4), "");

template<bool First>
void tick_context(std::uint8_t* context) {
    auto* const socket = read_packed<SocketObject*>(context, 9);
    if constexpr (First) socket->dispatch->first_tick(socket);
    else socket->dispatch->second_tick(socket);

    // The socket tick can change the state; the switch uses the new value.
    switch (context_state_005c2850(context)) {
    case 1: (First ? context_first_state1_005cd1c0 : context_second_state1_005cd420)(context); break;
    case 2: (First ? context_first_state2_005cd5d0 : context_second_state2_005cd6f0)(context); break;
    case 3: (First ? context_first_state3_005cdd20 : context_second_state3_005cdec0)(context); break;
    case 4: context_state4_005cdf10(context); break;
    }
}

constexpr auto* discovery_replies_00f592d0 = image_bytes(0x00f592d0);
constexpr auto* discovery_request_queue_00f59464 = image_bytes(0x00f59464);
constexpr auto* discovery_server_queue_00f59578 = image_bytes(0x00f59578);
constexpr auto* discovery_ping_queue_00f59a54 = image_bytes(0x00f59a54);
constexpr auto* discovery_received_00f5aab0 = image_bytes(0x00f5aab0);

DiscoverySocket& discovery_socket(std::int32_t index) {
    return *reinterpret_cast<DiscoverySocket*>(image_bytes(0x00f595b8) + index * sizeof(DiscoverySocket));
}

const char* discovery_payload() {
    return reinterpret_cast<const char*>(image_bytes(0x00f59478));
}

std::uint16_t discovery_port_005c6630() {
    return static_cast<std::uint16_t>(socket_port_005c7b00() + 1u);
}

bool ipv4_available_005c7840() {
    return image_value<std::uint8_t>(0x00f5333c) != 0 &&
           image_value<std::uint8_t>(0x00f5333d) != 0 &&
           image_value<std::int32_t>(0x00f53340) > 0;
}

bool ipx_available_005c7980() {
    return image_value<std::uint8_t>(0x00f5333c) != 0 &&
           image_value<std::uint8_t>(0x00f53344) != 0 &&
           image_value<std::int32_t>(0x00f53348) > 0;
}

bool resolve_discovery_host_005c7c30(const char* text, volatile std::uint32_t& output) {
    const auto* host = ::gethostbyname(text);
    if (host && host->h_addr_list && *host->h_addr_list) {
        const auto* bytes = reinterpret_cast<const std::uint8_t*>(*host->h_addr_list);
        output = ntohl(read_packed<std::uint32_t>(bytes, 0));
        return true;
    }
    output = 0;
    return false;
}

using IntervalBits [[gnu::may_alias]] = std::uint32_t;

volatile IntervalBits& interval_bits(volatile float& value) {
    return reinterpret_cast<volatile IntervalBits&>(value);
}

void write_ipv4_address(sockaddr& address, std::uint16_t port, std::uint32_t ip) {
    address = {};
    address.sa_family = AF_INET;
    auto* bytes = reinterpret_cast<std::uint8_t*>(&address);
    write_packed(bytes, 2, htons(port));
    write_packed(bytes, 4, htonl(ip));
}

std::int32_t discovery_broadcast_delay(std::int32_t rate) {
    const auto interval = static_cast<long double>(discovery_interval_00752bbc);
    const auto delay = core::binding_truncate_integer(static_cast<long double>(rate) * interval);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(delay));
}

float discovery_ping_seconds(std::int32_t elapsed, std::int32_t rate) {
    return static_cast<float>(static_cast<long double>(elapsed) / static_cast<long double>(rate));
}

// 005C6730 writes only the address fields present for the family; the caller
// retains ownership of the untouched bytes in its ring record.
void __cdecl decode_discovery_address_005c6730(std::uint8_t* record, std::uint8_t* port, const sockaddr* source) {
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(source);
    if (source->sa_family == AF_INET) {
        write_packed(port, 0, ntohs(read_packed<std::uint16_t>(bytes, 2)));
        write_packed(record, 0, std::uint32_t{0});
        write_packed(record, 4, ntohl(read_packed<std::uint32_t>(bytes, 4)));
    } else if (source->sa_family == AF_IPX) {
        write_packed(port, 0, ntohs(read_packed<std::uint16_t>(bytes, 12)));
        write_packed(record, 0, std::uint32_t{1});
        std::memcpy(record + 4, bytes + 2, 10);
    }
}

// Each queued request carries a remote 16-byte address, a local address to
// match against the bound sockets, and the 16-bit tag echoed in the ping.
bool discovery_destination(const std::uint8_t* request, const sockaddr& bound, sockaddr& destination) {
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(&bound);
    const auto kind = read_packed<std::uint32_t>(request, 16);
    auto* output = reinterpret_cast<std::uint8_t*>(&destination);
    if (kind == 0 && bound.sa_family == AF_INET) {
        if (read_packed<std::uint32_t>(bytes, 4) != htonl(read_packed<std::uint32_t>(request, 20)) ||
            read_packed<std::uint16_t>(bytes, 2) != htons(read_packed<std::uint16_t>(request, 30))) return false;
        destination = {};
        destination.sa_family = AF_INET;
        write_packed(output, 4, htonl(read_packed<std::uint32_t>(request, 4)));
        write_packed(output, 2, htons(read_packed<std::uint16_t>(request, 14)));
        return true;
    }
    if (kind == 1 && bound.sa_family == AF_IPX) {
        if (std::memcmp(bytes + 2, request + 20, 10) != 0 ||
            read_packed<std::uint16_t>(bytes, 12) != htons(read_packed<std::uint16_t>(request, 30))) return false;
        destination = {};
        destination.sa_family = AF_IPX;
        std::memcpy(output + 2, request + 4, 10);
        write_packed(output, 12, htons(read_packed<std::uint16_t>(request, 14)));
        return true;
    }
    return false;
}

} // namespace

std::uint8_t __cdecl discovery_enabled_005cc2c0() {
    return image_value<std::uint8_t>(0x00f5abb1);
}

std::int32_t __cdecl discovery_socket_count_005cc2f0() {
    return image_value<std::int32_t>(0x00f5abb8);
}

void __cdecl configure_discovery_005cc530() {
    auto& port = image_value<std::uint16_t>(0x00f5ac50);
    port = discovery_port_005c6630();
    const auto override_port = image_value<std::int32_t>(0x00f5ac48);
    if (override_port > 0 && override_port <= 0xffff) port = static_cast<std::uint16_t>(override_port);

    const auto has_target = image_value<std::uint8_t>(0x00f5abc8) != 0;
    auto& target_ip = image_value<std::uint32_t>(0x00f5ac4c);
    target_ip = 0;
    if (has_target) {
        const auto* text = reinterpret_cast<const char*>(image_bytes(0x00f5abc8));
        if (parse_ipv4_005c7b60(const_cast<std::uint32_t*>(&target_ip), text, nullptr) ||
            resolve_discovery_host_005c7c30(text, target_ip)) {
            auto& address = *reinterpret_cast<sockaddr*>(image_bytes(0x00f593e0));
            write_ipv4_address(address, port, target_ip);
        }
    }

    auto& send_interval = static_cast<volatile float&>(discovery_send_frequency_00752bc4);
    const bool short_send = send_interval < 4.0f;
    interval_bits(discovery_interval_00752bbc) = interval_bits(send_interval);
    if (short_send) discovery_interval_00752bbc = 4.0f;

    auto& request_interval = image_value<float>(0x00f5abc0);
    const bool positive_request = request_interval > 0.0f;
    const auto request_bits = interval_bits(request_interval);
    image_value<std::uint8_t>(0x00f5abb0) = 1;
    interval_bits(discovery_request_interval_00752bc0) = request_bits;
    if (positive_request && request_interval < 10.0f) discovery_request_interval_00752bc0 = 10.0f;
}

std::int32_t __cdecl begin_discovery_005cc140() {
    if (image_value<std::uint8_t>(0x00f5abb0) == 0) configure_discovery_005cc530();
    if (image_value<std::uint8_t>(0x00f5abbd) != 0 &&
        image_value<std::uint8_t>(0x00f5abbe) != 0 &&
        image_value<std::uint32_t>(0x00f5ac4c) == 0) return 0;
    if (!ipv4_available_005c7840() && !ipx_available_005c7980()) return 0;

    auto& broadcast_ip = image_value<std::uint32_t>(0x00f5abb4);
    broadcast_ip = 0xffffffffu;
    auto* const broadcast_ipx = image_bytes(0x00f59784);
    network::parse_ipx_005c8160(broadcast_ipx, "00000000", "FFFFFFFFFFFF");

    auto* ipv4 = image_bytes(0x00f59454);
    std::memset(ipv4, 0, 16);
    write_packed(ipv4, 0, std::uint16_t{AF_INET});
    write_packed(ipv4, 2, htons(discovery_port_005c6630()));
    write_packed(ipv4, 4, htonl(broadcast_ip));

    auto* ipx = image_bytes(0x00f593d0);
    write_packed(ipx, 0, std::uint16_t{AF_IPX});
    write_packed(ipx, 12, htons(discovery_port_005c6630()));
    std::memcpy(ipx + 2, broadcast_ipx, 10);

    image_value<std::int32_t>(0x00f5abb8) = 0;
    image_value<std::int32_t>(0x00f59a68) = 0;
    ringbufInit(discovery_request_queue_00f59464, 32, 34, image_bytes(0x00f5a670));
    ringbufInit(discovery_ping_queue_00f59a54, 32, 22, image_bytes(0x00f59790));
    ringbufInit(discovery_server_queue_00f59578, 0xc00, 1, image_bytes(0x00f59a70));
    std::memset(image_bytes(0x00f59478), 0, 256);
    image_value<std::int32_t>(0x00f593f0) = 0;
    image_value<std::int32_t>(0x00f592cc) = 0;
    image_value<std::uint8_t>(0x00f5abb1) = 1;
    return 1;
}

void __cdecl close_discovery_sockets_005cc410() {
    for (auto count = discovery_socket_count_005cc2f0(); count > 0; --count) {
        auto& entry = discovery_socket(count - 1);
        if (entry.handle == INVALID_SOCKET) continue;
        closesocket(entry.handle);
        entry.handle = INVALID_SOCKET;
    }
    image_value<std::int32_t>(0x00f5abb8) = 0;
}

void __cdecl end_discovery_005cc2a0() {
    if (discovery_enabled_005cc2c0() != 0) {
        close_discovery_sockets_005cc410();
        image_value<std::uint8_t>(0x00f5abb1) = 0;
    }
}

std::int32_t __cdecl create_discovery_socket_005cc450(DiscoverySocket* entry) {
    const auto family = entry->address.sa_family;
    const auto handle = ::socket(family, SOCK_DGRAM, family == AF_INET ? IPPROTO_UDP : 1000);
    entry->handle = handle;
    if (handle == INVALID_SOCKET) return 0;
    const std::uint32_t route = 1;
    if ((family == AF_IPX || ::nr2003_setsockopt(handle, SOL_SOCKET, SO_DONTROUTE,
            reinterpret_cast<const char*>(&route), sizeof route) == 0) &&
        ::bind(handle, &entry->address, sizeof entry->address) == 0) {
        const auto bound_handle = entry->handle;
        u_long nonblocking = 1;
        if (ioctlsocket(bound_handle, FIONBIO, &nonblocking) == 0) {
            const std::uint32_t broadcast = 1;
            if (::nr2003_setsockopt(bound_handle, SOL_SOCKET, SO_BROADCAST,
                    reinterpret_cast<const char*>(&broadcast), sizeof broadcast) != SOCKET_ERROR) return 1;
        }
    }
    closesocket(entry->handle);
    entry->handle = INVALID_SOCKET;
    return 0;
}

std::int32_t __cdecl add_discovery_ipv4_005cc300(const std::uint32_t* ip) {
    if (!ipv4_available_005c7840()) return 0;
    auto& count = image_value<std::int32_t>(0x00f5abb8);
    const auto slot = count;
    if (slot >= 8) return 0;

    auto& entry = discovery_socket(slot);
    entry.handle = INVALID_SOCKET;
    write_ipv4_address(entry.address, discovery_port_005c6630(),
                       read_packed<std::uint32_t>(reinterpret_cast<const std::uint8_t*>(ip), 0));
    if (create_discovery_socket_005cc450(&entry) == 0) return 0;
    count = count + 1;
    return 1;
}

std::int32_t __cdecl add_discovery_ipx_005cc380(const std::uint8_t* ipx) {
    if (!ipx_available_005c7980()) return 0;
    auto& count = image_value<std::int32_t>(0x00f5abb8);
    const auto slot = count;
    if (slot >= 8) return 0;

    auto& entry = discovery_socket(slot);
    auto* const bytes = reinterpret_cast<std::uint8_t*>(&entry.address);
    entry.handle = INVALID_SOCKET;
    std::memset(bytes, 0, 14);
    write_packed(bytes, 0, std::uint16_t{AF_IPX});
    write_packed(bytes, 12, htons(discovery_port_005c6630()));
    std::memcpy(bytes + 2, ipx, 10);
    if (create_discovery_socket_005cc450(&entry) == 0) return 0;
    count = count + 1;
    return 1;
}

std::uint32_t __cdecl set_discovery_payload_005ccd50(const void* input, std::uint32_t size) {
    if (size >= 0xff) return 0;
    auto* const payload = image_bytes(0x00f59478);
    if (size != 0) std::memcpy(payload + 1, input, size);
    payload[0] = 's';
    image_value<std::int32_t>(0x00f593f0) = static_cast<std::int32_t>(size + 1);
    return 1;
}

std::uint32_t __cdecl discovery_ping_enabled_005ccdc0() {
    return image_value<std::uint8_t>(0x00f5abbe) == 0;
}

std::uint32_t __cdecl queue_discovery_request_005ccdd0(const void* remote, const void* local, std::uint32_t tag) {
    if (ringbufAvail(discovery_request_queue_00f59464) <= 0) return 0;
    std::uint8_t request[34];
    std::memcpy(request, remote, 16);
    std::memcpy(request + 16, local, 16);
    write_packed(request, 32, static_cast<std::uint16_t>(tag));
    ringbufWrite(discovery_request_queue_00f59464, 1, request);
    return 1;
}

std::uint8_t __cdecl read_discovery_ping_005cce50(void* output) {
    if (ringbufUsed(discovery_ping_queue_00f59a54) <= 0) return 0;
    ringbufRead(output, 1, discovery_ping_queue_00f59a54);
    return 1;
}

std::uint8_t __cdecl read_discovery_response_005cce80(
    void* output, std::int32_t* size, void* remote, void* local, std::int32_t maximum) {
    if (ringbufUsed(discovery_server_queue_00f59578) <= 36) return 0;
    ringbufRead(remote, 16, discovery_server_queue_00f59578);
    ringbufRead(local, 16, discovery_server_queue_00f59578);
    ringbufRead(size, 4, discovery_server_queue_00f59578);
    const auto count = read_packed<std::int32_t>(reinterpret_cast<const std::uint8_t*>(size), 0);
    if (count > maximum) {
        ringbufAdvanceTail(discovery_server_queue_00f59578, count);
        return 0;
    }
    ringbufRead(output, count, discovery_server_queue_00f59578);
    return 1;
}

std::uint32_t __cdecl count10_005ce6c0(std::uint32_t count) {
    return count & 0x3ff;
}

std::uint32_t __cdecl count16_005ce6f0(std::uint32_t count) {
    return count & 0xffff;
}

std::int32_t __cdecl difference10_005ce6a0(std::uint32_t current, std::uint32_t previous) {
    return static_cast<std::int32_t>((current - previous + 0x200u) & 0x3ff) - 0x200;
}

std::int32_t __cdecl difference16_005ce6d0(std::uint32_t current, std::uint32_t previous) {
    return static_cast<std::int32_t>((current - previous + 0x8000u) & 0xffff) - 0x8000;
}

std::int32_t __cdecl communication_query_005c2d30() {
    if (image_value<std::uint8_t>(0x00f44f48) == 0) return 0;
    const auto* context = static_cast<const std::uint8_t*>(primary_context_005c2860());
    if (!context || context_state_005c2850(context) != 2) return 0;

    const auto baseline = read_packed<std::uint32_t>(context, 0x1d);
    const auto elapsed = difference16_005ce6d0(count16_005ce6f0(interrupt_count_005f77e0()), baseline);
    const auto delay = static_cast<const volatile std::uint8_t*>(context)[0x22];
    const auto adjustment = read_packed<std::uint32_t>(context, 0x19);
    const auto target = count16_005ce6f0(static_cast<std::uint32_t>(elapsed) + delay + adjustment);
    const auto next_background = count10_005ce6c0(static_cast<std::uint32_t>(background_count_005f77c0()) + 1);
    return difference10_005ce6a0(next_background, target);
}

bool __cdecl next_state_context_005c28c0(std::uint8_t** context) {
    // F0D995 is row 1; F3E4B7 is the last eligible row (43), inclusive.
    const auto last = reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[43]);
    auto next = *context ? reinterpret_cast<std::uintptr_t>(*context) + sizeof socket_contexts_00f0c708[0]
                         : reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[1]);
    for (; next <= last; next += sizeof socket_contexts_00f0c708[0]) {
        *context = reinterpret_cast<std::uint8_t*>(next);
        if (read_packed<std::int32_t>(*context, 1) != 0) return true;
    }
    *context = nullptr;
    return false;
}

void __cdecl poll_first_tick_005cc650() {
    auto& reply_count = image_value<std::int32_t>(0x00f59a68);
    if (!discovery_enabled_005cc2c0() || discovery_socket_count_005cc2f0() <= 0) {
        if (discovery_enabled_005cc2c0()) {
            reply_count = 0;
            ringbufAdvanceTail(discovery_request_queue_00f59464, ringbufUsed(discovery_request_queue_00f59464));
        }
        return;
    }

    auto& payload_size = image_value<std::int32_t>(0x00f593f0);
    std::uint8_t message[7];
    auto* const wire = reinterpret_cast<char*>(message);
    std::uint32_t bytes_sent = 0;
    for (std::int32_t index = 0; index < reply_count; ++index) {
        auto* const reply = discovery_replies_00f592d0 + 27 * index;
        const auto* const destination = reinterpret_cast<const sockaddr*>(reply + 5);
        if (reply[0] == 'P') {
            const auto port = socket_port_005c7b00();
            write_packed(reply, 25, port);
            message[0] = 'p';
            std::memcpy(message + 1, reply + 21, 6);
            const auto slot = read_packed<std::int32_t>(reply, 1);
            if (sendto(discovery_socket(slot).handle, wire, sizeof message, 0, destination, sizeof *destination) != SOCKET_ERROR)
                bytes_sent += sizeof message;
        } else if (reply[0] == 'S' && payload_size > 1) {
            const auto slot = read_packed<std::int32_t>(reply, 1);
            if (sendto(discovery_socket(slot).handle, discovery_payload(), payload_size, 0, destination, sizeof *destination) != SOCKET_ERROR)
                bytes_sent += static_cast<std::uint32_t>(payload_size);
        }
    }
    reply_count = 0;
    if (static_cast<std::int32_t>(bytes_sent) > 256) return;

    auto& countdown = image_value<std::int32_t>(0x00f592cc);
    const auto remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(countdown) - 1);
    countdown = remaining;
    if (remaining <= 0 && payload_size > 1) {
        countdown = discovery_broadcast_delay(task_get_rate_005f7760());
        for (std::int32_t index = 0; index < discovery_socket_count_005cc2f0(); ++index) {
            const auto& socket = discovery_socket(index);
            if (image_value<std::uint32_t>(0x00f5ac4c) != 0 && socket.address.sa_family == AF_INET) {
                const auto* target = reinterpret_cast<const sockaddr*>(image_bytes(0x00f593e0));
                sendto(socket.handle, discovery_payload(), payload_size, 0, target, sizeof *target);
            }
            if (image_value<std::uint8_t>(0x00f5abbd) != 0) continue;
            const sockaddr* broadcast;
            if (socket.address.sa_family == AF_INET) broadcast = reinterpret_cast<const sockaddr*>(image_bytes(0x00f59454));
            else if (socket.address.sa_family == AF_IPX) broadcast = reinterpret_cast<const sockaddr*>(image_bytes(0x00f593d0));
            else continue;
            sendto(socket.handle, discovery_payload(), payload_size, 0, broadcast, sizeof *broadcast);
        }
        return;
    }

    std::uint8_t request[34];
    sockaddr destination;
    while (ringbufUsed(discovery_request_queue_00f59464) > 0) {
        ringbufRead(request, 1, discovery_request_queue_00f59464);
        std::int32_t index = 0;
        for (; index < discovery_socket_count_005cc2f0(); ++index) {
            if (discovery_destination(request, discovery_socket(index).address, destination)) break;
        }
        if (index < discovery_socket_count_005cc2f0()) {
            message[0] = 'P';
            write_packed(message, 1, static_cast<std::uint16_t>(count10_005ce6c0(interrupt_count_005f77e0())));
            write_packed(message, 3, read_packed<std::uint16_t>(request, 32));
            write_packed(message, 5, std::uint16_t{0});
            sendto(discovery_socket(index).handle, wire, sizeof message, 0, &destination, sizeof destination);
        }
    }
}

void __cdecl poll_second_tick_005cc9e0() {
    if (!discovery_enabled_005cc2c0() || discovery_socket_count_005cc2f0() <= 0) return;

    auto& reply_count = image_value<std::int32_t>(0x00f59a68);
    auto* const packet = discovery_received_00f5aab0;
    sockaddr source;
    std::uint8_t ping[22];
    std::uint8_t addresses[32];
    for (std::int32_t index = 0; index < discovery_socket_count_005cc2f0(); ++index) {
        const auto& socket = discovery_socket(index);
#ifdef _WIN32
        int source_size = sizeof source;
#else
        socklen_t source_size = sizeof source;
#endif
        u_long available;
        while (ioctlsocket(socket.handle, FIONREAD, &available) != SOCKET_ERROR && available != 0) {
            const int size = recvfrom(socket.handle, reinterpret_cast<char*>(packet), 256, 0, &source, &source_size);
            if (size <= 0) break;
            source_size = sizeof source;
            const auto tag = packet[0];
            switch (tag) {
            case 'P':
            case 'S': {
                const bool ping_request = tag == 'P';
                if (ping_request) {
                    if (image_value<std::uint8_t>(0x00f5abbe) != 0) break;
                } else if (image_value<std::uint8_t>(0x00f5abbd) != 0 || image_value<std::uint8_t>(0x00f5abbc) != 0) {
                    break;
                }
                const auto count = reply_count;
                if (count >= 8 || (ping_request && size != 7)) break;
                auto* const reply = discovery_replies_00f592d0 + 27 * count;
                reply[0] = tag;
                write_packed(reply, 1, index);
                if (ping_request) {
                    const auto* source_bytes = reinterpret_cast<const std::uint8_t*>(&source);
                    std::memcpy(reply + 5, source_bytes, 4);
                    reply_count = count + 1;
                    std::memcpy(reply + 9, source_bytes + 4, 12);
                    std::memcpy(reply + 21, packet + 1, 6);
                } else {
                    std::memcpy(reply + 5, &source, sizeof source);
                    write_packed(reply, 21, std::uint32_t{0});
                    reply_count = count + 1;
                    write_packed(reply, 25, std::uint16_t{0});
                }
                break;
            }
            case 'p': {
                if (image_value<std::uint8_t>(0x00f5abbe) != 0 || size != 7) break;
                const auto previous = count10_005ce6c0(read_packed<std::uint16_t>(packet, 1));
                const auto elapsed = difference10_005ce6a0(count10_005ce6c0(interrupt_count_005f77e0()), previous);
                const auto rate = task_get_rate_005f7760();
                write_packed(ping, 4, read_packed<std::uint16_t>(packet, 3));
                write_packed(ping, 0, discovery_ping_seconds(elapsed, rate));
                decode_discovery_address_005c6730(ping + 6, ping + 20, &source);
                write_packed(ping, 20, read_packed<std::uint16_t>(packet, 5));
                if (ringbufAvail(discovery_ping_queue_00f59a54) > 0) ringbufWrite(discovery_ping_queue_00f59a54, 1, ping);
                break;
            }
            case 's': {
                if (image_value<std::int32_t>(0x00f593f0) > 1 || size <= 1) break;
                decode_discovery_address_005c6730(addresses, addresses + 14, &source);
                decode_discovery_address_005c6730(addresses + 16, addresses + 30, &socket.address);
                const auto payload_size = size - 1;
                if (ringbufAvail(discovery_server_queue_00f59578) >= payload_size + 36) {
                    ringbufWrite(discovery_server_queue_00f59578, 32, addresses);
                    ringbufWrite(discovery_server_queue_00f59578, 4, &payload_size);
                    ringbufWrite(discovery_server_queue_00f59578, payload_size, packet + 1);
                }
                break;
            }
            }
        }
    }
}

void __cdecl primary_first_tick_005ccfc0() {
    if (auto* context = static_cast<std::uint8_t*>(primary_context_005c2860())) tick_context<true>(context);
}

void __cdecl primary_second_tick_005cd030() {
    if (auto* context = static_cast<std::uint8_t*>(primary_context_005c2860())) tick_context<false>(context);
}

void __cdecl alternative_first_tick_005cd0a0() {
    poll_first_tick_005cc650();
    std::uint8_t* context = nullptr;
    while (next_state_context_005c28c0(&context)) tick_context<true>(context);
}

void __cdecl alternative_second_tick_005cd130() {
    poll_second_tick_005cc9e0();
    std::uint8_t* context = nullptr;
    while (next_state_context_005c28c0(&context)) tick_context<false>(context);
}

} // namespace nr2003::server
