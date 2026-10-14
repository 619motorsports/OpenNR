#include "track_material_profile.h"

namespace nr::physics {
namespace {
char text_0074b88c[] = "track_tire_wear";
char text_0074b8a0[] = "track_tire_heat";
char text_0074b8b4[] = "track_tire_wear_loss";
char text_0074b8d0[] = "track_tire_wear_exp";
char text_0074b8e8[] = "relative tire wear (>1.0 -> more wear)";
char text_0074b914[] = "relative tire heating (>1.0 -> more heat)";
char text_0074b944[] = "% grip lost for fully worn tire (0.2 -> 20% of grip lost)";
char text_0074b988[] = "controls grip/wear curve (<1.0 -> more wear at beginning, >1.0 more at end)";
char text_0074f638[] = "track_undefined_grip";
char text_0074f650[] = "track_asphalt_grip";
char text_0074f664[] = "track_concrete_grip";
char text_0074f678[] = "track_rumble_grip";
char text_0074f68c[] = "track_paint_grip";
char text_0074f6a0[] = "track_grass_grip";
char text_0074f6b4[] = "track_dirt_grip";
char text_0074f6c4[] = "track_sand_grip";
char text_0074f6d4[] = "track_gravel_grip";
char text_0074f6e8[] = "track_water_grip";
char text_0074f6fc[] = "track_armco_grip";
char text_0074f710[] = "track_tire_wall_grip";
char text_0074f728[] = "track_haybale_grip";
char text_0074f73c[] = "track_chain_fence_grip";
char text_0074f754[] = "track_shrub_grip";
char text_0074f768[] = "track_forest_grip";
char text_0074f77c[] = "track_wood_fence_grip";
char text_0074f794[] = "track_chassis_grip";
char text_0074f7a8[] = "track_opp_wheel_grip";
char text_0074f7c0[] = "track_wheel_grip";
char text_0074f828[] = "relative grip for undefined material";
char text_0074f850[] = "relative grip for asphalt material";
char text_0074f874[] = "relative grip for concrete material";
char text_0074f898[] = "relative grip for rumble strip";
char text_0074f8b8[] = "relative grip for paint material";
char text_0074f8dc[] = "relative grip for grass material";
char text_0074f900[] = "relative grip for sand material";
char text_0074f920[] = "relative grip for gravel material";
char text_0074f944[] = "relative grip for water material";
char text_0074f968[] = "relative grip for armco material";
char text_0074f98c[] = "relative grip for tire wall material";
char text_0074f9b4[] = "relative grip for hay bale material";
char text_0074f9d8[] = "relative grip for chain fence material";
char text_0074fa00[] = "relative grip for shrub material";
char text_0074fa24[] = "relative grip for forest material";
char text_0074fa48[] = "relative grip for wood fence material";
char text_0074fa70[] = "relative grip for chassis material";
char text_0074fa94[] = "relative grip for opp wheel material";
char text_0074fabc[] = "relative grip for wheel material";
}

const char* track_profile_pointer_0074b89c = text_0074b88c;
const char* track_profile_pointer_0074b8b0 = text_0074b8a0;
const char* track_profile_pointer_0074b8cc = text_0074b8b4;
const char* track_profile_pointer_0074b8e4 = text_0074b8d0;
const char* track_profile_pointer_0074b910 = text_0074b8e8;
const char* track_profile_pointer_0074b940 = text_0074b914;
const char* track_profile_pointer_0074b980 = text_0074b944;
const char* track_profile_pointer_0074b9d4 = text_0074b988;
const char* track_material_keys_0074f7d8[20] = {
    text_0074f638, text_0074f650, text_0074f664, text_0074f678, text_0074f68c, text_0074f6a0, text_0074f6b4, text_0074f6c4, text_0074f6d4, text_0074f6e8, text_0074f6fc, text_0074f710, text_0074f728, text_0074f73c, text_0074f754, text_0074f768, text_0074f77c, text_0074f794, text_0074f7a8, text_0074f7c0
};
const char* track_material_descriptions_0074fae0[20] = {
    text_0074f828, text_0074f850, text_0074f874, text_0074f898, text_0074f8b8, text_0074f8dc, text_0074f900, text_0074f920, text_0074f944, text_0074f968, text_0074f98c, text_0074f9b4, text_0074f9d8, text_0074fa00, text_0074fa24, text_0074fa48, text_0074fa70, text_0074fa94, text_0074fabc, nullptr
};
char track_profile_text_0074b9e8[6] = "track";
char track_profile_text_0074b9f0[6] = "track";
char track_profile_text_0074b9f8[6] = "track";
char track_profile_text_0074ba00[6] = "track";
char track_profile_text_0074ba08[7] = "track_";
char track_profile_text_0074ba10[6] = "track";

}
