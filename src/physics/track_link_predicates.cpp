#include "track_links.h"

namespace nr::physics {

// NR2003.exe 0x0051236A, complete original body.
__declspec(naked) std::uint8_t __cdecl track_bounds_overlap_0051236a(const void*, const void*) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0xc]
        XOR EAX,EAX
        PUSH EDI
        MOV ECX,dword ptr [ESI]
        TEST ECX,ECX
        JLE link_005123b1
        LEA EDI,[ESI + 0x4]
    link_0051237c:
        LEA EBX,[EAX + 0x1]
        MOV EAX,EBX
        CDQ
        IDIV ECX
        MOV EAX,dword ptr [ESP + 0x14]
        PUSH EAX
        MOV EAX,dword ptr [EDI + 0x20]
        MOV ECX,dword ptr [ESI + EDX*0x4 + 0x24]
        MOV EDX,dword ptr [ESI + EDX*0x4 + 0x4]
        PUSH ECX
        MOV ECX,dword ptr [EDI]
        PUSH EDX
        PUSH EAX
        PUSH ECX
        CALL track_line_bounds_overlap_005123ca
        ADD ESP,0x14
        TEST AL,AL
        JNZ link_005123b7
        MOV ECX,dword ptr [ESI]
        MOV EAX,EBX
        ADD EDI,0x4
        CMP EAX,ECX
        JL link_0051237c
    link_005123b1:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        RET
    link_005123b7:
        POP EDI
        POP ESI
        MOV AL,0x1
        POP EBX
        RET
    }
}

// NR2003.exe 0x005123CA, complete original body.
__declspec(naked) std::uint8_t __cdecl track_line_bounds_overlap_005123ca(float, float, float, float, const void*) {
    __asm {
        SUB ESP,0x10
        FLD dword ptr [ESP + 0x1c]
        FSUB dword ptr [ESP + 0x14]
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x34]
        MOV AL,0x1
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x30]
        FSUB dword ptr [ESP + 0x28]
        MOV ECX,dword ptr [EDI]
        MOV byte ptr [ESP + 0x12],AL
        MOV byte ptr [ESP + 0x13],AL
        XOR EAX,EAX
        TEST ECX,ECX
        FSTP dword ptr [ESP + 0x18]
        JLE link_005124dd
        LEA ESI,[EDI + 0x24]
    link_00512406:
        LEA EBP,[EAX + 0x1]
        MOV EAX,EBP
        CDQ
        IDIV ECX
        FLD dword ptr [EDI + EDX*0x4 + 0x4]
        FSUB dword ptr [ESI + -0x20]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [EDI + EDX*0x4 + 0x24]
        FSUB dword ptr [ESI]
        MOV ECX,dword ptr [ESP + 0x14]
        MOV EDX,dword ptr [ESI]
        FSTP dword ptr [ESP + 0x34]
        MOV EAX,dword ptr [ESP + 0x34]
        PUSH EAX
        MOV EAX,dword ptr [ESI + -0x20]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x20]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x28]
        PUSH EAX
        MOV EAX,dword ptr [ESP + 0x38]
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x38]
        PUSH EDX
        PUSH EAX
        PUSH ECX
        CALL track_segments_intersect_005124ea
        ADD ESP,0x20
        TEST AL,AL
        JNZ link_005124dd
        MOV BL,byte ptr [ESP + 0x12]
        TEST BL,BL
        JZ link_0051248a
        FLD dword ptr [ESP + 0x24]
        FSUB dword ptr [ESI + -0x20]
        FMUL dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x28]
        FSUB dword ptr [ESI]
        FMUL dword ptr [ESP + 0x14]
        FSUBP ST(1),ST(0)
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x41
        JNP link_0051248a
        XOR BL,BL
        MOV byte ptr [ESP + 0x12],BL
    link_0051248a:
        MOV DL,byte ptr [ESP + 0x13]
        TEST DL,DL
        JZ link_005124bc
        FLD dword ptr [ESP + 0x2c]
        FSUB dword ptr [ESI + -0x20]
        FMUL dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x30]
        FSUB dword ptr [ESI]
        FMUL dword ptr [ESP + 0x14]
        FSUBP ST(1),ST(0)
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x41
        JNP link_005124bc
        XOR DL,DL
        MOV byte ptr [ESP + 0x13],DL
    link_005124bc:
        MOV ECX,dword ptr [EDI]
        MOV EAX,EBP
        ADD ESI,0x4
        CMP EAX,ECX
        JL link_00512406
        TEST BL,BL
        JNZ link_005124dd
        TEST DL,DL
        JNZ link_005124dd
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        ADD ESP,0x10
        RET
    link_005124dd:
        POP EDI
        POP ESI
        POP EBP
        MOV AL,0x1
        POP EBX
        ADD ESP,0x10
        RET
    }
}

