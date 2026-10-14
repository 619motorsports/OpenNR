#include "tapi_devices.h"

namespace nr2003::network {

std::int32_t __stdcall tapi_negotiate_version_006c127f(std::uint32_t application,
    std::uint32_t device, std::uint32_t low, std::uint32_t high, void* version, void* extension) {
    if (tapi_negotiate_api_00f9dbc0 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_negotiate_name_006ff02c,
                                                     &tapi_negotiate_api_00f9dbc0);
        if (error != 0) {
            tapi_negotiate_api_00f9dbc0 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_negotiate_api_00f9dbc0 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using Negotiate = LONG (WINAPI*)(HLINEAPP, DWORD, DWORD, DWORD, LPDWORD, LPLINEEXTENSIONID);
    return reinterpret_cast<Negotiate>(tapi_negotiate_api_00f9dbc0)(
        static_cast<HLINEAPP>(application), device, low, high,
        static_cast<LPDWORD>(version), static_cast<LPLINEEXTENSIONID>(extension));
}

std::int32_t __stdcall tapi_get_device_caps_006c0694(std::uint32_t application,
    std::uint32_t device, std::uint32_t version, std::uint32_t extension, void* caps) {
    if (tapi_device_caps_api_00f9db18 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_device_caps_name_006fed30,
                                                     &tapi_device_caps_api_00f9db18);
        if (error != 0) {
            tapi_device_caps_api_00f9db18 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_device_caps_api_00f9db18 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using GetCaps = LONG (WINAPI*)(HLINEAPP, DWORD, DWORD, DWORD, LPLINEDEVCAPS);
    return reinterpret_cast<GetCaps>(tapi_device_caps_api_00f9db18)(
        static_cast<HLINEAPP>(application), device, version, extension, static_cast<LPLINEDEVCAPS>(caps));
}

}
