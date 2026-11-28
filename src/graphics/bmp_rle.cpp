#include "main_bitmap.h"
#include "runtime/rts.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

__declspec(dllimport) success __cdecl _fileReadUint32(::PapyFile*, unsigned long*);
__declspec(dllimport) success __cdecl _fileReadInt32(::PapyFile*, long*);
__declspec(dllimport) success __cdecl fileReadUint8(::PapyFile*, unsigned char*);
__declspec(dllimport) success __cdecl fileSeekFromCurrent(::PapyFile*, long);

namespace nr2003::menus {

// NR2003.exe 0x005d6b70. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl decode_bitmap_rle4_005d6b70(PapyFile*, void*, void*, std::int32_t) {
    __asm {
        sub esp,038h
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [esp + 04ch]
        push edi
        xor edi,edi
        mov eax,dword ptr [esi + 08h]
        mov dword ptr [esp + 050h],edi
        mov dword ptr [esp + 020h],eax
    loc_005d6b88:
        mov ebp,dword ptr [esp + 04ch]
        lea ecx,[esp + 034h]
        push ecx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d708b
        lea edx,[esp + 028h]
        push edx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d708b
        mov al,byte ptr [esp + 034h]
        test al,al
        jz loc_005d6c27
        xor ebx,ebx
        test al,al
        jbe loc_005d6b88
    loc_005d6bc6:
        test bl,01h
        jnz loc_005d6bda
        mov ecx,dword ptr [esp + 028h]
        and ecx,0ffh
        shr ecx,04h
        jmp loc_005d6be1
    loc_005d6bda:
        mov cl,byte ptr [esp + 028h]
        and ecx,0fh
    loc_005d6be1:
        mov al,byte ptr [esp + 058h]
        test al,al
        jz loc_005d6bf6
        mov eax,dword ptr [esp + 020h]
        mov ebp,dword ptr [esp + 050h]
        sub eax,ebp
        dec eax
        jmp loc_005d6bfa
    loc_005d6bf6:
        mov eax,dword ptr [esp + 050h]
    loc_005d6bfa:
        push eax
        mov eax,dword ptr [esp + 058h]
        push edi
        push ecx
        lea edx,[eax + ecx*04h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_color_005d7500
        mov eax,dword ptr [esp + 034h]
        inc edi
        inc ebx
        and eax,0ffh
        cmp ebx,eax
        jl loc_005d6bc6
        jmp loc_005d6b88
    loc_005d6c27:
        mov eax,dword ptr [esp + 028h]
        and eax,0ffh
        mov ecx,eax
        sub ecx,00h
        jz loc_005d707b
        dec ecx
        jz loc_005d7095
        dec ecx
        jz loc_005d7033
        test eax,eax
        mov dword ptr [esp + 024h],eax
        jle loc_005d6b88
        lea ecx,[edi + edi*02h]
        mov dword ptr [esp + 010h],ecx
        jmp loc_005d6c62
    loc_005d6c5e:
        mov ebp,dword ptr [esp + 04ch]
    loc_005d6c62:
        lea edx,[esp + 038h]
        push edx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d708b
        lea eax,[esp + 03ch]
        push eax
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d708b
        mov eax,dword ptr [esp + 038h]
        mov cl,byte ptr [esp + 058h]
        and eax,0ffh
        shr eax,04h
        test cl,cl
        jz loc_005d6caf
        mov ebp,dword ptr [esp + 020h]
        mov edx,dword ptr [esp + 050h]
        sub ebp,edx
        dec ebp
        jmp loc_005d6cb3
    loc_005d6caf:
        mov ebp,dword ptr [esp + 050h]
    loc_005d6cb3:
        mov ebx,dword ptr [esp + 054h]
        lea ecx,[ebx + eax*04h]
        push ecx
        lea ecx,[esp + 018h]
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d6d9f
        // Original table 0x005d70a4; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d6cd2_0
        cmp eax, 1
        je dispatch_005d6cd2_1
        cmp eax, 2
        je dispatch_005d6cd2_2
        cmp eax, 3
        je dispatch_005d6cd2_3
        cmp eax, 4
        je dispatch_005d6cd2_4
        cmp eax, 5
        je dispatch_005d6cd2_5
        cmp eax, 6
        je dispatch_005d6cd2_6
        popfd
        int 3
    dispatch_005d6cd2_0:
        popfd
        jmp loc_005d6d59
    dispatch_005d6cd2_1:
        popfd
        jmp loc_005d6d71
    dispatch_005d6cd2_2:
        popfd
        jmp loc_005d6d89
    dispatch_005d6cd2_3:
        popfd
        jmp loc_005d6cd9
    dispatch_005d6cd2_4:
        popfd
        jmp loc_005d6d11
    dispatch_005d6cd2_5:
        popfd
        jmp loc_005d6d29
    dispatch_005d6cd2_6:
        popfd
        jmp loc_005d6d41
    loc_005d6cd9:
        lea edx,[esp + 014h]
        lea ecx,[esp + 02ch]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov edx,dword ptr [esp + 010h]
        imul eax,ebp
        mov ebp,dword ptr [esi + 010h]
        mov cl,byte ptr [esp + 02eh]
        add eax,ebp
        add eax,edx
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 02dh]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 02ch]
        mov byte ptr [eax + 01h],cl
        jmp loc_005d6d9f
    loc_005d6d11:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 020h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_bgra_005d54c0
        jmp loc_005d6d9f
    loc_005d6d29:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 020h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_intensity_005d74e0
        jmp loc_005d6d9f
    loc_005d6d41:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 020h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d6d9f
    loc_005d6d59:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 020h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d6d9f
    loc_005d6d71:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 020h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d6d9f
    loc_005d6d89:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 020h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d6d9f:
        mov ecx,dword ptr [esp + 010h]
        mov eax,dword ptr [esp + 024h]
        inc edi
        add ecx,03h
        cmp eax,01h
        mov dword ptr [esp + 010h],ecx
        jle loc_005d6ecc
        mov eax,dword ptr [esp + 038h]
        mov cl,byte ptr [esp + 058h]
        and eax,0fh
        test cl,cl
        jz loc_005d6dd4
        mov ebp,dword ptr [esp + 020h]
        mov edx,dword ptr [esp + 050h]
        sub ebp,edx
        dec ebp
        jmp loc_005d6dd8
    loc_005d6dd4:
        mov ebp,dword ptr [esp + 050h]
    loc_005d6dd8:
        lea ecx,[ebx + eax*04h]
        push ecx
        lea ecx,[esp + 01ch]
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d6ec0
        // Original table 0x005d70c0; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d6df3_0
        cmp eax, 1
        je dispatch_005d6df3_1
        cmp eax, 2
        je dispatch_005d6df3_2
        cmp eax, 3
        je dispatch_005d6df3_3
        cmp eax, 4
        je dispatch_005d6df3_4
        cmp eax, 5
        je dispatch_005d6df3_5
        cmp eax, 6
        je dispatch_005d6df3_6
        popfd
        int 3
    dispatch_005d6df3_0:
        popfd
        jmp loc_005d6e7a
    dispatch_005d6df3_1:
        popfd
        jmp loc_005d6e92
    dispatch_005d6df3_2:
        popfd
        jmp loc_005d6eaa
    dispatch_005d6df3_3:
        popfd
        jmp loc_005d6dfa
    dispatch_005d6df3_4:
        popfd
        jmp loc_005d6e32
    dispatch_005d6df3_5:
        popfd
        jmp loc_005d6e4a
    dispatch_005d6df3_6:
        popfd
        jmp loc_005d6e62
    loc_005d6dfa:
        lea edx,[esp + 018h]
        lea ecx,[esp + 030h]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov edx,dword ptr [esp + 010h]
        imul eax,ebp
        mov ebp,dword ptr [esi + 010h]
        mov cl,byte ptr [esp + 032h]
        add eax,ebp
        add eax,edx
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 031h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 030h]
        mov byte ptr [eax + 01h],cl
        jmp loc_005d6ec0
    loc_005d6e32:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 024h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_bgra_005d54c0
        jmp loc_005d6ec0
    loc_005d6e4a:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 024h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_intensity_005d74e0
        jmp loc_005d6ec0
    loc_005d6e62:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 024h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d6ec0
    loc_005d6e7a:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 024h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d6ec0
    loc_005d6e92:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 024h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d6ec0
    loc_005d6eaa:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 024h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d6ec0:
        mov eax,dword ptr [esp + 010h]
        inc edi
        add eax,03h
        mov dword ptr [esp + 010h],eax
    loc_005d6ecc:
        cmp dword ptr [esp + 024h],02h
        jle loc_005d6fd3
        mov eax,dword ptr [esp + 03ch]
        mov cl,byte ptr [esp + 058h]
        and eax,0ffh
        shr eax,04h
        test cl,cl
        jz loc_005d6ef8
        mov ebp,dword ptr [esp + 020h]
        mov edx,dword ptr [esp + 050h]
        sub ebp,edx
        dec ebp
        jmp loc_005d6efc
    loc_005d6ef8:
        mov ebp,dword ptr [esp + 050h]
    loc_005d6efc:
        lea ecx,[ebx + eax*04h]
        push ecx
        lea ecx,[esp + 020h]
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d6fc7
        // Original table 0x005d70dc; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d6f17_0
        cmp eax, 1
        je dispatch_005d6f17_1
        cmp eax, 2
        je dispatch_005d6f17_2
        cmp eax, 3
        je dispatch_005d6f17_3
        cmp eax, 4
        je dispatch_005d6f17_4
        cmp eax, 5
        je dispatch_005d6f17_5
        cmp eax, 6
        je dispatch_005d6f17_6
        popfd
        int 3
    dispatch_005d6f17_0:
        popfd
        jmp loc_005d6f81
    dispatch_005d6f17_1:
        popfd
        jmp loc_005d6f99
    dispatch_005d6f17_2:
        popfd
        jmp loc_005d6fb1
    dispatch_005d6f17_3:
        popfd
        jmp loc_005d6f1e
    dispatch_005d6f17_4:
        popfd
        jmp loc_005d6f39
    dispatch_005d6f17_5:
        popfd
        jmp loc_005d6f51
    dispatch_005d6f17_6:
        popfd
        jmp loc_005d6f69
    loc_005d6f1e:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 028h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb_005d7720
        jmp loc_005d6fc7
    loc_005d6f39:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 028h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_bgra_005d54c0
        jmp loc_005d6fc7
    loc_005d6f51:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 028h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_intensity_005d74e0
        jmp loc_005d6fc7
    loc_005d6f69:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 028h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d6fc7
    loc_005d6f81:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 028h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d6fc7
    loc_005d6f99:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 028h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d6fc7
    loc_005d6fb1:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 028h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d6fc7:
        mov eax,dword ptr [esp + 010h]
        inc edi
        add eax,03h
        mov dword ptr [esp + 010h],eax
    loc_005d6fd3:
        cmp dword ptr [esp + 024h],03h
        jle loc_005d701b
        mov ecx,dword ptr [esp + 03ch]
        mov al,byte ptr [esp + 058h]
        and ecx,0fh
        test al,al
        jz loc_005d6ff6
        mov eax,dword ptr [esp + 020h]
        mov ebp,dword ptr [esp + 050h]
        sub eax,ebp
        dec eax
        jmp loc_005d6ffa
    loc_005d6ff6:
        mov eax,dword ptr [esp + 050h]
    loc_005d6ffa:
        push eax
        push edi
        push ecx
        lea eax,[ebx + ecx*04h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_color_005d7500
        mov eax,dword ptr [esp + 010h]
        inc edi
        add eax,03h
        mov dword ptr [esp + 010h],eax
    loc_005d701b:
        mov eax,dword ptr [esp + 024h]
        sub eax,04h
        test eax,eax
        mov dword ptr [esp + 024h],eax
        jg loc_005d6c5e
        jmp loc_005d6b88
    loc_005d7033:
        lea ecx,[esp + 040h]
        push ecx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d708b
        lea edx,[esp + 044h]
        push edx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d708b
        mov eax,dword ptr [esp + 040h]
        mov ecx,dword ptr [esp + 044h]
        and eax,0ffh
        and ecx,0ffh
        add edi,eax
        mov eax,dword ptr [esp + 050h]
        add eax,ecx
        mov dword ptr [esp + 050h],eax
        jmp loc_005d6b88
    loc_005d707b:
        mov eax,dword ptr [esp + 050h]
        inc eax
        xor edi,edi
        mov dword ptr [esp + 050h],eax
        jmp loc_005d6b88
    loc_005d708b:
        xor eax,eax
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,038h
        ret
    loc_005d7095:
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        add esp,038h
        ret
    }
}

