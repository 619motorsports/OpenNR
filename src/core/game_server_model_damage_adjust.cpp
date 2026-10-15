#include "game_server_model_damage_adjust.h"
#include "../physics/damage_classification.h"
#include "../physics/track_coordinates.h"
#include "task_clock_math.h"

namespace nr2003::core {
// These comparisons consume the native extended result without a FLOAT store.
static bool damage_above(float (__cdecl* read)(void*), void* input, const void* limit) {
    std::uint16_t status;
    __asm {
        push input
        call read
        mov ecx, limit
        fcomp dword ptr [ecx]
        add esp, 4
        fnstsw status
    }
    return (status & 0x4100u) == 0;
}

// NR2003.exe 00547FA0, 866 bytes.
void __cdecl adjust_model_damage_packet_00547fa0(void* input, std::uint32_t mode) {
    auto event = mode;
    auto* damage = static_cast<std::uint8_t*>(input);
    if (event == 0x22) {
        if ((server_packet_field<std::uint32_t>(damage, 12) & 0xFC00u) != 0) return;
        __asm mov mode, 01bh
        event = 0x1B;
        volatile std::int32_t candidates[64];
        volatile std::int32_t count = 0;
        if (static_cast<std::uint8_t>(damage_complete_00548310(damage)) != 0) candidates[count++] = 4;
        if (damage_above(session_packet_value_00548360, damage, damage_selection_threshold_006ea470)) {
            candidates[count++] = 5;
            candidates[count++] = 5;
            candidates[count++] = 5;
            candidates[count++] = 7;
            candidates[count++] = 7;
            candidates[count++] = 7;
            candidates[count++] = 10;
            candidates[count++] = 10;
            candidates[count++] = 10;
            candidates[count++] = 11;
            candidates[count++] = 9;
            candidates[count++] = 6;
            candidates[count++] = 9;
            candidates[count++] = 6;
        }
        for (std::uint32_t index = 0; index < 8; ++index) {
            if (static_cast<std::uint8_t>(damage_mask_005489b0(damage, index)) != 0) {
                candidates[count++] = 8;
                break;
            }
        }
        if (static_cast<std::uint8_t>(nr::physics::damage_flag_00548420(damage)) != 0) candidates[count++] = 0x1D;
        if (damage_above(damage_component_00548790, damage, &nr::physics::track_zero_006ea454)) candidates[count++] = 12;
        if (damage_above(session_packet_value_005487f0, damage, &nr::physics::track_zero_006ea454)) candidates[count++] = 14;
        if (damage_above(session_packet_value_005488b0, damage, damage_selection_threshold_006ea470)) {
            candidates[count++] = 16;
            candidates[count++] = 15;
            candidates[count++] = 17;
        }
        if (damage_above(session_packet_value_00548850, damage, damage_selection_threshold_006ea470)) candidates[count++] = 13;
        if (damage_above(session_packet_value_00548910, damage, &nr::physics::track_zero_006ea454)) {
            candidates[count++] = 18;
            candidates[count++] = 19;
            candidates[count++] = 20;
            candidates[count++] = 21;
        }
        if (damage_above(session_packet_value_00548960, damage, &nr::physics::track_zero_006ea454)) {
            candidates[count++] = 2;
            candidates[count++] = 3;
        }
        for (std::uint32_t index = 0; index < 4; ++index) {
            const auto value = damage_pair_00548b90(damage, index);
            if (value == 3) {
                candidates[count++] = 25;
                break;
            }
            if (static_cast<std::int32_t>(value) > 0) {
                candidates[count++] = 23;
                candidates[count++] = 24;
                break;
            }
        }
        for (std::uint32_t index = 0; index < 4; ++index) {
            std::uint16_t status;
            __asm {
                push index
                push damage
                call session_packet_value_00548c50
                fcomp dword ptr [damage_selection_threshold_006ea470]
                add esp, 8
                fnstsw status
            }
            if ((status & 0x4100u) == 0) {
                candidates[count++] = 1;
                break;
            }
        }
        for (std::uint32_t index = 0; index < 2; ++index)
            if (static_cast<std::uint8_t>(damage_pair_flag_00548ce0(damage, index)) != 0) candidates[count++] = 30;
        for (std::uint32_t index = 0; index < 4; ++index) {
            if (static_cast<std::int32_t>(damage_pair_00548bf0(damage, index)) > 1) {
                candidates[count++] = 22;
                break;
            }
        }
        if (count > 0) {
            std::int32_t selected;
            __asm {
                push 0
                call random_uniform_005f56b0
                fimul count
                add esp, 4
                call ftol_006c5018
                mov selected, eax
            }
            if (selected >= count) selected = count - 1;
            if (selected < 0) selected = 0;
            event = candidates[selected];
            if (event != 0x1B && static_cast<std::uint8_t>(damage_override_00547f50(damage)) != 0) event = 0x1A;
        } else {
            __asm {
                mov eax, mode
                mov event, eax
            }
        }
    }
    if (event == 3) server_packet_field<std::uint32_t>(damage, 12) |= 0x08000000u;
    else if (event == 9) server_packet_field<std::uint32_t>(damage, 12) |= 0x04000000u;
    const auto previous = server_packet_field<std::uint32_t>(damage, 12);
    server_packet_field<std::uint32_t>(damage, 12) = ((event << 10) ^ previous) & 0xFC00u ^ previous;
}
}
