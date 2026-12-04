#include "tapi_release.h"
#include "tapi_loader.h"
#include "tapi_pool.h"

// === src/network/tapi_dispatch_apis.cpp ===
namespace nr2003::network {

std::int32_t __stdcall tapi_set_call_parameters_006c1c67(std::uint32_t call,
    std::uint32_t bearer_mode, std::uint32_t minimum_rate, std::uint32_t maximum_rate,
    const void* dial_parameters) {
    if (tapi_call_parameters_api_00f9dc48 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_call_parameters_name_006ff2bc,
                                                     &tapi_call_parameters_api_00f9dc48);
        if (error != 0) {
            tapi_call_parameters_api_00f9dc48 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_call_parameters_api_00f9dc48 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using SetCallParameters = LONG (WINAPI*)(HCALL, DWORD, DWORD, DWORD, LPLINEDIALPARAMS);
    const auto set_parameters = reinterpret_cast<SetCallParameters>(tapi_call_parameters_api_00f9dc48);
    return set_parameters(static_cast<HCALL>(call), bearer_mode, minimum_rate, maximum_rate,
        const_cast<LPLINEDIALPARAMS>(static_cast<const LINEDIALPARAMS*>(dial_parameters)));
}

std::int32_t __stdcall tapi_get_device_id_006c09ba(std::uint32_t line,
    std::uint32_t address_id, std::uint32_t call, std::uint32_t select,
    void* device_id, const char* device_class) {
    if (tapi_device_id_api_00f9db44 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_device_id_name_006fedf0,
                                                     &tapi_device_id_api_00f9db44);
        if (error != 0) {
            tapi_device_id_api_00f9db44 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_device_id_api_00f9db44 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using GetDeviceId = LONG (WINAPI*)(HLINE, DWORD, HCALL, DWORD, LPVARSTRING, LPCSTR);
    const auto get_id = reinterpret_cast<GetDeviceId>(tapi_device_id_api_00f9db44);
    return get_id(static_cast<HLINE>(line), address_id, static_cast<HCALL>(call), select,
                  static_cast<LPVARSTRING>(device_id), device_class);
}

}

// === src/network/tapi_dispatch_metadata.cpp ===
namespace nr2003::network {

float __cdecl tapi_parameter_005c9aa0() {
    return tapi_parameter_006f796c;
}

float __cdecl tapi_parameter_005c9ab0() {
    return tapi_parameter_006f7970;
}

bool __cdecl tapi_progress_005c9ac0(SocketObject* socket) {
    auto* data = tapi_data(socket);
    return data[0xA6] == 0 || read_tapi_field<std::uint32_t>(data, 0) != 1 ||
        read_tapi_field<std::uint32_t>(data, 4) != 0;
}

}

// === src/network/tapi_dispatch_metadata_data.cpp ===
namespace nr2003::network {

const volatile float tapi_parameter_006f796c = 60.0f;
const volatile float tapi_parameter_006f7970 = 10.0f;

}
