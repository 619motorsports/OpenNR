#include "track_links.h"

namespace nr::physics {

// NR2003.exe 0x00512DEA, complete original body.
__declspec(naked) void __cdecl build_track_edge_planes_00512dea(void*, const void*, const void*) {
    __asm {
        SUB ESP,0x48
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x54]
        PUSH EDI
        FLD dword ptr [ESI + 0x58]
        FMUL dword ptr [track_zero_006ea454]
        FLD ST(0)
        FADD dword ptr [ESI + 0x5c]
        FXCH ST(1)
        FADD ST(0),ST(1)
        FSTP dword ptr [ESP + 0xc]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x60]
        FLD dword ptr [ESP + 0xc]
        FMUL dword ptr [track_zero_006ea454]
        FADD ST(0),ST(1)
        FXCH ST(1)
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x64]
        FSTP dword ptr [ESP + 0x3c]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESP + 0x3c]
        FLD dword ptr [ESP + 0x3c]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x68]
        FSTP dword ptr [ESP + 0x3c]
        FLD dword ptr [ESI + 0x6c]
        FMUL dword ptr [track_zero_006ea454]
        FLD ST(0)
        FADD dword ptr [ESI + 0x70]
        FXCH ST(1)
        FADD ST(0),ST(1)
        FSTP dword ptr [ESP + 0x10]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x74]
        FLD dword ptr [ESP + 0x10]
        FMUL dword ptr [track_zero_006ea454]
        FADD ST(0),ST(1)
        FXCH ST(1)
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x78]
        FSTP dword ptr [ESP + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESP + 0x40]
        FSTP dword ptr [ESP + 0x10]
        FLD dword ptr [ESP + 0x40]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x7c]
        FSTP dword ptr [ESP + 0x40]
        FLD dword ptr [ESI + 0x80]
        FMUL dword ptr [track_zero_006ea454]
        FLD ST(0)
        FADD dword ptr [ESI + 0x84]
        FXCH ST(1)
        FADD ST(0),ST(1)
        FSTP dword ptr [ESP + 0x14]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x88]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [track_zero_006ea454]
        FADD ST(0),ST(1)
        FXCH ST(1)
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x8c]
        FSTP dword ptr [ESP + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESP + 0x44]
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x44]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x90]
        FSTP dword ptr [ESP + 0x44]
        FLD dword ptr [ESI + 0xd0]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xd4]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xd8]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xdc]
        FMUL dword ptr [track_zero_006ea454]
        LEA EAX,[ESP + 0xc]
        PUSH EAX
        FADD dword ptr [ESI + 0xe0]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESI + 0xe4]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xe8]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xec]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xf0]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xf4]
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESI + 0x104]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x100]
        FSTP dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESP + 0x24]
        FSUBP ST(1),ST(0)
        FLD ST(1)
        FMUL dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [ESP + 0x18]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x20]
        FMUL ST(0),ST(4)
        FSUBP ST(1),ST(0)
        FSTP dword ptr [ESP + 0x18]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x10]
        FSTP dword ptr [ESP + 0x14]
        FSTP ST(0)
        CALL normalize_track_vector_005f6a70
        MOV EDI,dword ptr [ESP + 0x60]
        LEA ECX,[ESP + 0x10]
        FLD dword ptr [ESP + 0x10]
        FSUB dword ptr [EDI + 0x20]
        PUSH ECX
        FSTP dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x18]
        FSUB dword ptr [EDI + 0x24]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x1c]
        FSUB dword ptr [EDI + 0x28]
        FSTP dword ptr [ESP + 0x1c]
        CALL normalize_track_vector_005f6a70
        FLD dword ptr [ESP + 0x4c]
        FMUL dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x48]
        FMUL dword ptr [ESP + 0x18]
        MOV EDX,dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [ESP + 0x18]
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV dword ptr [ESI + 0x10],EDX
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x44]
        FMUL dword ptr [ESP + 0x14]
        MOV dword ptr [ESI + 0x14],EAX
        MOV dword ptr [ESI + 0x18],ECX
        FADDP ST(1),ST(0)
        FCHS
        FSTP dword ptr [ESI + 0x1c]
        FLD dword ptr [ESI + 0x94]
        FMUL dword ptr [track_zero_006ea454]
        FLD ST(0)
        FADD dword ptr [ESI + 0x98]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x14]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0x9c]
        FSTP ST(1)
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [track_zero_006ea454]
        FADD ST(0),ST(1)
        FXCH ST(1)
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xa0]
        FSTP dword ptr [ESP + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESP + 0x50]
        FLD dword ptr [ESP + 0x50]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xa4]
        FSTP dword ptr [ESP + 0x50]
        FLD dword ptr [ESI + 0xa8]
        FMUL dword ptr [track_zero_006ea454]
        FLD ST(0)
        FADD dword ptr [ESI + 0xac]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x18]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xb0]
        FSTP ST(1)
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [track_zero_006ea454]
        FADD ST(0),ST(1)
        FXCH ST(1)
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xb4]
        FSTP dword ptr [ESP + 0x54]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESP + 0x54]
        FSTP dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x54]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xb8]
        FSTP dword ptr [ESP + 0x54]
        FLD dword ptr [ESI + 0xbc]
        FMUL dword ptr [track_zero_006ea454]
        FLD ST(0)
        FADD dword ptr [ESI + 0xc0]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x1c]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xc4]
        FSTP ST(1)
        FLD dword ptr [ESP + 0x1c]
        FMUL dword ptr [track_zero_006ea454]
        FADD ST(0),ST(1)
        FXCH ST(1)
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xc8]
        FSTP dword ptr [ESP + 0x58]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESP + 0x58]
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x58]
        FMUL dword ptr [track_zero_006ea454]
        FADD dword ptr [ESI + 0xcc]
        FSTP dword ptr [ESP + 0x58]
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x1c]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x1c]
        FLD ST(2)
        FMUL dword ptr [ESP + 0x28]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x24]
        FMUL ST(0),ST(3)
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x18]
        FSUBP ST(1),ST(0)
        FSTP dword ptr [ESP + 0x1c]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x14]
        LEA EDX,[ESP + 0x14]
        FSTP dword ptr [ESP + 0x18]
        PUSH EDX
        FSTP ST(0)
        CALL normalize_track_vector_005f6a70
        FLD dword ptr [ESP + 0x18]
        FSUB dword ptr [EDI + 0x20]
        LEA EAX,[ESP + 0x18]
        PUSH EAX
        FSTP dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x20]
        FSUB dword ptr [EDI + 0x24]
        FSTP dword ptr [ESP + 0x20]
        FLD dword ptr [ESP + 0x24]
        FSUB dword ptr [EDI + 0x28]
        FSTP dword ptr [ESP + 0x24]
        CALL normalize_track_vector_005f6a70
        FLD dword ptr [ESP + 0x60]
        FMUL dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x5c]
        FMUL dword ptr [ESP + 0x20]
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV EDX,dword ptr [ESP + 0x20]
        MOV EAX,dword ptr [ESP + 0x24]
        MOV dword ptr [ESI + 0x20],ECX
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x58]
        FMUL dword ptr [ESP + 0x1c]
        MOV dword ptr [ESI + 0x24],EDX
        MOV dword ptr [ESI + 0x28],EAX
        FADDP ST(1),ST(0)
        FCHS
        FSTP dword ptr [ESI + 0x2c]
        FLD dword ptr [ESI + 0x5c]
        FADD dword ptr [ESI + 0x58]
        FLD ST(0)
        FADD dword ptr [ESI + 0x58]
        FXCH ST(1)
        FADD dword ptr [ESI + 0x60]
        FST dword ptr [ESP + 0x34]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x34]
        FADD dword ptr [ESI + 0x64]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x1c]
        FADD dword ptr [ESI + 0x68]
        FSTP dword ptr [ESP + 0x34]
        FSTP ST(0)
        FLD dword ptr [ESI + 0x70]
        FADD dword ptr [ESI + 0x6c]
        FLD ST(0)
        FADD dword ptr [ESI + 0x6c]
        FXCH ST(1)
        FADD dword ptr [ESI + 0x74]
        FST dword ptr [ESP + 0x38]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x38]
        FADD dword ptr [ESI + 0x78]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x20]
        FADD dword ptr [ESI + 0x7c]
        FSTP dword ptr [ESP + 0x38]
        FSTP ST(0)
        FLD dword ptr [ESI + 0x84]
        FADD dword ptr [ESI + 0x80]
        FLD ST(0)
        FADD dword ptr [ESI + 0x80]
        FXCH ST(1)
        FADD dword ptr [ESI + 0x88]
        FST dword ptr [ESP + 0x3c]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x3c]
        FADD dword ptr [ESI + 0x8c]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x24]
        FADD dword ptr [ESI + 0x90]
        FSTP dword ptr [ESP + 0x3c]
        LEA ECX,[ESP + 0x1c]
        FSTP ST(0)
        FLD dword ptr [ESI + 0xd4]
        FADD dword ptr [ESI + 0xd0]
        PUSH ECX
        FADD dword ptr [ESI + 0xd8]
        FADD dword ptr [ESI + 0xdc]
        FADD dword ptr [ESI + 0xe0]
        FSTP dword ptr [ESP + 0x2c]
        FLD dword ptr [ESI + 0xe8]
        FADD dword ptr [ESI + 0xe4]
        FADD dword ptr [ESI + 0xec]
        FADD dword ptr [ESI + 0xf0]
        FADD dword ptr [ESI + 0xf4]
        FSTP dword ptr [ESP + 0x30]
        FLD dword ptr [ESI + 0x104]
        FADD dword ptr [ESI + 0x100]
        FSTP dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x34]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x34]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [ESP + 0x28]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [ESP + 0x24]
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESP + 0x20]
        FSUBP ST(1),ST(0)
        FSTP dword ptr [ESP + 0x28]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x20]
        FSTP dword ptr [ESP + 0x24]
        CALL normalize_track_vector_005f6a70
        MOV EDX,dword ptr [ESP + 0x74]
        LEA EAX,[ESP + 0x20]
        LEA ECX,[ESP + 0x20]
        ADD ESP,0x14
        LEA EDI,[EDX + 0x20]
        MOV dword ptr [ESP + 0x5c],EAX
        MOV dword ptr [ESP + 0x58],EDI
        MOV dword ptr [ESP + 0x60],ECX
        MOV EAX,dword ptr [ESP + 0x60]
        MOV EBX,dword ptr [ESP + 0x5c]
        MOV ECX,dword ptr [ESP + 0x58]
        FLD dword ptr [EBX]
        FADD dword ptr [ECX]
        FLD dword ptr [EBX + 0x4]
        FADD dword ptr [ECX + 0x4]
        FLD dword ptr [EBX + 0x8]
        FADD dword ptr [ECX + 0x8]
        FXCH ST(2)
        FSTP dword ptr [EAX]
        FSTP dword ptr [EAX + 0x4]
        FSTP dword ptr [EAX + 0x8]
        LEA EDX,[ESP + 0xc]
        PUSH EDX
        CALL normalize_track_vector_005f6a70
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESP + 0x18]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [ESP + 0x10]
        MOV ECX,dword ptr [ESP + 0x14]
        MOV EDX,dword ptr [ESP + 0x18]
        MOV dword ptr [ESI + 0x30],EAX
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [ESP + 0x10]
        MOV dword ptr [ESI + 0x34],ECX
        MOV dword ptr [ESI + 0x38],EDX
        FADDP ST(1),ST(0)
        FCHS
        FSTP dword ptr [ESI + 0x3c]
        FLD dword ptr [ESI + 0x98]
        FADD dword ptr [ESI + 0x94]
        FLD ST(0)
        FADD dword ptr [ESI + 0x94]
        FXCH ST(1)
        FADD dword ptr [ESI + 0x9c]
        FST dword ptr [ESP + 0x34]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x34]
        FADD dword ptr [ESI + 0xa0]
        LEA EAX,[ESP + 0x10]
        PUSH EAX
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x14]
        FADD dword ptr [ESI + 0xa4]
        FSTP dword ptr [ESP + 0x38]
        FSTP ST(0)
        FLD dword ptr [ESI + 0xac]
        FADD dword ptr [ESI + 0xa8]
        FLD ST(0)
        FADD dword ptr [ESI + 0xa8]
        FXCH ST(1)
        FADD dword ptr [ESI + 0xb0]
        FST dword ptr [ESP + 0x3c]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x3c]
        FADD dword ptr [ESI + 0xb4]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x18]
        FADD dword ptr [ESI + 0xb8]
        FSTP dword ptr [ESP + 0x3c]
        FSTP ST(0)
        FLD dword ptr [ESI + 0xc0]
        FADD dword ptr [ESI + 0xbc]
        FLD ST(0)
        FADD dword ptr [ESI + 0xbc]
        FXCH ST(1)
        FADD dword ptr [ESI + 0xc4]
        FST dword ptr [ESP + 0x40]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x40]
        FADD dword ptr [ESI + 0xc8]
        FLD ST(0)
        FADD ST(0),ST(2)
        FSTP dword ptr [ESP + 0x1c]
        FADD dword ptr [ESI + 0xcc]
        FSTP dword ptr [ESP + 0x40]
        FSTP ST(0)
        FLD dword ptr [ESP + 0x18]
        FMUL dword ptr [ESP + 0x28]
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x1c]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x1c]
        FLD dword ptr [ESP + 0x14]
        FMUL dword ptr [ESP + 0x28]
        FSUBP ST(1),ST(0)
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x20]
        FMUL dword ptr [ESP + 0x18]
        FSUBP ST(1),ST(0)
        FSTP dword ptr [ESP + 0x1c]
        FXCH ST(1)
        FSTP dword ptr [ESP + 0x14]
        FSTP dword ptr [ESP + 0x18]
        CALL normalize_track_vector_005f6a70
        LEA ECX,[ESP + 0x14]
        LEA EDX,[ESP + 0x14]
        ADD ESP,0x8
        MOV dword ptr [ESP + 0x58],EDI
        MOV dword ptr [ESP + 0x5c],ECX
        MOV dword ptr [ESP + 0x60],EDX
        MOV EAX,dword ptr [ESP + 0x60]
        MOV EBX,dword ptr [ESP + 0x5c]
        MOV ECX,dword ptr [ESP + 0x58]
        FLD dword ptr [EBX]
        FADD dword ptr [ECX]
        FLD dword ptr [EBX + 0x4]
        FADD dword ptr [ECX + 0x4]
        FLD dword ptr [EBX + 0x8]
        FADD dword ptr [ECX + 0x8]
        FXCH ST(2)
        FSTP dword ptr [EAX]
        FSTP dword ptr [EAX + 0x4]
        FSTP dword ptr [EAX + 0x8]
        LEA EAX,[ESP + 0xc]
        PUSH EAX
        CALL normalize_track_vector_005f6a70
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0x14]
        MOV EAX,dword ptr [ESP + 0x18]
        ADD ESP,0x4
        FLD dword ptr [ESP + 0x38]
        MOV dword ptr [ESI + 0x40],ECX
        MOV dword ptr [ESI + 0x44],EDX
        MOV dword ptr [ESI + 0x48],EAX
        FMUL dword ptr [ESP + 0x14]
        FLD dword ptr [ESP + 0x34]
        FMUL dword ptr [ESP + 0x10]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESP + 0xc]
        FADDP ST(1),ST(0)
        FCHS
        FST dword ptr [ESI + 0x4c]
        FLD dword ptr [ESP + 0x2c]
        FMUL dword ptr [ESI + 0x18]
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [ESI + 0x14]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESI + 0x10]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x1c]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_005135d5
        FLD dword ptr [ESP + 0x38]
        FMUL dword ptr [ESI + 0x18]
        FLD dword ptr [ESP + 0x34]
        FMUL dword ptr [ESI + 0x14]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x10]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x1c]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_005135d5
        MOV EAX,0x1
        JMP link_005135d7
    link_005135d5:
        XOR EAX,EAX
    link_005135d7:
        FLD dword ptr [ESP + 0x2c]
        MOV byte ptr [ESI + 0xc],AL
        FMUL dword ptr [ESI + 0x28]
        FLD dword ptr [ESP + 0x28]
        FMUL dword ptr [ESI + 0x24]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x24]
        FMUL dword ptr [ESI + 0x20]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x2c]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_00513633
        FLD dword ptr [ESP + 0x38]
        FMUL dword ptr [ESI + 0x28]
        FLD dword ptr [ESP + 0x34]
        FMUL dword ptr [ESI + 0x24]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x30]
        FMUL dword ptr [ESI + 0x20]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x2c]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_00513633
        MOV EAX,0x1
        JMP link_00513635
    link_00513633:
        XOR EAX,EAX
    link_00513635:
        FLD dword ptr [ESP + 0x44]
        MOV byte ptr [ESI + 0xd],AL
        FMUL dword ptr [ESI + 0x38]
        FLD dword ptr [ESP + 0x40]
        FMUL dword ptr [ESI + 0x34]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x3c]
        FMUL dword ptr [ESI + 0x30]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x3c]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_00513691
        FLD dword ptr [ESP + 0x50]
        FMUL dword ptr [ESI + 0x38]
        FLD dword ptr [ESP + 0x4c]
        FMUL dword ptr [ESI + 0x34]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x48]
        FMUL dword ptr [ESI + 0x30]
        FADDP ST(1),ST(0)
        FADD dword ptr [ESI + 0x3c]
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_00513691
        MOV EAX,0x1
        JMP link_00513693
    link_00513691:
        XOR EAX,EAX
    link_00513693:
        FLD dword ptr [ESP + 0x44]
        MOV byte ptr [ESI + 0xe],AL
        FMUL dword ptr [ESI + 0x48]
        FLD dword ptr [ESP + 0x40]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x3c]
        FMUL dword ptr [ESI + 0x40]
        FADDP ST(1),ST(0)
        FADD ST(0),ST(1)
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        JP link_005136f7
        FLD dword ptr [ESP + 0x50]
        FMUL dword ptr [ESI + 0x48]
        FLD dword ptr [ESP + 0x4c]
        FMUL dword ptr [ESI + 0x44]
        FADDP ST(1),ST(0)
        FLD dword ptr [ESP + 0x48]
        FMUL dword ptr [ESI + 0x40]
        FADDP ST(1),ST(0)
        FADD ST(0),ST(1)
        FCOMP dword ptr [track_zero_006ea454]
        FNSTSW AX
        TEST AH,0x5
        FSTP ST(0)
        JP link_005136f9
        MOV EAX,0x1
        POP EDI
        MOV byte ptr [ESI + 0xf],AL
        POP ESI
        POP EBX
        ADD ESP,0x48
        RET
    link_005136f7:
        FSTP ST(0)
    link_005136f9:
        XOR EAX,EAX
        POP EDI
        MOV byte ptr [ESI + 0xf],AL
        POP ESI
        POP EBX
        ADD ESP,0x48
        RET
    }
}

}

