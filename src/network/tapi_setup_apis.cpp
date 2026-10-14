#include "tapi_setup_apis.h"

namespace nr2003::network {

std::int32_t __stdcall tapi_open_line_006c1321(std::uint32_t application,
    std::uint32_t device, void* line, std::uint32_t api_version,
    std::uint32_t extension_version, std::uintptr_t callback_instance,
    std::uint32_t privileges, std::uint32_t media_modes, const void* call_parameters) {
    if (tapi_open_line_api_00f9dbc8 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_open_line_name_006ff05c,
                                                     &tapi_open_line_api_00f9dbc8);
        if (error != 0) {
            tapi_open_line_api_00f9dbc8 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_open_line_api_00f9dbc8 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using OpenLine = LONG (WINAPI*)(HLINEAPP, DWORD, LPHLINE, DWORD, DWORD,
                                   DWORD_PTR, DWORD, DWORD, LPLINECALLPARAMS);
    return reinterpret_cast<OpenLine>(tapi_open_line_api_00f9dbc8)(
        static_cast<HLINEAPP>(application), device, static_cast<LPHLINE>(line),
        api_version, extension_version, callback_instance, privileges, media_modes,
        const_cast<LPLINECALLPARAMS>(static_cast<const LINECALLPARAMS*>(call_parameters)));
}

std::int32_t __stdcall tapi_set_status_messages_006c1fe1(std::uint32_t line,
    std::uint32_t line_states, std::uint32_t address_states) {
    if (tapi_status_messages_api_00f9dc78 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_status_messages_name_006ff3c0,
                                                     &tapi_status_messages_api_00f9dc78);
        if (error != 0) {
            tapi_status_messages_api_00f9dc78 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_status_messages_api_00f9dc78 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using SetStatusMessages = LONG (WINAPI*)(HLINE, DWORD, DWORD);
    return reinterpret_cast<SetStatusMessages>(tapi_status_messages_api_00f9dc78)(
        static_cast<HLINE>(line), line_states, address_states);
}

std::int32_t __stdcall tapi_get_address_status_006bffd4(std::uint32_t line,
    std::uint32_t address_id, void* status) {
    if (tapi_address_status_api_00f9dab8 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_address_status_name_006feb38,
                                                     &tapi_address_status_api_00f9dab8);
        if (error != 0) {
            tapi_address_status_api_00f9dab8 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_address_status_api_00f9dab8 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using GetAddressStatus = LONG (WINAPI*)(HLINE, DWORD, LPLINEADDRESSSTATUS);
    return reinterpret_cast<GetAddressStatus>(tapi_address_status_api_00f9dab8)(
        static_cast<HLINE>(line), address_id, static_cast<LPLINEADDRESSSTATUS>(status));
}

std::int32_t __stdcall tapi_make_call_006c10c8(std::uint32_t line, void* call,
    const char* destination, std::uint32_t country_code, const void* parameters) {
    if (tapi_make_call_api_00f9dba8 == 0) {
        const auto error = load_tapi_function_006bf2e8(tapi_make_call_name_006fefc0,
                                                     &tapi_make_call_api_00f9dba8);
        if (error != 0) {
            tapi_make_call_api_00f9dba8 = UINTPTR_MAX;
            return error;
        }
    }
    if (tapi_make_call_api_00f9dba8 == UINTPTR_MAX)
        return static_cast<std::int32_t>(0x80000049u);
    using MakeCall = LONG (WINAPI*)(HLINE, LPHCALL, LPCSTR, DWORD, LPLINECALLPARAMS);
    return reinterpret_cast<MakeCall>(tapi_make_call_api_00f9dba8)(
        static_cast<HLINE>(line), static_cast<LPHCALL>(call), destination, country_code,
        const_cast<LPLINECALLPARAMS>(static_cast<const LINECALLPARAMS*>(parameters)));
}

}
