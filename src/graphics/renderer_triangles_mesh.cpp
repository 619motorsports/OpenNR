#include "renderer_triangles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char triangle_strip_count_text_00754b38[] = "%snum_vertices = %d\n";
static const char triangle_fan_count_text_00754b50[] = "%snum_vertices = %d\n";

// NR2003.exe 0x005de360. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_triangle_strip_data_005de360(void*, void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 08h]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 010h]
        PUSH EAX
        PUSH EDI
        MOV ESI,ECX
        CALL copy_renderer_node_links_005de240
        MOV BL,AL
        TEST BL,BL
        JZ loc_005de3b3
        MOV ECX,dword ptr [ESI + 010h]
        MOV dword ptr [EDI + 010h],ECX
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005de3b3
        MOV EDX,dword ptr [ESI + 010h]
        PUSH EDX
        CALL allocate_renderer_coordinates_005de1e0
        ADD ESP,04h
        MOV dword ptr [EDI + 014h],EAX
        TEST EAX,EAX
        JZ loc_005de3bb
        MOV ECX,dword ptr [ESI + 010h]
        MOV ESI,dword ptr [ESI + 014h]
        SHL ECX,02h
        MOV EDI,EAX
        MOV EAX,ECX
        SHR ECX,02h
        rep movsd
        MOV ECX,EAX
        AND ECX,03h
        rep movsb
    loc_005de3b3:
        POP EDI
        MOV AL,BL
        POP ESI
        POP EBX
        RET 08h
    loc_005de3bb:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005de500. See docs/graphics.md.
__declspec(naked) bool __fastcall copy_triangle_fan_data_005de500(void*, void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 08h]
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 010h]
        PUSH EAX
        PUSH EDI
        MOV ESI,ECX
        CALL copy_renderer_node_links_005de240
        MOV BL,AL
        TEST BL,BL
        JZ loc_005de553
        MOV ECX,dword ptr [ESI + 010h]
        MOV dword ptr [EDI + 010h],ECX
        MOV EAX,dword ptr [ESI + 014h]
        TEST EAX,EAX
        JZ loc_005de553
        MOV EDX,dword ptr [ESI + 010h]
        PUSH EDX
        CALL allocate_renderer_coordinates_005de1e0
        ADD ESP,04h
        MOV dword ptr [EDI + 014h],EAX
        TEST EAX,EAX
        JZ loc_005de55b
        MOV ECX,dword ptr [ESI + 010h]
        MOV ESI,dword ptr [ESI + 014h]
        SHL ECX,02h
        MOV EDI,EAX
        MOV EAX,ECX
        SHR ECX,02h
        rep movsd
        MOV ECX,EAX
        AND ECX,03h
        rep movsb
    loc_005de553:
        POP EDI
        MOV AL,BL
        POP ESI
        POP EBX
        RET 08h
    loc_005de55b:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        RET 08h
    }
}

// NR2003.exe 0x005de3d0. See docs/graphics.md.
__declspec(naked) void __fastcall describe_triangle_strip_005de3d0(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV EAX,dword ptr [ESI + 010h]
        ADD EDI,04h
        PUSH EAX
        PUSH EDI
        PUSH offset triangle_strip_count_text_00754b38
        CALL renderer_diagnostic_006c75a5
        ADD ESP,0ch
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005de570. See docs/graphics.md.
__declspec(naked) void __fastcall describe_triangle_fan_005de570(void*, void*, void*) {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d8b90
        MOV EAX,dword ptr [ESI + 010h]
        ADD EDI,04h
        PUSH EAX
        PUSH EDI
        PUSH offset triangle_fan_count_text_00754b50
        CALL renderer_diagnostic_006c75a5
        ADD ESP,0ch
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d8be0
        POP EDI
        POP ESI
        RET 04h
    }
}

// NR2003.exe 0x005de410. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_triangle_strip_graph_005de410(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005de45b
        PUSH EDI
        CALL create_triangle_strip_005d84c0
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005de458
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_triangle_strip_data_005de360
        TEST AL,AL
        PUSH EDI
        JNZ loc_005de450
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005de450:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005de458:
        MOV EAX,EDI
        POP EDI
    loc_005de45b:
        POP ESI
        POP EBX
        RET 04h
    }
}

// NR2003.exe 0x005de5b0. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_triangle_fan_graph_005de5b0(void*, void*, void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0ch]
        MOV EBX,ECX
        PUSH EBX
        MOV ECX,ESI
        MOV EAX,dword ptr [ESI]
        CALL dword ptr [EAX + 0ch]
        TEST EAX,EAX
        JNZ loc_005de5fb
        PUSH EDI
        CALL create_triangle_fan_005d8530
        MOV EDI,EAX
        TEST EDI,EDI
        JZ loc_005de5f8
        PUSH ESI
        PUSH EDI
        MOV ECX,EBX
        CALL copy_triangle_fan_data_005de500
        TEST AL,AL
        PUSH EDI
        JNZ loc_005de5f0
        CALL PersistentObject::release
        ADD ESP,04h
        XOR EDI,EDI
        MOV EAX,EDI
        POP EDI
        POP ESI
        POP EBX
        RET 04h
    loc_005de5f0:
        MOV EDX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EDX + 08h]
    loc_005de5f8:
        MOV EAX,EDI
        POP EDI
    loc_005de5fb:
        POP ESI
        POP EBX
        RET 04h
    }
}

}
