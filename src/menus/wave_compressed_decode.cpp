#include "wave_compressed.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) bool __fastcall decode_compressed_wave_004f0dc0(CompressedWaveState*, void*, WaveBuffer, std::uint16_t*, std::uint32_t*) {
    __asm {
        push ebx
        mov ebx, dword ptr [esp + 08h]
        push ebp
        push esi
        test ebx, ebx
        push edi
        mov esi, ecx
        je compressed_4f0dd0
        inc dword ptr [ebx]
    compressed_4f0dd0:
        mov eax, dword ptr [esi]
        test eax, eax
        je compressed_4f0de6
        mov ecx, dword ptr [eax]
        dec ecx
        mov dword ptr [eax], ecx
        jne compressed_4f0de6
        push eax
        call mem_free_005cfccc
        add esp, 04h
    compressed_4f0de6:
        sub esp, 010h
        mov eax, offset read_compressed_callback_004f0ba0
        mov ebp, esp
        mov ecx, offset seek_compressed_callback_004f0c90
        mov edx, offset close_compressed_callback_004f0d40
        lea edi, [esi + 04h]
        mov dword ptr [ebp], eax
        push 00h
        push 00h
        mov eax, offset tell_compressed_callback_004f0d50
        mov dword ptr [ebp + 04h], ecx
        push edi
        push esi
        mov dword ptr [esi], ebx
        mov dword ptr [ebp + 08h], edx
        mov dword ptr [ebp + 0ch], eax
        call vorbis_open_callbacks_006befac
        add esp, 020h
        test eax, eax
        jne compressed_4f0e83
        push -01h
        push edi
        call vorbis_info_006befa6
        mov edx, dword ptr [esp + 020h]
        mov cx, word ptr [eax + 04h]
        mov dword ptr [esi + 02d4h], eax
        mov eax, dword ptr [eax + 08h]
        mov word ptr [edx], cx
        mov ecx, dword ptr [esp + 024h]
        push -01h
        push edi
        mov dword ptr [ecx], eax
        call vorbis_pcm_total_006befa0
        add esp, 010h
        mov dword ptr [esi + 02dch], eax
        test ebx, ebx
        mov dword ptr [esi + 02d8h], 00h
        mov byte ptr [esi + 02ech], 01h
        je compressed_4f0e7a
        mov eax, dword ptr [ebx]
        dec eax
        mov dword ptr [ebx], eax
        jne compressed_4f0e7a
        push ebx
        call mem_free_005cfccc
        add esp, 04h
    compressed_4f0e7a:
        xor al, al
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 0ch
    compressed_4f0e83:
        test ebx, ebx
        je compressed_4f0e97
        mov eax, dword ptr [ebx]
        dec eax
        mov dword ptr [ebx], eax
        jne compressed_4f0e97
        push ebx
        call mem_free_005cfccc
        add esp, 04h
    compressed_4f0e97:
        pop edi
        pop esi
        pop ebp
        mov al, 01h
        pop ebx
        ret 0ch
    }
}

__declspec(naked) void __fastcall close_compressed_wave_004f0ef0(CompressedWaveState*) {
    __asm {
        push esi
        mov esi, ecx
        lea eax, [esi + 04h]
        push eax
        call vorbis_clear_006befb8
        add esp, 04h
        mov byte ptr [esi + 02ech], 00h
        pop esi
        ret
    }
}

}

