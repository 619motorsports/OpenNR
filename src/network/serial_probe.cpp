#include "../platform/msvc_alias.h"
#include "serial_fields.h"

namespace nr2003::network {
// Main 005CBC60 and Server 005CB770 use the same query and output layout.
int __cdecl probe_serial_device_005cbc60(const char* name, std::uint8_t* output) {
    struct Frame { DCB dcb; COMMPROP properties; } frame;
    NR_ASSERT_LAYOUT_32((sizeof(Frame) == 0x5c && offsetof(Frame, properties) == 0x1c), "");
    const auto handle = CreateFileA(name, 0, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    if (handle == INVALID_HANDLE_VALUE) return 0;

    const bool queried = GetCommProperties(handle, &frame.properties) && GetCommState(handle, &frame.dcb);
    if (queried) {
        const auto set = [output](unsigned offset, std::uint32_t value) {
            serial_field<std::uint32_t>(output, offset) = value;
        };
        set(4, 3);
        set(8, 38400);
        set(12, 57600);
        set(16, 115200);
        const auto baud = frame.dcb.BaudRate;
        set(0, baud == 38400 || baud == 57600 || baud == 115200 ? baud : 38400);
        set(20, 3);
        const auto rts = frame.dcb.fRtsControl;
        set(24, frame.dcb.fOutxCtsFlow && (rts == RTS_CONTROL_DISABLE || rts == RTS_CONTROL_HANDSHAKE) ? 2 : 1);
        const auto properties = frame.properties.wSettableStopParity;
        set(28, ((properties & 0x0300u) >> 6) | ((properties & 0x0c00u) >> 10) | ((properties & 0x1000u) >> 8));
        constexpr std::uint32_t parity_bits[]{4, 8, 1, 2, 16};
        const auto parity = frame.dcb.Parity;
        set(32, parity < sizeof parity_bits / sizeof *parity_bits ? parity_bits[parity] : 0);
        set(36, properties & 7u);
        const auto stop = frame.dcb.StopBits;
        set(40, stop <= TWOSTOPBITS ? 1u << stop : 0);
    }
    return CloseHandle(handle) && queried;
}

} // namespace nr2003::network
