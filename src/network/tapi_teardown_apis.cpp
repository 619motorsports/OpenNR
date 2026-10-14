#include "tapi_teardown.h"
#include "tapi_loader.h"

namespace nr2003::network {

std::int32_t __stdcall tapi_get_call_status_006c0539(std::uint32_t call, void* status) {
    if (tapi_call_status_api_00f9db04 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_call_status_name_006fecd4,
                                                     &tapi_call_status_api_00f9db04);
        if (error != 0) {
            tapi_call_status_api_00f9db04 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_call_status_api_00f9db04 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using GetCallStatus = LONG (WINAPI*)(HCALL, LPLINECALLSTATUS);
    const auto get_status = reinterpret_cast<GetCallStatus>(tapi_call_status_api_00f9db04);
    return get_status(static_cast<HCALL>(call), static_cast<LPLINECALLSTATUS>(status));
}

std::int32_t __stdcall tapi_drop_call_006bfa89(std::uint32_t call,
    const char* user_data, std::uint32_t bytes) {
    if (tapi_drop_api_00f9da74 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_drop_name_006fe9fc,
                                                     &tapi_drop_api_00f9da74);
        if (error != 0) {
            tapi_drop_api_00f9da74 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_drop_api_00f9da74 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using DropCall = LONG (WINAPI*)(HCALL, LPCSTR, DWORD);
    const auto drop = reinterpret_cast<DropCall>(tapi_drop_api_00f9da74);
    return drop(static_cast<HCALL>(call), user_data, bytes);
}

}
