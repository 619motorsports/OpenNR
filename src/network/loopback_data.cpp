#include "loopback.h"

namespace nr2003::network {
SocketObject loopback_server_00f5c234{};
SocketObject loopback_client_00f5c240{};
volatile std::int32_t loopback_server_frequency_00753e8c = 1;
volatile std::uint32_t loopback_server_packet_size_00753e90 = 0x404;
volatile std::int32_t loopback_client_frequency_00753e94 = 1;
volatile std::uint32_t loopback_client_packet_size_00753e98 = 0x214;
volatile std::uint8_t loopback_started_00f5c94a{};
char loopback_name_00753fbc[4] = "MEM";
LoopbackDispatch loopback_dispatch_00753e38{{
    {reinterpret_cast<void*>(loopback_parameter_first_005cf2e0),
     reinterpret_cast<void*>(loopback_parameter_second_005cf2f0)},
    loopback_progress_005cf300, loopback_state_005cf320,
    loopback_send_capacity_005cf330, loopback_receive_size_005cf350,
    loopback_send_interval_005cf370, loopback_receive_interval_005cf390,
    write_loopback_header_005cf3b0, read_loopback_header_005cf3e0,
    loopback_send_buffer_005cf470, loopback_receive_buffer_005cf490,
    begin_loopback_005cf4b0, close_loopback_005cf4c0, force_close_loopback_005cf4d0,
    loopback_ready_005cf4e0, send_loopback_005cf540, receive_loopback_005cf560,
    first_loopback_tick_005cf600, second_loopback_tick_005cf6d0}, loopback_name_005cf2d0};
}
