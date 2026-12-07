#include "../platform/msvc_alias.h"
#include "tapi_teardown.h"

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((offsetof(LINECALLSTATUS, dwCallState) == 0xC), "");

std::int32_t __cdecl read_tapi_idle_state_005ca0b0(SocketObject* socket, std::uint8_t* idle) {
    alignas(DWORD) std::uint8_t status[0x1000]{};
    write_tapi_field(status, 0, std::uint32_t{sizeof(status)});
    if (tapi_get_call_status_006c0539(
            read_tapi_field<std::uint32_t>(tapi_data(socket), tapi_field::call_handle), status) != 0)
        return 0;
    *idle = status[offsetof(LINECALLSTATUS, dwCallState)] & 1;
    return 1;
}

}
