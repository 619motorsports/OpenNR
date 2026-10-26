#include "socket_factory.h"

namespace nr2003::network {

SocketDispatch socket_dispatch_00753118{
    {reinterpret_cast<void*>(socket_parameter_005c53f0), reinterpret_cast<void*>(socket_parameter_005c5400)},
    reinterpret_cast<SocketPredicate>(socket_progress_005c5410),
    socket_state_005c5450,
    socket_send_capacity_005c5460,
    socket_receive_size_005c5480,
    socket_send_interval_005c54a0,
    socket_receive_interval_005c54c0,
    write_socket_header_005c54e0,
    read_socket_header_005c5510,
    socket_send_buffer_005c55a0,
    socket_receive_buffer_005c55b0,
    begin_socket_005c55c0,
    close_socket_object_005c5680,
    force_close_socket_005c56f0,
    socket_ready_005c5750,
    send_packet_005c5770,
    receive_packet_005c5930,
    socket_first_tick_005c60d0,
    socket_second_tick_005c6340
};

}
