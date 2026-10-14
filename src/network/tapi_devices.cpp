#include "tapi_devices.h"

namespace nr2003::network {

std::int32_t __cdecl enumerate_tapi_devices_005c87d0() {
    if (!static_cast<volatile std::uint8_t&>(tapi_initialized_00f57599)) return 0;
    auto& total = static_cast<volatile std::uint32_t&>(tapi_device_count_00f575a0);
    auto& accepted = static_cast<volatile std::uint32_t&>(tapi_accepted_devices_00f575a4);
    auto hardware_count = total;
    accepted = 0;
    std::uint32_t slot = 0;
    for (std::uint32_t device = 0; device < hardware_count; ++device) {
        const auto offset = slot * 0xC0;
        if (query_tapi_device_005c9340(device, tapi_device_storage_00f54300 + offset) == 1)
            accepted = accepted + 1;
        hardware_count = total;
        if (device + 1 < hardware_count) slot = accepted;
    }
    for (unsigned index = 0; index != 4; ++index)
        *reinterpret_cast<volatile std::uint8_t*>(&tapi_record_storage_00f54908[index][8]) = 0;
    static_cast<volatile std::uint8_t&>(tapi_devices_ready_00f57598) = 1;
    return 1;
}

void __cdecl reset_tapi_devices_005c8850() {
    if (static_cast<volatile std::uint8_t&>(tapi_disabled_00f575ac) == 0) {
        static_cast<volatile std::uint32_t&>(tapi_accepted_devices_00f575a4) = 0;
        static_cast<volatile std::uint8_t&>(tapi_devices_ready_00f57598) = 0;
    }
}

std::uint32_t __cdecl tapi_available_devices_005ca230() {
    const auto disabled = static_cast<volatile std::uint8_t&>(tapi_disabled_00f575ac);
    const auto count = static_cast<volatile std::uint32_t&>(tapi_accepted_devices_00f575a4);
    return disabled ? 0 : count;
}

std::int32_t __cdecl tapi_device_name_005ca250(std::uint32_t index, void* output) {
    if (index >= tapi_available_devices_005ca230()) return 0;
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(
        tapi_device_storage_00f54300 + index * 0xC0 + 4);
    auto* target = static_cast<volatile std::uint32_t*>(output);
    for (unsigned word = 0; word != 16; ++word) target[word] = source[word];
    return 1;
}

std::int32_t __cdecl tapi_device_configuration_005ca290(std::uint32_t index, void* output) {
    if (index >= tapi_available_devices_005ca230()) return 0;
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(
        tapi_device_storage_00f54300 + index * 0xC0 + 0x44);
    auto* target = static_cast<volatile std::uint32_t*>(output);
    for (unsigned word = 0; word != 30; ++word) target[word] = source[word];
    return 1;
}

}
