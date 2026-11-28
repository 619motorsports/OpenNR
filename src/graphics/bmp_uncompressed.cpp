#include "main_bitmap.h"
#include "runtime/rts.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

__declspec(dllimport) success __cdecl _fileReadUint32(::PapyFile*, unsigned long*);
__declspec(dllimport) success __cdecl _fileReadInt32(::PapyFile*, long*);
__declspec(dllimport) success __cdecl fileReadUint8(::PapyFile*, unsigned char*);
__declspec(dllimport) success __cdecl fileSeekFromCurrent(::PapyFile*, long);

namespace nr2003::menus {

// NR2003.exe 0x005d5e90. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl decode_bitmap_1_005d5e90(PapyFile*, void*, void*, std::int32_t) {
    __asm {
        sub esp,054h
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [esp + 068h]
        push edi
        mov edi,dword ptr [esi + 04h]
        mov ecx,dword ptr [esi + 08h]
        mov eax,edi
        mov dword ptr [esp + 060h],edi
        and eax,08000001fh
        mov dword ptr [esp + 054h],ecx
        jns loc_005d5eb7
        dec eax
        or eax,0ffffffe0h
        inc eax
    loc_005d5eb7:
        jz loc_005d5ee0
        cmp eax,018h
        jg loc_005d5ee0
        cmp eax,08h
        jg loc_005d5ecf
        mov dword ptr [esp + 048h],03h
        xor ebx,ebx
        jmp loc_005d5ee6
    loc_005d5ecf:
        xor edx,edx
        cmp eax,010h
        setle dl
        inc edx
        xor ebx,ebx
        mov dword ptr [esp + 048h],edx
        jmp loc_005d5ee6
    loc_005d5ee0:
        xor ebx,ebx
        mov dword ptr [esp + 048h],ebx
    loc_005d5ee6:
        cmp ecx,ebx
        mov dword ptr [esp + 018h],ecx
        jle loc_005d61ed
    loc_005d5ef2:
        cmp edi,ebx
        mov dword ptr [esp + 050h],edi
        jle loc_005d61c2
        mov dword ptr [esp + 044h],ebx
        mov dword ptr [esp + 040h],ebx
        mov dword ptr [esp + 03ch],ebx
        mov dword ptr [esp + 038h],ebx
        mov dword ptr [esp + 034h],ebx
    loc_005d5f12:
        mov ecx,dword ptr [esp + 068h]
        lea eax,[esp + 06ch]
        push eax
        push ecx
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d61fa
        mov edx,dword ptr [esp + 038h]
        mov ebx,dword ptr [esp + 040h]
        mov ebp,dword ptr [esp + 034h]
        mov eax,dword ptr [esp + 03ch]
        mov dword ptr [esp + 030h],07h
        mov dword ptr [esp + 02ch],edx
    loc_005d5f48:
        mov dword ptr [esp + 028h],eax
        cmp edi,08h
        mov eax,edi
        jl loc_005d5f58
        mov eax,08h
    loc_005d5f58:
        mov ecx,dword ptr [esp + 044h]
        add ecx,ebx
        cmp ecx,eax
        jge loc_005d6176
        mov ecx,dword ptr [esp + 030h]
        mov dl,byte ptr [esp + 06ch]
        mov eax,01h
        shl eax,cl
        mov cl,byte ptr [esp + 074h]
        and al,dl
        neg al
        sbb eax,eax
        neg eax
        test cl,cl
        mov ecx,dword ptr [esp + 018h]
        jz loc_005d5f8e
        lea edi,[ecx + -01h]
        jmp loc_005d5f94
    loc_005d5f8e:
        mov edi,dword ptr [esp + 054h]
        sub edi,ecx
    loc_005d5f94:
        mov edx,dword ptr [esp + 070h]
        lea ecx,[esp + 010h]
        lea eax,[edx + eax*04h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d614e
        // Original table 0x005d6204; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d5fb3_0
        cmp eax, 1
        je dispatch_005d5fb3_1
        cmp eax, 2
        je dispatch_005d5fb3_2
        cmp eax, 3
        je dispatch_005d5fb3_3
        cmp eax, 4
        je dispatch_005d5fb3_4
        cmp eax, 5
        je dispatch_005d5fb3_5
        cmp eax, 6
        je dispatch_005d5fb3_6
        popfd
        int 3
    dispatch_005d5fb3_0:
        popfd
        jmp loc_005d6079
    dispatch_005d5fb3_1:
        popfd
        jmp loc_005d60b4
    dispatch_005d5fb3_2:
        popfd
        jmp loc_005d60fc
    dispatch_005d5fb3_3:
        popfd
        jmp loc_005d5fba
    dispatch_005d5fb3_4:
        popfd
        jmp loc_005d5ff0
    dispatch_005d5fb3_5:
        popfd
        jmp loc_005d602f
    dispatch_005d5fb3_6:
        popfd
        jmp loc_005d6054
    loc_005d5fba:
        lea ecx,[esp + 010h]
        push ecx
        lea ecx,[esp + 020h]
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov edx,dword ptr [esp + 028h]
        imul eax,edi
        add eax,dword ptr [esi + 010h]
        add eax,edx
        mov dl,byte ptr [esp + 01eh]
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 01dh]
        inc eax
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 01ch]
        mov byte ptr [eax + 01h],dl
        jmp loc_005d614e
    loc_005d5ff0:
        lea eax,[esp + 010h]
        lea ecx,[esp + 014h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov ecx,dword ptr [esi + 010h]
        imul eax,edi
        mov edi,dword ptr [esp + 02ch]
        add eax,ecx
        mov cl,byte ptr [esp + 014h]
        add eax,edi
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 015h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 016h]
        inc eax
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 017h]
        mov byte ptr [eax + 01h],dl
        jmp loc_005d614e
    loc_005d602f:
        lea eax,[esp + 010h]
        lea ecx,[esp + 058h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,edi
        mov dl,byte ptr [esp + 05ah]
        add ecx,eax
        mov byte ptr [ecx + ebx*01h],dl
        jmp loc_005d614e
    loc_005d6054:
        lea eax,[esp + 010h]
        lea ecx,[esp + 05ch]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,edi
        mov dl,byte ptr [esp + 05fh]
        add ecx,eax
        mov byte ptr [ecx + ebx*01h],dl
        jmp loc_005d614e
    loc_005d6079:
        lea eax,[esp + 010h]
        lea ecx,[esp + 04ch]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esp + 04ch]
        movzx cx,byte ptr [esp + 04eh]
        mov dl,ah
        and ecx,0fff8h
        and dl,0fch
        movzx dx,dl
        shl ecx,05h
        or ecx,edx
        shl ecx,03h
        shr al,03h
        movzx ax,al
        jmp loc_005d613f
    loc_005d60b4:
        lea eax,[esp + 010h]
        lea ecx,[esp + 020h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        movzx cx,byte ptr [esp + 023h]
        mov dl,byte ptr [esp + 022h]
        and ecx,0ff80h
        and dl,0f8h
        xor ax,ax
        add ecx,ecx
        mov al,dl
        or ecx,eax
        mov eax,dword ptr [esp + 020h]
        mov dl,ah
        and dl,0f8h
        movzx dx,dl
        shl ecx,05h
        or ecx,edx
        shl ecx,02h
        shr al,03h
        movzx ax,al
        jmp loc_005d613f
    loc_005d60fc:
        lea eax,[esp + 010h]
        lea ecx,[esp + 024h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        movzx cx,byte ptr [esp + 027h]
        mov dl,byte ptr [esp + 026h]
        and ecx,0fff0h
        and dl,0f0h
        xor ax,ax
        shl ecx,04h
        mov al,dl
        or ecx,eax
        mov eax,dword ptr [esp + 024h]
        mov dl,al
        shr dl,04h
        xor dl,ah
        and dl,0fh
        shl ecx,04h
        xor dl,ah
        xor ax,ax
        mov al,dl
    loc_005d613f:
        mov edx,dword ptr [esi + 0ch]
        or ecx,eax
        imul edx,edi
        add edx,dword ptr [esi + 010h]
        mov word ptr [edx + ebp*01h],cx
    loc_005d614e:
        mov eax,dword ptr [esp + 028h]
        mov edi,dword ptr [esp + 02ch]
        mov ecx,dword ptr [esp + 030h]
        add eax,03h
        add edi,04h
        add ebp,02h
        dec ecx
        mov dword ptr [esp + 02ch],edi
        mov edi,dword ptr [esp + 050h]
        mov dword ptr [esp + 030h],ecx
        inc ebx
        jmp loc_005d5f48
    loc_005d6176:
        mov eax,dword ptr [esp + 034h]
        mov ebp,dword ptr [esp + 038h]
        mov ebx,dword ptr [esp + 03ch]
        mov edx,dword ptr [esp + 040h]
        mov ecx,dword ptr [esp + 044h]
        sub edi,08h
        add eax,010h
        add ebp,020h
        add ebx,018h
        add edx,08h
        sub ecx,08h
        mov dword ptr [esp + 050h],edi
        test edi,edi
        mov dword ptr [esp + 034h],eax
        mov dword ptr [esp + 038h],ebp
        mov dword ptr [esp + 03ch],ebx
        mov dword ptr [esp + 040h],edx
        mov dword ptr [esp + 044h],ecx
        jg loc_005d5f12
        mov edi,dword ptr [esp + 060h]
        xor ebx,ebx
    loc_005d61c2:
        mov eax,dword ptr [esp + 048h]
        cmp eax,ebx
        jz loc_005d61dc
        push eax
        mov eax,dword ptr [esp + 06ch]
        push eax
        call fileSeekFromCurrent
        add esp,08h
        test eax,eax
        jz loc_005d61fa
    loc_005d61dc:
        mov eax,dword ptr [esp + 018h]
        dec eax
        cmp eax,ebx
        mov dword ptr [esp + 018h],eax
        jg loc_005d5ef2
    loc_005d61ed:
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        add esp,054h
        ret
    loc_005d61fa:
        pop edi
        pop esi
        pop ebp
        xor eax,eax
        pop ebx
        add esp,054h
        ret
    }
}

