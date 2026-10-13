#include "main_bitmap.h"
#include "runtime/rts.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x00446e70. See docs/graphics.md.
__declspec(naked) void __fastcall copy_bitmap_color_00446e70(void*, void*, const void*) {
    __asm {
        mov eax,ecx
        mov ecx,dword ptr [esp + 04h]
        mov dl,byte ptr [ecx]
        mov byte ptr [eax],dl
        mov dl,byte ptr [ecx + 01h]
        mov byte ptr [eax + 01h],dl
        mov dl,byte ptr [ecx + 02h]
        mov cl,byte ptr [ecx + 03h]
        mov byte ptr [eax + 02h],dl
        mov byte ptr [eax + 03h],cl
        ret 04h
    }
}

// NR2003.exe 0x005d54c0. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_bgra_005d54c0(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov eax,dword ptr [ecx + 0ch]
        mov edx,dword ptr [esp + 08h]
        imul eax,dword ptr [esp + 0ch]
        lea eax,[eax + edx*04h]
        mov edx,dword ptr [ecx + 010h]
        mov ecx,dword ptr [esp + 04h]
        add eax,edx
        mov byte ptr [eax],cl
        inc eax
        mov byte ptr [eax],ch
        mov cx,word ptr [esp + 06h]
        inc eax
        mov byte ptr [eax],cl
        mov byte ptr [eax + 01h],ch
        ret 0ch
    }
}

// NR2003.exe 0x005d54f0. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_rgb565_005d54f0(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov eax,dword ptr [esp + 04h]
        push ebx
        movzx dx,byte ptr [esp + 0ah]
        mov bl,ah
        push esi
        and bl,0fch
        and edx,0fff8h
        movzx si,bl
        shl edx,05h
        shr al,03h
        or edx,esi
        mov esi,dword ptr [esp + 010h]
        movzx ax,al
        shl edx,03h
        or edx,eax
        mov eax,dword ptr [ecx + 0ch]
        imul eax,dword ptr [esp + 014h]
        mov ecx,dword ptr [ecx + 010h]
        lea eax,[eax + esi*02h]
        pop esi
        pop ebx
        mov word ptr [eax + ecx*01h],dx
        ret 0ch
    }
}

// NR2003.exe 0x005d5540. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_argb1555_005d5540(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov ax,word ptr [esp + 06h]
        xor dx,dx
        mov dl,ah
        and al,0f8h
        and edx,0ff80h
        push ebx
        movzx ax,al
        add edx,edx
        push esi
        or edx,eax
        mov eax,dword ptr [esp + 0ch]
        mov bl,ah
        and bl,0f8h
        movzx si,bl
        shl edx,05h
        shr al,03h
        or edx,esi
        mov esi,dword ptr [esp + 010h]
        movzx ax,al
        shl edx,02h
        or edx,eax
        mov eax,dword ptr [ecx + 0ch]
        imul eax,dword ptr [esp + 014h]
        mov ecx,dword ptr [ecx + 010h]
        lea eax,[eax + esi*02h]
        pop esi
        pop ebx
        mov word ptr [eax + ecx*01h],dx
        ret 0ch
    }
}

// NR2003.exe 0x005d55a0. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_argb4444_005d55a0(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov ax,word ptr [esp + 06h]
        xor dx,dx
        mov dl,ah
        and al,0f0h
        and edx,0fff0h
        push ebx
        movzx ax,al
        shl edx,04h
        or edx,eax
        mov eax,dword ptr [esp + 08h]
        mov bl,al
        push esi
        shr bl,04h
        xor bl,ah
        mov esi,dword ptr [esp + 010h]
        and bl,0fh
        xor bl,ah
        xor ax,ax
        shl edx,04h
        mov al,bl
        or edx,eax
        mov eax,dword ptr [ecx + 0ch]
        imul eax,dword ptr [esp + 014h]
        mov ecx,dword ptr [ecx + 010h]
        lea eax,[eax + esi*02h]
        pop esi
        pop ebx
        mov word ptr [eax + ecx*01h],dx
        ret 0ch
    }
}

// NR2003.exe 0x005d5600. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_alpha_005d5600(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov eax,dword ptr [ecx + 0ch]
        mov edx,dword ptr [ecx + 010h]
        imul eax,dword ptr [esp + 0ch]
        mov ecx,dword ptr [esp + 08h]
        add eax,edx
        mov dl,byte ptr [esp + 07h]
        mov byte ptr [eax + ecx*01h],dl
        ret 0ch
    }
}

// NR2003.exe 0x005d74e0. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_intensity_005d74e0(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov eax,dword ptr [ecx + 0ch]
        mov edx,dword ptr [ecx + 010h]
        imul eax,dword ptr [esp + 0ch]
        mov ecx,dword ptr [esp + 08h]
        add eax,edx
        mov dl,byte ptr [esp + 06h]
        mov byte ptr [eax + ecx*01h],dl
        ret 0ch
    }
}

