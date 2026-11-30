#include "crt_x87_error.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define CRT_X87_ERROR_DISPATCH crt_x87_error_dispatch_006d6d19
namespace nr2003::server {
#else
#define CRT_X87_ERROR_DISPATCH crt_x87_error_dispatch_006d7209
namespace nr2003::core {
#endif

// Main 006CFE37 / Server 006CF947. The binary adapter joins this frame at +9.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl crt_x87_error_frame_006cf947() {
#else
__declspec(naked) void __cdecl crt_x87_error_frame_006cfe37() {
#endif
    __asm {
        PUSH EBP
        MOV EBP,ESP
        ADD ESP,-0x20
        MOV dword ptr [EBP + -0x20],EAX
        FSTP qword ptr [EBP + -0x8]
        MOV dword ptr [EBP + -0x1c],ECX
        MOV EAX,dword ptr [EBP + 0x10]
        MOV ECX,dword ptr [EBP + 0x14]
        MOV dword ptr [EBP + -0x18],EAX
        MOV dword ptr [EBP + -0x14],ECX
        LEA EAX,[EBP + 0x8]
        LEA ECX,[EBP + -0x20]
        PUSH EAX
        PUSH ECX
        PUSH EDX
        CALL CRT_X87_ERROR_DISPATCH
        ADD ESP,0xc
        FLD qword ptr [EBP + -0x8]
        CMP word ptr [EBP + 0x8],0x27f
        JZ math_006cfe71
        FLDCW word ptr [EBP + 0x8]
    math_006cfe71:
        LEAVE
        RET
    }
}

}

#undef CRT_X87_ERROR_DISPATCH

