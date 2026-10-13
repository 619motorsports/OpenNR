#include "track_coordinates.h"

namespace nr::physics {
namespace {

// Original internal case entry 0x00513EC7, not a separate counted body.
__declspec(naked) void __cdecl surface_curve_block_00513ec7() {
    __asm {
        PUSH EBX
        PUSH EBP
        FLD dword ptr [track_zero_006ea454]
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x10]
        PUSH EDI
        MOV EAX,dword ptr [ESI + 0x1540]
        TEST EAX,EAX
        JLE L00513ff8
        FSTP st(0)
        FLD dword ptr [track_surface_resolution_00bba5a0]
        FMUL dword ptr [ESP + 0x1c]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x1c]
        FISTP dword ptr [ESP + 0x18]
        MOV EBX,dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [ESI + 0x1538]
        SUB EBX,EAX
        JNS L00513f0b
        XOR EBX,EBX
    L00513f0b:
        MOV EAX,dword ptr [ESI + 0x153c]
        CMP EBX,EAX
        JL L00513f18
        LEA EBX,[EAX + -0x1]
    L00513f18:
        FLD dword ptr [ESP + 0x24]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP L00513f33
        MOV dword ptr [ESP + 0x24],0x0
        JMP L00513f4e
    L00513f33:
        FLD dword ptr [ESP + 0x24]
        FCOMP dword ptr [track_one_006e97d8]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00513f4e
        MOV dword ptr [ESP + 0x24],0x3f800000
    L00513f4e:
        MOV EAX,dword ptr [ESI + 0x1540]
        MOV byte ptr [ESP + 0x1c],0x0
        CMP EAX,0x1
        JNZ L00513f6f
        MOV EDX,dword ptr [ESI + 0x1544]
        MOV EAX,dword ptr [EDX + 0x10]
        FLD dword ptr [EAX + EBX*0x8]
        JMP L00513ff8
    L00513f6f:
        MOV EBP,dword ptr [ESI + 0x1544]
        LEA EDI,[EAX + -0x1]
        MOV ECX,EDI
        TEST ECX,ECX
        LEA EDX,[ECX + ECX*0x4]
        LEA EDX,[EBP + EDX*0x4]
        JL L00513fc3
    L00513f85:
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [EDX + 0x8]
        FADD dword ptr [EDX]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x20]
        FCOMP dword ptr [ESP + 0x18]
        FNSTSW AX
        AND EAX,0x4100
        JZ L00513fb5
        DEC ECX
        SUB EDX,0x14
        TEST ECX,ECX
        JGE L00513f85
        MOV EDX,EBP
        MOV EAX,dword ptr [EDX + 0x10]
        FLD dword ptr [EAX + EBX*0x8]
        JMP L00513ff8
    L00513fb5:
        CMP ECX,EDI
        MOV AL,0x1
        JZ L00513fbf
        MOV AL,byte ptr [ESP + 0x1c]
    L00513fbf:
        TEST ECX,ECX
        JGE L00513fcd
    L00513fc3:
        MOV EDX,EBP
        MOV EAX,dword ptr [EDX + 0x10]
        FLD dword ptr [EAX + EBX*0x8]
        JMP L00513ff8
    L00513fcd:
        TEST AL,AL
        JZ L00513fd9
        MOV EAX,dword ptr [EDX + 0x10]
        FLD dword ptr [EAX + EBX*0x8]
        JMP L00513ff8
    L00513fd9:
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [EDX + 0xc]
        MOV ECX,dword ptr [EDX + 0x10]
        FADD dword ptr [EDX + 0x4]
        LEA EAX,[ECX + EBX*0x8]
        FDIVP st(1), st(0)
        FMUL dword ptr [EAX + 0x4]
        FADD dword ptr [EAX]
    L00513ff8:
        MOV EAX,dword ptr [ESI + 0x1548]
        TEST EAX,EAX
        JLE L005140b6
        XOR BL,BL
        CMP EAX,0x1
        JNZ L0051401f
        MOV ECX,dword ptr [ESI + 0x154c]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ECX + 0x18]
        JMP L005140b1
    L0051401f:
        MOV ESI,dword ptr [ESI + 0x154c]
        LEA EDI,[EAX + -0x1]
        MOV EDX,EDI
        MOV ECX,EDX
        SHL ECX,0x5
        ADD ECX,ESI
        TEST EDX,EDX
        JL L00514070
    L00514035:
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ECX + 0x8]
        FADD dword ptr [ECX]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x20]
        FCOMP dword ptr [ESP + 0x1c]
        FNSTSW AX
        AND EAX,0x4100
        JZ L00514066
        DEC EDX
        SUB ECX,0x20
        TEST EDX,EDX
        JGE L00514035
        FLD dword ptr [ESP + 0x24]
        MOV ECX,ESI
        FMUL dword ptr [ECX + 0x18]
        JMP L005140b1
    L00514066:
        CMP EDX,EDI
        JNZ L0051406c
        MOV BL,0x1
    L0051406c:
        TEST EDX,EDX
        JGE L0051407b
    L00514070:
        FLD dword ptr [ESP + 0x24]
        MOV ECX,ESI
        FMUL dword ptr [ECX + 0x18]
        JMP L005140b1
    L0051407b:
        TEST BL,BL
        JZ L00514088
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ECX + 0x18]
        JMP L005140b1
    L00514088:
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ECX + 0xc]
        FADD dword ptr [ECX + 0x4]
        FDIVP st(1), st(0)
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ECX + 0x1c]
        FADD dword ptr [ECX + 0x14]
        FMULP st(1), st(0)
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ECX + 0x18]
        FADDP st(1), st(0)
    L005140b1:
        FADD dword ptr [ECX + 0x10]
        FMULP st(1), st(0)
    L005140b6:
        FLD dword ptr [track_surface_scale_0074c36c]
        MOV EAX,dword ptr [ESP + 0x28]
        POP EDI
        FMUL st(0), st(1)
        POP ESI
        POP EBP
        POP EBX
        FADD dword ptr [EAX]
        FSTP dword ptr [EAX]
        FSTP st(0)
        RET
    }
}