// NR2003.exe 0x005d7500. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_color_005d7500(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        sub esp,01ch
        push esi
        mov esi,ecx
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d76ee
        // Original table 0x005d76f8; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d7514_0
        cmp eax, 1
        je dispatch_005d7514_1
        cmp eax, 2
        je dispatch_005d7514_2
        cmp eax, 3
        je dispatch_005d7514_3
        cmp eax, 4
        je dispatch_005d7514_4
        cmp eax, 5
        je dispatch_005d7514_5
        cmp eax, 6
        je dispatch_005d7514_6
        popfd
        int 3
    dispatch_005d7514_0:
        popfd
        jmp loc_005d75f8
    dispatch_005d7514_1:
        popfd
        jmp loc_005d764d
    dispatch_005d7514_2:
        popfd
        jmp loc_005d7694
    dispatch_005d7514_3:
        popfd
        jmp loc_005d751b
    dispatch_005d7514_4:
        popfd
        jmp loc_005d755a
    dispatch_005d7514_5:
        popfd
        jmp loc_005d759e
    dispatch_005d7514_6:
        popfd
        jmp loc_005d75cb
    loc_005d751b:
        lea eax,[esp + 024h]
        lea ecx,[esp + 08h]
        push eax
        call copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov ecx,dword ptr [esp + 028h]
        imul eax,dword ptr [esp + 02ch]
        mov edx,dword ptr [esi + 010h]
        lea ecx,[ecx + ecx*02h]
        add eax,ecx
        pop esi
        add eax,edx
        mov dl,byte ptr [esp + 06h]
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 05h]
        inc eax
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 04h]
        mov byte ptr [eax + 01h],dl
        add esp,01ch
        ret 0ch
    loc_005d755a:
        lea eax,[esp + 024h]
        lea ecx,[esp + 04h]
        push eax
        call copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov edx,dword ptr [esp + 028h]
        imul ecx,dword ptr [esp + 02ch]
        lea eax,[ecx + edx*04h]
        mov ecx,dword ptr [esi + 010h]
        add eax,ecx
        mov cl,byte ptr [esp + 04h]
        pop esi
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 01h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 02h]
        inc eax
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 03h]
        mov byte ptr [eax + 01h],dl
        add esp,01ch
        ret 0ch
    loc_005d759e:
        lea eax,[esp + 024h]
        lea ecx,[esp + 018h]
        push eax
        call copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,dword ptr [esp + 02ch]
        mov edx,dword ptr [esp + 028h]
        add ecx,eax
        mov al,byte ptr [esp + 01ah]
        pop esi
        mov byte ptr [ecx + edx*01h],al
        add esp,01ch
        ret 0ch
    loc_005d75cb:
        lea ecx,[esp + 024h]
        push ecx
        lea ecx,[esp + 020h]
        call copy_bitmap_color_00446e70
        mov edx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul edx,dword ptr [esp + 02ch]
        mov cl,byte ptr [esp + 01fh]
        add edx,eax
        mov eax,dword ptr [esp + 028h]
        pop esi
        mov byte ptr [edx + eax*01h],cl
        add esp,01ch
        ret 0ch
    loc_005d75f8:
        lea edx,[esp + 024h]
        lea ecx,[esp + 014h]
        push edx
        call copy_bitmap_color_00446e70
        mov eax,dword ptr [esp + 014h]
        movzx cx,byte ptr [esp + 016h]
        mov dl,ah
        and ecx,0fff8h
        and dl,0fch
        movzx dx,dl
        shl ecx,05h
        shr al,03h
        or ecx,edx
        mov edx,dword ptr [esi + 0ch]
        movzx ax,al
        shl ecx,03h
        or ecx,eax
        imul edx,dword ptr [esp + 02ch]
        mov eax,dword ptr [esp + 028h]
        lea edx,[edx + eax*02h]
        mov eax,dword ptr [esi + 010h]
        pop esi
        mov word ptr [edx + eax*01h],cx
        add esp,01ch
        ret 0ch
    loc_005d764d:
        lea ecx,[esp + 024h]
        push ecx
        lea ecx,[esp + 010h]
        call copy_bitmap_color_00446e70
        movzx dx,byte ptr [esp + 0fh]
        mov al,byte ptr [esp + 0eh]
        and edx,0ff80h
        and al,0f8h
        xor cx,cx
        add edx,edx
        mov cl,al
        mov eax,dword ptr [esp + 0ch]
        or edx,ecx
        mov cl,ah
        and cl,0f8h
        movzx cx,cl
        shl edx,05h
        or edx,ecx
        shl edx,02h
        shr al,03h
        movzx ax,al
        jmp loc_005d76d6
    loc_005d7694:
        lea ecx,[esp + 024h]
        push ecx
        lea ecx,[esp + 014h]
        call copy_bitmap_color_00446e70
        movzx dx,byte ptr [esp + 013h]
        mov al,byte ptr [esp + 012h]
        and edx,0fff0h
        and al,0f0h
        xor cx,cx
        shl edx,04h
        mov cl,al
        mov eax,dword ptr [esp + 010h]
        or edx,ecx
        mov cl,al
        shr cl,04h
        xor cl,ah
        and cl,0fh
        shl edx,04h
        xor cl,ah
        xor ax,ax
        mov al,cl
    loc_005d76d6:
        mov ecx,dword ptr [esi + 0ch]
        or edx,eax
        imul ecx,dword ptr [esp + 02ch]
        mov eax,dword ptr [esp + 028h]
        lea ecx,[ecx + eax*02h]
        mov eax,dword ptr [esi + 010h]
        mov word ptr [ecx + eax*01h],dx
    loc_005d76ee:
        pop esi
        add esp,01ch
        ret 0ch
    }
}

// NR2003.exe 0x005d7720. See docs/graphics.md.
__declspec(naked) void __fastcall write_bitmap_rgb_005d7720(void*, void*, std::uint32_t, std::int32_t, std::int32_t) {
    __asm {
        mov eax,dword ptr [ecx + 0ch]
        mov edx,dword ptr [esp + 08h]
        imul eax,dword ptr [esp + 0ch]
        lea edx,[edx + edx*02h]
        add eax,edx
        mov edx,dword ptr [ecx + 010h]
        mov cl,byte ptr [esp + 06h]
        add eax,edx
        mov byte ptr [eax],cl
        mov ecx,dword ptr [esp + 04h]
        inc eax
        mov byte ptr [eax],ch
        mov byte ptr [eax + 01h],cl
        ret 0ch
    }
}

}

