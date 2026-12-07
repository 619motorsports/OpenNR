#include "../platform/ptr32.h"
#include "game_server_model_prepare.h"
#include "../physics/model_damage_input.h"
#include <intrin.h>
#include "physics/coefficient_table.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_surface_population.h"
#include "platform_input.h"

// === src/core/game_server_model_damage_receive.cpp ===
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
    const Word self = nr::platform::ptr_to_u32(this);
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
    const Word model = nr::platform::ptr_to_u32(nr::physics::model_records_00acca30) + index * 0x2214u;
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
#pragma runtime_checks("", restore)

// === src/core/game_server_model_weight_response.cpp ===
namespace nr2003::core {
using nr::physics::selected_model_00760b38;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
using nr::physics::track_half_006ea44c;
using nr::physics::track_three_halves_006ea494;
using nr::physics::surface_quarter_006ea50c;
using nr::physics::coefficient_records_0074aa70;

namespace {

constexpr unsigned profile_value(unsigned record) {
    return record - 0x0074aa70 + offsetof(nr::physics::CoefficientRecord, value);
}

// Main x87 instruction VAs; each operand reads the live profile record's value.
enum : unsigned {
    ai_strength_to_traction_circle = profile_value(0x0074b328), // 004F6FCF
    ai_strength_to_aero_drag = profile_value(0x0074b340), // 004F7040
    ai_strength_to_engine_power = profile_value(0x0074b358), // 004F709D
    ai_strength_to_traction_circle_spread = profile_value(0x0074b370), // 004F6F30, 004F6F8D
    ai_strength_to_engine_power_spread = profile_value(0x0074b388), // 004F7071
    ai_strength_to_aero_drag_spread = profile_value(0x0074b3a0), // 004F7006
    vehicle_aero_to_aero_drag = profile_value(0x0074b460), // 004F6FE5
    vehicle_engine_to_engine_power = profile_value(0x0074b478), // 004F7056
    vehicle_chassis_to_traction_circle = profile_value(0x0074b490), // 004F6F13, 004F6F70
    ai_strength_to_driver_consistency_spread = profile_value(0x0074b4a8), // 004F710C
    driver_consistency = profile_value(0x0074b4c0), // 004F70DC
    driver_consistency_to_driver_commitment_dev = profile_value(0x0074b4d8), // 004F712F
    driver_consistency_to_dlong_lookahead_dev = profile_value(0x0074b4f0), // 004F713D
    driver_consistency_to_dlat_lookahead_dev = profile_value(0x0074b508), // 004F714B
    driver_consistency_to_left_offset_dev = profile_value(0x0074b520), // 004F7159
    pitcrew_speed_to_pitcrew_speed = profile_value(0x0074b538), // 004F717B
    pitcrew_consistency_to_pitcrew_consistency = profile_value(0x0074b550), // 004F7199
    driver_finishing_to_driver_consistency = profile_value(0x0074b568), // 004F70F6
};

} // namespace

// NR2003.exe 004F6E90, 799 bytes.
void __thiscall ModelPreparationWeights::finalize_004f6e90() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    auto coeff = [](unsigned offset) -> double {
        return static_cast<double>(*reinterpret_cast<const volatile float*>(
            reinterpret_cast<const std::uint8_t*>(coefficient_records_0074aa70) + offset));
    };
    const double one = static_cast<double>(track_one_006e97d8);
    const double zero = static_cast<double>(track_zero_006ea454);
    const double half = static_cast<double>(track_half_006ea44c);

    const bool is_selected = server_packet_field<void*>(model, 0) == selected_model_00760b38;
    const float first = is_selected ? 1.0f : *reinterpret_cast<const volatile float*>(&track_target_first_00748520);
    const double target_second = is_selected ? one : static_cast<double>(*reinterpret_cast<const volatile float*>(&track_target_second_0074851c));

    const double blend_arg = static_cast<double>(server_packet_field<float>(model, 0x198));
    const double blend = static_cast<double>(server_packet_field<float>(model, 0x50)) * blend_arg
                       + (one - blend_arg) * static_cast<double>(track_three_halves_006ea494);
    server_packet_field<float>(model, 0x118) = static_cast<float>(blend);

    double strength_adj = target_second;
    if (static_cast<double>(first) < target_second) {
        server_packet_field<float>(model, 0x19c) = static_cast<float>(static_cast<double>(first) / target_second);
    } else {
        server_packet_field<std::uint32_t>(model, 0x19c) = 0x3F800000u;
        strength_adj = (static_cast<double>(first) - target_second) * 2.0 + target_second;
    }

