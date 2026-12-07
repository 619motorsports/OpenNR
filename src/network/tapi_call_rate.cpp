#include "../platform/msvc_alias.h"
#include "tapi_modem.h"

namespace nr2003::network {

NR_ASSERT_LAYOUT_32((offsetof(LINECALLINFO, dwRate) == 0x1C), "");
NR_ASSERT_LAYOUT_32((sizeof(COMMTIMEOUTS) == 20), "");

std::int32_t __cdecl read_tapi_call_rate_005ca610(SocketObject* socket) {
    alignas(DWORD) std::uint8_t call_info[0x1000]{};
    auto* data = tapi_data(socket);
    write_tapi_field(call_info, 0, std::uint32_t{sizeof(call_info)});
    if (tapi_get_call_info_006c0470(read_tapi_field<std::uint32_t>(data, tapi_field::call_handle),
                                  call_info) != 0) return 0;
    auto rate = assumed_modem_rate_00f575a8;
    if (rate == 0) {
        const auto maximum = read_tapi_field<std::uint32_t>(data, tapi_field::maximum_rate);
        const auto reported = read_tapi_field<std::uint32_t>(call_info, offsetof(LINECALLINFO, dwRate));
        rate = maximum != 0 && reported >= maximum ? maximum : reported;
    }
    write_tapi_field(data, tapi_field::rate, rate);
    return 1;
}

}
