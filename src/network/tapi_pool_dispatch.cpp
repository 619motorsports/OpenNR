#include "tapi_pool.h"

namespace nr2003::network {

SocketDispatch tapi_dispatch_00753928{
    {reinterpret_cast<void*>(tapi_parameter_005c9aa0), reinterpret_cast<void*>(tapi_parameter_005c9ab0)},
    tapi_progress_005c9ac0,
    reinterpret_cast<SocketStateGetter>(tapi_state_005c9af0),
    tapi_send_capacity_005c9b00,
    tapi_receive_size_005c9b20,
    tapi_send_interval_005c9b40,
    tapi_receive_interval_005c9b60,
    write_tapi_header_005c9b80,
    read_tapi_header_005c9bb0,
    tapi_send_buffer_005c9c40,
    tapi_receive_buffer_005c9c50,
    begin_tapi_connection_005c8b20,
    request_tapi_shutdown_005c8d00,
    release_tapi_connection_005c8d30,
    tapi_ready_005c8d90,
    send_tapi_frame_005c8db0,
    read_tapi_frame_005c8e00,
    service_tapi_connection_005c8e30,
    receive_tapi_identity_005c9190
};

}
