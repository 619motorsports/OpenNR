#include "socket_handshake.h"

namespace nr2003::network {

sockaddr socket_received_address_00f48b80{};
std::int32_t socket_received_address_size_00f48b90{};
std::int32_t last_network_interrupt_00f48b5c{};
std::int32_t current_socket_index_00f48b94{};
char connect_error_format_007537ac[3] = "%d";
char full_reply_007537b0[5] = "FULL";
char reply_error_format_007537b8[3] = "%d";
char bind_error_format_007537bc[3] = "%d";
char poll_error_format_007537c0[3] = "%d";

}
