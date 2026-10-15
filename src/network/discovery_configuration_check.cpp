#include "discovery_configuration.h"
#include <cstdio>
#include <cstring>

namespace nr2003::network {

bool check_discovery_configuration() {
    unsigned char saved_fpu[108];
    __asm { lea eax, saved_fpu
        fnsave [eax] }
    const auto saved_error = GetLastError();
    bool okay = true;
    const auto saved_ready = discovery_config_ready_00f5bb40;
    const auto saved_override = discovery_port_override_00f5bbd8;
    const auto saved_port = discovery_target_port_00f5bbe0;
    const auto saved_target = discovery_target_00f5bbdc;
    const auto saved_address = discovery_target_address_00f5a370;
    char saved_text[128];
    std::memcpy(saved_text, discovery_target_text_00f5bb58, sizeof(saved_text));
    std::uint32_t saved_send, saved_request, saved_interval, saved_request_interval;
    std::memcpy(&saved_send, &discovery_send_frequency_00753b5c, 4);
    std::memcpy(&saved_request, &discovery_request_frequency_00f5bb50, 4);
    std::memcpy(&saved_interval, const_cast<const float*>(&discovery_interval_00753b54), 4);
    std::memcpy(&saved_request_interval, &discovery_request_interval_00753b58, 4);
    discovery_target_text_00f5bb58[0] = 0;
    discovery_port_override_00f5bbd8 = 0;
    const std::uint32_t cases[][3] = {
        {0x00000000, 0x40800000, 0x00000000},
        {0x80000000, 0x40800000, 0x80000000},
        {0x00000001, 0x40800000, 0x41200000},
        {0x3F800000, 0x40800000, 0x41200000},
        {0x40800000, 0x40800000, 0x41200000},
        {0x41200000, 0x41200000, 0x41200000},
        {0xC0800000, 0x40800000, 0xC0800000},
        {0x7F800000, 0x7F800000, 0x7F800000},
        {0xFF800000, 0x40800000, 0xFF800000},
        {0x7FC12345, 0x7FC12345, 0x7FC12345},
        {0x7F812345, 0x7F812345, 0x7F812345}
    };
    unsigned case_index = 0;
    for (const auto& entry : cases) {
        std::memcpy(&discovery_send_frequency_00753b5c, &entry[0], 4);
        std::memcpy(&discovery_request_frequency_00f5bb50, &entry[0], 4);
        discovery_config_ready_00f5bb40 = 0;
        discovery_target_00f5bbdc = 0xDEADBEEF;
        configure_discovery_005cca20();
        std::uint32_t interval, request_interval;
        std::memcpy(&interval, const_cast<const float*>(&discovery_interval_00753b54), 4);
        std::memcpy(&request_interval, &discovery_request_interval_00753b58, 4);
        if (interval != entry[1] || request_interval != entry[2] || discovery_config_ready_00f5bb40 != 1 ||
            discovery_target_00f5bbdc != 0 || std::memcmp(&saved_address, &discovery_target_address_00f5a370, sizeof(saved_address)) != 0) {
            std::fprintf(stderr, "Discovery configuration case %u input %08X: intervals %08X/%08X, expected %08X/%08X; ready %u, target %08X, address_changed %u.\n",
                case_index, entry[0], interval, request_interval, entry[1], entry[2],
                static_cast<unsigned>(discovery_config_ready_00f5bb40), discovery_target_00f5bbdc,
                static_cast<unsigned>(std::memcmp(&saved_address, &discovery_target_address_00f5a370, sizeof(saved_address)) != 0));
            okay = false;
        }
        ++case_index;
    }
    const auto default_port = discovery_port_005c6b20();
    const std::uint32_t ports[] = {0, 1, 0xFFFF, 0x10000, 0xFFFFFFFF};
    for (const auto port : ports) {
        discovery_port_override_00f5bbd8 = port;
        configure_discovery_005cca20();
        const auto expected = port > 0 && port <= 0xFFFF ? port : default_port;
        if (discovery_target_port_00f5bbe0 != expected) {
            std::fprintf(stderr, "Discovery port override %08X: got %04X, expected %04X.\n",
                port, static_cast<unsigned>(discovery_target_port_00f5bbe0), expected);
            okay = false;
        }
    }
    if (GetLastError() != saved_error) {
        std::fprintf(stderr, "Discovery configuration changed the native last error.\n");
        okay = false;
    }
    discovery_config_ready_00f5bb40 = saved_ready;
    discovery_port_override_00f5bbd8 = saved_override;
    discovery_target_port_00f5bbe0 = saved_port;
    discovery_target_00f5bbdc = saved_target;
    discovery_target_address_00f5a370 = saved_address;
    std::memcpy(discovery_target_text_00f5bb58, saved_text, sizeof(saved_text));
    std::memcpy(&discovery_send_frequency_00753b5c, &saved_send, 4);
    std::memcpy(&discovery_request_frequency_00f5bb50, &saved_request, 4);
    std::memcpy(const_cast<float*>(&discovery_interval_00753b54), &saved_interval, 4);
    std::memcpy(&discovery_request_interval_00753b58, &saved_request_interval, 4);
    SetLastError(saved_error);
    __asm { lea eax, saved_fpu
        frstor [eax] }
    return okay;
}

}
