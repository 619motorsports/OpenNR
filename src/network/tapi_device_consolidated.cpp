#include "../platform/msvc_alias.h"
#include "tapi_devices.h"
#include "core/task_clock.h"

// === src/network/tapi_device_apis.cpp ===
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

// === src/network/tapi_device_parameters.cpp ===
namespace nr2003::network {

void __cdecl tapi_supported_rates_005ca2d0(std::uint32_t* configuration,
    const std::uint8_t*, const std::uint8_t* capabilities) {
    const auto maximum = *reinterpret_cast<const volatile std::uint32_t*>(capabilities + 0x38);
    auto* output = static_cast<volatile std::uint32_t*>(configuration);
    unsigned count = 0;
    for (std::uint32_t rate = 0x5460; rate <= 0x8340; rate += 0x960)
        if (maximum >= rate) output[12 + count++] = rate;
    output[21] = 0x5460;
    output[11] = count;
    output[1] = 0x9600;
    count = 1;
    if (maximum >= 0x9600) {
        output[2] = 0xE100;
        count = 2;
    }
    if (maximum >= 0xE100) output[++count] = 0x1C200;
    output[10] = 0x9600;
    output[0] = count;
}

void __cdecl tapi_supported_flow_005ca380(std::uint32_t* configuration,
    const std::uint8_t* dcb, const std::uint8_t* properties) {
    auto* output = static_cast<volatile std::uint32_t*>(configuration);
    const auto supported = (*reinterpret_cast<const volatile std::uint32_t*>(properties + 0x40) >> 4) & 1;
    output[22] = 1;
    if (supported) output[22] = 3;
    const auto flags = *reinterpret_cast<const volatile std::uint32_t*>(dcb + 8);
    const auto control = (flags >> 12) & 3;
    const auto enabled = (flags & 4) != 0 && (control == 0 || control == 2);
    output[23] = supported && enabled ? 2u : 1u;
}

void __cdecl tapi_supported_parity_005ca3e0(std::uint32_t* configuration,
    const std::uint8_t* properties, const std::uint8_t* dcb) {
    auto* output = static_cast<volatile std::uint32_t*>(configuration);
    const auto supported = *reinterpret_cast<const volatile std::uint16_t*>(properties + 0x2A);
    output[24] = 0;
    if (supported & 0x400) output[24] = 1;
    if (supported & 0x800) output[24] |= 2;
    if (supported & 0x100) output[24] |= 4;
    if (supported & 0x200) output[24] |= 8;
    if (supported & 0x1000) output[24] |= 16;
    output[25] = 0;
    const auto selected = *reinterpret_cast<const volatile std::uint8_t*>(dcb + 0x13);
    if (selected == 2) output[25] = 1;
    else if (selected == 3) output[25] = 2;
    else if (selected == 0) output[25] = 4;
    else if (selected == 1) output[25] = 8;
    else if (selected == 4) output[25] = 16;
}

void __cdecl tapi_supported_stop_bits_005ca470(std::uint32_t* configuration,
    const std::uint8_t* properties, const std::uint8_t* dcb) {
    auto* output = static_cast<volatile std::uint32_t*>(configuration);
    const auto supported = *reinterpret_cast<const volatile std::uint16_t*>(properties + 0x2A);
    output[26] = 0;
    if (supported & 1) output[26] = 1;
    if (supported & 2) output[26] |= 2;
    if (supported & 4) output[26] |= 4;
    output[27] = 0;
    const auto selected = *reinterpret_cast<const volatile std::uint8_t*>(dcb + 0x14);
    if (selected == 0) output[27] = 1;
    else if (selected == 1) output[27] = 2;
    else if (selected == 2) output[27] = 4;
}

void __cdecl tapi_supported_flags_005ca4e0(std::uint32_t* configuration,
    const std::uint8_t* properties) {
    auto* output = static_cast<volatile std::uint32_t*>(configuration);
    const auto flags = *reinterpret_cast<const volatile std::uint32_t*>(properties + 0x40);
    output[28] = 0;
    if (flags & 2) output[28] = 1;
    if (flags & 1) output[28] |= 2;
    output[29] = 0;
    if (flags & 0x80) output[28] |= 2;
}

}

