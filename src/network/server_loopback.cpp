#include "loopback_fields.h"
#include "server_context_protocol.h"

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern volatile std::uint32_t loopback_defaults_00752ef4[4];
void* __cdecl primary_context_005c2860();
bool __cdecl next_state_context_005c28c0(std::uint8_t**);
std::int32_t __cdecl background_count_005f77c0();
std::int32_t __cdecl server_count_005f77d0();

// Server 005C3180 only touches the first byte when count is zero.
void __cdecl set_packet_count_005c3180(std::uint8_t* packet, std::uint32_t count) {
    if (count == 0) {
        auto& first = network::loopback_field<std::uint8_t>(packet, 0);
        first = static_cast<std::uint8_t>(first & 0xfeu);
        return;
    }
    auto& word = network::loopback_field<std::uint16_t>(packet, 0);
    word = static_cast<std::uint16_t>(((word | 1u) & ~0x3eu) | ((count * 2u - 1u) & 0x3eu));
}

namespace {
using network::LoopbackDispatch;
using network::SocketDispatch;
using network::SocketObject;
using network::loopback_field;

constexpr std::uint32_t server_object = 0x00f5b2a4;
constexpr std::uint32_t client_object = 0x00f5b2b0;
constexpr std::uint32_t server_payload = 0x00f5b2f8;
constexpr std::uint32_t client_payload = 0x00f5ac70;
constexpr std::uint32_t amount_offset = 0x61c;
constexpr std::uint32_t pending_offset = 0x620;
constexpr std::uint32_t header_offset = 0x621;
constexpr std::uint32_t live_offset = 0x631;
constexpr std::uint32_t handshake_offset = 0x632;

constexpr std::uint8_t* cell(std::uint32_t address) {
    return server_zero_state_00760000 + (address - 0x00760000);
}

SocketObject* endpoint(std::uint32_t address) {
    return reinterpret_cast<SocketObject*>(cell(address));
}

std::uint8_t* payload(SocketObject* object) {
    return loopback_field<std::uint8_t*>(object, 8);
}

// 005CEDF0, 005CEE00, 005CEE10 and 005CEE30.
const float parameter_006e9514 = 5.0f;
float __cdecl first_parameter() { return parameter_006e9514; }
float __cdecl second_parameter() { return parameter_006e9514; }
bool __cdecl progress(SocketObject* object) {
    return object != endpoint(server_object) || loopback_field<std::int32_t>(payload(object), 0) != 1;
}
std::int32_t __cdecl state(SocketObject* object) { return loopback_field<std::int32_t>(payload(object), 0); }

// 005CEE40 through 005CEEA0.
std::uint32_t __cdecl send_capacity(SocketObject* object) {
    return loopback_field<std::uint32_t>(payload(object), 0x625) & 0xffffu;
}
std::uint32_t __cdecl receive_size(SocketObject* object) { return loopback_field<std::uint16_t>(payload(object), 0x627); }
std::int32_t __cdecl send_interval(SocketObject* object) { return loopback_field<std::uint8_t>(payload(object), 0x622) & 0xfu; }
std::int32_t __cdecl receive_interval(SocketObject* object) {
    return loopback_field<std::uint16_t>(payload(object), header_offset) >> 12;
}

// 005CEEC0 and 005CEEF0.
void __cdecl write_header(SocketObject* object, std::uint8_t* output) {
    auto* source = payload(object) + header_offset;
    for (std::uint32_t offset = 0; offset != 16; offset += 4) {
        loopback_field<std::uint32_t>(output, offset) = loopback_field<std::uint32_t>(source, offset);
    }
}

void __cdecl read_header(SocketObject* object, std::uint8_t* input) {
    auto* data = payload(object);
    const auto frequency = (loopback_field<std::uint16_t>(input, 2) >> 4) & 0xfu;
    if (frequency != (loopback_field<std::uint8_t>(data, 0x622) & 0xfu) &&
        frequency >= (loopback_field<std::uint8_t>(data, 0x624) & 0xfu)) {
        auto& header = loopback_field<std::uint16_t>(data, header_offset);
        header = static_cast<std::uint16_t>((header & 0xf0ffu) | (frequency << 8));
    }
    const auto bytes = loopback_field<std::uint16_t>(input, 10);
    if (bytes != (loopback_field<std::uint32_t>(data, 0x625) & 0xffffu) &&
        bytes <= (loopback_field<std::uint32_t>(data, 0x62d) & 0xffffu)) {
        loopback_field<std::uint16_t>(data, 0x625) = bytes;
    }
}

// 005CEF80 through 005CEFE0.
std::uint8_t* __cdecl send_buffer(SocketObject* object) {
    return payload(object) + (object == endpoint(client_object) ? 4 : 0x218);
}
std::uint8_t* __cdecl receive_buffer(SocketObject* object) {
    return payload(object) + (object == endpoint(client_object) ? 0x218 : 4);
}
void __cdecl begin(SocketObject* object) { loopback_field<std::uint32_t>(payload(object), 0) = 1; }
void __cdecl close(SocketObject* object) { loopback_field<std::uint32_t>(payload(object), 0) = 0; }
void __cdecl force_close(SocketObject* object) { loopback_field<std::uint32_t>(payload(object), 0) = 0; }

// 005CEFF0 uses the dedicated scheduler counters and signed packet frequencies.
bool __cdecl ready(SocketObject* object) {
    const bool server = object == endpoint(server_object);
    const auto count = server ? server_count_005f77d0() : background_count_005f77c0();
    const auto frequency = static_cast<std::int32_t>(loopback_defaults_00752ef4[server ? 0 : 2]);
    return count % frequency == 0 &&
        loopback_field<std::uint8_t>(payload(object), pending_offset) == 0;
}

// 005CF050 publishes the length before setting the pending flag.
bool __cdecl send(SocketObject* object, std::uint32_t bytes) {
    auto* data = payload(object);
    loopback_field<std::uint32_t>(data, amount_offset) = bytes;
    loopback_field<std::uint8_t>(data, pending_offset) = 1;
    return true;
}

// 005CF070 snapshots the two buffer addresses before calling the peer's state slot.
bool __cdecl receive(SocketObject* object, std::uint32_t* bytes) {
    auto* client = endpoint(client_object);
    const auto client_data = reinterpret_cast<std::uintptr_t>(payload(client));
    auto* server = endpoint(server_object);
    const auto server_data = reinterpret_cast<std::uintptr_t>(payload(server));
    const bool on_server = object == server;
    auto* peer = on_server ? client : server;
    auto* source = reinterpret_cast<std::uint8_t*>(on_server ? client_data + 4 : server_data + 0x218);
    auto* destination = reinterpret_cast<std::uint8_t*>(on_server ? server_data + 4 : client_data + 0x218);
    auto* table = loopback_field<SocketDispatch*>(peer, 4);
    if (table->state(peer) == 4) {
        loopback_field<std::uint32_t>(payload(object), 0) = 4;
        return false;
    }
    auto* record = payload(peer);
    auto& pending = loopback_field<std::uint8_t>(record, pending_offset);
    if (pending == 0) return false;

    auto& length = loopback_field<std::uint32_t>(record, amount_offset);
    const auto size = length;
    const auto word_bytes = size & ~3u;
    for (std::uint32_t offset = 0; offset != word_bytes; offset += 4) {
        loopback_field<std::uint32_t>(destination, offset) = loopback_field<std::uint32_t>(source, offset);
    }
    for (auto offset = word_bytes; offset != size; ++offset) {
        loopback_field<std::uint8_t>(destination, offset) = loopback_field<std::uint8_t>(source, offset);
    }
    const auto published = length;
    pending = 0;
    loopback_field<std::uint32_t>(bytes, 0) = published;
    return true;
}

// 005CF1F0 and 005CF230 select contexts by the socket's transport type.
SocketObject* context_socket(void* context) { return loopback_field<SocketObject*>(context, 9); }

void* loopback_context(bool server) {
    if (server) {
        auto* context = primary_context_005c2860();
        return context != nullptr && loopback_field<std::uint32_t>(context_socket(context), 0) == 1 ? context : nullptr;
    }
    std::uint8_t* cursor = nullptr;
    while (next_state_context_005c28c0(&cursor)) {
        if (loopback_field<std::uint32_t>(context_socket(cursor), 0) == 1) break;
    }
    return cursor;
}

// 005CF110 tail-jumps to 005CF130 only in state 1.
void __cdecl first_tick(SocketObject* object) {
    if (state(object) != 1) return;
    const bool server = object == endpoint(server_object);
    auto* context = loopback_context(server);
    if (context == nullptr) return;
    auto* peer = payload(context_socket(context));
    const auto peer_state = loopback_field<std::int32_t>(peer, 0);
    auto& peer_handshake = loopback_field<std::uint8_t>(peer, handshake_offset);
    if (peer_state != 1 && (peer_state != 2 || peer_handshake == 0)) return;
    if (peer_handshake == 1) {
        if (server) {
            auto* local = payload(object);
            peer_handshake = 0;
            loopback_field<std::uint32_t>(local, 0) = 2;
        } else {
            peer_handshake = 0;
            loopback_field<std::uint32_t>(payload(object), 0) = 2;
        }
    }
    loopback_field<std::uint8_t>(payload(object), handshake_offset) = 1;
}

// 005CF1E0 is a single RET; 005CEDE0 returns the dedicated transport name.
void __cdecl second_tick(SocketObject*) {}
const char name_00753024[] = "MEM";
const char* __cdecl name(SocketObject*) { return name_00753024; }

LoopbackDispatch loopback_dispatch_00752ea0{{
    {reinterpret_cast<void*>(first_parameter), reinterpret_cast<void*>(second_parameter)},
    progress, state, send_capacity, receive_size, send_interval, receive_interval,
    write_header, read_header, send_buffer, receive_buffer, begin, close, force_close,
    ready, send, receive, first_tick, second_tick}, name};

std::uint8_t* setting_bytes(std::uint32_t index) {
    return reinterpret_cast<std::uint8_t*>(const_cast<std::uint32_t*>(&loopback_defaults_00752ef4[index]));
}

std::int32_t prepare_endpoint(void* output, std::uint32_t object_address, std::uint32_t data_address,
                              std::uint32_t local, std::uint32_t remote) {
    auto* object = endpoint(object_address);
    auto* data = cell(data_address);
    loopback_field<std::uint32_t>(object, 0) = 1;
    loopback_field<SocketDispatch*>(object, 4) = &loopback_dispatch_00752ea0.prefix;
    loopback_field<std::uint8_t*>(object, 8) = data;
    loopback_field<std::uint8_t>(data, live_offset) = 1;
    loopback_field<std::uint8_t>(data, handshake_offset) = 0;
    loopback_field<std::uint32_t>(data, 0) = 0;
    set_packet_count_005c3180(data + header_offset, 0x11);

    auto& first_low = loopback_field<std::uint16_t>(payload(object), header_offset);
    const auto local_frequency = loopback_field<std::uint8_t>(setting_bytes(local), 0);
    first_low = static_cast<std::uint16_t>((first_low & 0xf0ffu) | ((local_frequency & 0xfu) << 8));
    auto& first_high = loopback_field<std::uint16_t>(payload(object), header_offset);
    first_high = static_cast<std::uint16_t>((first_high & 0x0fffu) | (loopback_defaults_00752ef4[remote] << 12));

    auto& second_low = loopback_field<std::uint16_t>(payload(object), 0x623);
    const auto minimum_local = loopback_field<std::uint8_t>(setting_bytes(local), 0);
    second_low = static_cast<std::uint16_t>((second_low & 0xfff0u) | (minimum_local & 0xfu));
    auto& second_high = loopback_field<std::uint16_t>(payload(object), 0x623);
    const auto minimum_remote = loopback_defaults_00752ef4[remote];
    second_high = static_cast<std::uint16_t>((second_high & 0xff0fu) | ((minimum_remote & 0xfu) << 4));
    auto& flags = loopback_field<std::uint16_t>(payload(object), 0x623);
    flags = static_cast<std::uint16_t>((flags & 0xf1ffu) | 0x0100u);
    auto& version = loopback_field<std::uint16_t>(payload(object), 0x623);
    version = static_cast<std::uint16_t>((version & 0x0fffu) | 0x1000u);

    for (std::uint32_t offset = 0x625; offset != 0x631; offset += 4) {
        auto* record = payload(object);
        loopback_field<std::uint16_t>(record, offset) = loopback_field<std::uint16_t>(setting_bytes(local + 1), 0);
        record = payload(object);
        loopback_field<std::uint16_t>(record, offset + 2) = loopback_field<std::uint16_t>(setting_bytes(remote + 1), 0);
    }
    // The client clears its outgoing packet flag; the server leaves its flag alone.
    if (object_address == client_object) loopback_field<std::uint8_t>(payload(object), pending_offset) = 0;
    loopback_field<SocketObject*>(output, 0) = object;
    return 1;
}
} // namespace

// 005CEC30. This publishes the server endpoint into a packed context pointer slot.
std::int32_t __cdecl prepare_race_channel_005cec30(void* packed_socket_slot) {
    return prepare_endpoint(packed_socket_slot, server_object, server_payload, 0, 2);
}

// 005CEA70 is called by the mode-1 branch at 005C3013, not by server startup.
std::int32_t __cdecl create_loopback_client_005cea70(void* packed_socket_slot) {
    return prepare_endpoint(packed_socket_slot, client_object, client_payload, 2, 0);
}

// The mode-1 cleanup branch at 005C3127 tail-jumps to 005CEDD0.
void __cdecl release_loopback_server_005cedd0(void* object) {
    loopback_field<std::uint8_t>(payload(static_cast<SocketObject*>(object)), live_offset) = 0;
}

} // namespace nr2003::server
