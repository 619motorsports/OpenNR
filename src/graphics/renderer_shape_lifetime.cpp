#include "renderer_shape.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

// NR2003.exe 0x005d8d80. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_child_node_005d8d80(void*) {
    __asm {
        MOV EDX,ECX
        CALL initialize_renderer_object_005d8c00
        MOV dword ptr [EDX],offset child_node_table_006f860c
        MOV EAX,EDX
        RET
    }
}

// NR2003.exe 0x005d8d90. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_child_node_005d8d90(void*) {
    __asm {
        MOV dword ptr [ECX],offset child_node_table_006f860c
        JMP dispose_renderer_object_005d8c20
    }
}

// NR2003.exe 0x005e3b40. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_child_node_005e3b40(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_child_node_005d8d90
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e3b5c
        TEST ESI,ESI
        JZ loc_005e3b5c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e3b5c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005df580. See docs/graphics.md.
__declspec(naked) void* __fastcall initialize_shape_descriptor_005df580(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL initialize_child_node_005d8d80
        XOR EAX,EAX
        MOV dword ptr [ESI],offset shape_descriptor_table_006f8900
        MOV dword ptr [ESI + 0ch],EAX
        MOV dword ptr [ESI + 010h],EAX
        MOV EAX,ESI
        POP ESI
        RET
    }
}

// NR2003.exe 0x005df5a0. See docs/graphics.md.
__declspec(naked) void __fastcall dispose_shape_descriptor_005df5a0(void*) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        MOV EAX,dword ptr [ESI + 0ch]
        MOV dword ptr [ESI],offset shape_descriptor_table_006f8900
        PUSH EAX
        CALL PersistentObject::release
        MOV ECX,dword ptr [ESI + 010h]
        PUSH ECX
        CALL PersistentObject::release
        ADD ESP,08h
        XOR EAX,EAX
        MOV dword ptr [ESI + 0ch],EAX
        MOV dword ptr [ESI + 010h],EAX
        MOV ECX,ESI
        POP ESI
        JMP dispose_child_node_005d8d90
    }
}

// NR2003.exe 0x005e43f0. See docs/graphics.md.
__declspec(naked) void* __fastcall destroy_shape_descriptor_005e43f0(void*, void*, std::uint32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        CALL dispose_shape_descriptor_005df5a0
        TEST byte ptr [ESP + 08h],01h
        JZ loc_005e440c
        TEST ESI,ESI
        JZ loc_005e440c
        PUSH ESI
        CALL _memFree
        ADD ESP,04h
    loc_005e440c:
        MOV EAX,ESI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005d87f0. See docs/graphics.md.
__declspec(naked) void* __cdecl create_shape_descriptor_005d87f0() {
    __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 014h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ loc_005d881a
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ loc_005d881a
        CALL initialize_shape_descriptor_005df580
        TEST EAX,EAX
        JZ loc_005d8818
        INC dword ptr [EAX + 04h]
    loc_005d8818:
        POP ECX
        RET
    loc_005d881a:
        XOR EAX,EAX
        POP ECX
        RET
    }
}

}
