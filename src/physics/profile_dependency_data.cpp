#include "profile_dependencies.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using nr::physics::CoefficientRecord;
#define CATEGORY_SECTIONS category_sections_0071d840
#define CATEGORY_INDICES category_coefficient_indices_0074ac7c
#define PIT_LANE_PARAMETERS pit_lane_parameters_00747de8
#else
namespace nr::physics {
#define CATEGORY_SECTIONS category_sections_0071e840
#define CATEGORY_INDICES category_coefficient_indices_0074bc14
#define PIT_LANE_PARAMETERS pit_lane_parameters_00748d80
#endif

static const char safety_0071e828[] = "SAFETY";
static const char cup_0071e830[] = "CUP";
static const char gns_0071e834[] = "GNS";
static const char cts_0071e838[] = "CTS";
static const char pta_0071e83c[] = "PTA";
const char* CATEGORY_SECTIONS[5]{safety_0071e828, cup_0071e830, gns_0071e834, cts_0071e838, pta_0071e83c};
std::int32_t CATEGORY_INDICES[2]{23, 24};

static const char string_00748b24[] = "ai_track";
static const char string_00748b30[] = "begin_stall_entry_offset";
static const char string_00748b4c[] = "ai_track";
static const char string_00748b58[] = "begin_stall_approach_offset";
static const char string_00748b74[] = "ai_track";
static const char string_00748b80[] = "begin_pacestall_entry_offset";
static const char string_00748ba0[] = "ai_track";
static const char string_00748bac[] = "begin_pacestall_approach_offset";
static const char string_00748bcc[] = "ai_track";
static const char string_00748bd8[] = "stall_exit_goal_dlong_offset";
static const char string_00748bf8[] = "ai_track";
static const char string_00748c04[] = "stall_exit_goal_dlat_offset";
static const char string_00748c20[] = "ai_track";
static const char string_00748c2c[] = "pacestall_exit_goal_dlong_offset";
static const char string_00748c50[] = "ai_track";
static const char string_00748c5c[] = "pacestall_exit_goal_dlat_offset";
static const char string_00748c7c[] = "ai_track";
static const char string_00748c88[] = "pit_lane_start_dlong";
static const char string_00748ca0[] = "ai_track";
static const char string_00748cac[] = "pit_lane_end_dlong";
static const char string_00748cc0[] = "ai_track";
static const char string_00748ccc[] = "pit_at_end_of_track";
static const char string_00748ce0[] = "ai_track";
static const char string_00748cec[] = "merge_from_pit_line_dlong";
static const char string_00748d08[] = "ai_track";
static const char string_00748d14[] = "merge_to_pit_line_dlong";
static const char string_00748d2c[] = "ai_track";
static const char string_00748d38[] = "merge_to_pit_line_length";
static const char string_00748d54[] = "ai_track";
static const char string_00748d60[] = "slow_pit_line_dlat_offset";

CoefficientRecord PIT_LANE_PARAMETERS[15] = {
    {69, string_00748b24, string_00748b30, nullptr, 18.0f, 0}, // 0x748D80
    {69, string_00748b4c, string_00748b58, nullptr, 30.0f, 0}, // 0x748D98
    {69, string_00748b74, string_00748b80, nullptr, 18.0f, 0}, // 0x748DB0
    {69, string_00748ba0, string_00748bac, nullptr, 30.0f, 0}, // 0x748DC8
    {69, string_00748bcc, string_00748bd8, nullptr, 12.0f, 0}, // 0x748DE0
    {69, string_00748bf8, string_00748c04, nullptr, -3.5f, 0}, // 0x748DF8
    {69, string_00748c20, string_00748c2c, nullptr, 12.0f, 0}, // 0x748E10
    {69, string_00748c50, string_00748c5c, nullptr, -3.5f, 0}, // 0x748E28
    {69, string_00748c7c, string_00748c88, nullptr, 0.0f, 0}, // 0x748E40
    {69, string_00748ca0, string_00748cac, nullptr, 0.0f, 0}, // 0x748E58
    {69, string_00748cc0, string_00748ccc, nullptr, 1.0f, 0}, // 0x748E70
    {69, string_00748ce0, string_00748cec, nullptr, 0.0f, 0}, // 0x748E88
    {69, string_00748d08, string_00748d14, nullptr, 0.0f, 0}, // 0x748EA0
    {69, string_00748d2c, string_00748d38, nullptr, 100.0f, 0}, // 0x748EB8
    {69, string_00748d54, string_00748d60, nullptr, 3.5f, 0}, // 0x748ED0
};
#undef PIT_LANE_PARAMETERS
#undef CATEGORY_INDICES
#undef CATEGORY_SECTIONS

}

