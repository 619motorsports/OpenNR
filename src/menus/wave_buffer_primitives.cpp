#include "wave_input.h"

namespace nr2003::menus {

__declspec(naked) WaveBuffer* __fastcall copy_wave_buffer_004ee120(WaveBuffer*, void*, const WaveBuffer*) {
    __asm {
        mov eax, ecx
        mov ecx, [esp + 4]
        mov edx, [ecx]
        test edx, edx
        mov [eax], edx
        jz copy_done
        inc dword ptr [edx]
    copy_done:
        ret 4
    }
}
__declspec(naked) WaveBuffer* __fastcall copy_wave_buffer_004ee190(WaveBuffer*, void*, const WaveBuffer*) {
    __asm {
        mov eax, ecx
        mov ecx, [esp + 4]
        mov edx, [ecx]
        test edx, edx
        mov [eax], edx
        jz decoded_copy_done
        inc dword ptr [edx]
    decoded_copy_done:
        ret 4
    }
}
__declspec(naked) WaveBuffer* __fastcall initialize_wave_buffer_004ee1b0(WaveBuffer*, void*, WaveBlock*) {
    __asm {
        mov edx, [esp + 4]
        mov eax, ecx
        test edx, edx
        mov [eax], edx
        jz initialize_done
        inc dword ptr [edx]
    initialize_done:
        ret 4
    }
}
__declspec(naked) WaveBlock* __fastcall initialize_wave_block_004ee1d0(WaveBlock*, void*,
    std::int32_t, const std::uint8_t*) {
    __asm {
        push edi
        mov edi, [esp + 8]
        mov eax, ecx
        test edi, edi
        mov dword ptr [eax], 0
        mov [eax + 4], edi
        jle block_done
        push ebp
        mov ebp, [esp + 010h]
        push esi
        mov esi, -8
        lea edx, [eax + 8]
        sub esi, eax
    fill_byte:
        test edx, edx
        jz next_byte
        mov cl, [ebp]
        mov [edx], cl
    next_byte:
        inc edx
        lea ecx, [esi + edx]
        cmp ecx, edi
        jl fill_byte
        pop esi
        pop ebp
    block_done:
        pop edi
        ret 8
    }
}

}
