#include "ogl_lod_control.h"
#include "ogl_configuration_construct.h"
#include "ogl_display_profile.h"
#include "ogl_frame_timing.h"
#include "ogl_texture_upload.h"

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001A580..1001A5B8. Reload the public double for each independent rounded output.
void __fastcall set_ogl_lod_1001a580(void*, void*, volatile double value_home) {
    auto* input = &value_home;
    __asm {
        mov edx, input
        fld qword ptr [edx]
        fstp dword ptr [ogl_lod_value_10070ff8]
        fld qword ptr [edx]
        fmul qword ptr [ogl_lod_detail_scale_10066170]
        fadd dword ptr [ogl_upload_one_100653d0]
        fstp dword ptr [ogl_lod_detail_10070ffc]
        fld qword ptr [edx]
        fmul qword ptr [ogl_lod_bias_scale_10066168]
        fadd dword ptr [ogl_timing_bias_10065814]
        fstp dword ptr [ogl_lod_bias_10071000]
    }
}

// rend_ogl.dll 1001A5C0..1001A5C6. Return the real float through the ordinary Win32 ST0 result.
double __fastcall query_ogl_lod_1001a5c0(void*) {
    return ogl_lod_value_10070ff8;
}

// rend_ogl.dll 1001A5F0..1001A662. The old mode word is read only after a failed or bypassed profile read.
std::uint32_t __fastcall analyze_ogl_display_1001a5f0(void* object, void*,
    void* volatile old_home, void* volatile new_home, std::uint32_t volatile force_home) {
    void* volatile owner = object;
    const auto force = *reinterpret_cast<const volatile std::uint8_t*>(&force_home);
    auto* candidate = new_home;
    if (force == 0 && read_ogl_display_profile_1001aaa0(ogl_configuration_10079ed0, nullptr, candidate) == 1) return 1;
    auto* previous = old_home;
    using ChangeMode = void (__thiscall*)(void*, void*);
    if (previous != candidate) {
        auto table = ogl_frame_field<const volatile std::uintptr_t*>(owner, 0);
        reinterpret_cast<ChangeMode>(table[0x40 / 4])(owner, candidate);
        auto* mode_table = ogl_frame_field<void*>(candidate, 0);
        auto* renderer_table = ogl_frame_field<void*>(owner, 0);
        // Height is already a pending viewport argument while the fresh width getter runs.
        __asm {
            mov esi, candidate
            mov edi, renderer_table
            mov edx, mode_table
            mov ecx, esi
            call dword ptr [edx+4]
            push eax
            mov eax, dword ptr [esi]
            mov ecx, esi
            call dword ptr [eax]
            push eax
            push 0
            push 0
            mov ecx, owner
            call dword ptr [edi+0Ch]
        }
    }
    const auto result = benchmark_ogl_display_1001b0e0(ogl_configuration_10079ed0, nullptr, candidate);
    if (previous != candidate) {
        auto table = ogl_frame_field<const volatile std::uintptr_t*>(owner, 0);
        reinterpret_cast<ChangeMode>(table[0x40 / 4])(owner, previous);
    }
    return result;
}
}
#pragma optimize("", on)
