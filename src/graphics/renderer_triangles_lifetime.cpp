#include "renderer_triangles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005de290. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_triangle_strip_005de290(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL initialize_renderer_node_base_005de1c0
        XOR EAX,EAX
        MOV dword ptr [ESI],offset triangle_strip_table_006f8840
        MOV dword ptr [ESI + 010h],EAX
        MOV dword ptr [ESI + 014h],EAX
        MOV EAX,ESI
        POP ESI
        RET
    }
}

// NR2003.exe 0x005de2b0. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_triangle_strip_005de2b0(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 014h]
        MOV dword ptr [ESI],offset triangle_strip_table_006f8840
        TEST EAX,EAX
        JZ loc_005de2c9
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005de2c9:
        MOV dword ptr [ESI + 014h],00h
        MOV dword ptr [ESI + 010h],00h
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_node_base_005de210
    }
}

// NR2003.exe 0x005de460. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_triangle_fan_005de460(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL initialize_renderer_node_base_005de1c0
        XOR EAX,EAX
        MOV dword ptr [ESI],offset triangle_fan_table_006f885c
        MOV dword ptr [ESI + 010h],EAX
        MOV dword ptr [ESI + 014h],EAX
        MOV EAX,ESI
        POP ESI
        RET
    }
}

// NR2003.exe 0x005de480. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_triangle_fan_005de480(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 014h]
        MOV dword ptr [ESI],offset triangle_fan_table_006f885c
        TEST EAX,EAX
        JZ loc_005de499
        PUSH EAX
        CALL _memFree
        ADD ESP,04h
    loc_005de499:
        MOV dword ptr [ESI + 014h],00h
        MOV dword ptr [ESI + 010h],00h
        MOV ECX,ESI
        POP ESI
        JMP dispose_renderer_node_base_005de210
    }
}

// NR2003.exe 0x005e4230. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_triangle_strip_005e4230(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_triangle_strip_005de2b0
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e424c
        TEST ESI,ESI
        JZ loc_005e424c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e424c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005e4270. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_triangle_fan_005e4270(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_triangle_fan_005de480
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e428c
        TEST ESI,ESI
        JZ loc_005e428c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e428c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005d84c0. See docs/graphics.md.
__declspec(naked) void* __cdecl create_triangle_strip_005d84c0() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 018h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d84ea
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d84ea
        CALL initialize_triangle_strip_005de290
        TEST EAX,EAX
        JZ loc_005d84e8
        INC dword ptr [EAX + 04h]
    loc_005d84e8:
        POP ECX
        RET
    loc_005d84ea:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

// NR2003.exe 0x005d8530. See docs/graphics.md.
__declspec(naked) void* __cdecl create_triangle_fan_005d8530() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 018h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d855a
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d855a
        CALL initialize_triangle_fan_005de460
        TEST EAX,EAX
        JZ loc_005d8558
        INC dword ptr [EAX + 04h]
    loc_005d8558:
        POP ECX
        RET
    loc_005d855a:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

}