// NR2003.exe 0x005d6220. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl decode_bitmap_4_005d6220(PapyFile*, void*, void*, std::int32_t) {
    __asm {
        sub esp,030h
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [esp + 044h]
        push edi
        mov edi,dword ptr [esi + 04h]
        mov ecx,dword ptr [esi + 08h]
        mov eax,edi
        mov dword ptr [esp + 03ch],edi
        and eax,080000007h
        mov dword ptr [esp + 034h],ecx
        jns loc_005d6247
        dec eax
        or eax,0fffffff8h
        inc eax
    loc_005d6247:
        jz loc_005d626c
        cmp eax,06h
        jg loc_005d626c
        cmp eax,02h
        jg loc_005d625d
        mov dword ptr [esp + 02ch],03h
        jmp loc_005d6274
    loc_005d625d:
        xor edx,edx
        cmp eax,04h
        setle dl
        inc edx
        mov dword ptr [esp + 02ch],edx
        jmp loc_005d6274
    loc_005d626c:
        mov dword ptr [esp + 02ch],00h
    loc_005d6274:
        test ecx,ecx
        mov dword ptr [esp + 014h],ecx
        jle loc_005d6560
    loc_005d6280:
        test edi,edi
        mov dword ptr [esp + 024h],edi
        jle loc_005d6535
        xor ebx,ebx
        mov ebp,01h
        mov dword ptr [esp + 028h],ebx
    loc_005d6297:
        mov ecx,dword ptr [esp + 044h]
        lea eax,[esp + 030h]
        push eax
        push ecx
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d656d
        mov eax,dword ptr [esp + 030h]
        mov cl,byte ptr [esp + 050h]
        and eax,0ffh
        shr eax,04h
        test cl,cl
        jz loc_005d62ce
        mov edx,dword ptr [esp + 014h]
        lea edi,[edx + -01h]
        jmp loc_005d62d8
    loc_005d62ce:
        mov edi,dword ptr [esp + 034h]
        mov ecx,dword ptr [esp + 014h]
        sub edi,ecx
    loc_005d62d8:
        mov ecx,dword ptr [esp + 04ch]
        lea edx,[ecx + eax*04h]
        lea ecx,[esp + 048h]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d63fc
        // Original table 0x005d6578; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d62f7_0
        cmp eax, 1
        je dispatch_005d62f7_1
        cmp eax, 2
        je dispatch_005d62f7_2
        cmp eax, 3
        je dispatch_005d62f7_3
        cmp eax, 4
        je dispatch_005d62f7_4
        cmp eax, 5
        je dispatch_005d62f7_5
        cmp eax, 6
        je dispatch_005d62f7_6
        popfd
        int 3
    dispatch_005d62f7_0:
        popfd
        jmp loc_005d63ad
    dispatch_005d62f7_1:
        popfd
        jmp loc_005d63c8
    dispatch_005d62f7_2:
        popfd
        jmp loc_005d63e3
    dispatch_005d62f7_3:
        popfd
        jmp loc_005d62fe
    dispatch_005d62f7_4:
        popfd
        jmp loc_005d6330
    dispatch_005d62f7_5:
        popfd
        jmp loc_005d636f
    dispatch_005d62f7_6:
        popfd
        jmp loc_005d6392
    loc_005d62fe:
        lea eax,[esp + 048h]
        lea ecx,[esp + 01ch]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov cl,byte ptr [esp + 01eh]
        imul eax,edi
        add eax,dword ptr [esi + 010h]
        add eax,ebx
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 01dh]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 01ch]
        mov byte ptr [eax + 01h],cl
        jmp loc_005d63fc
    loc_005d6330:
        lea edx,[esp + 048h]
        lea ecx,[esp + 018h]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov ecx,dword ptr [esi + 010h]
        imul eax,edi
        mov edi,dword ptr [esp + 028h]
        add eax,ecx
        mov cl,byte ptr [esp + 018h]
        add eax,edi
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 019h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 01ah]
        inc eax
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 01bh]
        mov byte ptr [eax + 01h],dl
        jmp loc_005d63fc
    loc_005d636f:
        lea eax,[esp + 048h]
        lea ecx,[esp + 038h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,edi
        mov dl,byte ptr [esp + 03ah]
        add ecx,eax
        mov byte ptr [ecx + ebp*01h + -01h],dl
        jmp loc_005d63fc
    loc_005d6392:
        lea eax,[ebp + -01h]
        push edi
        push eax
        push ecx
        lea edx,[esp + 054h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d63fc
    loc_005d63ad:
        lea eax,[ebp + -01h]
        push edi
        push eax
        push ecx
        lea edx,[esp + 054h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d63fc
    loc_005d63c8:
        lea eax,[ebp + -01h]
        push edi
        push eax
        push ecx
        lea edx,[esp + 054h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d63fc
    loc_005d63e3:
        lea eax,[ebp + -01h]
        push edi
        push eax
        push ecx
        lea edx,[esp + 054h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d63fc:
        cmp dword ptr [esp + 024h],01h
        jle loc_005d650d
        mov eax,dword ptr [esp + 030h]
        mov cl,byte ptr [esp + 050h]
        and eax,0fh
        test cl,cl
        mov ecx,dword ptr [esp + 014h]
        jz loc_005d641f
        lea edi,[ecx + -01h]
        jmp loc_005d6425
    loc_005d641f:
        mov edi,dword ptr [esp + 034h]
        sub edi,ecx
    loc_005d6425:
        mov edx,dword ptr [esp + 04ch]
        lea ecx,[esp + 010h]
        lea eax,[edx + eax*04h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d650d
        // Original table 0x005d6594; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d6444_0
        cmp eax, 1
        je dispatch_005d6444_1
        cmp eax, 2
        je dispatch_005d6444_2
        cmp eax, 3
        je dispatch_005d6444_3
        cmp eax, 4
        je dispatch_005d6444_4
        cmp eax, 5
        je dispatch_005d6444_5
        cmp eax, 6
        je dispatch_005d6444_6
        popfd
        int 3
    dispatch_005d6444_0:
        popfd
        jmp loc_005d64c7
    dispatch_005d6444_1:
        popfd
        jmp loc_005d64df
    dispatch_005d6444_2:
        popfd
        jmp loc_005d64f7
    dispatch_005d6444_3:
        popfd
        jmp loc_005d644b
    dispatch_005d6444_4:
        popfd
        jmp loc_005d647f
    dispatch_005d6444_5:
        popfd
        jmp loc_005d6497
    dispatch_005d6444_6:
        popfd
        jmp loc_005d64af
    loc_005d644b:
        lea ecx,[esp + 010h]
        push ecx
        lea ecx,[esp + 024h]
        call BitmapColorView::copy_bitmap_color_00446e70
        mov edx,dword ptr [esi + 0ch]
        mov cl,byte ptr [esp + 022h]
        imul edx,edi
        add edx,dword ptr [esi + 010h]
        lea eax,[edx + ebx*01h + 03h]
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 021h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 020h]
        mov byte ptr [eax + 01h],cl
        jmp loc_005d650d
    loc_005d647f:
        push edi
        push ebp
        push ecx
        lea edx,[esp + 01ch]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_bgra_005d54c0
        jmp loc_005d650d
    loc_005d6497:
        push edi
        push ebp
        push ecx
        lea eax,[esp + 01ch]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_intensity_005d74e0
        jmp loc_005d650d
    loc_005d64af:
        push edi
        push ebp
        push ecx
        lea edx,[esp + 01ch]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d650d
    loc_005d64c7:
        push edi
        push ebp
        push ecx
        lea eax,[esp + 01ch]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d650d
    loc_005d64df:
        push edi
        push ebp
        push ecx
        lea edx,[esp + 01ch]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d650d
    loc_005d64f7:
        push edi
        push ebp
        push ecx
        lea eax,[esp + 01ch]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d650d:
        mov eax,dword ptr [esp + 024h]
        mov edi,dword ptr [esp + 028h]
        sub eax,02h
        add ebx,06h
        add edi,08h
        add ebp,02h
        test eax,eax
        mov dword ptr [esp + 024h],eax
        mov dword ptr [esp + 028h],edi
        jg loc_005d6297
        mov edi,dword ptr [esp + 03ch]
    loc_005d6535:
        mov eax,dword ptr [esp + 02ch]
        test eax,eax
        jz loc_005d654f
        mov ecx,dword ptr [esp + 044h]
        push eax
        push ecx
        call fileSeekFromCurrent
        add esp,08h
        test eax,eax
        jz loc_005d656d
    loc_005d654f:
        mov eax,dword ptr [esp + 014h]
        dec eax
        test eax,eax
        mov dword ptr [esp + 014h],eax
        jg loc_005d6280
    loc_005d6560:
        mov eax,01h
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,030h
        ret
    loc_005d656d:
        pop edi
        pop esi
        pop ebp
        xor eax,eax
        pop ebx
        add esp,030h
        ret
    }
}

// NR2003.exe 0x005d65b0. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl decode_bitmap_8_005d65b0(PapyFile*, void*, void*, std::int32_t) {
    __asm {
        sub esp,03ch
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [esp + 050h]
        push edi
        mov edi,dword ptr [esi + 04h]
        mov edx,dword ptr [esi + 08h]
        mov eax,edi
        mov dword ptr [esp + 048h],edi
        and eax,080000003h
        mov dword ptr [esp + 038h],edx
        jns loc_005d65d7
        dec eax
        or eax,0fffffffch
        inc eax
    loc_005d65d7:
        jnz loc_005d65e1
        xor ebx,ebx
        mov dword ptr [esp + 02ch],ebx
        jmp loc_005d65ee
    loc_005d65e1:
        mov ecx,04h
        sub ecx,eax
        mov dword ptr [esp + 02ch],ecx
        mov ebx,ecx
    loc_005d65ee:
        xor ebp,ebp
        mov dword ptr [esp + 014h],edx
        cmp edx,ebp
        jle loc_005d6868
    loc_005d65fc:
        cmp edi,ebp
        mov dword ptr [esp + 034h],edi
        jle loc_005d683f
        xor ebx,ebx
        mov dword ptr [esp + 028h],ebp
        mov dword ptr [esp + 024h],ebp
    loc_005d6612:
        mov ecx,dword ptr [esp + 050h]
        lea eax,[esp + 03ch]
        push eax
        push ecx
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d6875
        mov al,byte ptr [esp + 05ch]
        test al,al
        jz loc_005d663d
        mov edx,dword ptr [esp + 014h]
        lea edi,[edx + -01h]
        jmp loc_005d6647
    loc_005d663d:
        mov edi,dword ptr [esp + 038h]
        mov eax,dword ptr [esp + 014h]
        sub edi,eax
    loc_005d6647:
        mov eax,dword ptr [esp + 03ch]
        mov ecx,dword ptr [esp + 058h]
        and eax,0ffh
        lea edx,[ecx + eax*04h]
        lea ecx,[esp + 054h]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d680c
        // Original table 0x005d6880; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d666f_0
        cmp eax, 1
        je dispatch_005d666f_1
        cmp eax, 2
        je dispatch_005d666f_2
        cmp eax, 3
        je dispatch_005d666f_3
        cmp eax, 4
        je dispatch_005d666f_4
        cmp eax, 5
        je dispatch_005d666f_5
        cmp eax, 6
        je dispatch_005d666f_6
        popfd
        int 3
    dispatch_005d666f_0:
        popfd
        jmp loc_005d6737
    dispatch_005d666f_1:
        popfd
        jmp loc_005d6772
    dispatch_005d666f_2:
        popfd
        jmp loc_005d67ba
    dispatch_005d666f_3:
        popfd
        jmp loc_005d6676
    dispatch_005d666f_4:
        popfd
        jmp loc_005d66ae
    dispatch_005d666f_5:
        popfd
        jmp loc_005d66ed
    dispatch_005d666f_6:
        popfd
        jmp loc_005d6712
    loc_005d6676:
        lea eax,[esp + 054h]
        lea ecx,[esp + 018h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov edx,dword ptr [esp + 024h]
        imul eax,edi
        mov edi,dword ptr [esi + 010h]
        mov cl,byte ptr [esp + 01ah]
        add eax,edi
        add eax,edx
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 019h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 018h]
        mov byte ptr [eax + 01h],cl
        jmp loc_005d680c
    loc_005d66ae:
        lea edx,[esp + 054h]
        lea ecx,[esp + 010h]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov ecx,dword ptr [esi + 010h]
        imul eax,edi
        mov edi,dword ptr [esp + 028h]
        add eax,ecx
        mov cl,byte ptr [esp + 010h]
        add eax,edi
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 011h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 012h]
        inc eax
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 013h]
        mov byte ptr [eax + 01h],dl
        jmp loc_005d680c
    loc_005d66ed:
        lea eax,[esp + 054h]
        lea ecx,[esp + 040h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,edi
        mov dl,byte ptr [esp + 042h]
        add ecx,eax
        mov byte ptr [ecx + ebx*01h],dl
        jmp loc_005d680c
    loc_005d6712:
        lea eax,[esp + 054h]
        lea ecx,[esp + 044h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,edi
        mov dl,byte ptr [esp + 047h]
        add ecx,eax
        mov byte ptr [ecx + ebx*01h],dl
        jmp loc_005d680c
    loc_005d6737:
        lea eax,[esp + 054h]
        lea ecx,[esp + 030h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esp + 030h]
        movzx cx,byte ptr [esp + 032h]
        mov dl,ah
        and ecx,0fff8h
        and dl,0fch
        movzx dx,dl
        shl ecx,05h
        or ecx,edx
        shl ecx,03h
        shr al,03h
        movzx ax,al
        jmp loc_005d67fd
    loc_005d6772:
        lea eax,[esp + 054h]
        lea ecx,[esp + 01ch]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        movzx cx,byte ptr [esp + 01fh]
        mov dl,byte ptr [esp + 01eh]
        and ecx,0ff80h
        and dl,0f8h
        xor ax,ax
        add ecx,ecx
        mov al,dl
        or ecx,eax
        mov eax,dword ptr [esp + 01ch]
        mov dl,ah
        and dl,0f8h
        movzx dx,dl
        shl ecx,05h
        or ecx,edx
        shl ecx,02h
        shr al,03h
        movzx ax,al
        jmp loc_005d67fd
    loc_005d67ba:
        lea eax,[esp + 054h]
        lea ecx,[esp + 020h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        movzx cx,byte ptr [esp + 023h]
        mov dl,byte ptr [esp + 022h]
        and ecx,0fff0h
        and dl,0f0h
        xor ax,ax
        shl ecx,04h
        mov al,dl
        or ecx,eax
        mov eax,dword ptr [esp + 020h]
        mov dl,al
        shr dl,04h
        xor dl,ah
        and dl,0fh
        shl ecx,04h
        xor dl,ah
        xor ax,ax
        mov al,dl
    loc_005d67fd:
        mov edx,dword ptr [esi + 0ch]
        or ecx,eax
        imul edx,edi
        add edx,dword ptr [esi + 010h]
        mov word ptr [edx + ebp*01h],cx
    loc_005d680c:
        mov eax,dword ptr [esp + 034h]
        mov edx,dword ptr [esp + 024h]
        mov ecx,dword ptr [esp + 028h]
        dec eax
        add edx,03h
        add ecx,04h
        add ebp,02h
        inc ebx
        test eax,eax
        mov dword ptr [esp + 034h],eax
        mov dword ptr [esp + 024h],edx
        mov dword ptr [esp + 028h],ecx
        jg loc_005d6612
        mov ebx,dword ptr [esp + 02ch]
        mov edi,dword ptr [esp + 048h]
    loc_005d683f:
        xor ebp,ebp
        cmp ebx,ebp
        jz loc_005d6857
        mov eax,dword ptr [esp + 050h]
        push ebx
        push eax
        call fileSeekFromCurrent
        add esp,08h
        test eax,eax
        jz loc_005d6875
    loc_005d6857:
        mov eax,dword ptr [esp + 014h]
        dec eax
        cmp eax,ebp
        mov dword ptr [esp + 014h],eax
        jg loc_005d65fc
    loc_005d6868:
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        add esp,03ch
        ret
    loc_005d6875:
        pop edi
        pop esi
        pop ebp
        xor eax,eax
        pop ebx
        add esp,03ch
        ret
    }
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
// Main 005D68A0..005D6B50. The original surface home receives each color.
__declspec(noinline) __declspec(safebuffers) std::int32_t __cdecl decode_bitmap_24_005d68a0(PapyFile*, void*, std::int32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto* surface = reinterpret_cast<const volatile Word*>(homes[1]);
    const auto width = static_cast<std::int32_t>(surface[1]);
    const Word height = surface[2];
    const Word padding = static_cast<Word>(width % 4);
    if (static_cast<std::int32_t>(height) <= 0) return 1;
    std::uint8_t incoming[4];
    volatile std::uint8_t converted[4];
    Word remaining_rows = height;
    do {
        if (width > 0) {
            Word column = 0;
            do {
                auto* file = reinterpret_cast<PapyFile*>(homes[0]);
                if (read_bitmap_color_005d5da0(file, incoming, 3) == 0) return 0;
                const auto reverse = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
                const Word row = reverse ? remaining_rows - 1u : height - remaining_rows;
                reinterpret_cast<BitmapColorView*>(const_cast<Word*>(homes + 1))->copy_bitmap_color_00446e70(incoming);
                const Word format = surface[0];
                if (format >= 3u && format <= 9u) {
                    reinterpret_cast<BitmapColorView*>(const_cast<std::uint8_t*>(converted))->copy_bitmap_color_00446e70(const_cast<const Word*>(homes + 1));
                    if (format == 6u) {
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column * 3u;
                        *reinterpret_cast<volatile std::uint8_t*>(destination) = converted[2];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 1u) = converted[1];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 2u) = converted[0];
                    } else if (format == 7u) {
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column * 4u;
                        *reinterpret_cast<volatile std::uint8_t*>(destination) = converted[0];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 1u) = converted[1];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 2u) = converted[2];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 3u) = converted[3];
                    } else if (format == 8u || format == 9u) {
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column;
                        *reinterpret_cast<volatile std::uint8_t*>(destination) = converted[format == 8u ? 2u : 3u];
                    } else {
                        Word packed;
                        if (format == 3u) {
                            const Word color = *reinterpret_cast<const volatile Word*>(converted);
                            const Word red = converted[2];
                            packed = ((red & 0xf8u) << 8) | (((color >> 8) & 0xfcu) << 3) | ((color & 0xffu) >> 3);
                        } else if (format == 4u) {
                            const Word alpha = converted[3];
                            const Word red = converted[2];
                            const Word color = *reinterpret_cast<const volatile Word*>(converted);
                            packed = ((alpha & 0x80u) << 8) | ((red & 0xf8u) << 7) |
                                (((color >> 8) & 0xf8u) << 2) | ((color & 0xffu) >> 3);
                        } else {
                            const Word alpha = converted[3];
                            const Word red = converted[2];
                            const Word color = *reinterpret_cast<const volatile Word*>(converted);
                            packed = ((alpha & 0xf0u) << 8) | ((red & 0xf0u) << 4) |
                                ((color >> 8) & 0xf0u) | ((color & 0xffu) >> 4);
                        }
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column * 2u;
                        *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(packed);
                    }
                }
                ++column;
            } while (column < static_cast<Word>(width));
        }
        if (padding != 0) {
            auto* file = reinterpret_cast<::PapyFile*>(homes[0]);
            if (fileSeekFromCurrent(file, static_cast<long>(padding)) == 0) return 0;
        }
        --remaining_rows;
    } while (remaining_rows != 0);
    return 1;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
