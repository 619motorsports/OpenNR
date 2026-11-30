#pragma runtime_checks("", off)
#pragma optimize("", off)
#include "game_server_session_advance_internal.h"

namespace nr2003::core {
using namespace session_advance_detail;
using nr::physics::track_constant_006e9808;
using nr::physics::track_half_006ea44c;
using nr::physics::track_edge_constant_006ea668;

const double session_advance_cosine_scale_006ee720 = 0x1.921fb53c8d4f1p+1;
static const float session_advance_phase_frequency_006f53c0 = 0x1.555556p-4f;

// The original public words and sixteen-byte scratch stay outside the readable helper frame.
static void __cdecl update_level_packet(void* object,volatile U* incoming,volatile U* packet) {
    __asm {
        mov eax,incoming
        fld qword ptr [eax + 4]
        fmul qword ptr [session_advance_time_scale_006ee698]
        fstp dword ptr [eax + 4]
    }
    U variant;
    {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0x2c8;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* encoded=word<U*>(object,0x2bc);
        auto* key=word<U*>(object,0x2c4);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        variant=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    packet[0]=incoming[0]+(variant!=0?6u:0u);
    void* blend_lock=reinterpret_cast<std::uint8_t*>(object)+0x190;
    __asm {
        mov ebx,packet
        fild dword ptr [ebx]
        push blend_lock
        mov eax,incoming
        fadd dword ptr [eax + 4]
        fmul dword ptr [session_advance_phase_frequency_006f53c0]
        fmul qword ptr [session_advance_cosine_scale_006ee720]
        fcos
        fadd qword ptr [track_constant_006e9808]
        fmul dword ptr [track_half_006ea44c]
        fstp dword ptr [ebx + 8]
        call network::lock_protected_005f5890
    }
    {
        auto* key=word<U*>(object,0x18c);
        auto* encoded=word<U*>(object,0x184);
        __asm push blend_lock
        const auto left=word(encoded),right=word(key);
        packet[3]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    {
        void* lock_address=reinterpret_cast<std::uint8_t*>(object)+0x164;
        __asm {push lock_address
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0x160);
        auto* encoded=word<U*>(object,0x158);
        __asm push lock_address
        const auto left=word(encoded),right=word(key);
        packet[0]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    {
        __asm {push blend_lock
            call network::lock_protected_005f5890}
        auto* key=word<U*>(object,0x18c);
        auto* encoded=word<U*>(object,0x184);
        __asm push blend_lock
        const auto left=word(encoded),right=word(key);
        packet[1]=left^right;
        __asm call network::unlock_protected_005f58a0
    }
    __asm {
        mov ebx,incoming
        fild dword ptr [ebx]
        fadd dword ptr [ebx + 4]
        fst dword ptr [ebx]
        call _ftol
        mov esi,object
        mov edx,[esi + 2B8h]
        mov edi,eax
        mov eax,[esi + 154h]
        push edx
        add eax,edi
        mov ebx,incoming
        mov [ebx + 4],edi
        push eax
        call seed_random_005f5650
        mov ecx,[esi + 2B8h]
        mov ebx,incoming
        mov ebx,[ebx + 0Ch]
        push ecx
        call random_uniform_005f56b0
        fsub qword ptr [track_edge_constant_006ea668]
        fmul dword ptr [ebx + 4]
        mov eax,[esi + 154h]
        mov edx,[esi + 2B8h]
        push edx
        fadd st(0),st(0)
        lea ecx,[eax + edi + 1]
        push ecx
        mov eax,incoming
        fstp dword ptr [eax + 0Ch]
        call seed_random_005f5650
        mov edx,[esi + 2B8h]
        push edx
        call random_uniform_005f56b0
        fsub qword ptr [track_edge_constant_006ea668]
        fmul dword ptr [ebx + 4]
        add esp,38h
        fadd st(0),st(0)
        mov eax,incoming
        fsub dword ptr [eax + 0Ch]
        fild dword ptr [eax + 4]
        fsubr dword ptr [eax]
        fmul qword ptr [session_advance_sine_scale_006ee718]
        fsin
        fxch st(1)
        fxch st(1)
        fmulp st(1),st(0)
        fadd dword ptr [eax + 0Ch]
        mov ebx,packet
        fld dword ptr [ebx]
        fsub dword ptr [ebx + 4]
        fmul dword ptr [ebx + 8]
        fadd dword ptr [ebx + 0Ch]
        faddp st(1),st(0)
        fstp dword ptr [esi + 108h]
    }
}

// Main 005A4B10, 420 bytes. The fourth public word becomes the first noise sample.
__declspec(naked) void __fastcall update_session_level_005a4b10(void*,void*,U,U,U,U) {
    __asm {
        sub esp,10h
        lea eax,[esp + 14h]
        mov edx,esp
        push edx
        push eax
        push ecx
        call update_level_packet
        add esp,0Ch
        add esp,10h
        ret 10h
    }
}
}
