#include "main_model_render_attenuation.h"
#include "physics/track_coordinates.h"
#include "physics/track_frame.h"
#include "physics/track_initialization.h"
#include "menus/sound_curves.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::graphics {
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
using nr::physics::track_constant_006ea478;
using nr::physics::track_length_value_00bad918;
using nr2003::menus::exponential_curve_negative_one_006ea4a8;
namespace attenuation_detail {
using U=std::uint32_t;
static volatile U& word(U address) { return *reinterpret_cast<volatile U*>(address); }
static bool greater(std::uint16_t s) { return (s&0x4100u)==0; }
static bool less(std::uint16_t s) { return (s&0x0500u)==0x0100u; }
static void zero() { __asm fld dword ptr [track_zero_006ea454] }

static void callback(volatile U* incoming) {
    std::uint16_t status;
    __asm {mov eax,incoming
        fld dword ptr [eax+8]
        fsub dword ptr [eax]
        fstp dword ptr [eax+8]
        fld dword ptr [eax+4]
        fcomp dword ptr [track_constant_006ea478]
        fnstsw ax
        mov status,ax}
    if(greater(status)) {zero();return;}
    __asm {mov eax,incoming
        fld dword ptr [eax+8]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        mov status,ax}
    if(less(status)) {zero();return;}
    const U kind=incoming[3];
    if(kind!=16&&kind!=11&&kind!=10&&kind!=2&&kind!=1) {zero();return;}
    __asm {mov eax,incoming
        fld dword ptr [eax+8]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        mov status,ax}
    if(greater(status)) incoming[2]=0x3F800000;
    __asm {mov eax,incoming
        fld dword ptr [eax+4]
        fcomp dword ptr [model_attenuation_boundary_006f5e3c]
        fnstsw ax
        mov status,ax}
    if(less(status)) {
        __asm {mov eax,incoming
            fld dword ptr [track_one_006e97d8]
            fmul dword ptr [eax+8]}
        return;
    }
    __asm {mov eax,incoming
        fld dword ptr [eax+4]
        fsub dword ptr [model_attenuation_boundary_006f5e3c]
        fmul dword ptr [model_attenuation_scale_006f5e38]
        fsubr dword ptr [track_one_006e97d8]
        fmul dword ptr [eax+8]}
}

static void sample(volatile U* incoming,volatile U* packet) {
    const U volatile model=incoming[0];
    U index=word(model+0x54)&0x7FFFu;
    if(static_cast<std::int32_t>(index)>=
        *reinterpret_cast<volatile std::int32_t*>(&nr::physics::track_segment_count_00bad920)) {zero();return;}
    const U volatile segment=reinterpret_cast<U>(
        *reinterpret_cast<std::uint8_t* volatile*>(&nr::physics::track_segments_00bcf734))+index*0x1550u;
    std::uint16_t status;
    __asm {mov eax,model
        mov edx,segment
        fld dword ptr [eax+3Ch]
        fsub dword ptr [edx+4]
        fcom dword ptr [exponential_curve_negative_one_006ea4a8]
        fnstsw ax
        mov status,ax}
    if(less(status)) __asm fadd dword ptr [track_length_value_00bad918]
    __asm {mov edx,segment
        fmul dword ptr [edx+0Ch]}
    index=word(segment+0x60);
    const U initial_end=word(segment+0x64);
    incoming[0]=0;
    __asm {mov eax,packet
        fstp dword ptr [eax]
        mov edx,model
        fld dword ptr [edx+8]
        fsub dword ptr [edx+20h]
        fstp dword ptr [eax+8]}
    if(static_cast<std::int32_t>(index)>static_cast<std::int32_t>(initial_end)) {
        __asm {mov eax,incoming
            fld dword ptr [eax]}
        return;
    }
    U row=segment+0x9D8u+index*0x108u;
    do {
        __asm {mov eax,row
            fld dword ptr [eax-0ACh]
            fsub dword ptr [eax-0B0h]}
        const U kind=word(row-0x100u);
        U delta;
        __asm {push kind
            push ecx
            mov eax,packet
            mov edx,row
            fmul dword ptr [eax]
            mov ecx,[eax+8]
            mov delta,ecx
            fadd dword ptr [edx-0B0h]
            mov edx,model
            fsub dword ptr [edx+40h]
            fabs
            fstp dword ptr [eax+4]
            fld dword ptr [eax]
            mov edx,row
            fmul dword ptr [edx+4]
            fadd dword ptr [edx]
            fstp dword ptr [esp]
            push dword ptr [eax+4]
            push delta
            mov edx,incoming
            call dword ptr [edx+4]
            mov edx,incoming
            fcom dword ptr [edx]
            add esp,10h
            fnstsw ax
            mov status,ax}
        if(greater(status)) {
            __asm {mov eax,incoming
                fstp dword ptr [eax]}
        } else __asm fstp st(0)
        const U end=word(segment+0x64);
        ++index;row+=0x108u;
        if(static_cast<std::int32_t>(index)>static_cast<std::int32_t>(end)) break;
    } while(true);
    __asm {mov eax,incoming
        fld dword ptr [eax]}
}
}

// Main00564AD0..00564B79. Retain the actual third argument home and raw ST0 result.
__declspec(naked) double __cdecl model_track_attenuation_callback_00564ad0(
    std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t) {
    __asm {lea eax,[esp+4]
        push eax
        call attenuation_detail::callback
        add esp,4
        _emit 0C3h}
}
// Main0051658A..0051668E. Native12-byte scratch and first public argument stay at entry-relative addresses.
__declspec(naked) double __cdecl sample_model_track_attenuation_0051658a(void*,ModelAttenuationCallback) {
    __asm {sub esp,0Ch
        lea eax,[esp+10h]
        lea edx,[esp]
        push edx
        push eax
        call attenuation_detail::sample
        add esp,8
        add esp,0Ch
        _emit 0C3h}
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
