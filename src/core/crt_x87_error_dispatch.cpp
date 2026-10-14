#include "crt_x87_error.h"

namespace nr2003::core {

// NR2003.exe 0x006D7209, complete original body.
__declspec(naked) void __cdecl crt_x87_error_dispatch_006d7209(std::int32_t, void*, std::uint16_t*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0x58
        MOV EAX,dword ptr [EBP + 0x10]
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [EBP + 0xc]
        MOVZX ECX,word ptr [EAX]
        MOV EAX,dword ptr [ESI]
        PUSH EDI
        DEC EAX
        MOV dword ptr [EBP + 0x10],ECX
        JZ err_006d724e
        DEC EAX
        JZ err_006d724a
        DEC EAX
        JZ err_006d7246
        DEC EAX
        JZ err_006d7242
        DEC EAX
        JZ err_006d724e
        DEC EAX
        DEC EAX
        JZ err_006d723a
        DEC EAX
        JNZ err_006d72a4
        PUSH 0x10
        JMP err_006d7250
    err_006d723a:
        MOV dword ptr [ESI],0x1
        JMP err_006d72a4
    err_006d7242:
        PUSH 0x12
        JMP err_006d7250
    err_006d7246:
        PUSH 0x11
        JMP err_006d7250
    err_006d724a:
        PUSH 0x4
        JMP err_006d7250
    err_006d724e:
        PUSH 0x8
    err_006d7250:
        POP EBX
        LEA EDI,[ESI + 0x18]
        PUSH ECX
        PUSH EDI
        PUSH EBX
        CALL crt_x87_handle_masked_006cd272
        ADD ESP,0xc
        TEST EAX,EAX
        JNZ err_006d72a4
        MOV EAX,dword ptr [EBP + 0x8]
        CMP EAX,0x10
        JZ err_006d727b
        CMP EAX,0x16
        JZ err_006d727b
        CMP EAX,0x1d
        JZ err_006d727b
        AND dword ptr [EBP + -0x20],0xfffffffe
        JMP err_006d728d
    err_006d727b:
        MOV ECX,dword ptr [EBP + -0x20]
        FLD qword ptr [ESI + 0x10]
        AND ECX,0xffffffe3
        FSTP qword ptr [EBP + -0x30]
        OR ECX,0x3
        MOV dword ptr [EBP + -0x20],ECX
    err_006d728d:
        LEA ECX,[ESI + 0x8]
        PUSH EDI
        PUSH ECX
        PUSH EAX
        LEA EAX,[EBP + 0x10]
        PUSH EBX
        PUSH EAX
        LEA EAX,[EBP + -0x58]
        PUSH EAX
        CALL crt_x87_raise_record_006ccfbf
        ADD ESP,0x18
    err_006d72a4:
        PUSH 0xffff
        PUSH dword ptr [EBP + 0x10]
        CALL crt_x87_control_006cd762
        CMP dword ptr [ESI],0x8
        POP ECX
        POP ECX
        JZ err_006d72cc
        CMP dword ptr [crt_x87_matherr_selector_00760470],0x0
        JNZ err_006d72cc
        PUSH ESI
        CALL crt_x87_default_matherr_006d7206
        TEST EAX,EAX
        POP ECX
        JNZ err_006d72d4
    err_006d72cc:
        PUSH dword ptr [ESI]
        CALL crt_x87_set_errno_006cd511
        POP ECX
    err_006d72d4:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

// NR2003.exe 0x006D7206, complete original body.
__declspec(naked) std::int32_t __cdecl crt_x87_default_matherr_006d7206(void*) {
    __asm {
        XOR EAX,EAX
        RET
    }
}

}

