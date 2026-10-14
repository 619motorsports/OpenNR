#include "track_surface_population.h"
#include "track_fields.h"

namespace nr::physics {
using nr2003::core::seed_random_005f5650;
using nr2003::core::random_integer_005f5670;
using nr2003::core::random_normal_005f56e0;

// NR2003.exe 0x005101C0, complete original body.
__declspec(naked) void __cdecl subdivide_surface_samples_005101c0(void*, float, float, float, float, float, float) {
    __asm {
        PUSH ECX
        FLD dword ptr [ESP + 0x20]
        FCOMP dword ptr [track_constant_006f45d8]
        FNSTSW AX
        TEST AH,0x5
        JP L00510226
        FLD dword ptr [ESP + 0x1c]
        FCOMP dword ptr [surface_next_sample_00ba72ec]
        FNSTSW AX
        AND EAX,0x4100
        JNZ L005102d8
        MOV ECX,dword ptr [ESP + 0x8]
    L005101ed:
        FLD dword ptr [ESP + 0xc]
        MOV EAX,[surface_sample_index_00bb3f5c]
        FSTP dword ptr [ECX + EAX*0x8]
        FLD dword ptr [surface_next_sample_00ba72ec]
        FADD dword ptr [track_constant_006f45d8]
        INC dword ptr [surface_sample_index_00bb3f5c]
        FSTP dword ptr [surface_next_sample_00ba72ec]
        FLD dword ptr [ESP + 0x1c]
        FCOMP dword ptr [surface_next_sample_00ba72ec]
        FNSTSW AX
        AND EAX,0x4100
        JZ L005101ed
        POP ECX
        RET
    L00510226:
        MOV ECX,dword ptr [ESP + 0x20]
        MOV EDX,dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [ESP + 0x10]
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x1c]
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x18]
        PUSH ECX
        PUSH EDX
        PUSH ESI
        PUSH EAX
        LEA ECX,[ESP + 0x30]
        PUSH EDI
        LEA EDX,[ESP + 0x20]
        PUSH ECX
        PUSH EDX
        CALL midpoint_surface_sample_005102e0
        FLD dword ptr [ESP + 0x48]
        FMUL dword ptr [track_half_006ea44c]
        MOV EAX,dword ptr [ESP + 0x44]
        ADD ESP,0x1c
        FSTP dword ptr [ESP + 0x2c]
        MOV EBX,dword ptr [ESP + 0x2c]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [track_half_006ea44c]
        PUSH EBX
        PUSH EAX
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x18]
        FSTP dword ptr [ESP]
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [track_half_006ea44c]
        PUSH ECX
        PUSH ECX
        FSTP dword ptr [ESP]
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x2c]
        PUSH EDI
        CALL subdivide_surface_samples_005101c0
        FLD dword ptr [ESP + 0x48]
        FADD dword ptr [ESP + 0x44]
        ADD ESP,0x1c
        MOV EDX,dword ptr [ESP + 0xc]
        PUSH EBX
        SUB ESP,0x8
        FSTP dword ptr [ESP + 0x4]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [track_half_006ea44c]
        FSTP dword ptr [ESP]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [track_half_006ea44c]
        PUSH ESI
        PUSH ECX
        FSTP dword ptr [ESP]
        PUSH EDX
        PUSH EDI
        CALL subdivide_surface_samples_005101c0
        ADD ESP,0x1c
        POP EDI
        POP ESI
        POP EBX
    L005102d8:
        POP ECX
        RET
    }
}

}
