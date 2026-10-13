#include "renderer_vertices.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005da000. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_vertex_list_005da000(void*) {
    __asm {
        MOV EDX,ECX
        CALL initialize_renderer_object_005d8c00
        MOV dword ptr [EDX],offset vertex_list_table_006f86ec
        MOV EAX,EDX
        RET
    }
}

// NR2003.exe 0x005da070. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_vertex_list_005da070(void*) {
    __asm {
        MOV dword ptr [ECX],offset vertex_list_table_006f86ec
        JMP dispose_renderer_object_005d8c20
    }
}

// NR2003.exe 0x005da080. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_vertex_channels_005da080(void*) {
    __asm {
        MOV EAX,ECX
        XOR ECX,ECX
        MOV dword ptr [EAX + 04h],ECX
        MOV dword ptr [EAX + 08h],ECX
        MOV dword ptr [EAX + 0ch],ECX
        MOV dword ptr [EAX + 010h],ECX
        MOV dword ptr [EAX + 014h],ECX
        MOV dword ptr [EAX + 018h],ECX
        MOV dword ptr [EAX + 01ch],ECX
        MOV dword ptr [EAX + 020h],ECX
        MOV dword ptr [EAX + 024h],ECX
        MOV dword ptr [EAX + 028h],ECX
        MOV dword ptr [EAX + 02ch],ECX
        MOV dword ptr [EAX + 030h],ECX
        MOV dword ptr [EAX + 034h],ECX
        MOV dword ptr [EAX + 038h],ECX
        MOV dword ptr [EAX + 03ch],ECX
        MOV dword ptr [EAX + 040h],ECX
        MOV dword ptr [EAX + 044h],ECX
        MOV dword ptr [EAX + 048h],ECX
        MOV dword ptr [EAX + 04ch],ECX
        MOV dword ptr [EAX + 050h],ECX
        MOV dword ptr [EAX + 054h],ECX
        MOV dword ptr [EAX + 058h],ECX
        MOV dword ptr [EAX + 05ch],ECX
        MOV dword ptr [EAX + 060h],ECX
        MOV dword ptr [EAX],offset vertex_channels_table_006f8710
        RET
    }
}

// NR2003.exe 0x005da0e0. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_vertex_channels_005da0e0(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        XOR EDI,EDI
        MOV EAX,dword ptr [ESI + 04h]
        MOV dword ptr [ESI],offset vertex_channels_table_006f8710
        CMP EAX,EDI
        JZ loc_005da0fc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da0fc:
        MOV EAX,dword ptr [ESI + 08h]
        CMP EAX,EDI
        JZ loc_005da10c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da10c:
        MOV EAX,dword ptr [ESI + 0ch]
        CMP EAX,EDI
        JZ loc_005da11c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da11c:
        MOV EAX,dword ptr [ESI + 010h]
        CMP EAX,EDI
        JZ loc_005da12c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da12c:
        MOV EAX,dword ptr [ESI + 014h]
        CMP EAX,EDI
        JZ loc_005da13c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da13c:
        MOV EAX,dword ptr [ESI + 018h]
        CMP EAX,EDI
        JZ loc_005da14c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da14c:
        MOV EAX,dword ptr [ESI + 01ch]
        CMP EAX,EDI
        JZ loc_005da15c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da15c:
        MOV EAX,dword ptr [ESI + 020h]
        CMP EAX,EDI
        JZ loc_005da16c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da16c:
        MOV EAX,dword ptr [ESI + 024h]
        CMP EAX,EDI
        JZ loc_005da17c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da17c:
        MOV EAX,dword ptr [ESI + 028h]
        CMP EAX,EDI
        JZ loc_005da18c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da18c:
        MOV EAX,dword ptr [ESI + 02ch]
        CMP EAX,EDI
        JZ loc_005da19c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da19c:
        MOV EAX,dword ptr [ESI + 030h]
        CMP EAX,EDI
        JZ loc_005da1ac
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da1ac:
        MOV EAX,dword ptr [ESI + 034h]
        CMP EAX,EDI
        JZ loc_005da1bc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da1bc:
        MOV EAX,dword ptr [ESI + 038h]
        CMP EAX,EDI
        JZ loc_005da1cc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da1cc:
        MOV EAX,dword ptr [ESI + 03ch]
        CMP EAX,EDI
        JZ loc_005da1dc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da1dc:
        MOV EAX,dword ptr [ESI + 040h]
        CMP EAX,EDI
        JZ loc_005da1ec
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da1ec:
        MOV EAX,dword ptr [ESI + 044h]
        CMP EAX,EDI
        JZ loc_005da1fc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da1fc:
        MOV EAX,dword ptr [ESI + 048h]
        CMP EAX,EDI
        JZ loc_005da20c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da20c:
        MOV EAX,dword ptr [ESI + 04ch]
        CMP EAX,EDI
        JZ loc_005da21c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da21c:
        MOV EAX,dword ptr [ESI + 050h]
        CMP EAX,EDI
        JZ loc_005da22c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da22c:
        MOV EAX,dword ptr [ESI + 054h]
        CMP EAX,EDI
        JZ loc_005da23c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da23c:
        MOV EAX,dword ptr [ESI + 058h]
        CMP EAX,EDI
        JZ loc_005da24c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da24c:
        MOV EAX,dword ptr [ESI + 05ch]
        CMP EAX,EDI
        JZ loc_005da25c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da25c:
        MOV EAX,dword ptr [ESI + 060h]
        CMP EAX,EDI
        JZ loc_005da26c
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005da26c:
        MOV dword ptr [ESI + 04h],EDI
        MOV dword ptr [ESI + 08h],EDI
        MOV dword ptr [ESI + 0ch],EDI
        MOV dword ptr [ESI + 010h],EDI
        MOV dword ptr [ESI + 014h],EDI
        MOV dword ptr [ESI + 018h],EDI
        MOV dword ptr [ESI + 01ch],EDI
        MOV dword ptr [ESI + 020h],EDI
        MOV dword ptr [ESI + 024h],EDI
        MOV dword ptr [ESI + 028h],EDI
        MOV dword ptr [ESI + 02ch],EDI
        MOV dword ptr [ESI + 030h],EDI
        MOV dword ptr [ESI + 034h],EDI
        MOV dword ptr [ESI + 038h],EDI
        MOV dword ptr [ESI + 03ch],EDI
        MOV dword ptr [ESI + 040h],EDI
        MOV dword ptr [ESI + 044h],EDI
        MOV dword ptr [ESI + 048h],EDI
        MOV dword ptr [ESI + 04ch],EDI
        MOV dword ptr [ESI + 050h],EDI
        MOV dword ptr [ESI + 054h],EDI
        MOV dword ptr [ESI + 058h],EDI
        MOV dword ptr [ESI + 05ch],EDI
        MOV dword ptr [ESI + 060h],EDI
        POP EDI
        POP ESI
        RET
    }
}

