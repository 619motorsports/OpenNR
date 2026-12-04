#pragma once

#include "socket_handshake.h"
#include "adapter_discovery.h"

namespace nr2003::network {

extern char ipv4_address_format_007538c4[15];
extern char ipx_address_format_007538d4[9];
u_short WSAAPI host_native_short_006c37be(u_short);
void check_socket_address_dependencies();

}
