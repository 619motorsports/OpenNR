#include "startup_window.h"

namespace nr2003::graphics {

// NR2003.exe 00465B80..00465B9F; the original four-byte color stores B,G,R,A.
__declspec(naked) std::uint8_t* __fastcall construct_startup_color_00465b80(
    std::uint8_t*, void*, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov dl, [esp+8]
        mov eax, ecx
        mov cl, [esp+0ch]
        mov [eax], cl
        mov cl, [esp+4]
        mov [eax+1], dl
        mov dl, [esp+10h]
        mov [eax+2], cl
        mov [eax+3], dl
        ret 10h
    }
}

// NR2003.exe 004E8D70..004E8DD8; stack argument bytes remain original scratch storage.
__declspec(naked) std::uint8_t* __fastcall read_startup_argb4444_004e8d70(
    const nr::graphics::PixelSurface*, void*, std::uint8_t*, std::int32_t, std::int32_t) {
    __asm {
        mov eax, [ecx+0ch]
        mov edx, [esp+8]
        imul eax, [esp+0ch]
        mov ecx, [ecx+10h]
        push ebx
        lea eax, [eax+edx*2]
        push esi
        mov esi, [esp+0ch]
        mov dx, [eax+ecx]
        mov bl, dl
        mov ecx, edx
        shl bl, 4
        mov al, dl
        mov dl, bl
        shr dl, 4
        and al, 0f0h
        or dl, bl
        mov [esp+14h], al
        mov [esi], dl
        mov dl, [esp+14h]
        xor eax, eax
        mov bl, dl
        mov al, dh
        shr ecx, 4
        shr bl, 4
        and cl, 0f0h
        or bl, dl
        mov dl, cl
        and al, 0f0h
        shr dl, 4
        or dl, cl
        mov cl, al
        shr cl, 4
        or cl, al
        mov [esi+1], bl
        mov [esi+2], dl
        mov [esi+3], cl
        mov eax, esi
        pop esi
        pop ebx
        ret 0ch
    }
}

}
