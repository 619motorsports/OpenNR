#include "tapi_modem.h"
#include "tapi_loader.h"

namespace nr2003::network {

std::int32_t __stdcall tapi_get_call_info_006c0470(std::uint32_t call, void* info) {
    if (tapi_call_info_api_00f9daf8 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_call_info_name_006fec9c,
                                                     &tapi_call_info_api_00f9daf8);
        if (error != 0) {
            tapi_call_info_api_00f9daf8 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_call_info_api_00f9daf8 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using GetCallInfo = LONG (WINAPI*)(HCALL, LPLINECALLINFO);
    const auto get_call_info = reinterpret_cast<GetCallInfo>(tapi_call_info_api_00f9daf8);
    return get_call_info(static_cast<HCALL>(call), static_cast<LPLINECALLINFO>(info));
}

}
