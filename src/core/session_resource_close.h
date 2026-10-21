#pragma once
#include "car_resources.h"

namespace nr2003::core {
extern void* volatile session_profile_resource_008b5908;
extern PapyFile* volatile session_profile_file_008b5a10;
extern void* volatile session_shared_resource_008d1220;

std::uint32_t __cdecl close_session_profile_file_00463d00();
}
