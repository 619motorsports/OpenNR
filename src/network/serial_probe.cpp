#include "serial_fields.h"

namespace nr2003::network {
// NR2003.exe 005CBC60, 450 bytes. The first incoming word becomes the handle.
__declspec(noinline) int __cdecl probe_serial_device_005cbc60(
    const char*, std::uint8_t*) {
    struct Frame { DCB dcb; COMMPROP properties; } frame;
    static_assert(sizeof(Frame) == 0x5C);
    static_assert(offsetof(Frame, properties) == 0x1C);
    struct Capture {
        HANDLE handle;
        const char* name;
        std::uint8_t* output;
        std::uint32_t baud, flags, properties;
        std::uint8_t parity, stop;
        int result;
    } volatile captured;
    captured.result = 0;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.name, eax
    }
    captured.handle = CreateFileA(captured.name, 0, 0, nullptr, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
    __asm {
        mov eax, captured.handle
        mov dword ptr [ebp + 8], eax
    }
    if (captured.handle == INVALID_HANDLE_VALUE) return 0;
    if (GetCommProperties(captured.handle, &frame.properties) == 0) goto close_handle;
    if (GetCommState(captured.handle, &frame.dcb) == 0) goto close_handle;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.output, eax
    }
    captured.baud = serial_field<std::uint32_t>(&frame.dcb, 4);
    serial_field<std::uint32_t>(captured.output, 4) = 3;
    serial_field<std::uint32_t>(captured.output, 8) = 0x9600;
    serial_field<std::uint32_t>(captured.output, 12) = 0xE100;
    serial_field<std::uint32_t>(captured.output, 16) = 0x1C200;
    serial_field<std::uint32_t>(captured.output, 0) =
        captured.baud == 0x9600 || captured.baud == 0xE100 || captured.baud == 0x1C200 ? captured.baud : 0x9600;
    captured.flags = serial_field<std::uint32_t>(&frame.dcb, 8);
    serial_field<std::uint32_t>(captured.output, 20) = 3;
    serial_field<std::uint32_t>(captured.output, 24) =
        (captured.flags & 4u) && (((captured.flags >> 12) & 3u) == 0 || ((captured.flags >> 12) & 3u) == 2) ? 2 : 1;
    captured.properties = serial_field<std::uint32_t>(&frame.properties, 42);
    serial_field<std::uint32_t>(captured.output, 28) = 0;
    if (captured.properties & 0x400u) serial_field<std::uint32_t>(captured.output, 28) = 1;
    if (captured.properties & 0x800u) serial_field<std::uint32_t>(captured.output, 28) |= 2;
    if (captured.properties & 0x100u) serial_field<std::uint32_t>(captured.output, 28) |= 4;
    if (captured.properties & 0x200u) serial_field<std::uint32_t>(captured.output, 28) |= 8;
    if (captured.properties & 0x1000u) serial_field<std::uint32_t>(captured.output, 28) |= 16;
    captured.parity = serial_field<std::uint8_t>(&frame.dcb, 19);
    serial_field<std::uint32_t>(captured.output, 32) = 0;
    switch (captured.parity) {
    case 2: serial_field<std::uint32_t>(captured.output, 32) = 1; break;
    case 3: serial_field<std::uint32_t>(captured.output, 32) = 2; break;
    case 0: serial_field<std::uint32_t>(captured.output, 32) = 4; break;
    case 1: serial_field<std::uint32_t>(captured.output, 32) = 8; break;
    case 4: serial_field<std::uint32_t>(captured.output, 32) = 16; break;
    }
    serial_field<std::uint32_t>(captured.output, 36) = 0;
    if (captured.properties & 1u) serial_field<std::uint32_t>(captured.output, 36) = 1;
    if (captured.properties & 2u) serial_field<std::uint32_t>(captured.output, 36) |= 2;
    if (captured.properties & 4u) serial_field<std::uint32_t>(captured.output, 36) |= 4;
    captured.stop = serial_field<std::uint8_t>(&frame.dcb, 20);
    serial_field<std::uint32_t>(captured.output, 40) = 0;
    switch (captured.stop) {
    case 0: serial_field<std::uint32_t>(captured.output, 40) = 1; break;
    case 1: serial_field<std::uint32_t>(captured.output, 40) = 2; break;
    case 2: serial_field<std::uint32_t>(captured.output, 40) = 4; break;
    }
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.handle, eax
    }
    captured.result = 1;
close_handle:
    if (CloseHandle(captured.handle) == 0) return 0;
    return captured.result;
}
}
