#include "tapi_service.h"

namespace nr2003::network {

void __cdecl poll_tapi_completion_005c8de0(SocketObject* socket) {
    poll_comm_completion_005cb510(tapi_data(socket) + 0xA5);
}

}
