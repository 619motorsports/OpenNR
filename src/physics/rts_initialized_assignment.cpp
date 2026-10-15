#include "rts_initialized_loader.h"

namespace nr::physics {

// rts.dll 10011A50, 153 bytes. SETZ CL preserves the slot pointer's upper bytes in the first virtual argument.
__declspec(naked) void __cdecl rts_parse_initialized_assignment_10011a50(void*, char*, std::uint32_t) {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x10]
        PUSH EDI
        TEST ESI,ESI
        JZ L10011ae5
        MOVSX EAX,byte ptr [ESI]
        PUSH EAX
        CALL rts_profile_isspace_10016a3f
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L10011ae5
        MOV AL,byte ptr [ESI]
        MOV EDI,ESI
        TEST AL,AL
        MOV EBX,ESI
        JZ L10011a97
    L10011a79:
        CMP AL,0x3d
        JZ L10011a9c
        MOVSX ECX,AL
        PUSH ECX
        CALL rts_profile_isspace_10016a3f
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L10011a8f
        MOV EBX,EDI
    L10011a8f:
        MOV AL,byte ptr [EDI + 0x1]
        INC EDI
        TEST AL,AL
        JNZ L10011a79
    L10011a97:
        CMP byte ptr [EDI],0x3d
        JNZ L10011ae5
    L10011a9c:
        PUSH ESI
        MOV byte ptr [EBX + 0x1],0x0
        CALL rts_valid_profile_name_100108b0
        ADD ESP,0x4
        TEST AL,AL
        JZ L10011ae5
        MOV EDX,dword ptr [ESP + 0x10]
        PUSH ESI
        PUSH EDX
        CALL rts_find_initialized_value_100112a0
        MOV ESI,EAX
        ADD ESP,0x8
        TEST ESI,ESI
        JZ L10011ae5
        MOV EBX,dword ptr [ESP + 0x18]
        MOV EAX,dword ptr [ESI]
        TEST BL,BL
        SETZ CL
        INC EDI
        PUSH ECX
        PUSH EDI
        MOV ECX,ESI
        CALL dword ptr [EAX + 0xc]
        MOV EDX,dword ptr [ESI]
        PUSH 0x1
        MOV ECX,ESI
        CALL dword ptr [EDX + 0x24]
        MOV EAX,dword ptr [ESI]
        PUSH EBX
        MOV ECX,ESI
        CALL dword ptr [EAX + 0x28]
    L10011ae5:
        POP EDI
        POP ESI
        POP EBX
        RET
    }
}

}