// NR2003.exe 0x005daa20. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_plain_vertices_005daa20(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL initialize_vertex_list_005da000
        LEA EDX,[ESI + 0ch]
        MOV ECX,EDX
        CALL initialize_vertex_channels_005da080
        XOR EAX,EAX
        MOV dword ptr [ESI],offset plain_vertices_table_006f8718
        MOV dword ptr [ESI + 070h],EAX
        MOV dword ptr [ESI + 074h],EAX
        MOV dword ptr [ESI + 078h],EAX
        MOV dword ptr [ESI + 07ch],EAX
        MOV dword ptr [ESI + 080h],EAX
        MOV dword ptr [ESI + 084h],EAX
        MOV dword ptr [ESI + 088h],EAX
        MOV dword ptr [ESI + 08ch],EAX
        MOV EAX,ESI
        MOV dword ptr [EDX],offset plain_channels_table_006f8714
        POP ESI
        RET
    }
}

// NR2003.exe 0x005daa70. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_plain_vertices_005daa70(void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        XOR EDI,EDI
        MOV EAX,dword ptr [ESI + 074h]
        LEA EBX,[ESI + 0ch]
        CMP EAX,EDI
        MOV dword ptr [ESI],offset plain_vertices_table_006f8718
        MOV dword ptr [EBX],offset plain_channels_table_006f8714
        JZ loc_005daa96
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005daa96:
        MOV EAX,dword ptr [ESI + 078h]
        CMP EAX,EDI
        JZ loc_005daaa6
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005daaa6:
        MOV EAX,dword ptr [ESI + 07ch]
        CMP EAX,EDI
        JZ loc_005daab6
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005daab6:
        MOV EAX,dword ptr [ESI + 080h]
        CMP EAX,EDI
        JZ loc_005daac9
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005daac9:
        MOV EAX,dword ptr [ESI + 084h]
        CMP EAX,EDI
        JZ loc_005daadc
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005daadc:
        MOV EAX,dword ptr [ESI + 088h]
        CMP EAX,EDI
        JZ loc_005daaef
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005daaef:
        MOV EAX,dword ptr [ESI + 08ch]
        CMP EAX,EDI
        JZ loc_005dab02
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005dab02:
        MOV ECX,EBX
        MOV dword ptr [ESI + 070h],EDI
        MOV dword ptr [ESI + 074h],EDI
        MOV dword ptr [ESI + 078h],EDI
        MOV dword ptr [ESI + 07ch],EDI
        MOV dword ptr [ESI + 080h],EDI
        MOV dword ptr [ESI + 084h],EDI
        MOV dword ptr [ESI + 088h],EDI
        MOV dword ptr [ESI + 08ch],EDI
        CALL dispose_vertex_channels_005da0e0
        MOV ECX,ESI
        POP EDI
        POP ESI
        POP EBX
        JMP dispose_vertex_list_005da070
    }
}

// NR2003.exe 0x005e3db0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_vertex_list_005e3db0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_vertex_list_005da070
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e3dcc
        TEST ESI,ESI
        JZ loc_005e3dcc
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e3dcc:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e3de0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_vertex_channels_005e3de0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_vertex_channels_005da0e0
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e3dfc
        TEST ESI,ESI
        JZ loc_005e3dfc
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e3dfc:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e3e20. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_plain_vertices_005e3e20(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_plain_vertices_005daa70
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e3e3c
        TEST ESI,ESI
        JZ loc_005e3e3c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e3e3c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e4a10. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_plain_channels_005e4a10(void*, void*, std::uint32_t) {
    __asm {
        SUB ECX,0ch
        JMP destroy_plain_vertices_005e3e20
    }
}

// NR2003.exe 0x005d81c0. See docs/graphics.md.
__declspec(naked) void* __cdecl create_plain_vertices_005d81c0() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 090h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d81ed
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d81ed
        CALL initialize_plain_vertices_005daa20
        TEST EAX,EAX
        JZ loc_005d81eb
        INC dword ptr [EAX + 04h]
    loc_005d81eb:
        POP ECX
        RET
    loc_005d81ed:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

// NR2003.exe 0x005da010. See docs/graphics.md.
__declspec(naked) void* __cdecl allocate_vertex_channel_005da010(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        LEA EDX,[ESP + 04h]
        LEA ECX,[EAX*08h + 00h]
        PUSH ECX
        PUSH EDX
        CALL _memAlloc
        MOV ECX,dword ptr [ESP + 0ch]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,ECX
        RET
    }
}

}
