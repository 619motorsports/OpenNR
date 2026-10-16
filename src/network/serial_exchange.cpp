#include "serial_fields.h"
#include "comm_write.h"

namespace nr2003::network {
// NR2003.exe 005CB170, 61 bytes.
__declspec(noinline) void __cdecl begin_serial_connection_005cb170(SocketObject* object) {
    struct Capture { SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.object = object;
    set_comm_state_005cbb90(captured.object, 1);
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    serial_field<std::uint8_t>(captured.data, 0x76) = 1;
    serial_field<std::uint8_t>(captured.data, 0x77) = 0;
    if (serial_field<std::uint8_t>(captured.data, 0x71) == 0 ||
        serial_field<std::uint8_t>(&connection_log_flag_00f45ed9, 0) != 0)
        report_socket_005c2ff0(captured.object, 0x40F, nullptr);
}
// NR2003.exe 005CB1B0, 81 bytes. Clear the captured descriptor, then reload after the state call.
__declspec(noinline) void __cdecl close_serial_connection_005cb1b0(SocketObject* object) {
    struct Capture { SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.object = object;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (serial_field<std::uint8_t>(captured.data, 0x77) != 0)
        PurgeComm(serial_field<HANDLE>(captured.data, 0x72), 3);
    serial_field<std::uint8_t>(captured.data, 0x77) = 0;
    set_comm_state_005cbb90(captured.object, 0);
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (serial_field<std::uint8_t>(captured.data, 0x71) == 0 ||
        serial_field<std::uint8_t>(&connection_log_flag_00f45ed9, 0) != 0)
        report_socket_005c2ff0(captured.object, 0x412, nullptr);
}
// NR2003.exe 005CB210, 78 bytes. The report precedes the final state call.
__declspec(noinline) void __cdecl force_close_serial_connection_005cb210(SocketObject* object) {
    struct Capture { SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.object = object;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (serial_field<std::uint8_t>(captured.data, 0x77) != 0)
        PurgeComm(serial_field<HANDLE>(captured.data, 0x72), 3);
    serial_field<std::uint8_t>(captured.data, 0x77) = 0;
    if (serial_field<std::uint8_t>(captured.data, 0x71) == 0 ||
        serial_field<std::uint8_t>(&connection_log_flag_00f45ed9, 0) != 0)
        report_socket_005c2ff0(captured.object, 0x412, nullptr);
    set_comm_state_005cbb90(captured.object, 0);
}
// NR2003.exe 005CB4F0, 19 bytes. Tail forwarding retains the actual argument word.
__declspec(naked) void __cdecl poll_serial_completion_005cb4f0(SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [eax + 8]
        add ecx, 070h
        mov dword ptr [esp + 4], ecx
        jmp poll_comm_completion_005cb510
    }
}
// NR2003.exe 005CB260, 22 bytes. Return the actual BYTE, not a normalized bool.
__declspec(noinline) std::uint8_t __cdecl serial_ready_005cb260(SocketObject* object) {
    struct Capture { SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.object = object;
    poll_serial_completion_005cb4f0(captured.object);
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    return serial_field<std::uint8_t>(captured.data, 0x76);
}
// NR2003.exe 005CB280, 33 bytes.
__declspec(noinline) bool __cdecl send_serial_005cb280(SocketObject* object, std::uint32_t volatile bytes) {
    struct Capture { SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.object = object;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    return write_comm_frame_005cb390(captured.data + 0x70, captured.object, bytes, captured.data + 0x8BD);
}
// NR2003.exe 005CB560, 38 bytes.
__declspec(noinline) bool __cdecl receive_serial_005cb560(SocketObject* object, std::uint32_t* output) {
    struct Capture { SocketObject* object; std::uint32_t* output; std::uint8_t* data; } volatile captured;
    captured.object = object;
    captured.output = output;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    return read_comm_frame_005cb590(captured.data + 0x70, captured.object, 0x200,
        captured.data + 0x8BD, captured.output);
}
// NR2003.exe 005CBB20, 31 bytes.
__declspec(noinline) bool __cdecl read_serial_bytes_005cbb20(SocketObject* object, std::uint32_t capacity, void* buffer) {
    struct Capture { void* buffer; std::uint32_t capacity; SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.buffer = buffer;
    captured.capacity = capacity;
    captured.object = object;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    return read_comm_bytes_005cb7f0(captured.data + 0x70, captured.object, captured.capacity, captured.buffer);
}
// NR2003.exe 005CB8C0, 41 bytes. The second descriptor read follows completion polling.
__declspec(noinline) void __cdecl first_serial_tick_005cb8c0(SocketObject* object) {
    struct Capture { SocketObject* object; std::uint8_t* data; } volatile captured;
    captured.object = object;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (serial_field<std::int32_t>(captured.data, 0) != 0) poll_serial_completion_005cb4f0(captured.object);
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (serial_field<std::int32_t>(captured.data, 0) == 1) send_serial_identity_005cb8f0(captured.object);
}
// NR2003.exe 005CB8F0, 223 bytes.
__declspec(noinline) void __cdecl send_serial_identity_005cb8f0(SocketObject* object) {
    using Ready = std::uint8_t (__cdecl*)(SocketObject*);
    struct Capture {
        SocketObject* object;
        std::uint8_t* data;
        const char* text;
        std::uint32_t phase, count, index;
        std::uint8_t character;
    } volatile captured;
    captured.object = object;
    captured.phase = comm_phase_005cbbc0(captured.object);
    if (captured.phase != 0 && captured.phase != 1) return;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (captured.phase == 1) {
        if (serial_field<std::uint8_t>(captured.data, 0x71) != 0) {
            captured.text = comm_server_identity_00753a08;
            captured.count = 0x15;
        } else {
            if (serial_field<std::uint8_t>(captured.data, 0xA) == 0) return;
            captured.text = comm_client_identity_00753a20;
            captured.count = 0x19;
        }
    } else {
        if (serial_field<std::uint8_t>(captured.data, 0x71) != 0) return;
        captured.text = serial_not_identity_00753a3c;
        captured.count = 0x11;
    }
    if (serial_field<Ready>(serial_field<void*>(captured.object, 4), 0x3C)(captured.object) == 0) return;
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    captured.index = 0;
    do {
        captured.character = serial_field<std::uint8_t>(const_cast<char*>(captured.text), captured.index);
        serial_field<std::uint8_t>(captured.data, 0x8BD + captured.index) = captured.character;
        ++captured.index;
    } while (captured.character != 0);
    serial_field<SocketSender>(serial_field<void*>(captured.object, 4), 0x40)(captured.object, captured.count);
}
// NR2003.exe 005CB9D0..9E5 and 005CB9F0..BB13, 314 code bytes; ten NOP bytes are excluded.
__declspec(noinline) void __cdecl second_serial_tick_005cb9d0(SocketObject*) {
    struct Capture {
        SocketObject* object;
        std::uint8_t* data;
        std::uint8_t* payload;
        std::uint32_t* output;
        std::uint32_t phase;
        std::uint8_t flag;
    } volatile captured;
    __asm {
        mov eax, dword ptr [ebp + 8]
        mov captured.object, eax
    }
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    if (serial_field<std::int32_t>(captured.data, 0) != 1) return;
    __asm {
        mov eax, captured.object
        mov dword ptr [ebp + 8], eax
        mov eax, dword ptr [ebp + 8]
        mov captured.object, eax
    }
    captured.data = serial_field<std::uint8_t*>(captured.object, 8);
    captured.payload = captured.data + 0x8BD;
    captured.phase = comm_phase_005cbbc0(captured.object);
    if (captured.phase == 1) {
        captured.data = serial_field<std::uint8_t*>(captured.object, 8);
        captured.flag = serial_field<std::uint8_t>(captured.data, 0x71);
        __asm {
            lea eax, [ebp + 8]
            mov captured.output, eax
        }
        if (captured.flag != 0) {
            if (!receive_serial_005cb560(captured.object, captured.output)) return;
            if (compare_packet_text_006d8090(captured.payload, comm_client_identity_00753a20, 0x19) != 0) return;
            captured.data = serial_field<std::uint8_t*>(captured.object, 8);
            serial_field<std::uint8_t>(captured.data, 0xA) = 1;
            set_comm_state_005cbb90(captured.object, 2);
            if (serial_field<std::uint8_t>(&connection_log_flag_00f45ed9, 0) != 0)
                report_socket_005c2ff0(captured.object, 0x410, nullptr);
        } else {
            if (!receive_serial_005cb560(captured.object, captured.output)) return;
            captured.data = serial_field<std::uint8_t*>(captured.object, 8);
            captured.flag = serial_field<std::uint8_t>(captured.data, 0xA);
            if (captured.flag == 0) {
                if (compare_packet_text_006d8090(captured.payload, comm_server_identity_00753a08, 0x15) == 0)
                    serial_field<std::uint8_t>(captured.data, 0xA) = 1;
            } else if (compare_packet_text_006d8090(captured.payload, comm_server_identity_00753a08, 0x15) != 0) {
                set_comm_state_005cbb90(captured.object, 2);
                set_comm_phase_005cbbb0(captured.object, 1);
                report_socket_005c2ff0(captured.object, 0x410, nullptr);
            }
        }
    } else if (captured.phase == 0) {
        captured.data = serial_field<std::uint8_t*>(captured.object, 8);
        captured.flag = serial_field<std::uint8_t>(captured.data, 0x71);
        if (read_serial_bytes_005cbb20(captured.object, 0x200, captured.payload))
            set_comm_phase_005cbbb0(captured.object, 1);
    }
}
}
