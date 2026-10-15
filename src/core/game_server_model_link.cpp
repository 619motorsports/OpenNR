#include "game_server_model_updates.h"

namespace nr2003::core {
static std::uintptr_t list_model(std::uintptr_t link) { return link ? link - 4u : 0; }
static bool list_model_less(std::uint8_t* first, std::uint8_t* second) {
    auto* left = server_packet_field<std::uint8_t*>(first, 0x5AE);
    auto* right = server_packet_field<std::uint8_t*>(second, 0x5AE);
    std::uint16_t status;
    __asm {
        mov eax, left
        fld dword ptr [eax + 03Ch]
        mov eax, right
        fcomp dword ptr [eax + 03Ch]
        fnstsw status
    }
    return (status & 0x100) != 0;
}

// NR2003.exe 004F5FA0, 273 bytes. Native links point four bytes inside each model.
void __cdecl link_session_model_004f5fa0(void* value) {
    auto* model = static_cast<std::uint8_t*>(value);
    const auto address = reinterpret_cast<std::uintptr_t>(model);
    const auto head = *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24);
    if (head == 0) {
        server_packet_field<std::uintptr_t>(model, 8) = address + 4u;
        server_packet_field<std::uintptr_t>(model, 4) = address ? address + 4u : 0;
        *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = address;
    } else {
        auto* cursor = reinterpret_cast<std::uint8_t*>(head);
        for (;;) {
            const auto forward = server_packet_field<std::uintptr_t>(cursor, 4);
            if (list_model(forward) == head || !list_model_less(cursor, model)) break;
            cursor = reinterpret_cast<std::uint8_t*>(list_model(forward));
        }
        const auto previous = list_model(server_packet_field<std::uintptr_t>(cursor, 8));
        server_packet_field<std::uintptr_t>(model, 8) = previous ? previous + 4u : 0;
        const auto reloaded = list_model(server_packet_field<std::uintptr_t>(cursor, 8));
        server_packet_field<std::uintptr_t>(reinterpret_cast<std::uint8_t*>(reloaded), 4) = address + 4u;
        server_packet_field<std::uintptr_t>(model, 4) = reinterpret_cast<std::uintptr_t>(cursor) + 4u;
        server_packet_field<std::uintptr_t>(cursor, 8) = address + 4u;
        if (reinterpret_cast<std::uintptr_t>(cursor) == *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24)
            && !list_model_less(cursor, model))
            *reinterpret_cast<volatile std::uintptr_t*>(server_active_model_head_00acca24) = address;
    }
    auto& count = *reinterpret_cast<volatile std::uint32_t*>(server_active_model_count_00acca28);
    count = count + 1u;
    if (server_packet_field<std::uint8_t>(model, 0x59B) != 0) return;
    const auto index = server_packet_field<std::uint32_t>(model, 0x5B2);
    if (index == static_cast<std::uint32_t>(selected_server_model_0055ab00())) return;
    if (*reinterpret_cast<volatile std::uint8_t*>(server_model_link_mode_00bebd9e) == 0) return;
    activate_bank_model_00578ec0(server_model_bank_00c74e20, nullptr, server_packet_field<std::uint32_t>(model, 0x5B2));
}

// NR2003.exe 00578EC0, 83 bytes.
std::uintptr_t __fastcall activate_bank_model_00578ec0(void* value, void*, std::uint32_t index) {
    auto* bank = static_cast<std::uint8_t*>(value);
    auto* object = server_packet_field<std::uint8_t*>(bank, 0x9870u + index * 4u);
    if (object == nullptr) {
        return server_model_selected_0055ab10(index);
    }
    if (server_packet_field<std::uint32_t>(object, 0x54) == 0) {
        auto* anchor = bank + 0x9930;
        auto* first = server_packet_field<std::uint8_t*>(anchor, 0);
        if (first != nullptr) server_packet_field<std::uint8_t*>(first, 0x54) = object + 0x50;
        first = server_packet_field<std::uint8_t*>(anchor, 0);
        server_packet_field<std::uint8_t*>(object, 0x54) = anchor;
        server_packet_field<std::uint8_t*>(object, 0x50) = first;
        server_packet_field<std::uint8_t*>(anchor, 0) = object;
    }
    object = server_packet_field<std::uint8_t*>(bank, 0x9870u + index * 4u);
    server_packet_field<std::uint8_t>(object, 0x5A) = 1;
    return reinterpret_cast<std::uintptr_t>(object);
}
}