// NR2003.exe 0x005124EA, complete original body.
__declspec(naked) std::uint8_t __cdecl track_segments_intersect_005124ea(float, float, float, float, float, float, float, float) {
    __asm {
        PUSH ECX
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESP + 0x20]
        FSUBP ST(1),ST(0)
        // Keep the original zero-displacement encoding: FST dword ptr [ESP].
        _emit 0xd9
        _emit 0x54
        _emit 0x24
        _emit 0x00
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x44
        JNP link_005125ab
        FLD dword ptr [ESP + 0x8]
        FSUB dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0xc]
        FSUB dword ptr [ESP + 0x1c]
        FLD dword ptr [track_one_006e97d8]
        // Keep the original zero-displacement encoding: FDIV dword ptr [ESP].
        _emit 0xd8
        _emit 0x74
        _emit 0x24
        _emit 0x00
        FLD ST(1)
        FMUL dword ptr [ESP + 0x20]
        FLD ST(3)
        FMUL dword ptr [ESP + 0x24]
        FSUBP ST(1),ST(0)
        FMUL ST(0),ST(1)
        FSTP dword ptr [ESP + 0x20]
        FXCH ST(1)
        FMUL dword ptr [ESP + 0x10]
        FXCH ST(2)
        FMUL dword ptr [ESP + 0x14]
        FSUBP ST(2),ST(0)
        FXCH ST(1)
        FMUL ST(0),ST(1)
        FSTP dword ptr [ESP + 0x24]
        FSTP ST(0)
        FLD dword ptr [ESP + 0x20]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        AND EAX,0x100
        JNZ link_005125a7
        FLD dword ptr [ESP + 0x20]
        FCOMP dword ptr [track_one_006e97d8]
        FNSTSW AX
        TEST AH,0x41
        JP link_005125a7
        FLD dword ptr [ESP + 0x24]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        AND EAX,0x100
        JNZ link_005125a7
        FLD dword ptr [ESP + 0x24]
        FCOMP dword ptr [track_one_006e97d8]
        FNSTSW AX
        TEST AH,0x41
        JP link_005125a7
        MOV EAX,0x1
        POP ECX
        RET
    link_005125a7:
        XOR EAX,EAX
        POP ECX
        RET
    link_005125ab:
        XOR AL,AL
        POP ECX
        RET
    }
}

// NR2003.exe 0x00512D7A, complete original body.
__declspec(naked) std::uint8_t __cdecl track_line_intersection_00512d7a(float, float, float, float, float, float, float, float, float*, float*) {
    __asm {
        FLD dword ptr [ESP + 0xc]
        FMUL dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [ESP + 0x1c]
        FSUBP ST(1),ST(0)
        FCOM dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x44
        JNP link_00512dd6
        FLD dword ptr [ESP + 0x8]
        FSUB dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [ESP + 0x24]
        MOV ECX,dword ptr [ESP + 0x28]
        FMUL dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x4]
        FSUB dword ptr [ESP + 0x14]
        FMUL dword ptr [ESP + 0x20]
        FSUBP ST(1),ST(0)
        FDIVRP ST(1),ST(0)
        FLD dword ptr [ESP + 0xc]
        FMUL ST(0),ST(1)
        FADD dword ptr [ESP + 0x4]
        FSTP dword ptr [EAX]
        MOV AL,0x1
        FMUL dword ptr [ESP + 0x10]
        FADD dword ptr [ESP + 0x8]
        FSTP dword ptr [ECX]
        RET
    link_00512dd6:
        FSTP ST(0)
        XOR AL,AL
        RET
    }
}

}

