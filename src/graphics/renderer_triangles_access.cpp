#include "renderer_triangles.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char triangle_strip_name_text_007550e0[] = "TriStripDescriptor";
static const char triangle_fan_name_text_007550f4[] = "TriFanDescriptor";

// NR2003.exe 0x005e4220. See docs/graphics.md.
__declspec(naked) const char* __fastcall triangle_strip_name_005e4220(void*) {
    __asm {
        MOV EAX,offset triangle_strip_name_text_007550e0
        RET
    }
}

// NR2003.exe 0x005e4260. See docs/graphics.md.
__declspec(naked) const char* __fastcall triangle_fan_name_005e4260(void*) {
    __asm {
        MOV EAX,offset triangle_fan_name_text_007550f4
        RET
    }
}

// NR2003.exe 0x005de2e0. See docs/graphics.md.
__declspec(naked) void __fastcall visit_triangle_strip_005de2e0(void*, void*, void*) {
    __asm {
        MOV EAX,dword ptr [ECX + 010h]
        SUB ESP,010h
        SUB EAX,02h
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ECX + 014h]
        PUSH EDI
        TEST EAX,EAX
        MOV EDI,01h
        MOV EBX,02h
        JLE loc_005de351
        PUSH EBP
        MOV EBP,dword ptr [ESP + 024h]
        MOV dword ptr [ESP + 010h],EAX
    loc_005de306:
        DEC EDI
        MOV EAX,dword ptr [ESI]
        XOR EDI,01h
        INC EDI
        DEC EBX
        XOR EBX,01h
        INC EBX
        MOV ECX,dword ptr [ESI + EBX*04h]
        CMP EAX,ECX
        JZ loc_005de342
        MOV EDX,dword ptr [ESI + EDI*04h]
        CMP EAX,EDX
        JZ loc_005de342
        CMP EDX,ECX
        JZ loc_005de342
        MOV EDX,dword ptr [EBP]
        MOV dword ptr [ESP + 014h],EAX
        MOV EAX,dword ptr [ESI + EDI*04h]
        MOV dword ptr [ESP + 018h],EAX
        MOV ECX,dword ptr [ESI + EBX*04h]
        LEA EAX,[ESP + 014h]
        MOV dword ptr [ESP + 01ch],ECX
        PUSH EAX
        MOV ECX,EBP
        CALL dword ptr [EDX]
    loc_005de342:
        MOV EAX,dword ptr [ESP + 010h]
        ADD ESI,04h
        DEC EAX
        MOV dword ptr [ESP + 010h],EAX
        JNZ loc_005de306
        POP EBP
    loc_005de351:
        POP EDI
        POP ESI
        POP EBX
        ADD ESP,010h
        RET 04h
    }
}

// NR2003.exe 0x005de4b0. See docs/graphics.md.
__declspec(naked) void __fastcall visit_triangle_fan_005de4b0(void*, void*, void*) {
    __asm {
        SUB ESP,0ch
        PUSH EBX
        MOV EBX,ECX
        MOV EAX,dword ptr [EBX + 010h]
        MOV ECX,dword ptr [EBX + 014h]
        SUB EAX,02h
        TEST EAX,EAX
        JLE loc_005de4f9
        PUSH EBP
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 020h]
        LEA ESI,[ECX + 08h]
        MOV EBP,EAX
    loc_005de4cf:
        MOV EAX,dword ptr [EBX + 014h]
        MOV ECX,dword ptr [EAX]
        MOV dword ptr [ESP + 010h],ECX
        MOV EDX,dword ptr [ESI + -04h]
        MOV dword ptr [ESP + 014h],EDX
        MOV EAX,dword ptr [ESI]
        MOV EDX,dword ptr [EDI]
        MOV dword ptr [ESP + 018h],EAX
        LEA EAX,[ESP + 010h]
        MOV ECX,EDI
        PUSH EAX
        CALL dword ptr [EDX]
        ADD ESI,04h
        DEC EBP
        JNZ loc_005de4cf
        POP EDI
        POP ESI
        POP EBP
    loc_005de4f9:
        POP EBX
        ADD ESP,0ch
        RET 04h
    }
}

}
