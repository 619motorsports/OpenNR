#include "tapi_release.h"
#include "tapi_loader.h"

namespace nr2003::network {

std::int32_t __stdcall tapi_deallocate_call_006bf8dc(std::uint32_t call) {
    if (tapi_deallocate_call_api_00f9da5c == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_deallocate_call_name_006fe99c,
                                                     &tapi_deallocate_call_api_00f9da5c);
        if (error != 0) {
            tapi_deallocate_call_api_00f9da5c = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_deallocate_call_api_00f9da5c == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using DeallocateCall = LONG (WINAPI*)(HCALL);
    const auto deallocate = reinterpret_cast<DeallocateCall>(tapi_deallocate_call_api_00f9da5c);
    return deallocate(static_cast<HCALL>(call));
}

std::int32_t __stdcall tapi_close_line_006bf5fc(std::uint32_t line) {
    if (tapi_close_line_api_00f9da34 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_close_line_name_006fe8cc,
                                                     &tapi_close_line_api_00f9da34);
        if (error != 0) {
            tapi_close_line_api_00f9da34 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_close_line_api_00f9da34 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using CloseLine = LONG (WINAPI*)(HLINE);
    const auto close_line = reinterpret_cast<CloseLine>(tapi_close_line_api_00f9da34);
    return close_line(static_cast<HLINE>(line));
}

}
