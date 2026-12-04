#pragma once

#include "sound_resource_startup.h"
#include "../core/series_profiles.h"

namespace nr2003::menus {

extern nr2003::core::SeriesIntegerProfile sound_variant_profile_00d8c328;
extern char sound_variant_key_00750b74[19];
extern char sound_variant_section_00750b88[6];
extern char sound_variant_description_00d8c401[];

std::int32_t __cdecl start_sound_variant_profile_00593a50();
void __cdecl initialize_sound_variant_profile_00593a60();
std::int32_t __cdecl register_sound_variant_profile_exit_00593ab0();
void __cdecl destroy_sound_variant_profile_00593ac0();

}
