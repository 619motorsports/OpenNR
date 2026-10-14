#include "tapi_connection_begin.h"
#include "core/crt_heap_startup.h"
#include "core/task_clock.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 stack probes.
#endif

namespace nr2003::network {

using nr2003::core::crt_stack_probe_006c5af0;

static_assert(sizeof(DCB) == 28 && offsetof(COMMCONFIG, dcb) == 8);
static_assert(offsetof(COMMCONFIG, dwProviderSubType) == 0x24 && offsetof(COMMCONFIG, dwProviderOffset) == 0x28);
static_assert(offsetof(DCB, Parity) == 0x13 && offsetof(DCB, StopBits) == 0x14);

const char tapi_comm_class_007539f8[15] = "comm/datamodem";

namespace {

void clear_setup_buffer(std::uint8_t* buffer) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(buffer);
    for (unsigned index = 0; index != 0x400; ++index) words[index] = 0;
}

std::int32_t __cdecl acquire_handle_body(SocketObject* socket, std::uint8_t* buffer) {
    clear_setup_buffer(buffer);
    write_tapi_field(buffer, 0, std::uint32_t{0x1000});
    auto* const data = tapi_data(socket);
    if (tapi_get_device_id_006c09ba(read_tapi_field<std::uint32_t>(data, 0x99),
            0, 0, 1, buffer, tapi_comm_class_007539f8) != 0) return 0;
    const auto offset = read_tapi_field<std::uint32_t>(buffer, 0x14);
    write_tapi_field(data, 0xA7, read_tapi_field<std::uint32_t>(buffer, offset));
    return 1;
}

bool __cdecl line_unavailable_body(std::uint32_t line, std::uint8_t* buffer) {
    clear_setup_buffer(buffer);
    write_tapi_field(buffer, 0, std::uint32_t{0x1000});
    return tapi_get_address_status_006bffd4(line, 0, buffer) != 0 || (buffer[0x1C] & 2) == 0;
}

std::int32_t __cdecl dial_body(SocketObject* socket, std::uint8_t* buffer) {
    clear_setup_buffer(buffer);
    write_tapi_field(buffer, 0, std::uint32_t{0x1000});
    write_tapi_field(buffer, 4, std::uint32_t{1});
    auto* const data = tapi_data(socket);
    write_tapi_field(buffer, 0x10, std::uint32_t{0x10});
    write_tapi_field(buffer, 0x14, std::uint32_t{2});
    write_tapi_field(buffer, 0x18, std::uint32_t{1});
    write_tapi_field(buffer, 0x1C, std::uint32_t{0});
    write_tapi_field(buffer, 8, std::uint32_t{0x5460});
    write_tapi_field(buffer, 0xC, read_tapi_field<std::uint32_t>(data, 0x35));
    return tapi_make_call_006c10c8(read_tapi_field<std::uint32_t>(data, 0x99),
        data + 0x9D, reinterpret_cast<const char*>(data + 0x3D), 0, buffer) >= 0 ? 1 : 0;
}

std::int32_t __cdecl configure_body(SocketObject* socket, std::uint8_t* buffer) {
    clear_setup_buffer(buffer);
    DWORD size = 0x1000;
    auto* const data = tapi_data(socket);
    if (!GetCommConfig(reinterpret_cast<HANDLE>(read_tapi_field<std::uint32_t>(data, 0xA7)),
            reinterpret_cast<COMMCONFIG*>(buffer), &size) ||
        read_tapi_field<std::uint32_t>(buffer, 0x24) != 6) return 0;
    const auto offset = read_tapi_field<std::uint32_t>(buffer, 0x28);
    auto* const provider = buffer + offset;
    for (unsigned index = 0; index != 7; ++index)
        write_tapi_field(data, 0x61 + index * 4, read_tapi_field<std::uint32_t>(buffer, 8 + index * 4));
    write_tapi_field(data, 0x7D, read_tapi_field<std::uint32_t>(provider, 0x20));
    if (!set_tapi_dcb_005c9f60(data + 0x21, buffer + 8)) return 0;
    const auto flags = read_tapi_field<std::uint32_t>(data, 0x39);
    auto value = read_tapi_field<std::uint32_t>(provider, 0x20);
    value = flags & 1 ? value | 2 : value & ~2u;
    write_tapi_field(provider, 0x20, value);
    value = read_tapi_field<std::uint32_t>(provider, 0x20);
    value = flags & 2 ? value | 1 : value & ~1u;
    write_tapi_field(provider, 0x20, value);
    value = flags & 4 ? value | 0x80 : value & ~0x80u;
    write_tapi_field(provider, 0x20, value);
    value = read_tapi_field<std::uint32_t>(provider, 0x20);
    if (read_tapi_field<std::uint32_t>(data, 0x29) == 2) value = (value & ~0x20u) | 0x10;
    else value &= ~0x30u;
    write_tapi_field(provider, 0x20, value);
    if (!SetCommConfig(reinterpret_cast<HANDLE>(read_tapi_field<std::uint32_t>(data, 0xA7)),
            reinterpret_cast<COMMCONFIG*>(buffer), size) && nr2003::core::windows_version_005cfeb2() < 3)
        return 0;
    write_tapi_field(data, 0x11, std::uint32_t{buffer[0x1C] ? 2u : 1u});
    write_tapi_field(data, 0x15, std::uint32_t{buffer[0x1B] ? 1u : 0u});
    return 1;
}

void __cdecl restore_body(SocketObject* socket, std::uint8_t* buffer) {
    clear_setup_buffer(buffer);
    DWORD size = 0x1000;
    auto* const data = tapi_data(socket);
    if (!GetCommConfig(reinterpret_cast<HANDLE>(read_tapi_field<std::uint32_t>(data, 0xA7)),
            reinterpret_cast<COMMCONFIG*>(buffer), &size) ||
        read_tapi_field<std::uint32_t>(buffer, 0x24) != 6) return;
    for (unsigned index = 0; index != 7; ++index)
        write_tapi_field(buffer, 8 + index * 4, read_tapi_field<std::uint32_t>(data, 0x61 + index * 4));
    // The original restore writes a fixed offset, unlike the configuration path.
    write_tapi_field(buffer, 0x50, read_tapi_field<std::uint32_t>(data, 0x7D));
    SetCommConfig(reinterpret_cast<HANDLE>(read_tapi_field<std::uint32_t>(data, 0xA7)),
        reinterpret_cast<COMMCONFIG*>(buffer), size);
}

}

