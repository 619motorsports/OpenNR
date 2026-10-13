#include "renderer_vertices.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char vertex_list_name_text_00754f88[] = "VertexListDescriptor";
static const char plain_vertices_name_text_00754fa0[] = "PlainVertexListDescriptor";
static const std::uint32_t vertex_normal_epsilon_bits_006f8b88 = 0x1e3ce508;
static const std::uint32_t vertex_normal_one_bits_006e97d8 = 0x3f800000;

// NR2003.exe 0x005e3da0. See docs/graphics.md.
__declspec(naked) const char* __fastcall vertex_list_name_005e3da0(void*) {
    __asm {
        MOV EAX,offset vertex_list_name_text_00754f88
        RET
    }
}

// NR2003.exe 0x005e3e10. See docs/graphics.md.
__declspec(naked) const char* __fastcall plain_vertices_name_005e3e10(void*) {
    __asm {
        MOV EAX,offset plain_vertices_name_text_00754fa0
        RET
    }
}

// NR2003.exe 0x005e3d70. See docs/graphics.md.
__declspec(naked) void* __fastcall copy_vertex_list_coordinates_005e3d70(void*, void*, void*) {
    __asm {
        XOR EAX,EAX
        RET 04h
    }
}

// NR2003.exe 0x005e3d80. See docs/graphics.md.
__declspec(naked) void __fastcall vertex_list_coordinates_005e3d80(void*, void*, std::uint32_t, float*) {
    __asm {
        RET 08h
    }
}

// NR2003.exe 0x005e3d90. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall vertex_list_count_005e3d90(void*) {
    __asm {
        XOR EAX,EAX
        RET
    }
}

// NR2003.exe 0x005dad30. See docs/graphics.md.
__declspec(naked) void __fastcall plain_vertices_coordinates_005dad30(void*, void*, std::uint32_t, float*) {
    __asm {
        MOV EAX,dword ptr [ESP + 04h]
        MOV EDX,dword ptr [ECX + 074h]
        PUSH ESI
        FLD double ptr [EDX + EAX*08h]
        MOV EDX,dword ptr [ESP + 0ch]
        FSTP float ptr [EDX]
        MOV ESI,dword ptr [ECX + 078h]
        FLD double ptr [ESI + EAX*08h]
        FSTP float ptr [EDX + 04h]
        MOV ECX,dword ptr [ECX + 07ch]
        POP ESI
        FLD double ptr [ECX + EAX*08h]
        FSTP float ptr [EDX + 08h]
        RET 08h
    }
}

// NR2003.exe 0x005dad20. See docs/graphics.md.
__declspec(naked) std::uint32_t __fastcall plain_vertices_count_005dad20(void*) {
    __asm {
        MOV EAX,dword ptr [ECX + 070h]
        RET
    }
}

// NR2003.exe 0x005f6a70. See docs/graphics.md.
__declspec(naked) void __cdecl normalize_vertex_normal_005f6a70(float*) {
    __asm {
        MOV ECX,dword ptr [ESP + 04h]
        FLD float ptr [ECX + 08h]
        FLD float ptr [ECX + 04h]
        FLD float ptr [ECX]
        FLD st(0)
        FMUL st(0), st(1)
        FLD st(2)
        FMUL st(0), st(3)
        FADDP st(1), st(0)
        FLD st(3)
        FMUL st(0), st(4)
        FADDP st(1), st(0)
        FSQRT
        FSTP st(3)
        FSTP st(0)
        FSTP st(0)
        FLD st(0)
        FABS
        FLD float ptr [vertex_normal_epsilon_bits_006f8b88]
        FCOMPP
        FNSTSW AX
        AND EAX,04100h
        JNZ loc_005f6aba
        XOR EAX,EAX
        MOV dword ptr [ECX],03f800000h
        FSTP st(0)
        MOV dword ptr [ECX + 04h],EAX
        MOV dword ptr [ECX + 08h],EAX
        RET
    loc_005f6aba:
        FDIVR float ptr [vertex_normal_one_bits_006e97d8]
        FLD st(0)
        FMUL float ptr [ECX]
        FSTP float ptr [ECX]
        FLD st(0)
        FMUL float ptr [ECX + 04h]
        FSTP float ptr [ECX + 04h]
        FMUL float ptr [ECX + 08h]
        FSTP float ptr [ECX + 08h]
        RET
    }
}

}
