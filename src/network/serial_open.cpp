#include "serial_fields.h"

namespace nr2003::network {
static_assert(sizeof(DCB) == 28);
static_assert(sizeof(COMMTIMEOUTS) == 20);

// NR2003.exe 005CAE00, 191 bytes. Retain each partial DCB update before a rejected setting.
__declspec(noinline) int __cdecl configure_serial_dcb_005cae00(const std::uint8_t* input, DCB* output) {
    auto* configuration = const_cast<std::uint8_t*>(input);
    serial_field<std::uint8_t>(output, 0x12) = 8;
    const auto baud = serial_field<std::uint32_t>(configuration, 0x11);
    if (baud != 0x9600 && baud != 0xE100 && baud != 0x1C200) return 0;
    auto bits = serial_field<std::uint32_t>(output, 8);
    const auto flow = serial_field<std::uint32_t>(configuration, 0x15);
    bits = (bits & 0xFFFFFC97u) | 0x10u;
    serial_field<std::uint32_t>(output, 4) = baud;
    serial_field<std::uint32_t>(output, 8) = bits;
    if (flow == 2) bits = (bits & 0xFFFFEFFFu) | 0x2004u;
    else {
        if (flow != 1) return 0;
        bits = (bits & 0xFFFFDFFBu) | 0x1000u;
    }
    serial_field<std::uint32_t>(output, 8) = bits;
    bits &= 0xFFFFFFFDu;
    serial_field<std::uint32_t>(output, 8) = bits;
    switch (serial_field<std::uint32_t>(configuration, 0x19)) {
    case 1: serial_field<std::uint8_t>(output, 0x13) = 2; break;
    case 2: serial_field<std::uint8_t>(output, 0x13) = 3; break;
    case 4: serial_field<std::uint8_t>(output, 0x13) = 0; break;
    case 8: serial_field<std::uint8_t>(output, 0x13) = 1; break;
    default: return 0;
    }
    switch (serial_field<std::uint32_t>(configuration, 0x1D)) {
    case 1: serial_field<std::uint8_t>(output, 0x14) = 0; return 1;
    case 2: serial_field<std::uint8_t>(output, 0x14) = 1; return 1;
    case 4: serial_field<std::uint8_t>(output, 0x14) = 2; return 1;
    default: return 0;
    }
}

// NR2003.exe 005CABF0, 524 bytes. Normal cdecl copies require DF clear.
__declspec(noinline) int __cdecl open_serial_object_005cabf0(
    SocketObject*, const std::uint8_t*) {
    struct Frame { char name[16]; COMMTIMEOUTS timeouts; DCB dcb; } frame;
    static_assert(sizeof(Frame) == 64);
    static_assert(offsetof(Frame, timeouts) == 16 && offsetof(Frame, dcb) == 36);
    struct Capture {
        std::uint8_t* configuration;
        std::uint8_t* source;
        std::uint8_t* data;
        SocketObject* object;
        void* target;
        std::uint32_t index, count;
        HANDLE handle;
        std::uint8_t character;
        std::uint32_t value, parity, stop, baud;
    } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.configuration, eax
    }
    if (serial_field<std::uint8_t>(captured.configuration, 0) == 1) {
        captured.index = serial_field<std::uint32_t>(captured.configuration, 1);
        captured.count = serial_count_005cbbd0();
        if (captured.index >= captured.count) return 0;
        captured.source = &serial_devices_00f5a120[0][0] + captured.index * 0x31;
    } else captured.source = captured.configuration + 1;
    captured.index = 0;
    do {
        captured.character = serial_field<std::uint8_t>(captured.source, captured.index);
        serial_field<std::uint8_t>(&frame, captured.index) = captured.character;
        ++captured.index;
    } while (captured.character != 0);
    captured.handle = CreateFileA(frame.name, 0xC0000000u, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.object, eax
    }
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    serial_field<HANDLE>(captured.data, 0x72) = captured.handle;
    if (captured.handle == INVALID_HANDLE_VALUE) return 0;
    if (GetCommTimeouts(serial_field<HANDLE>(captured.data, 0x72), &frame.timeouts) == 0) goto close_handle;
    captured.target = captured.data + 0x5C;
    __asm {
        lea esi, frame.timeouts
        mov edi, captured.target
        mov ecx, 5
        rep movsd
    }
    serial_field<std::uint32_t>(&frame.timeouts, 0) = 0xFFFFFFFFu;
    serial_field<std::uint32_t>(&frame.timeouts, 4) = 0;
    serial_field<std::uint32_t>(&frame.timeouts, 8) = 0;
    serial_field<std::uint32_t>(&frame.timeouts, 12) = 0;
    serial_field<std::uint32_t>(&frame.timeouts, 16) = 0;
    if (SetCommTimeouts(serial_field<HANDLE>(captured.data, 0x72), &frame.timeouts) == 0) goto close_handle;
    serial_field<std::uint32_t>(&frame.dcb, 0) = 0;
    __asm {
        lea edi, frame.dcb
        add edi, 4
        mov ecx, 6
        xor eax, eax
        rep stosd
    }
    if (GetCommState(serial_field<HANDLE>(captured.data, 0x72), &frame.dcb) == 0) goto restore_timeouts;
    captured.target = captured.data + 0x40;
    __asm {
        lea esi, frame.dcb
        mov edi, captured.target
        mov ecx, 7
        rep movsd
    }
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.configuration, eax
    }
    if (configure_serial_dcb_005cae00(captured.configuration, &frame.dcb) != 1) goto restore_timeouts;
    if (SetCommState(serial_field<HANDLE>(captured.data, 0x72), &frame.dcb) == 0) goto restore_timeouts;
    captured.value = serial_field<std::uint32_t>(&frame.dcb, 4);
    serial_field<std::uint32_t>(captured.data, 0xB) = captured.value;
    captured.character = serial_field<std::uint8_t>(&frame.dcb, 0x14);
    serial_field<std::uint32_t>(captured.data, 0xF) = captured.character == 0 ? 1 : 2;
    captured.character = serial_field<std::uint8_t>(&frame.dcb, 0x13);
    serial_field<std::uint32_t>(captured.data, 0x13) = captured.character == 0 ? 0 : 1;
    captured.parity = serial_field<std::uint32_t>(captured.data, 0x13);
    captured.stop = serial_field<std::uint32_t>(captured.data, 0xF);
    captured.baud = serial_field<std::uint32_t>(captured.data, 0xB);
    captured.value = tapi_transfer_window_005caf80(captured.baud, captured.stop, captured.parity, 2);
    serial_field<std::uint32_t>(captured.data, 0x17) = captured.value;
    captured.parity = serial_field<std::uint32_t>(captured.data, 0x13);
    captured.stop = serial_field<std::uint32_t>(captured.data, 0xF);
    captured.baud = serial_field<std::uint32_t>(captured.data, 0xB);
    captured.value = tapi_transfer_window_005caf80(captured.baud, captured.stop, captured.parity, 2);
    serial_field<std::uint32_t>(captured.data, 0x1B) = captured.value;
    SetCommMask(serial_field<HANDLE>(captured.data, 0x72), 0x1FF);
    return 1;
restore_timeouts:
    SetCommTimeouts(serial_field<HANDLE>(captured.data, 0x72), reinterpret_cast<COMMTIMEOUTS*>(captured.data + 0x5C));
close_handle:
    CloseHandle(serial_field<HANDLE>(captured.data, 0x72));
    return 0;
}
}
