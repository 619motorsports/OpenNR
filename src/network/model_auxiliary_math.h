#pragma once
#include <cstdint>

namespace nr2003::network {
void __cdecl rebuild_auxiliary_motion_005f5f10(void*);
void __cdecl copy_auxiliary_frame_005f6070(void*, const void*);
void __cdecl auxiliary_quaternion_delta_005f7150(void*, const void*, const void*);
void __cdecl normalize_auxiliary_quaternion_005f6ff0(void*);
}
