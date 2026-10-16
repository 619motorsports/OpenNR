#include "serial_fields.h"

namespace nr2003::network {
// NR2003.exe 005CAAC0, 292 bytes. Public cdecl entry requires DF clear.
__declspec(noinline) int __cdecl create_serial_object_005caac0(
    SocketObject**, const std::uint8_t*) {
    struct Capture {
        SocketObject* object;
        std::uint8_t* data;
        const std::uint8_t* configuration;
        SocketObject** output;
        HANDLE event;
        std::int32_t result;
    } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.output, eax
    }
    *captured.output = nullptr;
    captured.object = acquire_serial_object_005cbb40();
    if (captured.object == nullptr) return 0;
    captured.event = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    serial_field<HANDLE>(captured.data, 0x8C) = captured.event;
    if (captured.event == nullptr) return 0;
    __asm {
        mov eax, dword ptr [ebp + 0Ch]
        mov captured.configuration, eax
    }
    captured.result = open_serial_object_005cabf0(captured.object, captured.configuration);
    if (captured.result != 1) {
        captured.data = serial_field<std::uint8_t*>(captured.object, 8);
        CloseHandle(serial_field<HANDLE>(captured.data, 0x8C));
        serial_field<HANDLE>(captured.data, 0x8C) = nullptr;
        return 0;
    }
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    serial_field<std::uint32_t>(captured.object, 0) = 3;
    serial_field<std::uint8_t>(captured.data, 0x70) = 0;
    serial_field<std::uint8_t>(captured.data, 8) = 1;
    serial_field<std::uint8_t>(captured.data, 9) = 0;
    serial_field<std::uint32_t>(captured.data, 0) = 0;
    serial_field<std::uint32_t>(captured.data, 4) = 0;
    serial_field<std::uint8_t>(captured.data, 10) = 0;
    serial_field<std::uint8_t>(captured.data, 0x77) = 0;
    serial_field<std::uint32_t>(captured.data, 0x78) = 0;
    serial_field<std::uint32_t>(captured.data, 0x7C) = 0;
    serial_field<std::uint32_t>(captured.data, 0x80) = 0;
    serial_field<std::uint32_t>(captured.data, 0x84) = 0;
    serial_field<HANDLE>(captured.data, 0x88) = serial_field<HANDLE>(captured.data, 0x8C);
    serial_field<std::uint32_t>(captured.data, 0x494) = 0;
    serial_field<std::uint32_t>(captured.data, 0x498) = 0;
    serial_field<std::uint32_t>(captured.data, 0x49C) = 0;
    serial_field<std::uint32_t>(captured.data, 0x4A0) = 0;
    serial_field<std::uint32_t>(captured.data, 0x4A4) = 0;
    serial_field<std::uint32_t>(captured.data, 0x490) = 0;
    serial_field<SerialDispatch*>(captured.object, 4) = &serial_dispatch_00753a50;
    __asm {
        mov edi, captured.data
        add edi, 090h
        mov ecx, 0100h
        or eax, -1
        rep stosd
    }
    serial_field<std::uint32_t>(captured.data, 0x8A8) = 0;
    serial_field<std::uint32_t>(captured.data, 0x8B5) = 0;
    serial_field<std::uint32_t>(captured.data, 0x8B9) = 0;
    serial_field<std::uint8_t>(captured.data, 0x8B4) = 0;
    __asm {
        mov edi, captured.data
        add edi, 04a8h
        mov ecx, 0100h
        or eax, -1
        rep stosd
        mov edi, captured.data
        add edi, 01fh
        mov esi, captured.configuration
        mov ecx, 8
        rep movsd
        mov eax, dword ptr [ebp + 8]
        mov captured.output, eax
        movsb
    }
    *captured.output = captured.object;
    return 1;
}

// NR2003.exe 005CA970, 125 bytes. Keep its receiver/header captures across packet initialization.
__declspec(noinline) int __cdecl create_serial_client_005ca970(
    SocketObject** output, const std::uint8_t* configuration) {
    struct Capture { SocketObject** output; std::uint8_t* data; std::uint8_t* header; int result; std::uint8_t low; } volatile captured;
    captured.output = output;
    captured.result = create_serial_object_005caac0(captured.output, configuration);
    if (captured.result != 1) return captured.result;
    captured.data = serial_field<std::uint8_t*>(*captured.output, 8);
    captured.header = captured.data + 0xABD;
    serial_field<std::uint8_t>(captured.data, 0x71) = 0;
    set_packet_count_005c3670(captured.header, 0x11);
    captured.low = serial_field<std::uint8_t>(captured.header, 0);
    serial_field<std::uint16_t>(captured.header, 2) = 0x2222;
    serial_field<std::uint16_t>(captured.header, 0) = static_cast<std::uint16_t>(captured.low | 0x2200u);
    serial_field<std::uint16_t>(captured.header, 4) = serial_field<std::uint16_t>(captured.data, 0x1B);
    serial_field<std::uint16_t>(captured.header, 6) = serial_field<std::uint16_t>(captured.data, 0x17);
    serial_field<std::uint16_t>(captured.header, 8) = serial_field<std::uint16_t>(captured.data, 0x1B);
    serial_field<std::uint16_t>(captured.header, 10) = serial_field<std::uint16_t>(captured.data, 0x17);
    serial_field<std::uint16_t>(captured.header, 12) = 0x200;
    serial_field<std::uint16_t>(captured.header, 14) = 0x200;
    return captured.result;
}

// NR2003.exe 005CAA00, 124 bytes. Server packet limits reverse the client-side WORD sources.
__declspec(noinline) int __cdecl create_serial_server_005caa00(
    SocketObject** output, const std::uint8_t* configuration) {
    struct Capture { SocketObject** output; std::uint8_t* data; std::uint8_t* header; int result; std::uint8_t low; } volatile captured;
    captured.output = output;
    captured.result = create_serial_object_005caac0(captured.output, configuration);
    if (captured.result != 1) return captured.result;
    captured.data = serial_field<std::uint8_t*>(*captured.output, 8);
    captured.header = captured.data + 0xABD;
    serial_field<std::uint8_t>(captured.data, 0x71) = static_cast<std::uint8_t>(captured.result);
    set_packet_count_005c3670(captured.header, 0x11);
    captured.low = serial_field<std::uint8_t>(captured.header, 0);
    serial_field<std::uint16_t>(captured.header, 2) = 0x2222;
    serial_field<std::uint16_t>(captured.header, 0) = static_cast<std::uint16_t>(captured.low | 0x2200u);
    serial_field<std::uint16_t>(captured.header, 4) = serial_field<std::uint16_t>(captured.data, 0x17);
    serial_field<std::uint16_t>(captured.header, 6) = serial_field<std::uint16_t>(captured.data, 0x1B);
    serial_field<std::uint16_t>(captured.header, 8) = serial_field<std::uint16_t>(captured.data, 0x17);
    serial_field<std::uint16_t>(captured.header, 10) = serial_field<std::uint16_t>(captured.data, 0x1B);
    serial_field<std::uint16_t>(captured.header, 12) = 0x200;
    serial_field<std::uint16_t>(captured.header, 14) = 0x200;
    return captured.result;
}
}
