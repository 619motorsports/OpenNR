#include "tapi_pool.h"

namespace nr2003::network {

SocketObject* __cdecl acquire_tapi_object_005ca1a0() {
    for (unsigned index = 0; index != 4; ++index) {
        if (tapi_record_storage_00f54908[index][8] == 0) {
            auto* socket = &tapi_object_storage_00f57568[index];
            socket->data = reinterpret_cast<SocketData*>(tapi_record_storage_00f54908[index]);
            return socket;
        }
    }
    return nullptr;
}

}