__declspec(naked) std::int32_t __cdecl acquire_tapi_comm_handle_005c9c60(SocketObject*) {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 1000h
        call crt_stack_probe_006c5af0
        push esp
        push dword ptr [ebp + 8]
        call acquire_handle_body
        add esp, 8
        leave
        ret
    }
}

__declspec(naked) bool __cdecl tapi_line_unavailable_005c9ce0(std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 1000h
        call crt_stack_probe_006c5af0
        push esp
        push dword ptr [ebp + 8]
        call line_unavailable_body
        add esp, 8
        leave
        ret
    }
}

__declspec(naked) std::int32_t __cdecl dial_tapi_call_005c8c60(SocketObject*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, 0fffffff8h
        mov eax, 1000h
        call crt_stack_probe_006c5af0
        push esp
        push dword ptr [ebp + 8]
        call dial_body
        add esp, 8
        leave
        ret
    }
}

__declspec(naked) std::int32_t __cdecl configure_tapi_comm_005c9d50(SocketObject*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, 0fffffff8h
        mov eax, 100ch
        call crt_stack_probe_006c5af0
        push esp
        push dword ptr [ebp + 8]
        call configure_body
        add esp, 8
        leave
        ret
    }
}

__declspec(naked) void __cdecl restore_tapi_comm_005c9ec0(SocketObject*) {
    __asm {
        push ebp
        mov ebp, esp
        mov eax, 1004h
        call crt_stack_probe_006c5af0
        push esp
        push dword ptr [ebp + 8]
        call restore_body
        add esp, 8
        leave
        ret
    }
}

}
