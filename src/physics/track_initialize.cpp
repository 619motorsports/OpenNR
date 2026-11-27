#include "track_initialization.h"
#include "core/task_clock_math.h"

namespace nr::physics {
using nr2003::menus::mem_allocate_005cfce4;
using nr2003::core::ftol_006c5018;

// NR2003.exe 0x00510B70, complete original body.
__declspec(naked) std::uint32_t __cdecl initialize_track_segments_00510b70(const void*) {
    __asm {
        SUB ESP,0x98
        PUSH EBP
        MOV EBP,dword ptr [ESP + 0xa0]
        MOV ECX,dword ptr [EBP + 0x10]
        MOV EAX,ECX
        SHL EAX,0x4
        ADD EAX,ECX
        LEA EAX,[EAX + EAX*0x4]
        LEA ECX,[ECX + EAX*0x4]
        SHL ECX,0x4
        PUSH ECX
        PUSH offset track_segments_00bcf734
        CALL mem_allocate_005cfce4
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L00510ef2
        PUSH EBX
        PUSH ESI
        PUSH EDI
        PUSH 0x3
        LEA EDX,[ESP + 0x40]
        PUSH 0x1
        PUSH EDX
        CALL save_track_fpu_0056772e
        XOR EBX,EBX
        ADD ESP,0xc
        MOV dword ptr [track_length_value_00bad918],EBX
        MOV EAX,dword ptr [EBP + 0x10]
        XOR EDI,EDI
        CMP EAX,EBX
        MOV dword ptr [ESP + 0x28],EBX
        MOV dword ptr [ESP + 0x18],0x501502f9
        MOV dword ptr [ESP + 0x1c],0xd01502f9
        MOV dword ptr [ESP + 0x24],0x501502f9
        MOV dword ptr [ESP + 0x20],0xd01502f9
        MOV [track_segment_count_00bad920],EAX
        JLE L00510e2d
    L00510bf9:
        MOV EAX,[track_segments_00bcf734]
        MOV EDX,dword ptr [EBP + 0xc]
        MOV ECX,dword ptr [track_length_value_00bad918]
        PUSH EDI
        LEA ESI,[EBX + EAX*0x1]
        MOV EAX,dword ptr [EDX + EDI*0x4]
        PUSH ECX
        PUSH EAX
        CALL initialize_track_segment_00510f00
        MOV ECX,dword ptr [ESP + 0x34]
        ADD ESP,0xc
        FSTP dword ptr [track_length_value_00bad918]
        MOV EAX,dword ptr [ESI]
        INC ECX
        MOV dword ptr [ESP + 0x28],ECX
        MOV ECX,dword ptr [ESI + 0xb0]
        CMP EAX,0x1
        MOV dword ptr [ESP + 0x14],ECX
        JNZ L00510c6a
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x40]
        FADDP st(1), st(0)
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x44]
        FADDP st(1), st(0)
        JMP L00510ca9
    L00510c6a:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [ESP + 0x10]
        FSINCOS
        FSTP dword ptr [ESP + 0x38]
        FSTP dword ptr [ESP + 0x2c]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x14]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [ESP + 0x14]
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESP + 0x38]
        FMUL dword ptr [ESP + 0x14]
        FSUBR dword ptr [ESI + 0x34]
    L00510ca9:
        FSTP dword ptr [ESP + 0x10]
        FCOM dword ptr [ESP + 0x1c]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00510cbe
        FST dword ptr [ESP + 0x1c]
    L00510cbe:
        FCOM dword ptr [ESP + 0x18]
        FNSTSW AX
        TEST AH,0x5
        JP L00510ccf
        FSTP dword ptr [ESP + 0x18]
        JMP L00510cd1
    L00510ccf:
        FSTP st(0)
    L00510cd1:
        FLD dword ptr [ESP + 0x10]
        FCOMP dword ptr [ESP + 0x20]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00510cea
        MOV EDX,dword ptr [ESP + 0x10]
        MOV dword ptr [ESP + 0x20],EDX
    L00510cea:
        FLD dword ptr [ESP + 0x10]
        FCOMP dword ptr [ESP + 0x24]
        FNSTSW AX
        TEST AH,0x5
        JP L00510d01
        MOV EAX,dword ptr [ESP + 0x10]
        MOV dword ptr [ESP + 0x24],EAX
    L00510d01:
        MOV EAX,dword ptr [ESI + 0x54]
        LEA ECX,[EAX + EAX*0x8]
        MOV EAX,dword ptr [ESI]
        CMP EAX,0x1
        FLD dword ptr [ESI + ECX*0x8 + 0x68]
        FSTP dword ptr [ESP + 0x14]
        JNZ L00510d48
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x40]
        FADDP st(1), st(0)
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESI + 0x8]
        FMUL dword ptr [ESI + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FSUBR dword ptr [ESI + 0x34]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESI + 0x44]
        FADDP st(1), st(0)
        JMP L00510d87
    L00510d48:
        FLD dword ptr [ESI + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x4c]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [ESP + 0x10]
        FSINCOS
        FSTP dword ptr [ESP + 0x34]
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [ESI + 0x44]
        FSUB dword ptr [ESP + 0x14]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESP + 0x10]
        FADD dword ptr [ESI + 0x30]
        FLD dword ptr [ESP + 0x34]
        FMUL dword ptr [ESP + 0x10]
        FSUBR dword ptr [ESI + 0x34]
    L00510d87:
        FSTP dword ptr [ESP + 0x10]
        FCOM dword ptr [ESP + 0x1c]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00510d9c
        FST dword ptr [ESP + 0x1c]
    L00510d9c:
        FCOM dword ptr [ESP + 0x18]
        FNSTSW AX
        TEST AH,0x5
        JP L00510dad
        FSTP dword ptr [ESP + 0x18]
        JMP L00510daf
    L00510dad:
        FSTP st(0)
    L00510daf:
        FLD dword ptr [ESP + 0x10]
        FCOMP dword ptr [ESP + 0x20]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00510dc8
        MOV EDX,dword ptr [ESP + 0x10]
        MOV dword ptr [ESP + 0x20],EDX
    L00510dc8:
        FLD dword ptr [ESP + 0x10]
        FCOMP dword ptr [ESP + 0x24]
        FNSTSW AX
        TEST AH,0x5
        JP L00510ddf
        MOV EAX,dword ptr [ESP + 0x10]
        MOV dword ptr [ESP + 0x24],EAX
    L00510ddf:
        MOV EAX,[track_segment_count_00bad920]
        INC EDI
        ADD EBX,0x1550
        CMP EDI,EAX
        JL L00510bf9
        MOV EAX,dword ptr [ESP + 0x28]
        TEST EAX,EAX
        JLE L00510e2d
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x1c]
        FSUB dword ptr [ESP + 0x18]
        FMULP st(1), st(0)
        FMUL dword ptr [track_length_value_00bad918]
        FSQRT
        FMUL qword ptr [track_constant_006f4628]
        FIDIV dword ptr [ESP + 0x28]
        FADD dword ptr [track_constant_006ed00c]
        FSTP dword ptr [track_float_00bcf6f8]
        JMP L00510e37
    L00510e2d:
        MOV dword ptr [track_float_00bcf6f8],0x42c80000
    L00510e37:
        FLD dword ptr [track_length_value_00bad918]
        FMUL dword ptr [track_half_006ea44c]
        FST dword ptr [track_float_00bad934]
        FCHS
        FSTP dword ptr [track_float_00ba7218]
        FLD dword ptr [track_length_value_00bad918]
        FADD dword ptr [track_constant_006ea478]
        FDIVR dword ptr [track_constant_006f4620]
        FST dword ptr [track_float_00bad910]
        FCOMP dword ptr [track_constant_006f461c]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L00510e82
        MOV dword ptr [track_float_00bad910],0x44800000
    L00510e82:
        FLD dword ptr [track_one_006e97d8]
        FDIV dword ptr [track_float_00bad910]
        FSTP dword ptr [track_float_00bcf6f0]
        CALL track_length_00516e1a
        FMUL dword ptr [track_float_00bad910]
        CALL ftol_006c5018
        MOV [track_word_00b9cbb4],EAX
        XOR ESI,ESI
        SAR EAX,0x1
        MOV [track_word_00b9cf58],EAX
        NEG EAX
        MOV [track_word_00bb3f54],EAX
        MOV EAX,[track_segment_count_00bad920]
        TEST EAX,EAX
        JLE L00510ed5
    L00510ec2:
        PUSH ESI
        CALL build_track_links_0051208a
        MOV EAX,[track_segment_count_00bad920]
        ADD ESP,0x4
        INC ESI
        CMP ESI,EAX
        JL L00510ec2
    L00510ed5:
        LEA ECX,[ESP + 0x3c]
        PUSH ECX
        CALL restore_track_fpu_0056775d
        ADD ESP,0x4
        MOV EAX,0x1
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        ADD ESP,0x98
        RET
    L00510ef2:
        XOR EAX,EAX
        POP EBP
        ADD ESP,0x98
        RET
    }
}

}

#if !defined(NR2003_SERVER_TRACK_INITIALIZE)
// Main getter for the spacing initialized at 00510B70.
// Evidence: ev_6e2cf8dfd397c5efc3736adc39498d4462463fc92ece05c8a762a3d4432731cc;
// ev_ace8cf8236884b502894be8c411ed53c62ffdd20a5fbca0e9a893e6a2d623b5.
long double __cdecl track_sample_spacing_005170aa() {
    return track_float_00bcf6f8;
#endif

}
