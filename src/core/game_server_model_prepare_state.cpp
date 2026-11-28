#include "game_server_model_prepare.h"

namespace nr2003::core {
// Main 005A1730..005A173A. Keep the native EAX-preserving store for the reset caller.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void __thiscall ModelPreparation::set_state_005a1730() {
    *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x5b6u) = 11;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

// NR2003.exe 00539880, 7 bytes.
std::uint8_t* __thiscall ModelPrepareInterface::rows_00539880() {
    return reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x106Cu);
}

// NR2003.exe 0053A580, 14 bytes.
std::int32_t __thiscall ModelPrepareInterface::rank_0053a580(std::uint32_t index) {
    return server_packet_field<std::int32_t>(reinterpret_cast<std::uint8_t*>(this), 0x28E76u + index * 4u);
}

// NR2003.exe 0053A590, 84 bytes.
std::int32_t __thiscall ModelPrepareInterface::find_row_0053a590(std::uint32_t index) {
    if (reinterpret_cast<ServerModelStatus*>(this)->flag_00539850() == 0) return -1;
    auto cursor = reinterpret_cast<std::uintptr_t>(rows_00539880()) + 8u;
    const auto wanted = *reinterpret_cast<volatile std::uint32_t*>(&index);
    for (std::int32_t row = 0; row < 48; ++row) {
        if (*reinterpret_cast<volatile std::uint8_t*>(cursor + 1u) == wanted) {
            const auto key = *reinterpret_cast<volatile std::uint8_t*>(cursor);
            const auto address = reinterpret_cast<std::uintptr_t>(model_prepare_keys_00acdc5a) + wanted * 0x2214u;
            if (key == *reinterpret_cast<volatile std::uint8_t*>(address)) return row;
        }
        cursor += 10u;
    }
    return -1;
}

// NR2003.exe 0052B4C0, 86 bytes.
void __thiscall ModelPreparation::reset_children_0052b4c0() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto offset = 0x13C7u;
    for (std::uint32_t index = 0; index < 8; ++index) {
        server_packet_field<std::uint8_t>(model, offset + 0x44u) &= 0xEF;
        server_packet_field<std::uint32_t>(model, offset + 4u) = 0;
        server_packet_field<std::uint32_t>(model, offset) = 0;
        server_packet_field<std::uint32_t>(model, offset - 4u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 8u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0xCu) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x10u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x14u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x18u) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x1Cu) = 0;
        server_packet_field<std::uint32_t>(model, offset + 0x20u) = 0;
        offset += 0x5Du;
    }
    server_packet_field<std::uint32_t>(model, 0x16AF) = 0;
    server_packet_field<std::uint32_t>(model, 0x16B3) = 0;
    server_packet_field<std::uint8_t>(model, 0x16B7) = 0;
    server_packet_field<std::uint8_t>(model, 0x16B8) = 1;
    server_packet_field<std::uint8_t>(model, 0x16B9) = 0;
}

// NR2003.exe 00547F90, 14 bytes.
std::uint32_t __cdecl damage_packet_state_00547f90(const void* packet) {
    return (*reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(packet) + 12u) >> 10) & 0x3Fu;
}
}
