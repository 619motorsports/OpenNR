#include "socket_service.h"
#include "runtime/rts.h"

namespace nr2003 {
namespace network {

void __cdecl append_socket_report_005c3130(std::uint8_t* context, const char* message) {
    reinterpret_cast<::messageQueue*>(context + 0x86)->write(0, message);
}

}
}
