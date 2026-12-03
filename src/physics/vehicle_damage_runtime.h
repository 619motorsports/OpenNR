#pragma once

#include <cstdint>

namespace nr::physics {

// Stock NR2003.exe 00548AA0..00548B5D: set/clear broken gear flag bit (0..7)
// in damage_pkt + 0x0e for the selected player car (gear 0=R->bit0, 1=N->noop, 2..8->bits1..7).
void __cdecl set_gear_damage_bit_00548aa0(std::uint32_t gear, std::uint32_t broken);

// Stock NR2003.exe 0051C300..0051C379: probabilistic gearbox failure from
// accumulated shift/grind torque stress in the drivetrain state (00BCF760).
void __cdecl step_gearbox_failure_0051c300(void* drivetrain_state, float dt);

// Stock NR2003.exe 0051C380..0051C3CF: probabilistic clutch failure (sets bit 7
// of damage_pkt + 0x0e via 0054B940).
void __cdecl step_clutch_failure_0051c380(void* drivetrain_state, float dt);

// Stock NR2003.exe 0051C3D0..0051C3EA: combined gearbox + clutch failure tick
// called per physics tick from finish_session_contacts_00554520 (0055460A).
void __cdecl step_drivetrain_failures_0051c3d0(void* drivetrain_state, float dt);

// Stock NR2003.exe 0054A2A0..0054A322: check if impact spark energy ignites a
// fuel leak on bg_model (sets fire flag via 0054B7D0 and fuel leak = 1.0f via 0054B800).
void __cdecl check_fuel_fire_ignition_0054a2a0(void* bg_model, float spark_energy);

// Stock NR2003.exe 0054A330..0054A700: drains the wheel/suspension damage queue
// at 00BEF3B8 (count 00BF39E8) and commits tire/suspension/axle damage to client models.
void __cdecl process_wheel_damage_queue_0054a330();

// Stock NR2003.exe 00549C40..0054A26B: client/player collision damage processor
// called from phase_four_provider_0055bfd0 (0055C347). Drains wheel damage queue,
// controller damage queue (00BF39EC), and collision event list (00BF39F0), calling
// update_session_damage_00549290 for player/client cars, checking fuel fire ignition,
// publishing damage via 00592DC0, and freeing all processed event nodes.
void __cdecl process_client_damage_events_00549c40();

// Stock NR2003.exe 0042B1F0..0042B401: applies 3DO visual broken/flat wheel tilt
// and offset on lfwheel/rfwheel/lrwheel/rrwheel when damage_pkt[2] wheel state == 3.
void __cdecl apply_car_visual_wheel_damage_0042b1f0(std::uint8_t* class_view,
                                                   const std::uint8_t* damage_pkt);

// Stock NR2003.exe 0042B6C0..0042BACD: applies 3DO visual 11-region body panel
// vertex morphing weights (0..255) and detached-panel switches (damage == 2.0f).
void __cdecl apply_car_visual_body_damage_0042b6c0(std::uint8_t* class_view,
                                                  const std::uint8_t* damage_pkt);

} // namespace nr::physics
