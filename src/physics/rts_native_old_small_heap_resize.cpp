#include "rts_native_heap_resize.h"

namespace nr::physics {

// rts.dll 0x1001e3e9, 169 bytes. Keep the native equality failure and ordered partial metadata writes.
__declspec(naked) std::int32_t __cdecl rts_resize_old_small_block_1001e3e9(void*, void*, void*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        MOV EDX,dword ptr [EBP + 0x10]
        PUSH EBX
        MOV EBX,dword ptr [EBP + 0xc]
        PUSH ESI
        MOVZX ECX,byte ptr [EDX]
        PUSH EDI
        MOV EDI,dword ptr [EBP + 0x8]
        AND dword ptr [EBP + -0x4],0x0
        MOV EAX,EBX
        SUB EAX,dword ptr [EDI + 0x10]
        SAR EAX,0xc
        CMP ECX,dword ptr [EBP + 0x14]
        LEA EDI,[EDI + EAX*0x8 + 0x18]
        JBE L1001e423
        MOV EAX,dword ptr [EBP + 0x14]
        SUB ECX,EAX
        MOV byte ptr [EDX],AL
        ADD dword ptr [EDI],ECX
        MOV dword ptr [EDI + 0x4],0xf1
        JMP L1001e483
    L1001e423:
        JNC L1001e48a
        MOV EAX,dword ptr [EBP + 0x14]
        LEA ESI,[EDX + EAX*0x1]
        LEA EAX,[EBX + 0xf8]
        CMP EAX,ESI
        JC L1001e48a
        LEA EAX,[ECX + EDX*0x1]
    L1001e438:
        CMP EAX,ESI
        JNC L1001e446
        CMP byte ptr [EAX],0x0
        JNZ L1001e444
        INC EAX
        JMP L1001e438
    L1001e444:
        CMP EAX,ESI
    L1001e446:
        JNZ L1001e48a
        MOV AL,byte ptr [EBP + 0x14]
        MOV byte ptr [EDX],AL
        MOV EAX,dword ptr [EBX]
        CMP EDX,EAX
        JA L1001e47e
        CMP ESI,EAX
        JBE L1001e47e
        LEA EAX,[EBX + 0xf8]
        CMP ESI,EAX
        JNC L1001e475
        XOR EAX,EAX
        MOV dword ptr [EBX],ESI
        CMP byte ptr [ESI],AL
        JNZ L1001e470
    L1001e469:
        INC EAX
        CMP byte ptr [ESI + EAX*0x1],0x0
        JZ L1001e469
    L1001e470:
        MOV dword ptr [EBX + 0x4],EAX
        JMP L1001e47e
    L1001e475:
        AND dword ptr [EBX + 0x4],0x0
        LEA EAX,[EBX + 0x8]
        MOV dword ptr [EBX],EAX
    L1001e47e:
        SUB ECX,dword ptr [EBP + 0x14]
        ADD dword ptr [EDI],ECX
    L1001e483:
        MOV dword ptr [EBP + -0x4],0x1
    L1001e48a:
        MOV EAX,dword ptr [EBP + -0x4]
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