// NR2003.exe 0x005d7100. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl decode_bitmap_rle8_005d7100(PapyFile*, void*, void*, std::int32_t) {
    __asm {
        sub esp,034h
        push ebx
        push ebp
        push esi
        mov esi,dword ptr [esp + 048h]
        push edi
        xor ebx,ebx
        mov eax,dword ptr [esi + 08h]
        mov dword ptr [esp + 01ch],eax
    loc_005d7114:
        xor edi,edi
    loc_005d7116:
        mov dword ptr [esp + 014h],ebx
    loc_005d711a:
        mov ebp,dword ptr [esp + 048h]
        lea ecx,[esp + 024h]
        push ecx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d748c
        lea edx,[esp + 028h]
        push edx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d748c
        mov al,byte ptr [esp + 024h]
        test al,al
        jz loc_005d71a1
        xor ebp,ebp
        test al,al
        jbe loc_005d711a
    loc_005d7158:
        mov al,byte ptr [esp + 054h]
        test al,al
        jz loc_005d7169
        mov eax,dword ptr [esp + 01ch]
        sub eax,ebx
        dec eax
        jmp loc_005d716b
    loc_005d7169:
        mov eax,ebx
    loc_005d716b:
        mov ecx,dword ptr [esp + 050h]
        push eax
        mov eax,dword ptr [esp + 02ch]
        push edi
        and eax,0ffh
        push ecx
        lea edx,[ecx + eax*04h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_color_005d7500
        mov eax,dword ptr [esp + 024h]
        inc edi
        inc ebp
        and eax,0ffh
        cmp ebp,eax
        jl loc_005d7158
        jmp loc_005d711a
    loc_005d71a1:
        mov eax,dword ptr [esp + 028h]
        and eax,0ffh
        mov ecx,eax
        sub ecx,00h
        jz loc_005d7486
        dec ecx
        jz loc_005d7496
        dec ecx
        jz loc_005d7446
        test eax,eax
        mov dword ptr [esp + 020h],eax
        jle loc_005d711a
        lea ebx,[edi + edi*02h]
    loc_005d71d2:
        mov ebp,dword ptr [esp + 048h]
        lea ecx,[esp + 02ch]
        push ecx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d748c
        lea edx,[esp + 034h]
        push edx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d748c
        mov al,byte ptr [esp + 054h]
        test al,al
        jz loc_005d7217
        mov ebp,dword ptr [esp + 01ch]
        mov ecx,dword ptr [esp + 014h]
        sub ebp,ecx
        dec ebp
        jmp loc_005d721b
    loc_005d7217:
        mov ebp,dword ptr [esp + 014h]
    loc_005d721b:
        mov eax,dword ptr [esp + 02ch]
        mov ecx,dword ptr [esp + 050h]
        and eax,0ffh
        lea edx,[ecx + eax*04h]
        lea ecx,[esp + 04ch]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d7317
        // Original table 0x005d74a4; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d7243_0
        cmp eax, 1
        je dispatch_005d7243_1
        cmp eax, 2
        je dispatch_005d7243_2
        cmp eax, 3
        je dispatch_005d7243_3
        cmp eax, 4
        je dispatch_005d7243_4
        cmp eax, 5
        je dispatch_005d7243_5
        cmp eax, 6
        je dispatch_005d7243_6
        popfd
        int 3
    dispatch_005d7243_0:
        popfd
        jmp loc_005d72d1
    dispatch_005d7243_1:
        popfd
        jmp loc_005d72e9
    dispatch_005d7243_2:
        popfd
        jmp loc_005d7301
    dispatch_005d7243_3:
        popfd
        jmp loc_005d724a
    dispatch_005d7243_4:
        popfd
        jmp loc_005d727c
    dispatch_005d7243_5:
        popfd
        jmp loc_005d7297
    dispatch_005d7243_6:
        popfd
        jmp loc_005d72b9
    loc_005d724a:
        lea eax,[esp + 04ch]
        lea ecx,[esp + 018h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi + 0ch]
        mov cl,byte ptr [esp + 01ah]
        imul eax,ebp
        add eax,dword ptr [esi + 010h]
        add eax,ebx
        mov byte ptr [eax],cl
        mov dl,byte ptr [esp + 019h]
        inc eax
        mov byte ptr [eax],dl
        mov cl,byte ptr [esp + 018h]
        mov byte ptr [eax + 01h],cl
        jmp loc_005d7317
    loc_005d727c:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 058h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_bgra_005d54c0
        jmp loc_005d7317
    loc_005d7297:
        lea eax,[esp + 04ch]
        lea ecx,[esp + 030h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,ebp
        mov dl,byte ptr [esp + 032h]
        add ecx,eax
        mov byte ptr [ecx + edi*01h],dl
        jmp loc_005d7317
    loc_005d72b9:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 058h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d7317
    loc_005d72d1:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 058h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d7317
    loc_005d72e9:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 058h]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d7317
    loc_005d7301:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 058h]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d7317:
        mov eax,dword ptr [esp + 020h]
        inc edi
        add ebx,03h
        cmp eax,01h
        jle loc_005d742a
        mov al,byte ptr [esp + 054h]
        test al,al
        jz loc_005d733d
        mov ebp,dword ptr [esp + 01ch]
        mov ecx,dword ptr [esp + 014h]
        sub ebp,ecx
        dec ebp
        jmp loc_005d7341
    loc_005d733d:
        mov ebp,dword ptr [esp + 014h]
    loc_005d7341:
        mov eax,dword ptr [esp + 034h]
        mov ecx,dword ptr [esp + 050h]
        and eax,0ffh
        lea edx,[ecx + eax*04h]
        lea ecx,[esp + 010h]
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov eax,dword ptr [esi]
        add eax,-03h
        cmp eax,06h
        ja loc_005d7426
        // Original table 0x005d74c0; retain flags during target selection.
        pushfd
        cmp eax, 0
        je dispatch_005d7369_0
        cmp eax, 1
        je dispatch_005d7369_1
        cmp eax, 2
        je dispatch_005d7369_2
        cmp eax, 3
        je dispatch_005d7369_3
        cmp eax, 4
        je dispatch_005d7369_4
        cmp eax, 5
        je dispatch_005d7369_5
        cmp eax, 6
        je dispatch_005d7369_6
        popfd
        int 3
    dispatch_005d7369_0:
        popfd
        jmp loc_005d73e0
    dispatch_005d7369_1:
        popfd
        jmp loc_005d73f8
    dispatch_005d7369_2:
        popfd
        jmp loc_005d7410
    dispatch_005d7369_3:
        popfd
        jmp loc_005d7370
    dispatch_005d7369_4:
        popfd
        jmp loc_005d738b
    dispatch_005d7369_5:
        popfd
        jmp loc_005d73a6
    dispatch_005d7369_6:
        popfd
        jmp loc_005d73c8
    loc_005d7370:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 01ch]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb_005d7720
        jmp loc_005d7426
    loc_005d738b:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 01ch]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_bgra_005d54c0
        jmp loc_005d7426
    loc_005d73a6:
        lea eax,[esp + 010h]
        lea ecx,[esp + 038h]
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,dword ptr [esi + 0ch]
        mov eax,dword ptr [esi + 010h]
        imul ecx,ebp
        mov dl,byte ptr [esp + 03ah]
        add ecx,eax
        mov byte ptr [ecx + edi*01h],dl
        jmp loc_005d7426
    loc_005d73c8:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 01ch]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_alpha_005d5600
        jmp loc_005d7426
    loc_005d73e0:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 01ch]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_rgb565_005d54f0
        jmp loc_005d7426
    loc_005d73f8:
        push ebp
        push edi
        push ecx
        lea eax,[esp + 01ch]
        mov ecx,esp
        push eax
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb1555_005d5540
        jmp loc_005d7426
    loc_005d7410:
        push ebp
        push edi
        push ecx
        lea edx,[esp + 01ch]
        mov ecx,esp
        push edx
        call BitmapColorView::copy_bitmap_color_00446e70
        mov ecx,esi
        call write_bitmap_argb4444_005d55a0
    loc_005d7426:
        inc edi
        add ebx,03h
    loc_005d742a:
        mov eax,dword ptr [esp + 020h]
        sub eax,02h
        test eax,eax
        mov dword ptr [esp + 020h],eax
        jg loc_005d71d2
        mov ebx,dword ptr [esp + 014h]
        jmp loc_005d711a
    loc_005d7446:
        lea eax,[esp + 03ch]
        push eax
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d748c
        lea ecx,[esp + 040h]
        push ecx
        push ebp
        call fileReadUint8
        add esp,08h
        test eax,eax
        jz loc_005d748c
        mov edx,dword ptr [esp + 03ch]
        mov eax,dword ptr [esp + 040h]
        and edx,0ffh
        and eax,0ffh
        add edi,edx
        add ebx,eax
        jmp loc_005d7116
    loc_005d7486:
        inc ebx
        jmp loc_005d7114
    loc_005d748c:
        xor eax,eax
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp,034h
        ret
    loc_005d7496:
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        add esp,034h
        ret
    }
}

}

