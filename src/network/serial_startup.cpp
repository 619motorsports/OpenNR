#include "serial_fields.h"

#include <cstring>

#if !defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::network {
// NR2003.exe 005CA800, 340 bytes. Each accepted probe increments the live count after its name DWORD store.
__declspec(noinline) int __cdecl begin_serial_005ca800() {
    struct Capture { std::uint32_t disabled, count, word; std::uint8_t byte; int result; } volatile captured;
    captured.disabled = serial_disabled_00f5a214;
    serial_device_count_00f5a218 = 0;
    if (captured.disabled == 0) {
        captured.result = probe_serial_device_005cbc60(serial_probe_com1_00753aa4, &serial_devices_00f5a120[0][5]);
        captured.count = serial_device_count_00f5a218;
        if (captured.result == 1) {
            captured.word = serial_field<std::uint32_t>(serial_name_com1_00753aac, 0);
            serial_field<std::uint32_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31) = captured.word;
            captured.byte = serial_field<std::uint8_t>(serial_name_com1_00753aac, 4);
            serial_device_count_00f5a218 = captured.count + 1;
            serial_field<std::uint8_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31 + 4) = captured.byte;
            ++captured.count;
        }
        captured.result = probe_serial_device_005cbc60(serial_probe_com2_00753ab4,
            &serial_devices_00f5a120[0][0] + captured.count * 0x31 + 5);
        captured.count = serial_device_count_00f5a218;
        if (captured.result == 1) {
            captured.word = serial_field<std::uint32_t>(serial_name_com2_00753abc, 0);
            serial_field<std::uint32_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31) = captured.word;
            captured.byte = serial_field<std::uint8_t>(serial_name_com2_00753abc, 4);
            serial_device_count_00f5a218 = captured.count + 1;
            serial_field<std::uint8_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31 + 4) = captured.byte;
            ++captured.count;
        }
        captured.result = probe_serial_device_005cbc60(serial_probe_com3_00753ac4,
            &serial_devices_00f5a120[0][0] + captured.count * 0x31 + 5);
        captured.count = serial_device_count_00f5a218;
        if (captured.result == 1) {
            captured.word = serial_field<std::uint32_t>(serial_name_com3_00753acc, 0);
            serial_field<std::uint32_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31) = captured.word;
            captured.byte = serial_field<std::uint8_t>(serial_name_com3_00753acc, 4);
            serial_device_count_00f5a218 = captured.count + 1;
            serial_field<std::uint8_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31 + 4) = captured.byte;
            ++captured.count;
        }
        captured.result = probe_serial_device_005cbc60(serial_probe_com4_00753ad4,
            &serial_devices_00f5a120[0][0] + captured.count * 0x31 + 5);
        if (captured.result == 1) {
            captured.count = serial_device_count_00f5a218;
            captured.word = serial_field<std::uint32_t>(serial_name_com4_00753adc, 0);
            serial_field<std::uint32_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31) = captured.word;
            captured.byte = serial_field<std::uint8_t>(serial_name_com4_00753adc, 4);
            serial_device_count_00f5a218 = captured.count + 1;
            serial_field<std::uint8_t>(&serial_devices_00f5a120[0][0], captured.count * 0x31 + 4) = captured.byte;
        }
    }
    for (std::uint32_t offset = 0; offset < 0x2B34; offset += 0xACD)
        serial_field<std::uint8_t>(serial_storage_00f575e8, offset + 8) = 0;
    serial_started_00f5a20c = 1;
    return 1;
}
// NR2003.exe 005CA960, 13 bytes.
__declspec(noinline) void __cdecl end_serial_005ca960() {
    serial_device_count_00f5a218 = 0;
    serial_started_00f5a20c = 0;
}
}
#else

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
auto* const serial_state = server_zero_state_00760000 + (0x00f5927c - 0x00760000);
auto* const serial_rows = serial_state - 0xec;
using network::serial_field;
}

void __cdecl enable_serial_005ca2f0() {
    serial_field<std::uint32_t>(serial_state, 8) = 0;
}

void __cdecl disable_serial_005ca300() {
    serial_field<std::uint32_t>(serial_state, 8) = 1;
}

// Server 005CA310. 005CB770 matches the Main probe.
int __cdecl begin_serial_005ca310() {
    const auto disabled = serial_field<std::uint32_t>(serial_state, 8);
    auto& count = serial_field<std::uint32_t>(serial_state, 12);
    count = 0;
    if (!disabled) {
        constexpr char ports[][5]{"COM1", "COM2", "COM3", "COM4"};
        auto row_index = 0u;
        for (const auto& port : ports) {
            const auto result = network::probe_serial_device_005cbc60(port, serial_rows + row_index * 0x31 + 5);
            row_index = count;
            if (result == 1) {
                auto* const row = serial_rows + row_index * 0x31;
                std::memcpy(row, port, 4);
                count = ++row_index;
                serial_field<std::uint8_t>(row, 4) = 0;
            }
        }
    }
    auto* const objects = server_zero_state_00760000 + (0x00f56660 - 0x00760000);
    for (unsigned offset = 0; offset < 0x2b34; offset += 0xacd)
        serial_field<std::uint8_t>(objects, offset) = 0;
    serial_field<std::uint8_t>(serial_state, 0) = 1;
    return 1;
}

void __cdecl end_serial_005ca470() {
    serial_field<std::uint32_t>(serial_state, 12) = 0;
    serial_field<std::uint8_t>(serial_state, 0) = 0;
}

} // namespace nr2003::server
#endif
