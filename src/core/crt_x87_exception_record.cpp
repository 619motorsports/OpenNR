#include "crt_x87_error.h"
#include <Windows.h>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif

// Main 006CCFBF / Server 006CCACF: same body, with image-specific call targets.
// Branch labels use the Main addresses.
#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl crt_x87_raise_record_006ccacf(void*, std::uint32_t*, std::uint32_t, std::uint32_t, const double*, double*) {
#else
__declspec(naked) void __cdecl crt_x87_raise_record_006ccfbf(void*, std::uint32_t*, std::uint32_t, std::uint32_t, const double*, double*) {
#endif
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV ECX,dword ptr [EBP + 0x8]
        XOR EAX,EAX
        PUSH EBX
        PUSH ESI
        MOV dword ptr [ECX + 0x4],EAX
        MOV ECX,dword ptr [EBP + 0x8]
        PUSH EDI
        PUSH 0x1
        MOV dword ptr [ECX + 0x8],EAX
        MOV ECX,dword ptr [EBP + 0x8]
        POP EBX
        MOV dword ptr [ECX + 0xc],EAX
        MOV CL,byte ptr [EBP + 0x10]
        TEST CL,0x10
        JZ err_006ccff1
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + 0x10],0xc000008f
        OR dword ptr [EAX + 0x4],EBX
    err_006ccff1:
        TEST CL,0x2
        JZ err_006cd004
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + 0x10],0xc0000093
        OR dword ptr [EAX + 0x4],0x2
    err_006cd004:
        // Keep the original register encoding: TEST BL,CL.
        _emit 0x84
        _emit 0xcb
        JZ err_006cd016
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + 0x10],0xc0000091
        OR dword ptr [EAX + 0x4],0x4
    err_006cd016:
        TEST CL,0x4
        JZ err_006cd029
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + 0x10],0xc000008e
        OR dword ptr [EAX + 0x4],0x8
    err_006cd029:
        TEST CL,0x8
        JZ err_006cd03c
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + 0x10],0xc0000090
        OR dword ptr [EAX + 0x4],0x10
    err_006cd03c:
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EAX,dword ptr [EBP + 0x8]
        PUSH 0x2
        MOV ECX,dword ptr [ESI]
        MOV EDX,dword ptr [EAX + 0x8]
        NOT ECX
        AND ECX,EBX
        AND EDX,0xffffffef
        SHL ECX,0x4
        OR ECX,EDX
        POP EDI
        MOV dword ptr [EAX + 0x8],ECX
        MOV ECX,dword ptr [ESI]
        MOV EAX,dword ptr [EBP + 0x8]
        NOT ECX
        MOV EDX,dword ptr [EAX + 0x8]
        AND ECX,0x4
        SHL ECX,0x1
        AND EDX,0xfffffff7
        OR ECX,EDX
        MOV dword ptr [EAX + 0x8],ECX
        MOV ECX,dword ptr [ESI]
        MOV EAX,dword ptr [EBP + 0x8]
        NOT ECX
        MOV EDX,dword ptr [EAX + 0x8]
        SHR ECX,0x1
        AND ECX,0x4
        AND EDX,0xfffffffb
        OR ECX,EDX
        MOV dword ptr [EAX + 0x8],ECX
        MOV ECX,dword ptr [ESI]
        MOV EAX,dword ptr [EBP + 0x8]
        NOT ECX
        MOV EDX,dword ptr [EAX + 0x8]
        SHR ECX,0x3
        AND ECX,EDI
        AND EDX,0xfffffffd
        OR ECX,EDX
        MOV dword ptr [EAX + 0x8],ECX
        MOV ECX,dword ptr [ESI]
        MOV EAX,dword ptr [EBP + 0x8]
        NOT ECX
        MOV EDX,dword ptr [EAX + 0x8]
        SHR ECX,0x5
        AND ECX,EBX
        AND EDX,0xfffffffe
        OR ECX,EDX
        MOV dword ptr [EAX + 0x8],ECX
#if defined(NR2003_SERVER_FOREGROUND)
        CALL crt_x87_status_006cd255
#else
        CALL crt_x87_status_006cd745
