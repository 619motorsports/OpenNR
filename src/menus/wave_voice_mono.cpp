#include "wave_voice_methods.h"
#include "core/task_clock_math.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

using nr2003::core::ftol_006c5018;

__declspec(naked) std::int32_t __fastcall mono_voice_length_004f21d0(WaveVoice*) {
    __asm {
        mov al, byte ptr [ecx + 02dh]
        test al, al
        je mono_4f21db
        or eax, -01h
        ret
    mono_4f21db:
        mov eax, dword ptr [ecx + 010h]
        test eax, eax
        je mono_4f21e8
        mov eax, dword ptr [eax + 04h]
        add eax, eax
        ret
    mono_4f21e8:
        xor eax, eax
        mov eax, eax
        ret
    }
}

__declspec(naked) std::uint32_t __fastcall read_mono_voice_004f21f0(WaveVoice*, void*, std::uint16_t*, std::uint32_t, std::uint32_t) {
    __asm {
        sub esp, 0ch
        push ebx
        push ebp
        mov ebp, ecx
        push esi
        push edi
        mov eax, dword ptr [ebp + 010h]
        test eax, eax
        je mono_4f2205
        mov eax, dword ptr [eax + 04h]
        jmp mono_4f2207
    mono_4f2205:
        xor eax, eax
    mono_4f2207:
        mov edx, dword ptr [ebp + 014h]
        lea ecx, [eax + eax]
        mov eax, dword ptr [ebp + 010h]
        mov dword ptr [esp + 018h], ecx
        mov esi, eax
        lea ebx, [eax + 08h]
        test esi, esi
        mov dword ptr [esp + 014h], ebx
        je mono_4f2226
        mov esi, dword ptr [esi + 04h]
        jmp mono_4f2228
    mono_4f2226:
        xor esi, esi
    mono_4f2228:
        mov edi, dword ptr [esp + 024h]
        lea eax, [eax + esi + 08h]
        test edi, edi
        mov dword ptr [esp + 010h], eax
        je mono_4f2316
        mov esi, dword ptr [esp + 020h]
        jmp mono_4f2246
    mono_4f2242:
        mov ebx, dword ptr [esp + 014h]
    mono_4f2246:
        cmp edx, dword ptr [esp + 010h]
        je mono_4f2283
        mov al, byte ptr [edx]
        xor ebx, ebx
        xor al, -080h
        add esi, 02h
        mov bh, al
        mov word ptr [esi - 02h], bx
        mov bl, byte ptr [ebp + 028h]
        mov eax, ebx
        xor bl, 01h
        and eax, 0ffh
        mov byte ptr [ebp + 028h], bl
        add edx, eax
        dec edi
        jne mono_4f2242
        mov eax, dword ptr [esp + 024h]
        mov dword ptr [ebp + 014h], edx
        sub eax, edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0ch
        ret 0ch
    mono_4f2283:
        test edi, edi
        je mono_4f2316
        mov al, byte ptr [ebp + 02dh]
        test al, al
        je mono_4f2316
        test ecx, ecx
        je mono_4f2316
        cmp edi, ecx
        mov edx, ebx
        jb mono_4f22e0
    mono_4f22a0:
        cmp ebx, dword ptr [esp + 010h]
        je mono_4f22d8
        mov al, byte ptr [ebp + 028h]
    mono_4f22a9:
        mov cl, byte ptr [edx]
        xor ebx, ebx
        xor cl, -080h
        add esi, 02h
        mov bh, cl
        mov ecx, eax
        and ecx, 0ffh
        mov word ptr [esi - 02h], bx
        add edx, ecx
        mov ecx, dword ptr [esp + 010h]
        xor al, 01h
        cmp edx, ecx
        jne mono_4f22a9
        mov ecx, dword ptr [esp + 018h]
        mov ebx, dword ptr [esp + 014h]
        mov byte ptr [ebp + 028h], al
    mono_4f22d8:
        sub edi, ecx
        mov edx, ebx
        cmp edi, ecx
        jae mono_4f22a0
    mono_4f22e0:
        test edi, edi
        je mono_4f2316
        mov al, byte ptr [ebp + 028h]
        mov dword ptr [esp + 020h], edi
    mono_4f22eb:
        mov cl, byte ptr [edx]
        xor ebx, ebx
        xor cl, -080h
        add esi, 02h
        mov bh, cl
        mov ecx, eax
        and ecx, 0ffh
        mov word ptr [esi - 02h], bx
        add edx, ecx
        mov ecx, dword ptr [esp + 020h]
        xor al, 01h
        dec edi
        dec ecx
        mov dword ptr [esp + 020h], ecx
        jne mono_4f22eb
        mov byte ptr [ebp + 028h], al
    mono_4f2316:
        mov eax, dword ptr [esp + 024h]
        mov dword ptr [ebp + 014h], edx
        sub eax, edi
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 0ch
        ret 0ch
    }
}

