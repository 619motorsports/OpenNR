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

// NR2003.exe 0x005d5af0. See docs/graphics.md.
__declspec(naked) bool __cdecl read_bitmap_header_005d5af0(PapyFile*, BitmapFileHeader*) {
    __asm {
        push esi
        mov esi,dword ptr [esp + 0ch]
        push edi
        mov edi,dword ptr [esp + 0ch]
        push esi
        push edi
        call fileReadUint16
        add esp,08h
        test eax,eax
        jnz loc_005d5b0b
        pop edi
        pop esi
        ret
    loc_005d5b0b:
        lea eax,[esi + 02h]
        push eax
        push edi
        call _fileReadUint32
        add esp,08h
        test eax,eax
        jnz loc_005d5b1f
        pop edi
        pop esi
        ret
    loc_005d5b1f:
        lea ecx,[esi + 06h]
        push ecx
        push edi
        call fileReadUint16
        add esp,08h
        test eax,eax
        jnz loc_005d5b33
        pop edi
        pop esi
        ret
    loc_005d5b33:
        lea edx,[esi + 08h]
        push edx
        push edi
        call fileReadUint16
        add esp,08h
        test eax,eax
        jnz loc_005d5b47
        pop edi
        pop esi
        ret
    loc_005d5b47:
        add esi,0ah
        push esi
        push edi
        call _fileReadUint32
        add esp,08h
        neg eax
        sbb eax,eax
        pop edi
        neg eax
        pop esi
        ret
    }
}

// NR2003.exe 0x005d5b60. See docs/graphics.md.
__declspec(naked) bool __cdecl read_bitmap_info_005d5b60(PapyFile*, BitmapInfo*) {
    __asm {
        push ebx
        push ebp
        mov ebp,dword ptr [esp + 0ch]
        push esi
        mov esi,dword ptr [esp + 014h]
        push edi
        mov ecx,0ah
        xor eax,eax
        mov edi,esi
        push esi
        rep stosd
        push ebp
        call _fileReadUint32
        add esp,08h
        test eax,eax
        jnz loc_005d5b8a
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5b8a:
        mov eax,dword ptr [esi]
        xor bl,bl
        cmp eax,0ch
        ja loc_005d5bbb
        lea eax,[esp + 018h]
        mov bl,01h
        push eax
        push ebp
        call fileReadInt16
        add esp,08h
        test eax,eax
        jnz loc_005d5bac
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5bac:
        movsx ecx,word ptr [esp + 018h]
        mov dword ptr [esi + 04h],ecx
        mov edi,06h
        jmp loc_005d5bd6
    loc_005d5bbb:
        lea edx,[esi + 04h]
        push edx
        push ebp
        call _fileReadInt32
        add esp,08h
        test eax,eax
        jnz loc_005d5bd1
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5bd1:
        mov edi,08h
    loc_005d5bd6:
        cmp edi,dword ptr [esi]
        jc loc_005d5be4
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5be4:
        test bl,bl
        jz loc_005d5c0c
        lea eax,[esp + 018h]
        push eax
        push ebp
        call fileReadInt16
        add esp,08h
        test eax,eax
        jnz loc_005d5bff
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5bff:
        movsx ecx,word ptr [esp + 018h]
        mov dword ptr [esi + 08h],ecx
        add edi,02h
        jmp loc_005d5c25
    loc_005d5c0c:
        lea edx,[esi + 08h]
        push edx
        push ebp
        call _fileReadInt32
        add esp,08h
        test eax,eax
        jnz loc_005d5c22
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5c22:
        add edi,04h
    loc_005d5c25:
        cmp edi,dword ptr [esi]
        jc loc_005d5c33
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5c33:
        lea eax,[esi + 0ch]
        push eax
        push ebp
        call fileReadUint16
        add esp,08h
        test eax,eax
        jnz loc_005d5c49
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5c49:
        mov eax,dword ptr [esi]
        add edi,02h
        cmp edi,eax
        jc loc_005d5c5c
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5c5c:
        lea ecx,[esi + 0eh]
        push ecx
        push ebp
        call fileReadUint16
        add esp,08h
        test eax,eax
        jnz loc_005d5c72
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5c72:
        mov eax,dword ptr [esi]
        add edi,02h
        cmp edi,eax
        jc loc_005d5c85
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5c85:
        lea edx,[esi + 010h]
        push edx
        push ebp
        call _fileReadUint32
        add esp,08h
        test eax,eax
        jnz loc_005d5c9b
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5c9b:
        mov eax,dword ptr [esi]
        add edi,04h
        cmp edi,eax
        jc loc_005d5cae
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5cae:
        lea eax,[esi + 014h]
        push eax
        push ebp
        call _fileReadUint32
        add esp,08h
        test eax,eax
        jnz loc_005d5cc4
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5cc4:
        mov eax,dword ptr [esi]
        add edi,04h
        cmp edi,eax
        jc loc_005d5cd7
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5cd7:
        lea ecx,[esi + 018h]
        push ecx
        push ebp
        call _fileReadInt32
        add esp,08h
        test eax,eax
        jnz loc_005d5ced
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5ced:
        mov eax,dword ptr [esi]
        add edi,04h
        cmp edi,eax
        jc loc_005d5d00
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5d00:
        lea edx,[esi + 01ch]
        push edx
        push ebp
        call _fileReadInt32
        add esp,08h
        test eax,eax
        jnz loc_005d5d16
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5d16:
        mov eax,dword ptr [esi]
        add edi,04h
        cmp edi,eax
        jc loc_005d5d29
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5d29:
        lea eax,[esi + 020h]
        push eax
        push ebp
        call _fileReadUint32
        add esp,08h
        test eax,eax
        jnz loc_005d5d3f
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5d3f:
        mov eax,dword ptr [esi]
        add edi,04h
        cmp edi,eax
        jc loc_005d5d52
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5d52:
        lea ecx,[esi + 024h]
        push ecx
        push ebp
        call _fileReadUint32
        add esp,08h
        test eax,eax
        jnz loc_005d5d68
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret
    loc_005d5d68:
        mov esi,dword ptr [esi]
        add edi,04h
        cmp edi,esi
        jc loc_005d5d7b
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5d7b:
        sub esi,edi
        push esi
        push ebp
        call fileSeekFromCurrent
        add esp,08h
        neg eax
        pop edi
        pop esi
        sbb eax,eax
        pop ebp
        neg eax
        pop ebx
        ret
    }
}

