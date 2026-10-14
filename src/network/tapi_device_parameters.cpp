#include "tapi_devices.h"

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
