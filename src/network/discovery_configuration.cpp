#include "discovery_configuration.h"
#include "tapi_fields.h"
#include "physics/track_initialization.h"

namespace nr2003::network {

using nr::physics::track_zero_006ea454;
using nr::physics::track_constant_006ea478;

void __cdecl configure_discovery_005cca20() {
    static_cast<volatile std::uint16_t&>(discovery_target_port_00f5bbe0) = discovery_port_005c6b20();
    const auto port = static_cast<std::int32_t>(static_cast<volatile std::uint32_t&>(discovery_port_override_00f5bbd8));
    if (port > 0 && port <= 0xFFFF)
        static_cast<volatile std::uint16_t&>(discovery_target_port_00f5bbe0) = static_cast<std::uint16_t>(port);
    const auto first = static_cast<volatile char&>(discovery_target_text_00f5bb58[0]);
    discovery_target_00f5bbdc = 0;
    if (first != 0) {
        auto* target = const_cast<std::uint32_t*>(&discovery_target_00f5bbdc);
        if (parse_ipv4_005c8050(target, discovery_target_text_00f5bb58, nullptr) != 0 ||
            resolve_discovery_host_005c8120(target, discovery_target_text_00f5bb58) != 0) {
            const auto target_port = static_cast<volatile std::uint16_t&>(discovery_target_port_00f5bbe0);
            auto* address = reinterpret_cast<std::uint8_t*>(&discovery_target_address_00f5a370);
            write_tapi_field(address, 0, std::uint32_t{0});
            write_tapi_field(address, 4, std::uint32_t{0});
            write_tapi_field(address, 0, std::uint16_t{2});
            write_tapi_field(address, 8, std::uint32_t{0});
            write_tapi_field(address, 12, std::uint32_t{0});
            const auto native_port = network_native_short_006c37ca(target_port);
            const auto ip = discovery_target_00f5bbdc;
            write_tapi_field(address, 2, native_port);
            write_tapi_field(address, 4, network_native_long_006c37d6(ip));
        }
    }
    __asm {
        fld dword ptr discovery_send_frequency_00753b5c
        fcomp dword ptr discovery_minimum_interval_006e9804
        mov eax, dword ptr discovery_send_frequency_00753b5c
        mov dword ptr discovery_interval_00753b54, eax
        fnstsw ax
        test ah, 5
        jp discovery_configuration_interval_done
        mov dword ptr discovery_interval_00753b54, 40800000h
    discovery_configuration_interval_done:
        fld dword ptr discovery_request_frequency_00f5bb50
        fcomp dword ptr track_zero_006ea454
        mov ecx, dword ptr discovery_request_frequency_00f5bb50
        mov byte ptr discovery_config_ready_00f5bb40, 1
        mov dword ptr discovery_request_interval_00753b58, ecx
        fnstsw ax
        and eax, 4100h
        jnz discovery_configuration_done
        fld dword ptr discovery_request_frequency_00f5bb50
        fcomp dword ptr track_constant_006ea478
        fnstsw ax
        test ah, 5
        jp discovery_configuration_done
        mov dword ptr discovery_request_interval_00753b58, 41200000h
    discovery_configuration_done:
    }
}

}
