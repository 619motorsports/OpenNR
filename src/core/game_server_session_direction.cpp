#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_advance_internal.h"

namespace nr2003::core {
using namespace session_advance_detail;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::normalize_track_vector_005f6a70;

// Main binary64 constants shared with the level and lap timing code.
const double session_advance_time_scale_006ee698 = 0x1.23456789abcdfp-12;
const double session_advance_sine_scale_006ee718 = 0x1.921fb53c8d4f1p+0;
static const float session_advance_time_stride_006ee578 = 3600.0f;

// Implementation only. The outer entry supplies the native 68-byte packet and public words.
static void __cdecl update_direction_packet(void* object,volatile U* incoming,volatile U* packet) {
    void* limit_lock=reinterpret_cast<std::uint8_t*>(object)+0x214;
    __asm {
        mov eax,incoming
        fild dword ptr [eax]
        fld qword ptr [eax + 4]
        fmul qword ptr [session_advance_time_scale_006ee698]
        fld st(1)
        faddp st(1),st(0)
        fstp dword ptr [eax]
        fmul dword ptr [session_advance_time_stride_006ee578]
        push limit_lock
        fadd qword ptr [eax + 4]
        fstp dword ptr [eax + 4]
        call network::lock_protected_005f5890
    }
    {
        auto* key=word<U*>(object,0x210);
        auto* encoded=word<U*>(object,0x208);
        __asm push limit_lock
        const auto left=word(encoded),right=word(key);
        packet[4]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    std::uint16_t status;
    __asm {
        mov eax,incoming
        mov ebx,packet
        fld dword ptr [eax]
        fcomp dword ptr [ebx + 10h]
        add esp,8
        fnstsw ax
        mov status,ax
    }
    if ((status&0x4100u)==0) {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0x1e8;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0x1e4);
        auto* encoded=word<U*>(object,0x1dc);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        incoming[0]=left^right;
        __asm call network::unlock_protected_005f58a0
        const auto refreshed=incoming[0];
        __asm add esp,8
        incoming[0]=refreshed;
    } else {
        {
            __asm {push limit_lock
                call network::lock_protected_005f5890}
            auto* key=word<U*>(object,0x210);
            auto* encoded=word<U*>(object,0x208);
            __asm push limit_lock
            const auto left=word(encoded),right=word(key);
            packet[4]=left^right;
            __asm call network::unlock_protected_005f58a0
        }
        void* start_lock=reinterpret_cast<std::uint8_t*>(object)+0x1bc;
        __asm {
            mov eax,incoming
            mov ebx,packet
            fld dword ptr [eax]
            fdiv dword ptr [ebx + 10h]
            push start_lock
            fmul qword ptr [session_advance_sine_scale_006ee718]
            fsin
            fstp dword ptr [ebx + 0Ch]
            call network::lock_protected_005f5890
        }
        {
            auto* key=word<U*>(object,0x1b8);
            auto* encoded=word<U*>(object,0x1b0);
            __asm push start_lock
            const auto left=word(encoded),right=word(key);
            packet[2]=left^right;
            __asm call network::unlock_protected_005f58a0
        }
        {
            void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0x1e8;
            __asm {push lock_address
                call network::lock_protected_005f5890}
            auto* key=word<U*>(object,0x1e4);
            auto* encoded=word<U*>(object,0x1dc);
            __asm push lock_address
            const auto right=word(key),left=word(encoded);
            incoming[0]=right^left;
            __asm call network::unlock_protected_005f58a0
        }
        {
            __asm {push start_lock
                call network::lock_protected_005f5890}
            auto* key=word<U*>(object,0x1b8);
            auto* encoded=word<U*>(object,0x1b0);
            __asm push start_lock
            const auto left=word(encoded),right=word(key);
            packet[4]=left^right;
            __asm call network::unlock_protected_005f58a0
        }
        __asm {
            mov eax,incoming
            mov ebx,packet
            fld dword ptr [eax]
            fsub dword ptr [ebx + 10h]
            add esp,20h
            fmul dword ptr [ebx + 0Ch]
            fadd dword ptr [ebx + 8]
            fstp dword ptr [eax]
        }
    }
    void* amplitude_lock=reinterpret_cast<std::uint8_t*>(object)+0x298;
    __asm {push amplitude_lock
        call network::lock_protected_005f5890}
    {
        auto* key=word<U*>(object,0x294);
        auto* encoded=word<U*>(object,0x28c);
        __asm push amplitude_lock
        const auto left=word(encoded),right=word(key);
        packet[4]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    __asm {
        mov eax,incoming
        mov ebx,packet
        fld dword ptr [eax]
        fcos
        push amplitude_lock
        fchs
        fmul dword ptr [ebx + 10h]
        fstp dword ptr [ebx + 20h]
        call network::lock_protected_005f5890
    }
    {
        auto* key=word<U*>(object,0x294);
        auto* encoded=word<U*>(object,0x28c);
        __asm push amplitude_lock
        const auto left=word(encoded),right=word(key);
        packet[4]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    U first_phase,second_phase;
    void* noise_lock=reinterpret_cast<std::uint8_t*>(object)+0x240;
    __asm {
        mov eax,incoming
        mov ebx,packet
        fld dword ptr [eax]
        fsin
        fchs
        fmul dword ptr [ebx + 10h]
        fstp dword ptr [ebx + 24h]
        fld dword ptr [eax + 4]
        fmul dword ptr [input_span_threshold_006e9824]
        fld st(0)
        call _ftol
        mov edi,eax
        mov first_phase,eax
        mov eax,incoming
        fld dword ptr [eax + 4]
        fmul dword ptr [session_advance_phase_scale_006f6f90]
        mov [eax],edi
        lea edx,[edi + 1]
        mov ebx,packet
        fld st(0)
        mov [ebx + 10h],edx
        call _ftol
        mov ebx,incoming
        fild dword ptr [ebx]
        mov second_phase,eax
        mov [ebx + 4],eax
        push noise_lock
        fsubr st(0),st(2)
        lea eax,[eax + 1]
        mov edi,packet
        mov [edi + 14h],eax
        fmul qword ptr [session_advance_sine_scale_006ee718]
        fsin
        fstp dword ptr [edi + 4]
        fild dword ptr [ebx + 4]
        fsubr st(0),st(1)
        fmul qword ptr [session_advance_sine_scale_006ee718]
        fsin
        fstp dword ptr [edi + 0Ch]
        fstp st(0)
        fstp st(0)
        call network::lock_protected_005f5890
    }
    {
        auto* key=word<U*>(object,0x23c);
        auto* encoded=word<U*>(object,0x234);
        __asm push noise_lock
        const auto left=word(encoded),right=word(key);
        incoming[0]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    __asm {
        mov esi,object
        mov eax,[esi + 154h]
        mov edx,[esi + 2B8h]
        add eax,first_phase
        push edx
        push eax
        call seed_random_005f5650
        mov ecx,[esi + 2B8h]
        push ecx
        call random_uniform_005f56b0
        fsub qword ptr [track_edge_constant_006ea668]
        mov ebx,incoming
        fmul dword ptr [ebx]
        mov edx,[esi + 2B8h]
        push edx
        fadd st(0),st(0)
        fstp dword ptr [ebx + 4]
        call random_uniform_005f56b0
        fmul qword ptr [session_engine_scale_006ee728]
        mov ecx,[esi + 154h]
        mov edi,packet
        mov edi,[edi + 10h]
        mov eax,[esi + 2B8h]
        add ecx,edi
        push eax
        push ecx
        mov ebx,packet
        fstp dword ptr [ebx + 8]
        call seed_random_005f5650
        mov edx,[esi + 2B8h]
        push edx
        call random_uniform_005f56b0
        fsub qword ptr [track_edge_constant_006ea668]
        mov ebx,incoming
        fmul dword ptr [ebx]
        mov eax,[esi + 2B8h]
        push eax
        fadd st(0),st(0)
        mov ebx,packet
        fstp dword ptr [ebx + 18h]
        call random_uniform_005f56b0
        fmul qword ptr [session_engine_scale_006ee728]
        mov edx,[esi + 154h]
        mov ecx,[esi + 2B8h]
        add edx,second_phase
        push ecx
        push edx
        mov ebx,packet
        fstp dword ptr [ebx + 1Ch]
        call seed_random_005f5650
        mov eax,[esi + 2B8h]
        add esp,40h
        push eax
        call random_uniform_005f56b0
        fsub qword ptr [track_edge_constant_006ea668]
        mov ebx,incoming
        fmul dword ptr [ebx]
        mov ecx,[esi + 2B8h]
        push ecx
        fadd st(0),st(0)
        mov ebx,packet
        fstp dword ptr [ebx]
        call random_uniform_005f56b0
        mov edx,[esi + 2B8h]
        mov eax,[esi + 154h]
        fmul qword ptr [session_engine_scale_006ee728]
        push edx
        mov ebx,packet
        mov edx,[ebx + 14h]
        add eax,edx
        push eax
        fstp dword ptr [ebx + 10h]
        call seed_random_005f5650
        mov ecx,[esi + 2B8h]
        push ecx
        call random_uniform_005f56b0
        fsub qword ptr [track_edge_constant_006ea668]
        mov eax,incoming
        fmul dword ptr [eax]
        fadd st(0),st(0)
        mov ebx,packet
        fld dword ptr [ebx + 18h]
        fsub dword ptr [eax + 4]
        fmul dword ptr [ebx + 4]
        fadd dword ptr [eax + 4]
        fstp dword ptr [eax + 4]
        fsub dword ptr [ebx]
        fmul dword ptr [ebx + 0Ch]
        fadd dword ptr [ebx]
        fstp dword ptr [ebx]
        fld dword ptr [ebx + 1Ch]
        fsub dword ptr [ebx + 8]
        fmul dword ptr [ebx + 4]
        mov edx,[esi + 2B8h]
        push edx
        fadd dword ptr [ebx + 8]
        fstp dword ptr [eax]
        call random_uniform_005f56b0
        fmul qword ptr [session_engine_scale_006ee728]
        lea edi,[esi + 118h]
        mov dword ptr [esi + 120h],0
        push edi
        mov eax,incoming
        mov ebx,packet
        fsub dword ptr [ebx + 10h]
        fmul dword ptr [ebx + 0Ch]
        fadd dword ptr [ebx + 10h]
        fld dword ptr [eax]
        fcos
        fmul dword ptr [eax + 4]
        fchs
        fld dword ptr [eax]
        fsin
        fmul dword ptr [eax + 4]
        fchs
        fstp dword ptr [ebx + 3Ch]
        fld st(1)
        fcos
        fmul dword ptr [ebx]
        fchs
        fxch st(2)
        fsin
        fmul dword ptr [ebx]
        fchs
        fstp dword ptr [ebx + 30h]
        fxch st(1)
        fadd st(0),st(1)
        fadd dword ptr [ebx + 20h]
        fstp dword ptr [edi]
        fstp st(0)
        fld dword ptr [ebx + 30h]
        fadd dword ptr [ebx + 3Ch]
        fadd dword ptr [ebx + 24h]
        fstp dword ptr [esi + 11Ch]
        fld dword ptr [edi + 8]
        fld dword ptr [edi + 4]
        fld dword ptr [edi]
        fld st(0)
        fmul st(0),st(1)
        fld st(2)
        fmul st(0),st(3)
        faddp st(1),st(0)
        fld st(3)
        fmul st(0),st(4)
        faddp st(1),st(0)
        fsqrt
        fstp dword ptr [esi + 114h]
        fstp st(0)
        fstp st(0)
        fstp st(0)
        call normalize_track_vector_005f6a70
        fld dword ptr [esi + 11Ch]
        fld dword ptr [edi]
        fpatan
        add esp,1Ch
        fstp dword ptr [esi + 110h]
    }
}

// Main 005A4690, 1,148 bytes. Preserve the original public time words and exposed scratch.
__declspec(naked) void __fastcall update_session_direction_005a4690(void*,void*,U,U,U) {
    __asm {
        sub esp,44h
        lea eax,[esp + 48h]
        mov edx,esp
        push edx
        push eax
        push ecx
        call update_direction_packet
        add esp,0Ch
        add esp,44h
        ret 0Ch
    }
}
}
