#include "game_server_model_prepare.h"
#include "../physics/model_damage_input.h"
#include <intrin.h>

namespace nr2003::core {
// NR2003.exe 0054B3E0, 38 bytes. Retain the four forward loads and stores.
void __thiscall ServerSessionPacket::copy_0054b3e0(const void* source) {
    auto* output = reinterpret_cast<std::uint8_t*>(this);
    auto* input = static_cast<const std::uint8_t*>(source);
    for (std::uint32_t offset = 0; offset < 16; offset += 4)
        server_packet_field<std::uint32_t>(output, offset) =
            *reinterpret_cast<const volatile std::uint32_t*>(input + offset);
    initialize_fields_0054b410();
}

// NR2003.exe 0053B530, 15 bytes.
void __thiscall ServerStepInterface::clear_model_flag_0053b530(std::uint32_t index) {
    const auto address = reinterpret_cast<std::uintptr_t>(this) + index + 0x308u;
    *reinterpret_cast<volatile std::uint8_t*>(address) = 0;
}

// NR2003.exe 0053EED0, 328 bytes.
void __thiscall ModelDamageReceiver::receive_0053eed0(const void* packet) {
    std::uint32_t sequence;
    const std::uint8_t* input;
    // Read the incoming slot after the native provider, not a compiler parameter shadow.
    __asm {
        call game_server_sequence_00544be0
        mov sequence, eax
        mov eax, packet
        mov input, eax
    }
    if (*reinterpret_cast<const volatile std::uint32_t*>(input) != sequence) return;
    const auto session = game_server_session_index_00509990();
    const auto packed_session = static_cast<std::int32_t>(
        *reinterpret_cast<const volatile std::uint32_t*>(input + 4) << 4) >> 4;
    if (packed_session != static_cast<std::int32_t>(session)) return;
    const auto phase = game_server_session_mode_005099a0();
    if ((*reinterpret_cast<const volatile std::uint32_t*>(input + 4) >> 28) != phase) return;
    const auto index = *reinterpret_cast<const volatile std::uint32_t*>(input + 12) & 0x7Fu;
    auto* model = reinterpret_cast<std::uint8_t*>(
        reinterpret_cast<std::uintptr_t>(nr::physics::model_records_00acca30) + index * 0x2214u);
    auto* payload = input + 8;
    std::uint8_t equal;
    __asm {
        mov esi, model
        add esi, 01327h
        mov edi, payload
        mov ecx, 4
        repe cmpsd
        sete equal
    }
    if (equal) return;
    volatile std::uint32_t local[26];
    auto* expanded = const_cast<std::uint32_t*>(local);
    reinterpret_cast<ServerSessionPacket*>(expanded)->copy_0054b3e0(payload);
    nr::physics::receive_model_damage_005675c0(expanded);
    __movsd(reinterpret_cast<unsigned long*>(model + 0x1327),
        reinterpret_cast<const unsigned long*>(expanded), 26);
    const auto timestamp = network::interrupt_count_005f7cd0();
    server_packet_field<std::uint32_t>(model, 0x1323) = timestamp;
    server_packet_field<std::uint32_t>(model, 0x131B) = 0;
    server_packet_field<std::uint32_t>(model, 0x131F) = 0;
    auto* context = server_packet_field<std::uint8_t*>(model, 0x138F);
    if (network::valid_context_005c2cf0(context)) {
        context = server_packet_field<std::uint8_t*>(model, 0x138F);
        const auto context_index = static_cast<std::uint32_t>(network::context_index_005c2e10(context));
        auto& mask = server_packet_field<std::uint32_t>(model, 0x131Bu + (context_index >> 5) * 4u);
        mask = mask | (1u << (context_index & 31u));
    }
    if (nr::physics::race_mode_005099b0() != 7 && nr::physics::race_mode_005099b0() != 5) return;
    auto* table = server_packet_field<std::uint8_t*>(model, 0);
    using Damage = const void* (__thiscall*)(void*);
    const auto current = server_packet_field<Damage>(table, 4)(model);
    if (damage_packet_state_00547f90(current) == 0) return;
    const auto clear_index = local[1] & 0x7Fu;
    *reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(this) + clear_index + 0x8B0u) = 0;
    const auto notify_index = local[1] & 0x7Fu;
    auto* receiver = static_cast<ServerStepInterface*>(server_session_interface_00538ac0());
    receiver->clear_model_flag_0053b530(notify_index);
}
}
