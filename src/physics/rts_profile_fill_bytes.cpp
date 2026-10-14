#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001e930, complete original body.
__declspec(naked) void* __cdecl rts_profile_fill_bytes_1001e930(void*, std::int32_t, std::uint32_t) {
    __asm {
        MOV EDX,dword ptr [ESP + 0xc]
        MOV ECX,dword ptr [ESP + 0x4]
        TEST EDX,EDX
        JZ L1001e983
        XOR EAX,EAX
        MOV AL,byte ptr [ESP + 0x8]
        PUSH EDI
        MOV EDI,ECX
        CMP EDX,0x4
        JC L1001e977
        NEG ECX
        AND ECX,0x3
        JZ L1001e959
        SUB EDX,ECX
    L1001e953:
        MOV byte ptr [EDI],AL
        INC EDI
        DEC ECX
        JNZ L1001e953
    L1001e959:
        MOV ECX,EAX
        SHL EAX,0x8
        ADD EAX,ECX
        MOV ECX,EAX
        SHL EAX,0x10
        ADD EAX,ECX
        MOV ECX,EDX
        AND EDX,0x3
        SHR ECX,0x2
        JZ L1001e977
        REP STOSD
        TEST EDX,EDX
        JZ L1001e97d
    L1001e977:
        MOV byte ptr [EDI],AL
        INC EDI
        DEC EDX
        JNZ L1001e977
    L1001e97d:
        MOV EAX,dword ptr [ESP + 0x8]
        POP EDI
        RET
    L1001e983:
        MOV EAX,dword ptr [ESP + 0x4]
        RET
    }
}

}
