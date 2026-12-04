#pragma once
#include "ogl_pow.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_texture_upload.h"
#include "ogl_frame_timing.h"
namespace nr::graphics {
extern std::uint8_t ogl_scene_light_state_1017a8c8[];
extern const std::uint8_t ogl_scene_light_view_10067144[];
extern const float ogl_scene_light_view_100673bc;
extern const float ogl_scene_light_view_100673c0;
extern const double ogl_scene_light_view_100673c8;
extern const double ogl_scene_light_view_100674a0;
extern char ogl_scene_light_view_100724d0[5];
void __fastcall update_ogl_directional_light_10051a70(void*, void*, void*, void*, void*);
void __fastcall update_ogl_attached_lights_10054d50(void*, void*);
void __fastcall update_ogl_wind_lights_10054f40(void*, void*);
void __cdecl multiply_ogl_light_quaternions_10058430(void*, void*, void*);
void __cdecl make_ogl_light_quaternion_100585e0(void*, float, float, float);
void __cdecl extract_ogl_light_angles_100588a0(void*, void*, void*, void*);
void __cdecl normalize_ogl_vector_10057e50(float*);
void __cdecl acos_ogl_light_st0_10059860();
void __cdecl acos_ogl_light_kernel_1005987d();
void __cdecl classify_ogl_light_double_1005b4b8();
void __cdecl classify_ogl_light_nan_1005b45c();
void __cdecl exit_ogl_light_math_1005b4db();

#if defined(__clang__) && defined(NR2003_EXTENDED_X87)
// Irreproducible custom x87 ST(0)->ST(0) ABI: the recovered MSVCRT _CIacos
// entry point (10059860) accepts its operand in ST(0) and returns in ST(0).
inline long double acos_ogl_float_bits(std::uint32_t scalar) {
    long double angle;
    __asm__ volatile("flds %1; call *%2; fstpt %0" : "=m"(angle)
                     : "m"(scalar), "r"(&acos_ogl_light_st0_10059860)
                     : "eax", "ecx", "edx", "cc", "memory", "st", "st(1)");
    return angle;
}
#endif
}
