#include "tapi_devices.h"
#include "core/crt_heap_startup.h"
#include "core/task_clock.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered function requires the MSVC x86 stack probe.
#endif

namespace nr2003::network {

using nr2003::core::crt_stack_probe_006c5af0;

static_assert(sizeof(DCB) == 28 && sizeof(LINEEXTENSIONID) == 16);
static_assert(offsetof(COMMPROP, dwProvSubType) == 0x18);
static_assert(offsetof(COMMPROP, wSettableStopParity) == 0x2A);
static_assert(offsetof(COMMPROP, wcProvChar) == 0x3C);
static_assert(offsetof(LINEDEVCAPS, dwLineNameSize) == 0x20);
static_assert(offsetof(LINEDEVCAPS, dwStringFormat) == 0x28);

namespace {

void clear_device_buffer(std::uint8_t* buffer) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(buffer);
    for (unsigned index = 0; index != 0x400; ++index) words[index] = 0;
}

std::int32_t __cdecl query_device_body(std::uint32_t device, std::uint8_t* output,
    std::uint8_t* frame) {
    auto& result = *reinterpret_cast<volatile std::int32_t*>(frame + 4);
    auto* line = frame + 8;
    auto* dcb = frame + 0x10;
    auto* extension = frame + 0x2C;
    auto* name = frame + 0x3C;
    auto* capabilities = frame + 0x7C;
    auto* properties = frame + 0x107C;
    auto* identity = frame + 0x207C;
    write_tapi_field(output, 0, device);
    result = 0;
    if (tapi_negotiate_version_006c127f(tapi_application_00f5759c, device,
            0x10004, 0x10004, output + 0xBC, extension) != 0) return 0;
    const auto version = read_tapi_field<std::uint32_t>(output, 0xBC);
    clear_device_buffer(capabilities);
    write_tapi_field(capabilities, 0, std::uint32_t{0x1000});
    if (tapi_get_device_caps_006c0694(tapi_application_00f5759c, device, version, 0, capabilities) != 0 ||
        !(*reinterpret_cast<const volatile std::uint8_t*>(capabilities + 0x34) & 1) ||
        !(*reinterpret_cast<const volatile std::uint8_t*>(capabilities + 0x3C) & 0x10) ||
        !(*reinterpret_cast<const volatile std::uint8_t*>(capabilities + 0xEC) & 8))
        return result;
    if (tapi_open_line_006c1321(tapi_application_00f5759c, device, line,
            version, 0, 0, 4, 0x10, nullptr) != 0) return result;
    clear_device_buffer(identity);
    write_tapi_field(identity, 0, std::uint32_t{0x1000});
    if (tapi_get_device_id_006c09ba(*reinterpret_cast<const volatile std::uint32_t*>(line),
            0, 0, 1, identity, tapi_comm_class_007539d4) == 0) {
        const auto offset = read_tapi_field<std::uint32_t>(identity, 0x14);
        const auto handle = reinterpret_cast<HANDLE>(read_tapi_field<std::uint32_t>(identity, offset));
        clear_device_buffer(properties);
        *reinterpret_cast<volatile HANDLE*>(frame + 0xC) = handle;
        write_tapi_field(properties, 0, std::uint16_t{0x1000});
        auto closing_handle = handle;
        if (GetCommProperties(handle, reinterpret_cast<COMMPROP*>(properties)) &&
            (read_tapi_field<std::uint32_t>(properties, 0x18) == 6 ||
             nr2003::core::windows_version_005cfeb2() >= 3) &&
            GetCommState(handle, reinterpret_cast<DCB*>(dcb))) {
            auto* configuration = reinterpret_cast<std::uint32_t*>(output + 0x44);
            tapi_supported_rates_005ca2d0(configuration, properties, capabilities);
            tapi_supported_flow_005ca380(configuration, dcb, properties + 0x3C);
            tapi_supported_parity_005ca3e0(configuration, properties, dcb);
            tapi_supported_stop_bits_005ca470(configuration, properties, dcb);
            tapi_supported_flags_005ca4e0(configuration, properties + 0x3C);
            const auto format = *reinterpret_cast<const volatile std::uint32_t*>(capabilities + 0x28);
            write_tapi_field(output, 0, device);
            if (format == 1) {
                auto length = read_tapi_field<std::uint32_t>(capabilities, 0x20);
                if (length >= 0x3F) length = 0x3F;
                auto* source = capabilities + read_tapi_field<std::uint32_t>(capabilities, 0x24);
                for (std::uint32_t word = 0; word != length / 4; ++word)
                    *reinterpret_cast<volatile std::uint32_t*>(name + word * 4) =
                        *reinterpret_cast<const volatile std::uint32_t*>(source + word * 4);
                for (std::uint32_t byte = length & ~3u; byte != length; ++byte)
                    *reinterpret_cast<volatile std::uint8_t*>(name + byte) =
                        *reinterpret_cast<const volatile std::uint8_t*>(source + byte);
                *reinterpret_cast<volatile std::uint8_t*>(name + length) = 0;
                unsigned index = 0;
                std::uint8_t character;
                do {
                    character = *reinterpret_cast<const volatile std::uint8_t*>(name + index);
                    *reinterpret_cast<volatile std::uint8_t*>(output + 4 + index) = character;
                    ++index;
                } while (character);
            }
            closing_handle = *reinterpret_cast<const volatile HANDLE*>(frame + 0xC);
            result = 1;
        }
        CloseHandle(closing_handle);
    }
    tapi_close_line_006bf5fc(*reinterpret_cast<const volatile std::uint32_t*>(line));
    return result;
}

}

__declspec(naked) std::int32_t __cdecl query_tapi_device_005c9340(std::uint32_t, std::uint8_t*) {
    __asm {
        push ebp
        mov ebp, esp
        and esp, 0fffffff8h
        mov eax, 307ch
        call crt_stack_probe_006c5af0
        push esp
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 8]
        call query_device_body
        add esp, 0ch
        leave
        ret
    }
}

}