    double chassis_scale1 = coeff(vehicle_chassis_to_traction_circle);
    if (target_second < one) {
        chassis_scale1 *= (one - (target_second - one) * coeff(ai_strength_to_traction_circle_spread));
    }
    const float chassis_delta = static_cast<float>(static_cast<double>(server_packet_field<float>(model, 0xb0)) - one - half);
    server_packet_field<float>(model, 0x138) = static_cast<float>(
        (static_cast<double>(chassis_delta) * chassis_scale1 + one)
        * static_cast<double>(server_packet_field<float>(model, 0x128))
        * static_cast<double>(server_packet_field<float>(model, 0x124)));

    double chassis_scale2 = coeff(vehicle_chassis_to_traction_circle);
    if (strength_adj < one) {
        chassis_scale2 *= (one - (strength_adj - one) * coeff(ai_strength_to_traction_circle_spread));
    }
    const auto mode = server_packet_field<std::uint32_t>(model_weight_selection_00bdbd00, 0);
    const double traction_term = (static_cast<double>(chassis_delta) * chassis_scale2 + one)
        * static_cast<double>(server_packet_field<float>(model, 0x128))
        * static_cast<double>(server_packet_field<float>(model, 0x124));
    const double strength_factor = (mode == 4)
        ? static_cast<double>(*reinterpret_cast<const float*>(&surface_quarter_006ea50c))
        : coeff(ai_strength_to_traction_circle);
    server_packet_field<float>(model, 0x134) = static_cast<float>(
        ((strength_adj - one) * strength_factor + one) * traction_term);

    double aero_scale = coeff(vehicle_aero_to_aero_drag);
    if (static_cast<double>(first) < one) {
        aero_scale *= (one - (static_cast<double>(first) - one) * coeff(ai_strength_to_aero_drag_spread));
    }
    const float first_delta = static_cast<float>(static_cast<double>(first) - one);
    const double aero_drag_veh = one - (static_cast<double>(server_packet_field<float>(model, 0x98)) - one - half) * aero_scale;
    const double aero_drag_ai = one - static_cast<double>(first_delta) * coeff(ai_strength_to_aero_drag);
    server_packet_field<float>(model, 0x12c) = static_cast<float>(aero_drag_veh * aero_drag_ai);

    double eng_scale = coeff(vehicle_engine_to_engine_power);
    if (static_cast<double>(first) < one) {
        eng_scale *= (one - static_cast<double>(first_delta) * coeff(ai_strength_to_engine_power_spread));
    }
    const double eng_power_veh = (static_cast<double>(server_packet_field<float>(model, 0xa4)) - one - half) * eng_scale + one;
    const double eng_power_ai = static_cast<double>(first_delta) * coeff(ai_strength_to_engine_power) + one;
    double eng_power = eng_power_veh * eng_power_ai;
    server_packet_field<float>(model, 0x130) = static_cast<float>(eng_power);
    if (server_packet_field<std::uint32_t>(model_weight_selection_00bdbd00, 0) == 4) {
        eng_power *= (static_cast<double>(first_delta) * static_cast<double>(*reinterpret_cast<const float*>(&input_span_threshold_006e9824)) + one);
        server_packet_field<float>(model, 0x130) = static_cast<float>(eng_power);
    }

    double consistency = (one - (static_cast<double>(server_packet_field<float>(model, 0x44)) - one) * coeff(driver_consistency))
                       * (one - (blend - one - half) * coeff(driver_finishing_to_driver_consistency))
                       * (one - (target_second - one) * coeff(ai_strength_to_driver_consistency_spread));
    if (consistency < zero) {
        consistency = zero;
    }
    server_packet_field<float>(model, 0x148) = static_cast<float>(coeff(driver_consistency_to_driver_commitment_dev) * consistency);
    server_packet_field<float>(model, 0x16c) = static_cast<float>(coeff(driver_consistency_to_dlong_lookahead_dev) * consistency);
    server_packet_field<float>(model, 0x170) = static_cast<float>(coeff(driver_consistency_to_dlat_lookahead_dev) * consistency);
    server_packet_field<float>(model, 0x174) = static_cast<float>(coeff(driver_consistency_to_left_offset_dev) * consistency);

    server_packet_field<float>(model, 0x140) = static_cast<float>(
        one - (static_cast<double>(server_packet_field<float>(model, 0xd4)) - one - static_cast<double>(*reinterpret_cast<const float*>(track_lower_limit_006e981c)))
        * coeff(pitcrew_speed_to_pitcrew_speed));
    server_packet_field<float>(model, 0x144) = static_cast<float>(
        one - (static_cast<double>(server_packet_field<float>(model, 0xc8)) - one)
        * coeff(pitcrew_consistency_to_pitcrew_consistency));
}
}
