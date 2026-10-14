#include "socket_ticks.h"

namespace nr2003::network {

PendingSocketAddress pending_socket_addresses_00f48418[4]{};
std::int32_t network_counter_00f48e98{};
std::int32_t socket_last_interrupt_00753198 = -1;
char server_identity_007530dc[25] = "I am a Papyrus MP Server";
char client_identity_007530f8[25] = "I am a Papyrus MP Client";
char full_reply_format_00753794[8] = "%d:FULL";
char server_reply_format_0075379c[6] = "%d:%s";
char client_reply_format_007537a4[6] = "%d:%s";

}