#endif
        // Keep the original register encoding: TEST BL,AL.
        _emit 0x84
        _emit 0xc3
        JZ err_006cd0c5
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0xc],0x10
    err_006cd0c5:
        TEST AL,0x4
        JZ err_006cd0d0
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0xc],0x8
    err_006cd0d0:
        TEST AL,0x8
        JZ err_006cd0db
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0xc],0x4
    err_006cd0db:
        TEST AL,0x10
        JZ err_006cd0e5
        MOV ECX,dword ptr [EBP + 0x8]
        OR dword ptr [ECX + 0xc],EDI
    err_006cd0e5:
        TEST AL,0x20
        JZ err_006cd0ef
        MOV EAX,dword ptr [EBP + 0x8]
        OR dword ptr [EAX + 0xc],EBX
    err_006cd0ef:
        MOV EAX,dword ptr [ESI]
        MOV ECX,0xc00
        AND EAX,ECX
        JZ err_006cd12e
        CMP EAX,0x400
        JZ err_006cd120
        CMP EAX,0x800
        JZ err_006cd114
        CMP EAX,ECX
        JNZ err_006cd134
        MOV EAX,dword ptr [EBP + 0x8]
        OR dword ptr [EAX],0x3
        JMP err_006cd134
    err_006cd114:
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX]
        AND ECX,0xfffffffe
        OR ECX,EDI
        JMP err_006cd12a
    err_006cd120:
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX]
        AND ECX,0xfffffffd
        OR ECX,EBX
    err_006cd12a:
        MOV dword ptr [EAX],ECX
        JMP err_006cd134
    err_006cd12e:
        MOV EAX,dword ptr [EBP + 0x8]
        AND dword ptr [EAX],0xfffffffc
    err_006cd134:
        MOV EAX,dword ptr [ESI]
        MOV ECX,0x300
        AND EAX,ECX
        JZ err_006cd15f
        CMP EAX,0x200
        JZ err_006cd152
        CMP EAX,ECX
        JNZ err_006cd16c
        MOV EAX,dword ptr [EBP + 0x8]
        AND dword ptr [EAX],0xffffffe3
        JMP err_006cd16c
    err_006cd152:
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX]
        AND ECX,0xffffffe7
        OR ECX,0x4
        JMP err_006cd16a
    err_006cd15f:
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX]
        AND ECX,0xffffffeb
        OR ECX,0x8
    err_006cd16a:
        MOV dword ptr [EAX],ECX
    err_006cd16c:
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EBP + 0x14]
        AND ECX,0xfff
        MOV EDX,dword ptr [EAX]
        SHL ECX,0x5
        AND EDX,0xfffe001f
        OR ECX,EDX
        MOV dword ptr [EAX],ECX
        MOV EAX,dword ptr [EBP + 0x8]
        OR dword ptr [EAX + 0x20],EBX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x20]
        AND ECX,0xffffffe3
        OR ECX,EDI
        MOV dword ptr [EAX + 0x20],ECX
        MOV EAX,dword ptr [EBP + 0x18]
        FLD qword ptr [EAX]
        MOV EAX,dword ptr [EBP + 0x8]
        FSTP qword ptr [EAX + 0x10]
        MOV EAX,dword ptr [EBP + 0x8]
        OR dword ptr [EAX + 0x50],EBX
        MOV EAX,dword ptr [EBP + 0x8]
        MOV ECX,dword ptr [EAX + 0x50]
        AND ECX,0xffffffe3
        OR ECX,EDI
        MOV EDI,dword ptr [EBP + 0x1c]
        MOV dword ptr [EAX + 0x50],ECX
        MOV EAX,dword ptr [EBP + 0x8]
        FLD qword ptr [EDI]
        FSTP qword ptr [EAX + 0x40]
#if defined(NR2003_SERVER_FOREGROUND)
        CALL crt_x87_clear_status_006cd263
#else
        CALL crt_x87_clear_status_006cd753
#endif
        LEA EAX,[EBP + 0x8]
        PUSH EAX
        PUSH EBX
        PUSH 0x0
        PUSH dword ptr [EBP + 0x10]
        // FF 15 through the named KERNEL32!RaiseException IAT entry:
        // Main 006E9108 / Server 006E8108. The import pops all four arguments.
        CALL dword ptr [RaiseException]
        MOV EAX,dword ptr [EBP + 0x8]
        TEST byte ptr [EAX + 0x8],0x10
        JZ err_006cd1e6
        AND dword ptr [ESI],0xfffffffe
    err_006cd1e6:
        TEST byte ptr [EAX + 0x8],0x8
        JZ err_006cd1ef
        AND dword ptr [ESI],0xfffffffb
    err_006cd1ef:
        TEST byte ptr [EAX + 0x8],0x4
        JZ err_006cd1f8
        AND dword ptr [ESI],0xfffffff7
    err_006cd1f8:
        TEST byte ptr [EAX + 0x8],0x2
        JZ err_006cd201
        AND dword ptr [ESI],0xffffffef
    err_006cd201:
        TEST byte ptr [EAX + 0x8],BL
        JZ err_006cd209
        AND dword ptr [ESI],0xffffffdf
    err_006cd209:
        MOV ECX,dword ptr [EAX]
        MOV EDX,0xfffff3ff
        AND ECX,0x3
        SUB ECX,0x0
        JZ err_006cd23d
        DEC ECX
        JZ err_006cd231
        DEC ECX
        JZ err_006cd227
        DEC ECX
        JNZ err_006cd23f
        OR byte ptr [ESI + 0x1],0xc
        JMP err_006cd23f
    err_006cd227:
        MOV ECX,dword ptr [ESI]
        AND CH,0xfb
        OR CH,0x8
        JMP err_006cd239
    err_006cd231:
        MOV ECX,dword ptr [ESI]
        AND CH,0xf7
        OR CH,0x4
    err_006cd239:
        MOV dword ptr [ESI],ECX
        JMP err_006cd23f
    err_006cd23d:
        AND dword ptr [ESI],EDX
    err_006cd23f:
        MOV ECX,dword ptr [EAX]
        SHR ECX,0x2
        AND ECX,0x7
        SUB ECX,0x0
        JZ err_006cd25f
        DEC ECX
        JZ err_006cd256
        DEC ECX
        JNZ err_006cd268
        AND dword ptr [ESI],EDX
        JMP err_006cd268
    err_006cd256:
        MOV ECX,dword ptr [ESI]
        AND ECX,EDX
        OR CH,0x2
        JMP err_006cd266
    err_006cd25f:
        MOV ECX,dword ptr [ESI]
        AND ECX,EDX
        OR CH,0x3
    err_006cd266:
        MOV dword ptr [ESI],ECX
    err_006cd268:
        FLD qword ptr [EAX + 0x40]
        FSTP qword ptr [EDI]
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}

}

