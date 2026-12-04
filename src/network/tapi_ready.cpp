#include "tapi_pool.h"

namespace nr2003::network {

bool __cdecl tapi_ready_005c8d90(SocketObject* socket) {
    poll_tapi_completion_005c8de0(socket);
    return tapi_data(socket)[0xAB] != 0;
}

}
