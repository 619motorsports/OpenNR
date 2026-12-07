#pragma once
#include "../platform/msvc_alias.h"

#include "coefficient_loader.h"
#include "model_wear.h"
#include "tire_condition.h"
#include "track_coordinates.h"

namespace nr::physics {

extern float track_tire_heat_0074b9dc;
extern std::uint32_t track_material_grips_0074fb30[20];
extern const std::uint32_t track_material_scales_006f6570[20];
extern const std::uint32_t track_material_auxiliary_006f65c0[20];
extern const std::uint32_t track_profile_sentinel_006f4610;
extern std::uint32_t track_material_overrides_00ba7170[20];
extern char track_material_section_00ba71d8[64];
extern float track_wear_override_00bad914;
extern float track_heat_override_00bad924;
extern float track_loss_override_00ba72e8;
extern float track_exponent_override_00bad91c;
extern std::uint8_t track_wear_profile_00ba72b8[0x2E];
extern std::uint8_t track_heat_profile_00ba7288[0x2E];
extern std::uint8_t track_loss_profile_00bcf6fc[0x2E];
extern std::uint8_t track_exponent_profile_00bc0bc8[0x2E];
extern std::uint8_t track_wear_override_profile_00bb3f60[0x2E];
extern std::uint8_t track_heat_override_profile_00ba721c[0x2E];
extern std::uint8_t track_loss_override_profile_00ba7250[0x2E];
extern std::uint8_t track_exponent_override_profile_00bcf6c0[0x2E];
extern std::uint8_t track_material_profiles_00b9cbc0[20 * 0x2E];
extern std::uint8_t track_material_override_profiles_00bc0bf8[20 * 0x2E];
extern const char* track_material_keys_0074f7d8[20];
extern const char* track_material_descriptions_0074fae0[20];
extern const char* track_profile_pointer_0074b89c;
extern const char* track_profile_pointer_0074b8b0;
extern const char* track_profile_pointer_0074b8cc;
extern const char* track_profile_pointer_0074b8e4;
extern const char* track_profile_pointer_0074b910;
extern const char* track_profile_pointer_0074b940;
extern const char* track_profile_pointer_0074b980;
extern const char* track_profile_pointer_0074b9d4;
extern char track_profile_text_0074b9e8[6];
extern char track_profile_text_0074b9f0[6];
extern char track_profile_text_0074b9f8[6];
extern char track_profile_text_0074ba00[6];
extern char track_profile_text_0074ba08[7];
extern char track_profile_text_0074ba10[6];

// Original initializer bodies. Exit registration remains a separate original path.
void __cdecl initialize_track_wear_profile_0050f800();
void __cdecl initialize_track_loss_profile_0050f860();
void __cdecl initialize_track_exponent_profile_0050f8c0();
void __cdecl initialize_track_heat_profile_0050f920();
void __cdecl initialize_track_material_profiles_0050f980();
void __cdecl initialize_track_wear_override_profile_0050f9f0();
void __cdecl initialize_track_loss_override_profile_0050fa50();
void __cdecl initialize_track_exponent_override_profile_0050fab0();
void __cdecl initialize_track_heat_override_profile_0050fb10();
void __cdecl initialize_track_material_override_profiles_0050fb70();

std::uint32_t __cdecl load_track_material_profile_0050fbd0(const char*);
void __cdecl write_track_material_record_00510040(const void*);
// Main 005100C0 keeps the legacy symbol for raw callers.
#if defined(NR2003_EXTENDED_X87)
extern "C" long double __cdecl track_material_grip_005100c0(std::uint32_t)
    NR_MSVC_ALIAS("?track_material_grip_005100c0@physics@nr@@YAXI@Z");
#else
void __cdecl track_material_grip_005100c0(std::uint32_t);
#endif
void __cdecl track_material_auxiliary_005100e0(std::uint32_t);
void check_track_material_profile();

}

namespace nr2003::server {
char* __cdecl series_category_name_0056bc00(std::int32_t index);
std::uint32_t __cdecl load_track_material_profile_0050f6e0(const char* filename);
}
