#pragma once
#include "../platform/msvc_alias.h"

#include <winsock2.h>
#include <cstddef>
#include <cstdint>

namespace nr2003 {
namespace network {

struct SocketObject;
using SocketStateGetter = std::int32_t (__cdecl*)(SocketObject*);
using SocketReceiver = bool (__cdecl*)(std::uint8_t*, std::uint32_t*, SocketObject*, int);
using SocketTick = void (__cdecl*)(SocketObject*);
using SocketPredicate = bool (__cdecl*)(SocketObject*);
using SocketBuffer = std::uint8_t* (__cdecl*)(SocketObject*);
using SocketAddressWriter = void (__cdecl*)(SocketObject*, std::uint8_t*);
using SocketSender = bool (__cdecl*)(SocketObject*, std::uint32_t);
using SocketPollReceiver = bool (__cdecl*)(SocketObject*, std::uint32_t*);
using SocketSizeGetter = std::uint32_t (__cdecl*)(SocketObject*);

struct SocketDispatch {
    void* unknown[2];
    SocketPredicate progress;
    SocketStateGetter state;
    SocketSizeGetter send_capacity;
    SocketSizeGetter receive_size;
    SocketStateGetter send_interval;
    SocketStateGetter receive_interval;
    SocketAddressWriter write_address;
    SocketAddressWriter read_address;
    SocketBuffer send_buffer;
    SocketBuffer receive_buffer;
    SocketTick begin;
    SocketTick close;
    SocketTick force_close;
    SocketPredicate ready;
    SocketSender send;
    SocketPollReceiver receive;
    SocketTick first_tick;
    SocketTick second_tick;
};

#pragma pack(push, 1)
struct SocketData {
    std::int32_t state;
    std::int32_t phase;
    SOCKET socket;
    SOCKET icmp_socket;
    std::uint8_t unknown_0010[0xA4];
    std::int32_t icmp_cooldown;
    std::uint8_t unknown_00b8[0x10];
    sockaddr destination;
    std::uint8_t unknown_00d8[0x10];
    std::int32_t socket_index;
    std::uint8_t unknown_00ec[4];
    std::int32_t poll_countdown;
    std::uint8_t unknown_00f4;
    std::uint8_t mode;
    std::uint8_t unknown_00f6[0x31];
    std::uint8_t packet[0x308];
};
#pragma pack(pop)

struct SocketObject {
    void* unknown;
    SocketDispatch* dispatch;
    SocketData* data;
};

NR_ASSERT_LAYOUT_32((offsetof(SocketObject, data) == 8), "Socket data pointer offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, state) == 0xC), "State dispatch offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, send_interval) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, write_address) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, send_buffer) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, begin) == 0x30), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, force_close) == 0x38), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, receive) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, first_tick) == 0x48), "First communication tick offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketDispatch, second_tick) == 0x4C), "Second communication tick offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, phase) == 4), "Socket phase offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, socket) == 8), "Socket handle offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, icmp_socket) == 0xC), "ICMP socket offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, icmp_cooldown) == 0xB4), "ICMP cooldown offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, poll_countdown) == 0xF0), "Poll countdown offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, destination) == 0xC8), "Destination offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, socket_index) == 0xE8), "Socket index offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, mode) == 0xF5), "Socket mode offset");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, packet) == 0x127), "Packet buffer offset");

extern std::uint8_t receive_error_flag_00753194;
extern std::uint8_t send_error_flag_00753195;
extern std::uint8_t network_log_flag_00f45eda;
extern std::uint8_t connection_log_flag_00f45ed9;
extern SOCKET sockets_00f48b60[];
extern SocketReceiver socket_receiver_007530d8;

void __cdecl report_socket_005c2ff0(SocketObject*, int, const char*);
void __cdecl set_socket_error_005c3170(SocketObject*, int);
void __cdecl service_socket_005c5cc0(SocketObject*);
int __cdecl compare_packet_text_006d8090(const std::uint8_t*, const char*, std::uint32_t);
SocketData* __cdecl set_socket_state_005c6b70(SocketObject*, std::int32_t);
void __cdecl set_socket_phase_005c6b90(SocketObject*, std::int32_t);
std::int32_t __cdecl socket_phase_005c6ba0(SocketObject*);
bool __cdecl send_packet_005c5770(SocketObject*, std::uint32_t);
bool __cdecl receive_packet_005c5930(SocketObject*, std::uint32_t*);
bool __cdecl receive_socket_005c5ae0(std::uint8_t*, std::uint32_t*, SocketObject*, int);

}
}
