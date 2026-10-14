#include "wave_voice_mono_22050_16.h"
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;

__declspec(naked) std::uint32_t __fastcall read_mono_22050_16_voice_004f1750(WaveVoice*, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 0xc
        mov eax, dword ptr [ecx + 0x10]
        mov dword ptr [esp + 0x8], ecx
        test eax, eax
        je mono16_4f1763
        mov eax, dword ptr [eax + 0x4]
        jmp mono16_4f1765
    mono16_4f1763:
        xor eax, eax
    mono16_4f1765:
        cdq
        sub eax, edx
        push ebx
        mov ebx, dword ptr [ecx + 0x10]
        push ebp
        sar eax, 1
        push esi
        mov esi, dword ptr [ecx + 0x14]
        lea ebp, [eax + eax]
        mov edx, dword ptr [esp + 0x20]
        mov ecx, ebp
        add ebx, 0x8
        sub ecx, esi
        push edi
        add ecx, ebx
        mov dword ptr [esp + 0x14], esi
        sar ecx, 1
        cmp edx, ecx
        mov dword ptr [esp + 0x10], ecx
        ja mono16_4f1796
        mov dword ptr [esp + 0x10], edx
    mono16_4f1796:
        mov ecx, dword ptr [esp + 0x10]
        mov edi, dword ptr [esp + 0x20]
        add ecx, ecx
        mov edx, ecx
        shr ecx, 0x2
        rep movsd
        mov ecx, edx
        mov edx, dword ptr [esp + 0x24]
        and ecx, 0x3
        rep movsb
        mov ecx, dword ptr [esp + 0x10]
        mov edi, dword ptr [esp + 0x14]
        mov esi, dword ptr [esp + 0x10]
        add ecx, ecx
        add edi, ecx
        sub edx, esi
        mov dword ptr [esp + 0x14], edi
        je mono16_4f182d
        mov esi, dword ptr [esp + 0x18]
        cmp byte ptr [esi + 0x2d], 0x0
        je mono16_4f182d
        test eax, eax
        je mono16_4f182d
        mov esi, dword ptr [esp + 0x20]
        add esi, ecx
        cmp edx, eax
        mov dword ptr [esp + 0x20], esi
        jb mono16_4f180d
    mono16_4f17e6:
        mov edi, dword ptr [esp + 0x20]
        mov ecx, ebp
        mov esi, ebx
        sub edx, eax
        shr ecx, 0x2
        rep movsd
        mov ecx, ebp
        lea ebp, [eax + eax]
        and ecx, 0x3
        rep movsb
        mov edi, dword ptr [esp + 0x20]
        add edi, ebp
        cmp edx, eax
        mov dword ptr [esp + 0x20], edi
        jae mono16_4f17e6
    mono16_4f180d:
        mov edi, dword ptr [esp + 0x20]
        add edx, edx
        mov ecx, edx
        mov esi, ebx
        mov eax, ecx
        add edx, ebx
        shr ecx, 0x2
        rep movsd
        mov ecx, eax
        mov dword ptr [esp + 0x14], edx
        and ecx, 0x3
        xor edx, edx
        rep movsb
    mono16_4f182d:
        mov eax, dword ptr [esp + 0x18]
        mov ecx, dword ptr [esp + 0x14]
        pop edi
        pop esi
        mov dword ptr [eax + 0x14], ecx
        mov eax, dword ptr [esp + 0x1c]
        pop ebp
        sub eax, edx
        pop ebx
        add esp, 0xc
        ret 0xc
    }
}

__declspec(naked) std::uint32_t __fastcall skip_mono_22050_16_voice_004f1850(WaveVoice*, void*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [ecx + 0x10]
        test eax, eax
        je mono16_4f185c
        mov eax, dword ptr [eax + 0x4]
        jmp mono16_4f185e
    mono16_4f185c:
        xor eax, eax
    mono16_4f185e:
        cdq
        push ebx
        sub eax, edx
        mov edx, dword ptr [ecx + 0x10]
        push esi
        push edi
        mov esi, eax
        mov eax, dword ptr [ecx + 0x14]
        mov edi, edx
        sar esi, 1
        test edi, edi
        lea ebx, [edx + 0x8]
        je mono16_4f187c
        mov edi, dword ptr [edi + 0x4]
        jmp mono16_4f187e
    mono16_4f187c:
        xor edi, edi
    mono16_4f187e:
        cmp byte ptr [ecx + 0x2d], 0x0
        je mono16_4f18a0
        mov edi, dword ptr [esp + 0x10]
        sub eax, ebx
        sar eax, 1
        add eax, edi
        xor edx, edx
        div esi
        lea eax, [ebx + 2*edx]
        mov dword ptr [ecx + 0x14], eax
        mov eax, edi
        pop edi
        pop esi
        pop ebx
        ret 0x4
    mono16_4f18a0:
        test esi, esi
        je mono16_4f18d0
        mov esi, dword ptr [esp + 0x10]
        sub edx, eax
        lea edx, [edx + edi + 0x8]
        shr edx, 1
        cmp esi, edx
        jbe mono16_4f18c2
        lea eax, [eax + 2*edx]
        pop edi
        mov dword ptr [ecx + 0x14], eax
        pop esi
        mov eax, edx
        pop ebx
        ret 0x4
    mono16_4f18c2:
        lea edx, [eax + 2*esi]
        mov eax, esi
        pop edi
        pop esi
        mov dword ptr [ecx + 0x14], edx
        pop ebx
        ret 0x4
    mono16_4f18d0:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        ret 0x4
    }
}

__declspec(naked) void __fastcall seek_mono_22050_16_voice_004f18e0(WaveVoice*, void*, float) {
    __asm {
        sub esp, 0x8
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je mono16_4f18f2
        mov eax, dword ptr [eax + 0x4]
        jmp mono16_4f18f4
    mono16_4f18f2:
        xor eax, eax
    mono16_4f18f4:
        mov dword ptr [esp + 0x4], eax
        mov dword ptr [esp + 0x8], 0x0
        fild qword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x10]
        call ftol_006c5018
        mov ecx, dword ptr [esi + 0x10]
        and al, -0x2
        lea edx, [eax + ecx + 0x6]
        mov dword ptr [esi + 0x14], edx
        pop esi
        add esp, 0x8
        ret 0x4
    }
}

__declspec(naked) float __fastcall mono_22050_16_voice_position_004f1920(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 0x10]
        mov edx, dword ptr [ecx + 0x14]
        mov ecx, dword ptr [ecx + 0x10]
        sub esp, 0x8
        add eax, 0x8
        test ecx, ecx
        je mono16_4f1938
        mov ecx, dword ptr [ecx + 0x4]
        jmp mono16_4f193a
    mono16_4f1938:
        xor ecx, ecx
    mono16_4f193a:
        sub edx, eax
        mov dword ptr [esp + 0x4], 0x0
        // Keep the original explicit zero displacements.
        _emit 0x89
        _emit 0x54
        _emit 0x24
        _emit 0x00
        _emit 0xdb
        _emit 0x44
        _emit 0x24
        _emit 0x00
        _emit 0x89
        _emit 0x4c
        _emit 0x24
        _emit 0x00
        _emit 0xda
        _emit 0x74
        _emit 0x24
        _emit 0x00
        add esp, 0x8
        ret
    }
}

}

