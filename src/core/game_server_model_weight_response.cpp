#include "game_server_model_prepare.h"
#include "physics/coefficient_table.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_surface_population.h"
#include "platform_input.h"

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

// NR2003.exe 004F6E90, 799 bytes. Keep extended accumulators across native FLOAT stores.
void __thiscall ModelPreparationWeights::finalize_004f6e90() {
    auto* model = reinterpret_cast<std::uint8_t*>(this);
    std::uint32_t first, scratch, mode;
    std::uint16_t status;
    std::uint8_t selected;
    __asm {
        mov ecx, model
        mov eax, dword ptr [track_target_first_00748520]
        mov edx, dword ptr [ecx]
        fld dword ptr [track_target_second_0074851c]
        mov first, eax
        mov eax, dword ptr [selected_model_00760b38]
        cmp edx, eax
        sete selected
    }
    if (selected) {
        __asm {
            fstp st(0)
            fld dword ptr [track_one_006e97d8]
            mov first, 03f800000h
        }
    }
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 050h]
        fmul dword ptr [ecx + 0198h]
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [ecx + 0198h]
        fmul dword ptr [track_three_halves_006ea494]
        faddp st(1), st(0)
        fst dword ptr [ecx + 0118h]
        fld st(1)
        fld dword ptr first
        fcomp st(3)
        fnstsw status
    }
    // Native fallthrough requires different C0 and C2 bits.
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            mov ecx, model
            fld dword ptr first
            fdiv st(0), st(3)
            fstp dword ptr [ecx + 019ch]
        }
    } else {
        __asm {
            mov ecx, model
            fstp st(0)
            fld dword ptr first
            fsub st(0), st(2)
            mov dword ptr [ecx + 019ch], 03f800000h
            fadd st(0), st(0)
            fadd st(0), st(2)
        }
    }
    __asm {
        fld dword ptr [coefficient_records_0074aa70 + vehicle_chassis_to_traction_circle]
        fld st(3)
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fld st(3)
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_traction_circle_spread]
            fsubr dword ptr [track_one_006e97d8]
            fmulp st(1), st(0)
        }
    }
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 0b0h]
        fsub dword ptr [track_one_006e97d8]
        fsub dword ptr [track_half_006ea44c]
        fst dword ptr scratch
        fmul st(0), st(1)
        fadd dword ptr [track_one_006e97d8]
        fmul dword ptr [ecx + 0128h]
        fmul dword ptr [ecx + 0124h]
        fstp dword ptr [ecx + 0138h]
        fstp st(0)
        fld dword ptr [coefficient_records_0074aa70 + vehicle_chassis_to_traction_circle]
        fld st(1)
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fld st(1)
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_traction_circle_spread]
            fsubr dword ptr [track_one_006e97d8]
            fmulp st(1), st(0)
        }
    }
    __asm {
        mov ecx, model
        fmul dword ptr scratch
        mov eax, dword ptr [model_weight_selection_00bdbd00]
        mov mode, eax
        fadd dword ptr [track_one_006e97d8]
        fmul dword ptr [ecx + 0128h]
        fmul dword ptr [ecx + 0124h]
        fxch st(1)
        fsub dword ptr [track_one_006e97d8]
    }
    if (mode == 4) {
        __asm fmul dword ptr [surface_quarter_006ea50c]
    } else {
        __asm fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_traction_circle]
    }
    __asm {
        mov ecx, model
        fadd dword ptr [track_one_006e97d8]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 0134h]
        fstp st(0)
        fld dword ptr [coefficient_records_0074aa70 + vehicle_aero_to_aero_drag]
        fld dword ptr first
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fld dword ptr first
            fsub dword ptr [track_one_006e97d8]
            fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_aero_drag_spread]
            fsubr dword ptr [track_one_006e97d8]
            fmulp st(1), st(0)
        }
    }
    __asm {
        mov ecx, model
        fld dword ptr first
        fsub dword ptr [track_one_006e97d8]
        fstp dword ptr scratch
        fld dword ptr [ecx + 098h]
        fsub dword ptr [track_one_006e97d8]
        fsub dword ptr [track_half_006ea44c]
        fmul st(0), st(1)
        fsubr dword ptr [track_one_006e97d8]
        fld dword ptr scratch
        fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_aero_drag]
        fsubr dword ptr [track_one_006e97d8]
        fmulp st(1), st(0)
        fstp dword ptr [ecx + 012ch]
        fstp st(0)
        fld dword ptr [coefficient_records_0074aa70 + vehicle_engine_to_engine_power]
        fld dword ptr first
        fcomp dword ptr [track_one_006e97d8]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fld dword ptr scratch
            fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_engine_power_spread]
            fsubr dword ptr [track_one_006e97d8]
            fmulp st(1), st(0)
        }
    }
    __asm {
        mov ecx, model
        fld dword ptr [ecx + 0a4h]
        fsub dword ptr [track_one_006e97d8]
        fsub dword ptr [track_half_006ea44c]
        fmulp st(1), st(0)
        fadd dword ptr [track_one_006e97d8]
        fld dword ptr scratch
        fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_engine_power]
        fadd dword ptr [track_one_006e97d8]
        fmulp st(1), st(0)
        fst dword ptr [ecx + 0130h]
    }
    if (server_packet_field<std::uint32_t>(model_weight_selection_00bdbd00, 0) == 4) {
        __asm {
            mov ecx, model
            fld dword ptr scratch
            fmul dword ptr [input_span_threshold_006e9824]
            fadd dword ptr [track_one_006e97d8]
            fmul st(0), st(1)
            fstp dword ptr [ecx + 0130h]
        }
    }
    __asm {
        mov ecx, model
        fstp st(0)
        fld dword ptr [ecx + 044h]
        fsub dword ptr [track_one_006e97d8]
        fmul dword ptr [coefficient_records_0074aa70 + driver_consistency]
        fsubr dword ptr [track_one_006e97d8]
        fxch st(1)
        fsub dword ptr [track_one_006e97d8]
        fsub dword ptr [track_half_006ea44c]
        fmul dword ptr [coefficient_records_0074aa70 + driver_finishing_to_driver_consistency]
        fsubr dword ptr [track_one_006e97d8]
        fmulp st(1), st(0)
        fxch st(1)
        fsub dword ptr [track_one_006e97d8]
        fmul dword ptr [coefficient_records_0074aa70 + ai_strength_to_driver_consistency_spread]
        fsubr dword ptr [track_one_006e97d8]
        fmulp st(1), st(0)
        fcom dword ptr [track_zero_006ea454]
        fnstsw status
    }
    if (((status ^ (status >> 2)) & 0x100u) != 0) {
        __asm {
            fstp st(0)
            fld dword ptr [track_zero_006ea454]
        }
    }
    __asm {
        mov ecx, model
        fld dword ptr [coefficient_records_0074aa70 + driver_consistency_to_driver_commitment_dev]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 0148h]
        fld dword ptr [coefficient_records_0074aa70 + driver_consistency_to_dlong_lookahead_dev]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 016ch]
        fld dword ptr [coefficient_records_0074aa70 + driver_consistency_to_dlat_lookahead_dev]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 0170h]
        fld dword ptr [coefficient_records_0074aa70 + driver_consistency_to_left_offset_dev]
        fmul st(0), st(1)
        fstp dword ptr [ecx + 0174h]
        fstp st(0)
        fld dword ptr [ecx + 0d4h]
        fsub dword ptr [track_one_006e97d8]
        fsub dword ptr [track_lower_limit_006e981c]
        fmul dword ptr [coefficient_records_0074aa70 + pitcrew_speed_to_pitcrew_speed]
        fsubr dword ptr [track_one_006e97d8]
        fstp dword ptr [ecx + 0140h]
        fld dword ptr [ecx + 0c8h]
        fsub dword ptr [track_one_006e97d8]
        fmul dword ptr [coefficient_records_0074aa70 + pitcrew_consistency_to_pitcrew_consistency]
        fsubr dword ptr [track_one_006e97d8]
        fstp dword ptr [ecx + 0144h]
    }
}
}
