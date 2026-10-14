#include "wave_voice_mono_22050.h"
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;

__declspec(naked) std::uint32_t __fastcall read_mono_22050_voice_004f1ac0(WaveVoice*, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 0x8
        push ebx
        push ebp
        push esi
        mov esi, ecx
        push edi
        mov dword ptr [esp + 0x14], esi
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je mono22050_4f1ad9
        mov ecx, dword ptr [eax + 0x4]
        jmp mono22050_4f1adb
    mono22050_4f1ad9:
        xor ecx, ecx
    mono22050_4f1adb:
        mov eax, dword ptr [esi + 0x10]
        mov edx, dword ptr [esi + 0x14]
        mov esi, eax
        mov dword ptr [esp + 0x10], ecx
        test esi, esi
        lea ebx, [eax + 0x8]
        je mono22050_4f1af3
        mov esi, dword ptr [esi + 0x4]
        jmp mono22050_4f1af5
    mono22050_4f1af3:
        xor esi, esi
    mono22050_4f1af5:
        mov edi, dword ptr [esp + 0x20]
        lea ebp, [eax + esi + 0x8]
        test edi, edi
        je mono22050_4f1b7c
        mov esi, dword ptr [esp + 0x1c]
        jmp mono22050_4f1b0b
    mono22050_4f1b07:
        mov ecx, dword ptr [esp + 0x10]
    mono22050_4f1b0b:
        cmp edx, ebp
        je mono22050_4f1b24
        mov al, byte ptr [edx]
        xor ecx, ecx
        xor al, -0x80
        add esi, 0x2
        mov ch, al
        inc edx
        mov word ptr [esi - 0x2], cx
        dec edi
        jne mono22050_4f1b07
        jmp mono22050_4f1b7c
    mono22050_4f1b24:
        test edi, edi
        je mono22050_4f1b7c
        mov eax, dword ptr [esp + 0x14]
        cmp byte ptr [eax + 0x2d], 0x0
        je mono22050_4f1b7c
        test ecx, ecx
        je mono22050_4f1b7c
        cmp edi, ecx
        mov edx, ebx
        jb mono22050_4f1b61
    mono22050_4f1b3c:
        cmp ebx, ebp
        je mono22050_4f1b59
    mono22050_4f1b40:
        mov cl, byte ptr [edx]
        xor eax, eax
        xor cl, -0x80
        add esi, 0x2
        mov ah, cl
        inc edx
        mov word ptr [esi - 0x2], ax
        cmp edx, ebp
        jne mono22050_4f1b40
        mov ecx, dword ptr [esp + 0x10]
    mono22050_4f1b59:
        sub edi, ecx
        mov edx, ebx
        cmp edi, ecx
        jae mono22050_4f1b3c
    mono22050_4f1b61:
        test edi, edi
        je mono22050_4f1b7c
        mov ebp, edi
    mono22050_4f1b67:
        mov cl, byte ptr [edx]
        xor eax, eax
        xor cl, -0x80
        add esi, 0x2
        mov ah, cl
        inc edx
        mov word ptr [esi - 0x2], ax
        dec edi
        dec ebp
        jne mono22050_4f1b67
    mono22050_4f1b7c:
        mov eax, dword ptr [esp + 0x20]
        mov ecx, dword ptr [esp + 0x14]
        sub eax, edi
        pop edi
        pop esi
        pop ebp
        mov dword ptr [ecx + 0x14], edx
        pop ebx
        add esp, 0x8
        ret 0xc
    }
}

__declspec(naked) std::uint32_t __fastcall skip_mono_22050_voice_004f1ba0(WaveVoice*, void*, std::uint32_t) {
    __asm {
        mov eax, dword ptr [ecx + 0x10]
        push ebx
        push esi
        push edi
        test eax, eax
        je mono22050_4f1baf
        mov ebx, dword ptr [eax + 0x4]
        jmp mono22050_4f1bb1
    mono22050_4f1baf:
        xor ebx, ebx
    mono22050_4f1bb1:
        mov edx, dword ptr [ecx + 0x10]
        mov esi, dword ptr [ecx + 0x14]
        mov eax, edx
        test eax, eax
        lea edi, [edx + 0x8]
        je mono22050_4f1bc5
        mov eax, dword ptr [eax + 0x4]
        jmp mono22050_4f1bc7
    mono22050_4f1bc5:
        xor eax, eax
    mono22050_4f1bc7:
        cmp byte ptr [ecx + 0x2d], 0x0
        je mono22050_4f1be8
        mov eax, esi
        mov esi, dword ptr [esp + 0x10]
        sub eax, edi
        xor edx, edx
        add eax, esi
        div ebx
        mov eax, esi
        add edx, edi
        pop edi
        pop esi
        mov dword ptr [ecx + 0x14], edx
        pop ebx
        ret 0x4
    mono22050_4f1be8:
        test ebx, ebx
        je mono22050_4f1c13
        sub edx, esi
        lea eax, [edx + eax + 0x8]
        mov edx, dword ptr [esp + 0x10]
        cmp edx, eax
        jbe mono22050_4f1c06
        lea edx, [eax + esi]
        pop edi
        pop esi
        mov dword ptr [ecx + 0x14], edx
        pop ebx
        ret 0x4
    mono22050_4f1c06:
        add esi, edx
        pop edi
        mov dword ptr [ecx + 0x14], esi
        pop esi
        mov eax, edx
        pop ebx
        ret 0x4
    mono22050_4f1c13:
        pop edi
        pop esi
        xor eax, eax
        pop ebx
        ret 0x4
    }
}

__declspec(naked) void __fastcall seek_mono_22050_voice_004f1c20(WaveVoice*, void*, float) {
    __asm {
        sub esp, 0x8
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 0x10]
        test eax, eax
        je mono22050_4f1c32
        mov eax, dword ptr [eax + 0x4]
        jmp mono22050_4f1c34
    mono22050_4f1c32:
        xor eax, eax
    mono22050_4f1c34:
        mov dword ptr [esp + 0x4], eax
        mov dword ptr [esp + 0x8], 0x0
        fild qword ptr [esp + 0x4]
        fmul dword ptr [esp + 0x10]
        call ftol_006c5018
        mov ecx, dword ptr [esi + 0x10]
        lea edx, [eax + ecx + 0x7]
        mov dword ptr [esi + 0x14], edx
        pop esi
        add esp, 0x8
        ret 0x4
    }
}

__declspec(naked) float __fastcall mono_22050_voice_position_004f1c60(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 0x10]
        mov edx, dword ptr [ecx + 0x14]
        mov ecx, dword ptr [ecx + 0x10]
        sub esp, 0x8
        add eax, 0x8
        test ecx, ecx
        je mono22050_4f1c78
        mov ecx, dword ptr [ecx + 0x4]
        jmp mono22050_4f1c7a
    mono22050_4f1c78:
        xor ecx, ecx
    mono22050_4f1c7a:
        sub edx, eax
        mov dword ptr [esp + 0x4], 0x0
        // Keep the original explicit zero displacements in these four instructions.
        _emit 0x89
        _emit 0x54
        _emit 0x24
        _emit 0x00
        _emit 0xDB
        _emit 0x44
        _emit 0x24
        _emit 0x00
        _emit 0x89
        _emit 0x4C
        _emit 0x24
        _emit 0x00
        _emit 0xDA
        _emit 0x74
        _emit 0x24
        _emit 0x00
        add esp, 0x8
        ret
    }
}

}

