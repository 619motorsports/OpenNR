#pragma once
#include "track_path_geometry.h"
#include "track_path_startup_state.h"
#include "track_initialization.h"
#include "track_coordinates.h"
#include "track_links.h"
#include "track_material_profile.h"
#include "coefficient_table.h"
#include "model_wear.h"
#include "core/embedded_car_interface.h"
#include "core/series_flag.h"
#include "core/game_server_track_initialize.h"
#include "core/game_server_track_reactions.h"
#include "core/game_server_track_controller.h"
#include "core/model_frame_lookups.h"
#include "menus/audio_backend_two.h"
#include "menus/audio_object_allocate.h"
namespace nr2003::core { extern std::uint32_t car_configuration_map_00725ab8[]; }
namespace nr2003::core { extern std::uint8_t car_template_head_00727280[]; }
namespace nr2003::core { extern const std::uint8_t controller_step_constant_006ea504[]; }
namespace nr2003::core { extern const std::uint8_t controller_step_constant_006ecfe8[]; }
namespace nr2003::core { extern const std::uint8_t controller_step_constant_006ed000[]; }
namespace nr2003::core { extern const std::uint8_t damage_selection_threshold_006ea470[]; }
namespace nr2003::core { extern const std::uint8_t model_prepare_numerator_006e9818[]; }
namespace nr2003::core { extern std::uint8_t model_weight_selection_00bdbd00[]; }
namespace nr2003::core { extern const std::uint8_t track_child_forward_scale_006f410c[]; }
namespace nr2003::core { extern const std::uint8_t track_finish_floor_006ed020[]; }
namespace nr2003::core { extern std::uint8_t track_initial_banks_00734368[]; }
namespace nr2003::core { extern const std::uint8_t track_pair_grip_006f4164[]; }
namespace nr2003::core { extern const std::uint8_t track_pair_small_006e9814[]; }
namespace nr2003::core { extern const std::uint8_t track_pair_three_006ea448[]; }
namespace nr2003::menus { extern const std::uint32_t audio_fade_step_006ea4cc; }
namespace nr2003::menus { extern const std::uint32_t audio_percent_scale_006ea4a4; }
namespace nr2003::network { extern const float discovery_minimum_interval_006e9804; }
namespace nr2003::network { extern const std::uint8_t particle_merge_minimum_006f412c[]; }
namespace nr::physics { extern const std::uint32_t surface_quarter_006ea50c; }
namespace nr::physics { extern const std::uint32_t surface_three_quarters_006ed6c8; }
namespace nr::physics { extern const std::uint32_t track_constant_006e9808[]; }
namespace nr::physics { extern const std::uint32_t track_constant_006ea4b0[]; }
namespace nr::physics { extern const std::uint32_t track_constant_006ed00c[]; }
namespace nr::physics { extern const float track_five_006ea514; }
namespace nr::physics { extern const float track_half_006ea44c; }
namespace nr::physics { extern const float track_one_006e97d8; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006ec748[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006ee5b0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006eebb8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4094[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4098[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40a8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40ac[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40c0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40c8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40d0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40d8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40e0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40e8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40f0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f40f8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4100[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4108[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4110[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4114[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4118[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f411c[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4120[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4128[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4130[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4134[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4138[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4140[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4148[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4150[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4158[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f415c[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4160[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4a98[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f4aa8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f50d0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f50d8[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f50e0[]; }
namespace nr::physics { extern const std::uint8_t track_path_constant_006f50e4[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749468[]; }
namespace nr::physics { extern std::uint8_t track_path_field_0074946c[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749470[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749474[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749478[]; }
namespace nr::physics { extern std::uint8_t track_path_field_0074947c[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749480[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749484[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00749488[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8f204[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8f254[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8f368[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8f808[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8f920[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8fa58[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00b8fa8c[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00bd7914[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00bdbdd3[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00bdbdd8[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00bdbddc[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00bdbde0[]; }
namespace nr::physics { extern std::uint8_t track_path_field_00bdbde4[]; }
namespace nr::physics { extern const float track_zero_006ea454; }