// === src/network/tapi_device_query.cpp ===
namespace nr2003::network {

NR_ASSERT_LAYOUT_32((sizeof(DCB) == 28 && sizeof(LINEEXTENSIONID) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(COMMPROP, dwProvSubType) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(COMMPROP, wSettableStopParity) == 0x2A), "");
NR_ASSERT_LAYOUT_32((offsetof(COMMPROP, wcProvChar) == 0x3C), "");
NR_ASSERT_LAYOUT_32((offsetof(LINEDEVCAPS, dwLineNameSize) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(LINEDEVCAPS, dwStringFormat) == 0x28), "");

namespace {

void clear_device_buffer(std::uint8_t* buffer) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(buffer);
    for (unsigned index = 0; index != 0x400; ++index) words[index] = 0;
}

std::int32_t __cdecl query_device_body(std::uint32_t device, std::uint8_t* output,
    std::uint8_t* frame) {
    auto& result = *reinterpret_cast<volatile std::int32_t*>(frame + 4);
    auto* line = frame + 8;
    auto* dcb = frame + 0x10;
    auto* extension = frame + 0x2C;
    auto* name = frame + 0x3C;
    auto* capabilities = frame + 0x7C;
    auto* properties = frame + 0x107C;
    auto* identity = frame + 0x207C;
    write_tapi_field(output, 0, device);
    result = 0;
    if (tapi_negotiate_version_006c127f(tapi_application_00f5759c, device,
            0x10004, 0x10004, output + 0xBC, extension) != 0) return 0;
    const auto version = read_tapi_field<std::uint32_t>(output, 0xBC);
    clear_device_buffer(capabilities);
    write_tapi_field(capabilities, 0, std::uint32_t{0x1000});
    if (tapi_get_device_caps_006c0694(tapi_application_00f5759c, device, version, 0, capabilities) != 0 ||
        !(*reinterpret_cast<const volatile std::uint8_t*>(capabilities + 0x34) & 1) ||
        !(*reinterpret_cast<const volatile std::uint8_t*>(capabilities + 0x3C) & 0x10) ||
        !(*reinterpret_cast<const volatile std::uint8_t*>(capabilities + 0xEC) & 8))
        return result;
    if (tapi_open_line_006c1321(tapi_application_00f5759c, device, line,
            version, 0, 0, 4, 0x10, nullptr) != 0) return result;
    clear_device_buffer(identity);
    write_tapi_field(identity, 0, std::uint32_t{0x1000});
    if (tapi_get_device_id_006c09ba(*reinterpret_cast<const volatile std::uint32_t*>(line),
            0, 0, 1, identity, tapi_comm_class_007539d4) == 0) {
        const auto offset = read_tapi_field<std::uint32_t>(identity, 0x14);
        const auto handle = reinterpret_cast<HANDLE>(read_tapi_field<std::uint32_t>(identity, offset));
        clear_device_buffer(properties);
        *reinterpret_cast<volatile HANDLE*>(frame + 0xC) = handle;
        write_tapi_field(properties, 0, std::uint16_t{0x1000});
        auto closing_handle = handle;
        if (GetCommProperties(handle, reinterpret_cast<COMMPROP*>(properties)) &&
            (read_tapi_field<std::uint32_t>(properties, 0x18) == 6 ||
             nr2003::core::windows_version_005cfeb2() >= 3) &&
            GetCommState(handle, reinterpret_cast<DCB*>(dcb))) {
            auto* configuration = reinterpret_cast<std::uint32_t*>(output + 0x44);
            tapi_supported_rates_005ca2d0(configuration, properties, capabilities);
            tapi_supported_flow_005ca380(configuration, dcb, properties + 0x3C);
            tapi_supported_parity_005ca3e0(configuration, properties, dcb);
            tapi_supported_stop_bits_005ca470(configuration, properties, dcb);
            tapi_supported_flags_005ca4e0(configuration, properties + 0x3C);
            const auto format = *reinterpret_cast<const volatile std::uint32_t*>(capabilities + 0x28);
            write_tapi_field(output, 0, device);
            if (format == 1) {
                auto length = read_tapi_field<std::uint32_t>(capabilities, 0x20);
                if (length >= 0x3F) length = 0x3F;
                auto* source = capabilities + read_tapi_field<std::uint32_t>(capabilities, 0x24);
                for (std::uint32_t word = 0; word != length / 4; ++word)
                    *reinterpret_cast<volatile std::uint32_t*>(name + word * 4) =
                        *reinterpret_cast<const volatile std::uint32_t*>(source + word * 4);
                for (std::uint32_t byte = length & ~3u; byte != length; ++byte)
                    *reinterpret_cast<volatile std::uint8_t*>(name + byte) =
                        *reinterpret_cast<const volatile std::uint8_t*>(source + byte);
                *reinterpret_cast<volatile std::uint8_t*>(name + length) = 0;
                unsigned index = 0;
                std::uint8_t character;
                do {
                    character = *reinterpret_cast<const volatile std::uint8_t*>(name + index);
                    *reinterpret_cast<volatile std::uint8_t*>(output + 4 + index) = character;
                    ++index;
                } while (character);
            }
            closing_handle = *reinterpret_cast<const volatile HANDLE*>(frame + 0xC);
            result = 1;
        }
        CloseHandle(closing_handle);
    }
    tapi_close_line_006bf5fc(*reinterpret_cast<const volatile std::uint32_t*>(line));
    return result;
}

}

std::int32_t __cdecl query_tapi_device_005c9340(std::uint32_t device, std::uint8_t* output) {
    alignas(8) std::uint8_t frame[0x307C];
    return query_device_body(device, output, frame);
}

}