// NR2003.exe 0x005d5da0. See docs/graphics.md.
__declspec(naked) bool __cdecl read_bitmap_color_005d5da0(PapyFile*, void*, std::int32_t) {
    __asm {
        push ebx
        mov ebx,dword ptr [esp + 010h]
        push esi
        mov esi,dword ptr [esp + 010h]
        test ebx,ebx
        push edi
        mov byte ptr [esi + 03h],0ffh
        jnz loc_005d5dbc
        pop edi
        pop esi
        mov eax,01h
        pop ebx
        ret
    loc_005d5dbc:
        mov edi,dword ptr [esp + 010h]
        push esi
        push edi
        call fileReadUint8
        add esp,08h
        test eax,eax
        jnz loc_005d5dd2
        pop edi
        pop esi
        pop ebx
        ret
    loc_005d5dd2:
        cmp ebx,01h
        jnz loc_005d5ddd
        pop edi
        mov eax,ebx
        pop esi
        pop ebx
        ret
    loc_005d5ddd:
        lea eax,[esi + 01h]
        push eax
        push edi
        call fileReadUint8
        add esp,08h
        test eax,eax
        jnz loc_005d5df2
        pop edi
        pop esi
        pop ebx
        ret
    loc_005d5df2:
        cmp ebx,02h
        jnz loc_005d5e00
        pop edi
        pop esi
        mov eax,01h
        pop ebx
        ret
    loc_005d5e00:
        add esi,02h
        push esi
        push edi
        call fileReadUint8
        add esp,08h
        test eax,eax
        jnz loc_005d5e15
        pop edi
        pop esi
        pop ebx
        ret
    loc_005d5e15:
        cmp ebx,03h
        jnz loc_005d5e23
        pop edi
        pop esi
        mov eax,01h
        pop ebx
        ret
    loc_005d5e23:
        add ebx,-03h
        push ebx
        push edi
        call fileSeekFromCurrent
        add esp,08h
        neg eax
        sbb eax,eax
        pop edi
        pop esi
        pop ebx
        neg eax
        ret
    }
}

// NR2003.exe 0x005d5e40. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl read_bitmap_palette_005d5e40(PapyFile*, void*, std::int32_t, std::uint32_t) {
    __asm {
        push ebx
        mov ebx,dword ptr [esp + 010h]
        push ebp
        push esi
        xor esi,esi
        push edi
        test ebx,ebx
        jle loc_005d5e71
        mov edi,dword ptr [esp + 018h]
        mov ebp,dword ptr [esp + 020h]
    loc_005d5e56:
        mov eax,dword ptr [esp + 014h]
        push ebp
        push edi
        push eax
        call read_bitmap_color_005d5da0
        add esp,0ch
        test eax,eax
        jz loc_005d5e7b
        inc esi
        add edi,04h
        cmp esi,ebx
        jl loc_005d5e56
    loc_005d5e71:
        pop edi
        pop esi
        pop ebp
        mov eax,01h
        pop ebx
        ret
    loc_005d5e7b:
        pop edi
        pop esi
        pop ebp
        xor eax,eax
        pop ebx
        ret
    }
}

}

