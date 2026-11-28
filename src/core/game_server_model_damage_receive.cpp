#include "game_server_model_prepare.h"
#include "../physics/model_damage_input.h"
#include <intrin.h>

namespace nr2003::core {
// NR2003.exe 0054B3E0, 38 bytes. Retain the four forward loads and stores.
__declspec(noinline) void __thiscall ServerSessionPacket::copy_0054b3e0(const void* source) {
    auto* output = reinterpret_cast<std::uint8_t*>(this);
    auto* input = static_cast<const std::uint8_t*>(source);
    for (std::uint32_t offset = 0; offset < 16; offset += 4)
        server_packet_field<std::uint32_t>(output, offset) =
            *reinterpret_cast<const volatile std::uint32_t*>(input + offset);
    initialize_fields_0054b410();
}

// NR2003.exe 0053B530, 15 bytes.
__declspec(noinline) void __thiscall ServerStepInterface::clear_model_flag_0053b530(std::uint32_t index) {
    const auto address = reinterpret_cast<std::uintptr_t>(this) + index + 0x308u;
    *reinterpret_cast<volatile std::uint8_t*>(address) = 0;
}

// Main 0053EED0..0053F017. Read the packet after sequence lookup and stop at the first differing word.
#pragma runtime_checks("", off)
__declspec(noinline) void __thiscall ModelDamageReceiver::receive_0053eed0(const void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(this);
    const auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word sequence = game_server_sequence_00544be0();
    const Word input = home[0];
    if (*reinterpret_cast<const volatile Word*>(input) != sequence) return;
    const auto session = game_server_session_index_00509990();
    const auto packed = static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(input + 4u) << 4u) >> 4;
    if (packed != static_cast<std::int32_t>(session)) return;
    const auto phase = game_server_session_mode_005099a0();
    if ((*reinterpret_cast<const volatile Word*>(input + 4u) >> 28u) != phase) return;
    const Word index = *reinterpret_cast<const volatile Word*>(input + 12u) & 127u;
    const Word model = reinterpret_cast<Word>(nr::physics::model_records_00acca30) + index * 0x2214u;
    const Word payload = input + 8u;
    bool equal = true;
    for (Word offset = 0; offset < 16u; offset += 4u) {
        const Word stored = *reinterpret_cast<const volatile Word*>(model + 0x1327u + offset);
        const Word received = *reinterpret_cast<const volatile Word*>(payload + offset);
        if (stored != received) { equal = false; break; }
    }
    if (equal) return;
    volatile Word local[26];
    auto* const expanded = const_cast<Word*>(local);
    reinterpret_cast<ServerSessionPacket*>(expanded)->copy_0054b3e0(reinterpret_cast<void*>(payload));
    nr::physics::receive_model_damage_005675c0(expanded);
    __movsd(reinterpret_cast<unsigned long*>(model + 0x1327u), reinterpret_cast<const unsigned long*>(expanded), 26);
    const Word ticks = static_cast<Word>(network::interrupt_count_005f7cd0());
    *reinterpret_cast<volatile Word*>(model + 0x1323u) = ticks;
    *reinterpret_cast<volatile Word*>(model + 0x131bu) = 0;
    *reinterpret_cast<volatile Word*>(model + 0x131fu) = 0;
    const auto* context = *reinterpret_cast<std::uint8_t* const volatile*>(model + 0x138fu);
    if (network::valid_context_005c2cf0(context)) {
        context = *reinterpret_cast<std::uint8_t* const volatile*>(model + 0x138fu);
        const Word context_index = static_cast<Word>(network::context_index_005c2e10(context));
        auto* const mask = reinterpret_cast<volatile Word*>(model + 0x131bu + (context_index >> 5u) * 4u);
        *mask = *mask | (1u << (context_index & 31u));
    }
    if (nr::physics::race_mode_005099b0() != 7 && nr::physics::race_mode_005099b0() != 5) return;
    const Word table = *reinterpret_cast<const volatile Word*>(model);
    using Damage = const void* (__fastcall*)(void*, void*);
    const Word target = *reinterpret_cast<const volatile Word*>(table + 4u);
    const auto* current = reinterpret_cast<Damage>(target)(reinterpret_cast<void*>(model), reinterpret_cast<void*>(table));
    if (damage_packet_state_00547f90(current) == 0) return;
    const Word clear_index = local[1] & 127u;
    *reinterpret_cast<volatile std::uint8_t*>(self + clear_index + 0x8b0u) = 0;
    const Word notify_index = local[1] & 127u;
    auto* const receiver = static_cast<ServerStepInterface*>(server_session_interface_00538ac0());
    receiver->clear_model_flag_0053b530(notify_index);
}
#pragma runtime_checks("", restore)
}