__declspec(naked) std::uint32_t __fastcall skip_mono_voice_004f2330(WaveVoice*, void*, std::uint32_t) {
    __asm {
        push ecx
        mov eax, dword ptr [ecx + 010h]
        test eax, eax
        je mono_4f233d
        mov eax, dword ptr [eax + 04h]
        jmp mono_4f233f
    mono_4f233d:
        xor eax, eax
    mono_4f233f:
        push ebx
        lea ebx, [eax + eax]
        mov eax, dword ptr [ecx + 010h]
        push ebp
        push esi
        push edi
        mov edi, dword ptr [ecx + 014h]
        lea edx, [eax + 08h]
        mov dword ptr [esp + 010h], edx
        mov edx, eax
        test edx, edx
        je mono_4f235e
        mov edx, dword ptr [edx + 04h]
        jmp mono_4f2360
    mono_4f235e:
        xor edx, edx
    mono_4f2360:
        mov esi, dword ptr [esp + 018h]
        lea eax, [eax + edx + 08h]
        test esi, esi
        je mono_4f23d0
    mono_4f236c:
        cmp edi, eax
        je mono_4f2397
        mov dl, byte ptr [ecx + 028h]
        mov ebp, edx
        xor dl, 01h
        and ebp, 0ffh
        mov byte ptr [ecx + 028h], dl
        add edi, ebp
        dec esi
        jne mono_4f236c
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [ecx + 014h], edi
        sub eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 04h
    mono_4f2397:
        test esi, esi
        je mono_4f23d0
        mov al, byte ptr [ecx + 02dh]
        test al, al
        je mono_4f23d0
        test ebx, ebx
        je mono_4f23d0
        mov edi, dword ptr [esp + 010h]
        cmp esi, ebx
        jb mono_4f23b4
    mono_4f23ae:
        sub esi, ebx
        cmp esi, ebx
        jae mono_4f23ae
    mono_4f23b4:
        test esi, esi
        je mono_4f23d0
        mov dl, byte ptr [ecx + 028h]
        mov ebx, esi
    mono_4f23bd:
        mov eax, edx
        xor dl, 01h
        and eax, 0ffh
        add edi, eax
        dec esi
        dec ebx
        jne mono_4f23bd
        mov byte ptr [ecx + 028h], dl
    mono_4f23d0:
        mov eax, dword ptr [esp + 018h]
        mov dword ptr [ecx + 014h], edi
        sub eax, esi
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 04h
    }
}

__declspec(naked) void __fastcall seek_mono_voice_004f23f0(WaveVoice*, void*, float) {
    __asm {
        sub esp, 08h
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 010h]
        test eax, eax
        je mono_4f2402
        mov eax, dword ptr [eax + 04h]
        jmp mono_4f2404
    mono_4f2402:
        xor eax, eax
    mono_4f2404:
        mov dword ptr [esp + 04h], eax
        mov dword ptr [esp + 08h], 00h
        fild qword ptr [esp + 04h]
        fmul dword ptr [esp + 010h]
        call ftol_006c5018
        mov ecx, dword ptr [esi + 010h]
        lea edx, [eax + ecx + 07h]
        mov dword ptr [esi + 014h], edx
        pop esi
        add esp, 08h
        ret 04h
    }
}

__declspec(naked) float __fastcall mono_voice_position_004f2430(WaveVoice*) {
    __asm {
        mov eax, dword ptr [ecx + 010h]
        mov edx, dword ptr [ecx + 014h]
        mov ecx, dword ptr [ecx + 010h]
        sub esp, 08h
        add eax, 08h
        test ecx, ecx
        je mono_4f2448
        mov ecx, dword ptr [ecx + 04h]
        jmp mono_4f244a
    mono_4f2448:
        xor ecx, ecx
    mono_4f244a:
        sub edx, eax
        mov dword ptr [esp + 04h], 00h
        // Keep the original zero displacement in MOV [ESP], EDX.
        _emit 089h
        _emit 054h
        _emit 024h
        _emit 000h
        // FILD dword ptr [ESP].
        _emit 0dbh
        _emit 044h
        _emit 024h
        _emit 000h
        // MOV [ESP], ECX.
        _emit 089h
        _emit 04ch
        _emit 024h
        _emit 000h
        // FIDIV dword ptr [ESP].
        _emit 0dah
        _emit 074h
        _emit 024h
        _emit 000h
        add esp, 08h
        ret
    }
}

}

