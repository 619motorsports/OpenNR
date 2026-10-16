#include "serial_transport.h"

namespace nr2003::network {
SocketObject serial_objects_00f575b4[4]{};
std::uint8_t serial_devices_00f5a120[4][0x31]{};
volatile std::uint8_t serial_started_00f5a20c{};
volatile std::uint32_t serial_disabled_00f5a214{}, serial_device_count_00f5a218{};
char serial_probe_com1_00753aa4[5] = "COM1", serial_name_com1_00753aac[5] = "COM1";
char serial_probe_com2_00753ab4[5] = "COM2", serial_name_com2_00753abc[5] = "COM2";
char serial_probe_com3_00753ac4[5] = "COM3", serial_name_com3_00753acc[5] = "COM3";
char serial_probe_com4_00753ad4[5] = "COM4", serial_name_com4_00753adc[5] = "COM4";
char serial_not_identity_00753a3c[17] = "Not an ID string";
char serial_name_format_00753ae4[7] = "COMM%d";
SerialDispatch serial_dispatch_00753a50{{
    {reinterpret_cast<void*>(serial_first_parameter_005cafc0), reinterpret_cast<void*>(serial_second_parameter_005cafd0)},
    serial_progress_005cafe0, serial_state_005cb000, serial_send_capacity_005cb010, serial_receive_size_005cb030,
    serial_send_interval_005cb050, serial_receive_interval_005cb070,
    write_serial_header_005cb090, read_serial_header_005cb0c0,
    serial_send_buffer_005cb150, serial_receive_buffer_005cb160,
    begin_serial_connection_005cb170, close_serial_connection_005cb1b0, force_close_serial_connection_005cb210,
    reinterpret_cast<SocketPredicate>(serial_ready_005cb260), send_serial_005cb280, receive_serial_005cb560,
    first_serial_tick_005cb8c0, second_serial_tick_005cb9d0}, serial_name_005caa90};
}
