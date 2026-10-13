#include "track_frame.h"
#include "core/task_clock_math.h"

namespace nr::physics {
using nr2003::core::ftol_006c5018;

// NR2003.exe 0x005F5960 through 0x005F59EB.
__declspec(naked) void __cdecl calculate_track_frame_005f5960(void*, float, float, float) {
    __asm {
        PUSH ECX
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0xc]
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0xc]
        PUSH EDI
        MOV EAX,dword ptr [ESI + 0x54]
        LEA EDI,[ESI + 0x18]
        PUSH EAX
        PUSH ECX
        LEA EAX,[ESP + 0x10]
        PUSH EDX
        LEA ECX,[ESP + 0x1c]
        PUSH EAX
        LEA EDX,[ESI + 0x38]
        PUSH ECX
        LEA EAX,[ESI + 0x34]
        PUSH EDX
        LEA ECX,[ESI + 0x2c]
        PUSH EAX
        LEA EDX,[ESI + 0x28]
        PUSH ECX
        LEA EAX,[ESI + 0x24]
        PUSH EDX
        LEA ECX,[ESI + 0x30]
        PUSH EAX
        LEA EDX,[ESI + 0x20]
        PUSH ECX
        LEA EAX,[ESI + 0x1c]
        PUSH EDX
        PUSH EAX
        PUSH EDI
        CALL calculate_track_coordinates_005150fa
        FLD dword ptr [ESP + 0x54]
        MOV dword ptr [ESI + 0x54],EAX
        MOV ECX,dword ptr [EDI]
        MOV dword ptr [ESI],ECX
        MOV EDX,dword ptr [EDI + 0x4]
        MOV EAX,dword ptr [ESP + 0x4c]
        MOV ECX,dword ptr [ESP + 0x50]
        MOV dword ptr [ESI + 0x4],EDX
        ADD ESP,0x38
        FADD dword ptr [EDI + 0x8]
        MOV dword ptr [ESI + 0x3c],EAX
        MOV dword ptr [ESI + 0x40],ECX
        FSTP dword ptr [ESI + 0x8]
        FLD dword ptr [ESP + 0x10]
        CALL ftol_006c5018
        FLD dword ptr [ESP + 0x8]
        MOV dword ptr [ESI + 0x4c],EAX
        CALL ftol_006c5018
        MOV dword ptr [ESI + 0x50],EAX
        POP EDI
        POP ESI
        POP ECX
        RET
    }
}

}

