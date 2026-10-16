#include "game_server_track_initialize.h"
#include "game_server_track_reactions.h"
#include "../physics/track_links.h"
#include "../physics/track_coordinates.h"
#include "../physics/track_frame.h"

namespace nr2003::core {
using nr::physics::normalize_track_vector_005f6a70;
using nr::physics::track_zero_006ea454;

// NR2003.exe 005F5CE0, 123 bytes. Keep the status-word gate and late output-pointer read.
__declspec(noinline) void* __cdecl build_track_reset_axes_005f5ce0(void*, void*, const void*) {
    struct Capture {
        volatile std::uint32_t* words;
        const void* basis;
        void* axis;
        void* result;
        std::uint8_t fallback;
    } volatile saved;
    __asm {
        lea eax, [ebp + 8]
        mov saved.words, eax
        mov edi, [eax + 8]
        mov saved.basis, edi
        fld dword ptr [edi + 8]
        fcomp dword ptr [track_zero_006ea454]
        fnstsw ax
        test ah, 044h
        setnp saved.fallback
    }
    if (saved.fallback) {
        auto* axis = reinterpret_cast<volatile std::uint32_t*>(saved.words[0]);
        axis[2] = 0;
        return const_cast<std::uint32_t*>(axis);
    }
    saved.axis = reinterpret_cast<void*>(saved.words[0]);
    __asm {
        mov esi, saved.axis
        mov edi, saved.basis
        push esi
        fld dword ptr [esi]
        fmul dword ptr [edi]
        fld dword ptr [edi + 4]
        fmul dword ptr [esi + 4]
        faddp st(1), st(0)
        fdiv dword ptr [edi + 8]
        fchs
        fstp dword ptr [esi + 8]
        call normalize_track_vector_005f6a70
        fld dword ptr [esi + 8]
        fmul dword ptr [edi + 4]
        fld dword ptr [esi + 4]
        fmul dword ptr [edi + 8]
        mov eax, saved.words
        mov eax, [eax + 4]
        add esp, 4
        fsubp st(1), st(0)
        fld dword ptr [esi]
        fmul dword ptr [edi + 8]
        fld dword ptr [esi + 8]
        fmul dword ptr [edi]
        fsubp st(1), st(0)
        fld dword ptr [edi]
        fmul dword ptr [esi + 4]
        fld dword ptr [esi]
        fmul dword ptr [edi + 4]
        fsubp st(1), st(0)
        fstp dword ptr [eax + 8]
        fxch st(1)
        fstp dword ptr [eax]
        fstp dword ptr [eax + 4]
        mov saved.result, eax
    }
    return saved.result;
}

// NR2003.exe 005F74A0, 18 bytes. The output pointer is read after both input loads.
__declspec(noinline) void* __cdecl write_track_reset_angle_005f74a0(void*, const void*) {
    void* volatile result;
    __asm {
        mov eax, [ebp + 0ch]
        fld dword ptr [eax + 0ch]
        fld dword ptr [eax]
        fpatan
        mov eax, [ebp + 8]
        fstp dword ptr [eax]
        mov result, eax
    }
    return result;
}

// NR2003.exe 0051E1C0, 221 bytes. Keep the linked call packets and ordered x87 stores.
__declspec(noinline) void* __cdecl write_track_reset_coordinates_0051e1c0(
    void*, std::uint32_t, void*, void*, void*, void*, void*, void*, void*, void*, void*, void*) {
    struct Capture {
        volatile std::uint32_t* words;
        const volatile std::uint32_t* frame;
        volatile std::uint32_t* first;
        void* second;
        void* result;
        std::uint32_t second_word;
    } volatile saved;
    __asm {
        lea eax, [ebp + 8]
        mov saved.words, eax
        mov esi, [eax]
        mov saved.frame, esi
        mov edi, [eax + 028h]
        mov saved.first, edi
        mov edx, [eax + 02ch]
        mov saved.second, edx
    }
    saved.first[0] = saved.frame[0x34 / 4];
    saved.second_word = saved.frame[0x38 / 4];
    __asm {
        mov esi, saved.frame
        lea ebx, [esi + 024h]
        mov edi, saved.first
        push ebx
        push saved.second
        push edi
        mov ecx, saved.second_word
        mov [edi + 4], ecx
        call build_track_reset_axes_005f5ce0
        push dword ptr [esi + 03ch]
        call track_position_wrap_0051700a
        mov ecx, saved.words
        mov eax, [ecx + 8]
        mov edx, [ecx + 0ch]
        fstp dword ptr [eax]
        mov ecx, [esi + 040h]
        mov eax, saved.words
        mov eax, [eax + 018h]
        mov [edx], ecx
        mov ecx, saved.words
        mov edx, [ecx + 01ch]
        fld dword ptr [esi + 014h]
        fmul dword ptr [edi + 8]
        fld dword ptr [esi + 010h]
        fmul dword ptr [edi + 4]
        mov ecx, [ecx + 010h]
        faddp st(1), st(0)
        fld dword ptr [esi + 0ch]
        fmul dword ptr [edi]
        faddp st(1), st(0)
        fmul dword ptr [track_child_update_speed_bias_006efe48]
        fstp dword ptr [eax]
        mov eax, saved.second
        fld dword ptr [esi + 014h]
        fmul dword ptr [eax + 8]
        fld dword ptr [esi + 010h]
        fmul dword ptr [eax + 4]
        mov eax, saved.words
        mov edi, [eax + 020h]
        faddp st(1), st(0)
        mov eax, saved.second
        fld dword ptr [eax]
        fmul dword ptr [esi + 0ch]
        faddp st(1), st(0)
        fmul dword ptr [track_child_update_speed_bias_006efe48]
        fstp dword ptr [edx]
        mov eax, saved.words
        fld dword ptr [eax + 4]
        fadd dword ptr [esi + 030h]
        lea eax, [esi + 058h]
        push eax
        fsubr dword ptr [esi + 8]
        fmul dword ptr [esi + 02ch]
        fstp dword ptr [ecx]
        fld dword ptr [esi + 014h]
        fmul dword ptr [ebx + 8]
        fld dword ptr [esi + 010h]
        fmul dword ptr [ebx + 4]
        mov edx, saved.words
        push dword ptr [edx + 014h]
        faddp st(1), st(0)
        fld dword ptr [esi + 0ch]
        fmul dword ptr [ebx]
        faddp st(1), st(0)
        fmul dword ptr [track_child_update_speed_bias_006efe48]
        fstp dword ptr [edi]
        call write_track_reset_angle_005f74a0
        fld dword ptr [esi + 094h]
        fmul dword ptr [track_child_update_speed_bias_006efe48]
        mov eax, saved.words
        mov eax, [eax + 024h]
        add esp, 018h
        fstp dword ptr [eax]
        mov saved.result, eax
    }
    return saved.result;
}
}
