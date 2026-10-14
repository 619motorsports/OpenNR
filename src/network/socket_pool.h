#pragma once

#include "socket_lifecycle.h"

namespace nr2003::network {

static_assert(sizeof(SocketData) == 0x42F);
static_assert(sizeof(SocketObject) == 12);
static_assert(offsetof(SocketData, unknown_00f4) == 0xF4);
alignas(4) extern SocketData socket_data_storage_00f48eb8[42];
alignas(4) extern SocketObject socket_object_storage_00f540c8[42];
static_assert(sizeof(socket_data_storage_00f48eb8) == 0xAFB6);
static_assert(sizeof(socket_object_storage_00f540c8) == 0x1F8);

SocketObject* __cdecl acquire_socket_object_005c6ca0();
bool __cdecl active_state1_socket_005c6cf0();
bool __cdecl active_socket_object_005c6d20();
void __cdecl release_socket_object_005c53b0(SocketObject*);
void check_socket_pool();

}
