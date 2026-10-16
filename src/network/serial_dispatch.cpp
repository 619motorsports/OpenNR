#include "serial_fields.h"
#include "physics/track_coordinates.h"
#include "core/crt_formatted_output.h"

namespace nr2003::network {
using nr::physics::track_five_006ea514;
// NR2003.exe 005CA7E0 and 005CA7F0, 11 bytes each.
__declspec(noinline) void __cdecl enable_serial_005ca7e0() { serial_disabled_00f5a214 = 0; }
__declspec(noinline) void __cdecl disable_serial_005ca7f0() { serial_disabled_00f5a214 = 1; }
// NR2003.exe 005CBBD0, 6 bytes.
__declspec(noinline) std::uint32_t __cdecl serial_count_005cbbd0() { return serial_device_count_00f5a218; }
// NR2003.exe 005CAFC0 and 005CAFD0, 7 bytes each. Both native literals are exactly 5.0f.
__declspec(naked) float __cdecl serial_first_parameter_005cafc0() {
    __asm { fld dword ptr [track_five_006ea514] }
    __asm ret
}
__declspec(naked) float __cdecl serial_second_parameter_005cafd0() {
    __asm { fld dword ptr [track_five_006ea514] }
    __asm ret
}
// NR2003.exe 005CAA90, 46 bytes. The formatted name retains its unresolved native buffer.
__declspec(noinline) const char* __cdecl serial_name_005caa90(SocketObject* object) {
    auto* data = serial_field<std::uint8_t*>(object, 8);
    if (serial_field<std::uint8_t>(data, 0x1F) == 0) return reinterpret_cast<char*>(data + 0x20);
    core::format_006c4f81(serial_name_buffer_00f5a1ec, serial_name_format_00753ae4,
        serial_field<std::uint32_t>(data, 0x20));
    return serial_name_buffer_00f5a1ec;
}
// NR2003.exe 005CAFE0, 32 bytes.
__declspec(noinline) bool __cdecl serial_progress_005cafe0(SocketObject* object) {
    auto* data = serial_field<void*>(object, 8);
    return serial_field<std::uint8_t>(data, 0x71) == 0 ||
        serial_field<std::int32_t>(data, 0) != 1 || serial_field<std::int32_t>(data, 4) != 0;
}
// NR2003.exe 005CB000, 10 bytes.
__declspec(noinline) std::int32_t __cdecl serial_state_005cb000(SocketObject* object) {
    return serial_field<std::int32_t>(serial_field<void*>(object, 8), 0);
}
// NR2003.exe 005CB010, 19 bytes. Keep the complete DWORD read before masking.
__declspec(noinline) std::uint32_t __cdecl serial_send_capacity_005cb010(SocketObject* object) {
    struct Capture { void* data; std::uint32_t value; } volatile captured;
    captured.data = serial_field<void*>(object, 8);
    captured.value = serial_field<std::uint32_t>(captured.data, 0xAC1);
    return captured.value & 0xFFFFu;
}
// NR2003.exe 005CB030, 17 bytes.
__declspec(noinline) std::uint32_t __cdecl serial_receive_size_005cb030(SocketObject* object) {
    return serial_field<std::uint16_t>(serial_field<void*>(object, 8), 0xAC3);
}
// NR2003.exe 005CB050, 17 bytes.
__declspec(noinline) std::int32_t __cdecl serial_send_interval_005cb050(SocketObject* object) {
    return serial_field<std::uint8_t>(serial_field<void*>(object, 8), 0xABE) & 0xFu;
}
// NR2003.exe 005CB070, 22 bytes.
__declspec(noinline) std::int32_t __cdecl serial_receive_interval_005cb070(SocketObject* object) {
    return serial_field<std::uint16_t>(serial_field<void*>(object, 8), 0xABD) >> 12;
}
// NR2003.exe 005CB090, 40 bytes. Preserve interleaved DWORD reads and stores.
__declspec(noinline) void __cdecl write_serial_header_005cb090(SocketObject* object, std::uint8_t* output) {
    auto* source = serial_field<std::uint8_t*>(object, 8) + 0xABD;
    serial_field<std::uint32_t>(output, 0) = serial_field<std::uint32_t>(source, 0);
    serial_field<std::uint32_t>(output, 4) = serial_field<std::uint32_t>(source, 4);
    serial_field<std::uint32_t>(output, 8) = serial_field<std::uint32_t>(source, 8);
    serial_field<std::uint32_t>(output, 12) = serial_field<std::uint32_t>(source, 12);
}
// NR2003.exe 005CB0C0, 144 bytes.
__declspec(noinline) void __cdecl read_serial_header_005cb0c0(SocketObject* object, std::uint8_t* input) {
    struct Capture { void* data; std::uint32_t current, limit; } volatile captured;
    captured.data = serial_field<void*>(object, 8);
    const auto incoming = serial_field<std::uint16_t>(input, 2);
    const auto frequency = static_cast<std::uint16_t>((incoming >> 4) & 0xFu);
    if (frequency != (serial_field<std::uint8_t>(captured.data, 0xABE) & 0xFu) &&
        frequency >= (serial_field<std::uint8_t>(captured.data, 0xAC0) & 0xFu)) {
        const auto previous = serial_field<std::uint16_t>(captured.data, 0xABD);
        serial_field<std::uint16_t>(captured.data, 0xABD) =
            static_cast<std::uint16_t>(previous ^ (((incoming << 4) ^ previous) & 0xF00u));
    }
    const auto bytes = serial_field<std::uint16_t>(input, 10);
    captured.current = serial_field<std::uint32_t>(captured.data, 0xAC1);
    if (bytes != (captured.current & 0xFFFFu)) {
        captured.limit = serial_field<std::uint32_t>(captured.data, 0xAC9);
        if (bytes <= (captured.limit & 0xFFFFu)) serial_field<std::uint16_t>(captured.data, 0xAC1) = bytes;
    }
}
// NR2003.exe 005CB150 and 005CB160, 13 bytes each.
__declspec(noinline) std::uint8_t* __cdecl serial_send_buffer_005cb150(SocketObject* object) {
    return serial_field<std::uint8_t*>(object, 8) + 0x8BD;
}
__declspec(noinline) std::uint8_t* __cdecl serial_receive_buffer_005cb160(SocketObject* object) {
    return serial_field<std::uint8_t*>(object, 8) + 0x8BD;
}
// NR2003.exe 005CBB40, 72 bytes. Four actual object/record slots share the native index.
__declspec(noinline) SocketObject* __cdecl acquire_serial_object_005cbb40() {
    for (std::uint32_t i = 0; i != 4; ++i) {
        if (serial_field<std::uint8_t>(serial_storage_00f575e8, i * 0xACD + 8) == 0) {
            serial_field<std::uint8_t*>(&serial_objects_00f575b4[i], 8) = serial_storage_00f575e8 + i * 0xACD;
            return &serial_objects_00f575b4[i];
        }
    }
    return nullptr;
}
}
