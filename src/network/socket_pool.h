#pragma once
#include "../platform/msvc_alias.h"

#include "socket_lifecycle.h"

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((sizeof(SocketData) == 0x42F), "");
NR_ASSERT_LAYOUT_32((sizeof(SocketObject) == 12), "");
NR_ASSERT_LAYOUT_32((offsetof(SocketData, unknown_00f4) == 0xF4), "");
NR_ALIGNAS_32(4) extern SocketData socket_data_storage_00f48eb8[42];
NR_ALIGNAS_32(4) extern SocketObject socket_object_storage_00f540c8[42];
NR_ASSERT_LAYOUT_32((sizeof(socket_data_storage_00f48eb8) == 0xAFB6), "");
NR_ASSERT_LAYOUT_32((sizeof(socket_object_storage_00f540c8) == 0x1F8), "");

SocketObject* __cdecl acquire_socket_object_005c6ca0();
bool __cdecl active_state1_socket_005c6cf0();
bool __cdecl active_socket_object_005c6d20();
void __cdecl release_socket_object_005c53b0(SocketObject*);
void check_socket_pool();

}