// Original internal case entry 0x005140CD, not a separate counted body.
__declspec(naked) void __cdecl surface_noise_block_005140cd() {
    __asm {
        FLD dword ptr [ESP + 0xc]
        FMUL dword ptr [track_five_006ea514]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x14]
        FISTP dword ptr [ESP + 0xc]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [track_five_006ea514]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x14]
        FISTP dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0xc]
        MOV EAX,dword ptr [ESP + 0x10]
        FLD dword ptr [track_surface_scale_0074c36c]
        AND EDX,0xf
        AND EAX,0xf
        SHL EDX,0x4
        ADD EDX,EAX
        MOV EAX,dword ptr [ESP + 0x18]
        FMUL dword ptr [EDX*0x4 + track_surface_noise_006f41d8]
        FADD dword ptr [EAX]
        FSTP dword ptr [EAX]
        RET
    }
}

void* const surface_targets_00514124[2] = {
    reinterpret_cast<void*>(&surface_curve_block_00513ec7),
    reinterpret_cast<void*>(&surface_noise_block_005140cd)
};
const std::uint8_t surface_selectors_0051412c[8] = {0, 0, 0, 0, 1, 1, 1, 1};

}

// NR2003.exe 0x00513EAA through 0x00514121, including both original case blocks.
__declspec(naked) void __cdecl adjust_track_surface_00513eaa(
    void*, std::uint32_t, float, float, float, float*, float*) {
    __asm {
        MOV EAX, dword ptr [ESP + 0x8]
        DEC EAX
        CMP EAX, 0x7
        JA surface_default
        XOR ECX, ECX
        MOV CL, byte ptr [EAX + surface_selectors_0051412c]
        JMP dword ptr [ECX * 0x4 + surface_targets_00514124]
    surface_default:
        RET
    }
}

}

