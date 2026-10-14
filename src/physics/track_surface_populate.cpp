#include "track_surface_population.h"
#include "track_fields.h"

namespace nr::physics {
using nr2003::core::seed_random_005f5650;
using nr2003::core::random_integer_005f5670;
using nr2003::core::random_normal_005f56e0;

// NR2003.exe 0x005105C0, complete original body.
__declspec(naked) void __cdecl populate_track_surface_samples_005105c0(const void*) {
    __asm {
        SUB ESP,0x20
        PUSH EBX
        PUSH EBP
        PUSH ESI
        PUSH EDI
        PUSH 0x0
        CALL random_integer_005f5670
        MOV dword ptr [ESP + 0x30],EAX
        MOV EAX,[track_segment_count_00bad920]
        ADD ESP,0x4
        XOR EDX,EDX
        TEST EAX,EAX
        MOV dword ptr [ESP + 0x10],EDX
        JLE L005107cb
        XOR ESI,ESI
        MOV dword ptr [ESP + 0x20],ESI
    L005105ee:
        MOV EAX,[track_segments_00bcf734]
        XOR EBX,EBX
        ADD ESI,EAX
        MOV EAX,dword ptr [ESP + 0x34]
        MOV EBP,offset surface_default_record_006f45e0
        FILD dword ptr [ESI + 0x1538]
        MOV ECX,dword ptr [EAX + 0xc]
        FMUL dword ptr [track_constant_006f45d8]
        MOV EDI,dword ptr [ECX + EDX*0x4]
        MOV ECX,dword ptr [EAX + 0x49]
        CMP ECX,EBX
        MOV dword ptr [ESP + 0x18],EDI
        FSUBR dword ptr [ESI + 0x4]
        FSTP dword ptr [ESP + 0x1c]
        JLE L0051063b
        MOV ECX,dword ptr [EAX + 0x4d]
        FLD dword ptr [ECX + 0x20]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L0051063b
        MOV EBP,ECX
    L0051063b:
        MOV ECX,dword ptr [EDI + 0x5a]
        CMP ECX,EBX
        MOV dword ptr [ESI + 0x1540],ECX
        JLE L00510703
        XOR EBP,EBP
        CMP ECX,EBX
        JLE L00510752
        MOV EAX,EDX
        MOV dword ptr [ESP + 0x14],EBX
        SHL EAX,0x4
        MOV dword ptr [ESP + 0x24],EAX
    L00510663:
        MOV EDI,dword ptr [ESI + 0x153c]
        MOV EAX,dword ptr [ESI + 0x1544]
        IMUL EDI,EBP
        LEA ECX,[ECX + ECX*0x4]
        LEA EDX,[EBX + EAX*0x1 + 0x10]
        MOV dword ptr [ESP + 0x28],EDX
        PUSH 0x0
        LEA ECX,[EAX + ECX*0x4]
        LEA ECX,[ECX + EDI*0x8]
        MOV dword ptr [EDX],ECX
        MOV EDX,dword ptr [ESP + 0x1c]
        MOV EDI,dword ptr [EDX + 0x62]
        MOV EDX,dword ptr [ESP + 0x18]
        ADD EDI,EDX
        MOV EDX,dword ptr [ESP + 0x28]
        ADD EDX,EBP
        MOV ECX,dword ptr [EDI]
        PUSH EDX
        MOV dword ptr [EBX + EAX*0x1],ECX
        FLD dword ptr [EDI + 0x4]
        FSUB dword ptr [EDI]
        FSTP dword ptr [EBX + EAX*0x1 + 0x8]
        CALL seed_random_005f5650
        MOV EAX,dword ptr [ESI + 0x153c]
        MOV ECX,dword ptr [ESI + 0x8]
        MOV EDI,dword ptr [EDI + 0x8]
        MOV EDX,dword ptr [ESP + 0x24]
        PUSH EAX
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x44]
        LEA EAX,[EDI + EDI*0x2]
        SHL EAX,0x4
        MOV EDI,dword ptr [ECX + 0x4d]
        PUSH EDX
        MOV EDX,dword ptr [ESP + 0x3c]
        ADD EAX,EDI
        PUSH EAX
        MOV EAX,dword ptr [EDX]
        PUSH EAX
        CALL build_surface_sample_values_00510100
        MOV ECX,dword ptr [ESP + 0x30]
        ADD ESP,0x1c
        ADD ECX,0xc
        INC EBP
        MOV dword ptr [ESP + 0x14],ECX
        MOV ECX,dword ptr [ESI + 0x1540]
        ADD EBX,0x14
        CMP EBP,ECX
        JL L00510663
        MOV EDI,dword ptr [ESP + 0x18]
        JMP L0051074e
    L00510703:
        MOV EBX,dword ptr [ESI + 0x1544]
        PUSH 0x0
        SHL EDX,0x4
        LEA ECX,[EBX + 0x14]
        MOV dword ptr [ESI + 0x1540],0x1
        PUSH EDX
        MOV dword ptr [EBX + 0x10],ECX
        MOV dword ptr [EBX],0x0
        MOV dword ptr [EBX + 0x8],0x0
        CALL seed_random_005f5650
        MOV EDX,dword ptr [ESI + 0x153c]
        MOV EAX,dword ptr [ESI + 0x8]
        MOV ECX,dword ptr [ESP + 0x24]
        PUSH EDX
        MOV EDX,dword ptr [EBX + 0x10]
        PUSH EAX
        PUSH ECX
        PUSH EBP
        PUSH EDX
        CALL build_surface_sample_values_00510100
        ADD ESP,0x1c
    L0051074e:
        MOV EDX,dword ptr [ESP + 0x10]
    L00510752:
        MOV EAX,dword ptr [EDI + 0x5e]
        TEST EAX,EAX
        MOV dword ptr [ESI + 0x1548],EAX
        JLE L005107ab
        XOR EBP,EBP
        TEST EAX,EAX
        JLE L005107ab
        XOR EBX,EBX
        XOR EDX,EDX
        JMP L0051076f
    L0051076b:
        MOV EDI,dword ptr [ESP + 0x18]
    L0051076f:
        MOV EAX,dword ptr [EDI + 0x66]
        MOV ECX,dword ptr [ESI + 0x154c]
        MOV EDI,dword ptr [EAX + EBX*0x1]
        ADD EAX,EBX
        ADD ECX,EDX
        INC EBP
        ADD EDX,0x20
        ADD EBX,0x10
        MOV dword ptr [ECX],EDI
        FLD dword ptr [EAX + 0x4]
        FSUB dword ptr [EAX]
        FSTP dword ptr [ECX + 0x8]
        MOV EDI,dword ptr [EAX + 0x8]
        MOV dword ptr [ECX + 0x10],EDI
        FLD dword ptr [EAX + 0xc]
        FSUB dword ptr [EAX + 0x8]
        FSTP dword ptr [ECX + 0x18]
        CMP EBP,dword ptr [ESI + 0x1548]
        JL L0051076b
        MOV EDX,dword ptr [ESP + 0x10]
    L005107ab:
        MOV ESI,dword ptr [ESP + 0x20]
        MOV EAX,[track_segment_count_00bad920]
        INC EDX
        ADD ESI,0x1550
        CMP EDX,EAX
        MOV dword ptr [ESP + 0x10],EDX
        MOV dword ptr [ESP + 0x20],ESI
        JL L005105ee
    L005107cb:
        TEST EAX,EAX
        MOV dword ptr [ESP + 0x10],0x0
        JLE L005108d7
        XOR ESI,ESI
        MOV dword ptr [ESP + 0x20],ESI
    L005107e1:
        MOV EAX,[track_segments_00bcf734]
        MOV dword ptr [ESP + 0x34],0x0
        ADD ESI,EAX
        MOV ECX,dword ptr [ESI + 0x1540]
        DEC ECX
        TEST ECX,ECX
        JLE L0051085f
        XOR EDX,EDX
    L005107fd:
        MOV ECX,dword ptr [ESI + 0x1544]
        XOR EAX,EAX
        FLD dword ptr [EDX + ECX*0x1 + 0x14]
        FSUB dword ptr [EDX + ECX*0x1]
        FSTP dword ptr [EDX + ECX*0x1 + 0x4]
        FLD dword ptr [EDX + ECX*0x1 + 0x1c]
        FSUB dword ptr [EDX + ECX*0x1 + 0x8]
        FSTP dword ptr [EDX + ECX*0x1 + 0xc]
        MOV EDI,dword ptr [ESI + 0x153c]
        TEST EDI,EDI
        JLE L00510848
        LEA EDI,[EDX + ECX*0x1 + 0x24]
        LEA EBX,[EDX + ECX*0x1 + 0x10]
    L0051082e:
        MOV ECX,dword ptr [EBX]
        MOV EBP,dword ptr [EDI]
        FLD dword ptr [EBP + EAX*0x8]
        FSUB dword ptr [ECX + EAX*0x8]
        LEA ECX,[ECX + EAX*0x8]
        INC EAX
        FSTP dword ptr [ECX + 0x4]
        CMP EAX,dword ptr [ESI + 0x153c]
        JL L0051082e
    L00510848:
        MOV EAX,dword ptr [ESP + 0x34]
        MOV ECX,dword ptr [ESI + 0x1540]
        INC EAX
        ADD EDX,0x14
        DEC ECX
        MOV dword ptr [ESP + 0x34],EAX
        CMP EAX,ECX
        JL L005107fd
    L0051085f:
        MOV EAX,dword ptr [ESI + 0x1548]
        XOR EDX,EDX
        DEC EAX
        TEST EAX,EAX
        JLE L005108b2
        XOR EAX,EAX
    L0051086e:
        MOV ECX,dword ptr [ESI + 0x154c]
        INC EDX
        FLD dword ptr [EAX + ECX*0x1 + 0x20]
        FSUB dword ptr [EAX + ECX*0x1]
        ADD EAX,0x20
        FSTP dword ptr [EAX + ECX*0x1 - 0x1c]
        FLD dword ptr [EAX + ECX*0x1 + 0x8]
        FSUB dword ptr [EAX + ECX*0x1 - 0x18]
        FSTP dword ptr [EAX + ECX*0x1 - 0x14]
        FLD dword ptr [EAX + ECX*0x1 + 0x10]
        FSUB dword ptr [EAX + ECX*0x1 - 0x10]
        FSTP dword ptr [EAX + ECX*0x1 - 0xc]
        FLD dword ptr [EAX + ECX*0x1 + 0x18]
        FSUB dword ptr [EAX + ECX*0x1 - 0x8]
        FSTP dword ptr [EAX + ECX*0x1 - 0x4]
        MOV ECX,dword ptr [ESI + 0x1548]
        DEC ECX
        CMP EDX,ECX
        JL L0051086e
    L005108b2:
        MOV EAX,dword ptr [ESP + 0x10]
        MOV ESI,dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [track_segment_count_00bad920]
        INC EAX
        ADD ESI,0x1550
        CMP EAX,ECX
        MOV dword ptr [ESP + 0x10],EAX
        MOV dword ptr [ESP + 0x20],ESI
        JL L005107e1
    L005108d7:
        MOV EDX,dword ptr [ESP + 0x2c]
        PUSH 0x0
        PUSH EDX
        CALL seed_random_005f5650
        ADD ESP,0x8
        POP EDI
        POP ESI
        POP EBP
        POP EBX
        ADD ESP,0x20
        RET
    }
}

}
