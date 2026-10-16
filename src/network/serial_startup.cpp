#include "serial_fields.h"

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
