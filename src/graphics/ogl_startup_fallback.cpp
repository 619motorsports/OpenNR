#include "ogl_startup_fallback.h"

#pragma optimize("", off)
namespace nr::graphics {
namespace {
bool ordered_greater(const void* value, const float* limit) {
    std::uint16_t status;
    __asm {
        mov eax, value
        mov edx, limit
        fld dword ptr [eax]
        fcomp dword ptr [edx]
        fnstsw ax
        mov status, ax
    }
    return (status & 0x4100) == 0;
}
}

// rend_ogl.dll 1001A5D0..1001A5E9. Only exact success one skips the actual fallback.
std::uint32_t __cdecl initialize_ogl_profile_1001a5d0() {
    if (read_ogl_startup_profile_1001a700(ogl_configuration_10079ed0) == 1) return 1;
    return select_ogl_profile_defaults_1001af90(ogl_configuration_10079ed0);
}

// rend_ogl.dll 1001AF90..1001B041. Writer failure does not change the native result one.
std::uint32_t __fastcall select_ogl_profile_defaults_1001af90(void* object) {
    void* volatile owner = object;
    auto* output = reinterpret_cast<std::uint8_t*>(static_cast<void*>(owner)) + 0x18;
    auto* maximum = ogl_capabilities_10075d60 + 0x7B;
    std::uint16_t status;
    // Retain FST before FCOMP, including the native signaling-NaN behavior.
    __asm {
        mov eax, maximum
        mov edx, output
        fld dword ptr [eax]
        fst dword ptr [edx]
        fcomp dword ptr [ogl_region_extent_pad_10065f48]
        fnstsw ax
        mov status, ax
    }
    if ((status & 0x4100) == 0 && ogl_frame_field<std::int32_t>(owner, 4) >= 1600)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x40000000;
    if (ordered_greater(output, &ogl_configuration_limit_10066184) && ogl_frame_field<std::int32_t>(owner, 4) >= 1280)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x40800000;
    if (ordered_greater(output, &ogl_texture_priority_limit_10066180) && ogl_frame_field<std::int32_t>(owner, 4) >= 1024)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x41000000;
    if (ordered_greater(output, &ogl_configuration_limit_1006617c) && ogl_frame_field<std::int32_t>(owner, 4) >= 800)
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x41800000;
    if (ordered_greater(output, &ogl_configuration_limit_10066178))
        ogl_frame_field<std::uint32_t>(owner, 0x18) = 0x42000000;
    write_ogl_startup_profile_1001acc0(owner);
    return 1;
}
}
#pragma optimize("", on)
