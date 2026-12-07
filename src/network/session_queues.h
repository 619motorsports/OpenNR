#pragma once
#include "../platform/msvc_alias.h"

#include "context_protected.h"
#include "context_packets.h"
#include "runtime/rts.h"

namespace nr2003::network {

extern std::uint8_t context_send_storage_00f023c8[44][0x410];
extern std::uint8_t context_receive_storage_00ee10b8[44][0xC10];
NR_ASSERT_LAYOUT_32((sizeof(context_send_storage_00f023c8) == 0xB2C0), "");
NR_ASSERT_LAYOUT_32((sizeof(context_receive_storage_00ee10b8) == 0x212C0), "");

void __cdecl start_context_session_005c2a50(std::uint8_t*, float, float, SocketObject*);
void __cdecl start_primary_session_005c28d0(std::uint8_t*, float, float, SocketObject*);
void __cdecl start_alternative_session_005c29e0(std::uint8_t*, float, float, SocketObject*);
SocketObject* __cdecl context_socket_005c2e30(const std::uint8_t*);
std::int32_t __cdecl context_send_available_005c2e40(std::uint8_t*);
void __cdecl enqueue_context_packets_005c2ec0(std::uint8_t*, std::int32_t, const std::uint8_t*);
std::int32_t __cdecl context_receive_used_005c2ea0(std::uint8_t*);
void __cdecl read_context_received_005c2f70(std::uint8_t*, std::int32_t, void*);
void __cdecl context_receive_head_005c2f90(std::uint8_t*, void**);
void __cdecl clear_context_received_005c2fb0(std::uint8_t*);
bool __cdecl read_context_report_005c2fd0(std::uint8_t*, char*, unsigned long);
float __cdecl context_start_first_005c34d0(SocketObject*, float);
float __cdecl context_start_second_005c34e0(SocketObject*, SocketObject*);
void check_session_queue_data();

// Original import-thunk bindings, not replacements for native queues.
void __cdecl ring_init_005cff00(void*, int, int, void*);
int __cdecl ring_used_005cfcde(void*);
void __cdecl ring_write_005cff2a(void*, int, const void*);
void __cdecl ring_read_005cff60(void*, int, void*);
void* __cdecl ring_head_005cff66(void*);
void __cdecl ring_advance_tail_005cff6c(void*, int);
bool __fastcall message_read_005cfe2e(::messageQueue*, void*, unsigned long*, char*, int);

}
