#pragma once
#include "game_server_track_updates.h"
#include "../physics/damage_condition_input.h"

namespace nr2003::core {
struct ModelPrepareInterface {
    std::uint8_t* __thiscall rows_00539880();
    std::int32_t __thiscall rank_0053a580(std::uint32_t);
    std::int32_t __thiscall find_row_0053a590(std::uint32_t);
};
struct ModelPreparation {
    void __thiscall set_state_005a1730();
    void __thiscall reset_children_0052b4c0();
    void __thiscall send_damage_0052e4e0(std::uint32_t);
};
struct ModelPreparationWeights {
    void __thiscall configure_004f7820(void*);
    void __thiscall set_component_004f7a20(std::uint32_t, std::uint32_t, std::uint32_t);
    void __thiscall initialize_004f76b0(void*, std::uint32_t, const char*, const char*);
    void __thiscall update_004f7200();
    void __thiscall set_mean_004f7680(std::uint32_t);
    // The native result remains extended in ST0.
    void __thiscall baseline_004f7690(std::int32_t);
    void __thiscall bind_004f6e00(void*);
    void __thiscall set_blend_004f71b0(float);
    void __thiscall sample_secondary_004f7650();
    void __thiscall reset_004f74b0();
    // The native sample remains extended in ST0.
    void __thiscall sample_004f6e10(std::uint32_t, std::uint32_t);
    void __thiscall finalize_004f6e90();
};
struct ModelWeightConfiguration {
    // These native getters return extended ST0 without a host FLOAT adapter.
    void __thiscall mean_004febe0(std::int32_t);
    void __thiscall spread_004fec30(std::int32_t);
};
std::uint32_t __cdecl damage_packet_state_00547f90(const void*);
void __cdecl adjust_model_damage_packet_00547fa0(void*, std::uint32_t);
struct ModelDamageReceiver { void __thiscall receive_0053eed0(const void*); };

// These complete storage extents remain unresolved.
extern std::uint8_t model_prepare_scalar_00b8f258[];
extern std::uint8_t model_prepare_scale_0074ab10[];
extern std::uint8_t model_prepare_sqrt_scale_0074ab28[];
extern const std::uint8_t model_prepare_numerator_006e9818[];
extern const std::uint8_t model_prepare_bias_006f5148[];
extern std::uint8_t model_prepare_direction_00bddde0[];
extern std::uint8_t model_prepare_value_0074ac78[];
extern std::uint8_t model_prepare_pair_0074aca8[];
extern std::uint8_t model_prepare_value_0074acc0[];
extern const std::uint8_t model_prepare_history_scale_006ed070[];
extern std::uint8_t model_prepare_keys_00acdc5a[];
extern std::uint8_t model_sample_indices_00748524[];
extern std::uint8_t model_sample_gate_0074b7b8[];
extern const std::uint8_t model_sample_lower_006f3e24[];
extern std::uint8_t model_weight_scale_0074b3c8[];
extern std::uint8_t model_weight_scale_0074b3e0[];
extern std::uint8_t model_weight_scale_0074b3f8[];
extern std::uint8_t model_weight_scale_0074b410[];
extern std::uint8_t model_weight_scale_0074b428[];
extern std::uint8_t model_weight_scale_0074b440[];
extern std::uint8_t model_weight_scale_0074b458[];
extern std::uint8_t model_weight_selection_00bdbd00[];
extern std::uint8_t model_weight_baselines_00748554[];
}
