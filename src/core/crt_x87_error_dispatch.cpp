#include "crt_x87_error.h"

#if defined(NR2003_SERVER_FOREGROUND)
#define NR2003_X87_DISPATCH crt_x87_error_dispatch_006d6d19
#define NR2003_X87_HANDLE_MASKED crt_x87_handle_masked_006ccd82
#define NR2003_X87_RAISE_RECORD crt_x87_raise_record_006ccacf
#define NR2003_X87_CONTROL crt_x87_control_006cd272
#define NR2003_X87_MATHERR_SELECTOR crt_matherr_selector_0075f4e0
#define NR2003_X87_DEFAULT_MATHERR crt_x87_default_matherr_006d6d16
#define NR2003_X87_SET_ERRNO crt_x87_set_errno_006cd021
namespace nr2003::server {
#else
#define NR2003_X87_DISPATCH crt_x87_error_dispatch_006d7209
#define NR2003_X87_HANDLE_MASKED crt_x87_handle_masked_006cd272
#define NR2003_X87_RAISE_RECORD crt_x87_raise_record_006ccfbf
#define NR2003_X87_CONTROL crt_x87_control_006cd762
#define NR2003_X87_MATHERR_SELECTOR crt_x87_matherr_selector_00760470
#define NR2003_X87_DEFAULT_MATHERR crt_x87_default_matherr_006d7206
#define NR2003_X87_SET_ERRNO crt_x87_set_errno_006cd511
namespace nr2003::core {
#endif

// Main 006D7209 / Server 006D6D19: all 94 instructions pair, including every
// branch. Only the selector address differs in the bytes; each call binds its
// own image's helper. Local labels use the Main addresses.
__declspec(naked) void __cdecl NR2003_X87_DISPATCH(std::int32_t, void *,
                                                   std::uint16_t *) {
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
        CALL NR2003_X87_HANDLE_MASKED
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
        CALL NR2003_X87_RAISE_RECORD
        ADD ESP,0x18
    err_006d72a4:
        PUSH 0xffff
        PUSH dword ptr [EBP + 0x10]
        CALL NR2003_X87_CONTROL
        CMP dword ptr [ESI],0x8
        POP ECX
        POP ECX
        JZ err_006d72cc
        CMP dword ptr [NR2003_X87_MATHERR_SELECTOR],0x0
        JNZ err_006d72cc
        PUSH ESI
        CALL NR2003_X87_DEFAULT_MATHERR
        TEST EAX,EAX
        POP ECX
        JNZ err_006d72d4
    err_006d72cc:
        PUSH dword ptr [ESI]
        CALL NR2003_X87_SET_ERRNO
        POP ECX
    err_006d72d4:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 006D6D16–006D6D18.
std::int32_t __cdecl crt_x87_default_matherr_006d6d16(void *) { return 0; }
#else
// NR2003.exe 0x006D7206.
std::int32_t __cdecl crt_x87_default_matherr_006d7206(void *) { return 0; }
#endif
}
