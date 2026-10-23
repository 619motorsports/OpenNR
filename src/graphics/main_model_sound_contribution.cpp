#include "main_model_render_attenuation.h"
#include "menus/sound_bank_playback_control.h"
#include "physics/track_coordinates.h"

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::graphics {
using nr::physics::track_zero_006ea454;
using nr::physics::track_one_006e97d8;
namespace sound_contribution_detail {
using U=std::uint32_t;
static volatile U& word(U address) { return *reinterpret_cast<volatile U*>(address); }
static void mix(volatile U* incoming,volatile U* packet) {
    if(word(reinterpret_cast<U>(model_sound_curve_override_00bf8a88))==0) {
        const U object=incoming[0];
        __asm {mov ecx,object
            mov edx,[ecx]
            call dword ptr [edx+30h]}
        return;
    }
    const U volatile second=incoming[2];
    const U volatile first=incoming[1];
    incoming[0]=0;
    const U base=reinterpret_cast<U>(model_sound_curve_buffers_00bf8a08);
    U cursor=base;
    do {
        const U buffer=word(cursor);
        const U mode=word(buffer+0x44u);
        bool skip=false;
        if(mode==3||mode==4) {
            const U other_mode=word(buffer+0x5Cu);
            skip=other_mode==3||other_mode==4;
        }
        if(!skip&&word(buffer+0xA8u)==0) {
            const U volatile curve=buffer+0x40u;
            __asm {push 0
                mov eax,packet
                add eax,8
                push first
                push eax
                mov ecx,curve
                call nr2003::menus::evaluate_sound_buffer_curve_004e9ce0
                push 0
                mov eax,packet
                push second
                push eax
                mov ecx,curve
                add ecx,18h
                call nr2003::menus::evaluate_sound_buffer_curve_004e9ce0}
            __asm {mov eax,packet
                fld dword ptr [eax+4]
                fmul dword ptr [eax+0Ch]
                fst dword ptr [eax+14h]
                mov edx,incoming
                fadd dword ptr [edx]
                fstp dword ptr [edx]}
        }
        cursor+=4;
    } while(cursor-base<0x80u);
    std::uint16_t status;
    __asm {mov eax,incoming
        fld dword ptr [eax]
        fcomp dword ptr [track_one_006e97d8]
        fnstsw ax
        mov status,ax}
    if((status&0x4100u)==0) incoming[0]=0x3F800000;
    else {
        __asm {mov eax,incoming
            fld dword ptr [eax]
            fcomp dword ptr [track_zero_006ea454]
            fnstsw ax
            mov status,ax}
        if((status&0x0500u)==0x0100u) incoming[0]=0;
    }
    __asm {fld dword ptr [model_sound_curve_maximum_00bf8ad8]
        fsub dword ptr [model_sound_curve_minimum_00bf8ad4]
        mov eax,incoming
        fmul dword ptr [eax]
        fadd dword ptr [model_sound_curve_minimum_00bf8ad4]}
}
}

void __cdecl mix_model_sound_curves_in_frame(volatile std::uint32_t* incoming,volatile std::uint32_t* packet) {
    sound_contribution_detail::mix(incoming,packet);
}

// Main005577D0..005578C0. Both real curve outputs remain in the original24-byte packet.
__declspec(naked) double __cdecl mix_model_sound_curves_005577d0(void*,std::uint32_t,std::uint32_t) {
    __asm {sub esp,18h
        lea eax,[esp+1Ch]
        lea edx,[esp]
        push edx
        push eax
        call sound_contribution_detail::mix
        add esp,8
        add esp,18h
        _emit 0C3h}
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
