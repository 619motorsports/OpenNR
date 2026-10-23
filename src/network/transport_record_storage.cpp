#include "serial_transport.h"
#include "loopback.h"

namespace nr2003::network {
// Main: four ACD-byte serial records and two 633-byte loopback records.
std::uint8_t serial_storage_00f575e8[0x2B34]{};
std::uint8_t loopback_client_data_00f5bc00[0x633]{};
std::uint8_t loopback_server_data_00f5c288[0x633]{};
static_assert(sizeof(serial_storage_00f575e8) == 4 * 0xACD);
static_assert(sizeof(loopback_client_data_00f5bc00) == 0x632 + 1);
static_assert(sizeof(loopback_server_data_00f5c288) == 0x632 + 1);
}
