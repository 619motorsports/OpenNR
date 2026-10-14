#include "rts_profile.h"

namespace nr::physics {

// rts.dll 0x10010A20, complete original body.
__declspec(naked) std::uint8_t __cdecl rts_unregister_profile_10010a20(nr2003::core::SeriesProfileValue*) {
    __asm {
        PUSH EBX
        PUSH EBP
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x10]
        TEST ESI,ESI
        PUSH EDI
        JZ L10010b48
        MOV AL,[rts_profiles_initialized_1004ce74]
        TEST AL,AL
        JZ L10010b48
        MOV EAX,dword ptr [ESI + 0x4]
        PUSH EAX
        CALL rts_find_profile_file_100110f0
        ADD ESP,0x4
        TEST EAX,EAX
        JNZ L10010a54
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET
    L10010a54:
        MOV ECX,dword ptr [ESI + 0x8]
        PUSH ECX
        PUSH EAX
        CALL rts_find_profile_section_10011180
        MOV EBP,EAX
        ADD ESP,0x8
        TEST EBP,EBP
        JNZ L10010a6e
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET
    L10010a6e:
        MOV EBX,dword ptr [ESI + 0xc]
        MOV EDI,dword ptr [EBP + 0xc]
        XOR ESI,ESI
        TEST EDI,EDI
        JZ L10010ab4
    L10010a7a:
        MOV EDX,dword ptr [EDI + 0x10]
        PUSH EBX
        MOV EAX,dword ptr [EDX + 0x4]
        PUSH EAX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JGE L10010a93
        MOV EDI,dword ptr [EDI + 0xc]
        JMP L10010a98
    L10010a93:
        MOV ESI,EDI
        MOV EDI,dword ptr [EDI + 0x8]
    L10010a98:
        TEST EDI,EDI
        JNZ L10010a7a
        TEST ESI,ESI
        JZ L10010ab4
        MOV ECX,dword ptr [ESI + 0x10]
        MOV EDX,dword ptr [ECX + 0x4]
        PUSH EDX
        PUSH EBX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JGE L10010ab7
    L10010ab4:
        LEA ESI,[EBP + 0x4]
    L10010ab7:
        LEA EDI,[EBP + 0x4]
        CMP ESI,EDI
        JNZ L10010ac5
        POP EDI
        POP ESI
        POP EBP
        XOR AL,AL
        POP EBX
        RET
    L10010ac5:
        MOV EAX,dword ptr [EBP]
        MOV EBX,dword ptr [ESI + 0x10]
        TEST EAX,EAX
        JZ L10010b3b
        MOV ECX,ESI
        CALL rts_profile_next_node_100024c0
        MOV EDX,dword ptr [EBP]
        PUSH ESI
        DEC EDX
        MOV ECX,EDI
        MOV dword ptr [EBP],EDX
        CALL RtsProfileOpaque::remove_node_10012af0
        XOR EAX,EAX
        MOV dword ptr [ESI + 0x8],EAX
        MOV dword ptr [ESI + 0xc],EAX
        MOV dword ptr [ESI + 0x4],EAX
        MOV AL,[rts_profile_guard_10058f36]
        TEST AL,0x1
        JNZ L10010b32
        MOV DL,AL
        PUSH offset rts_profile_teardown_10012750
        OR DL,0x1
        MOV byte ptr [rts_profile_guard_10058f36],DL
        CALL rts_register_exit_100167b9
        MOV AL,[rts_profile_guard_10058f36]
        ADD ESP,0x4
        TEST AL,0x1
        JNZ L10010b32
        MOV DL,AL
        PUSH offset rts_profile_teardown_10012750
        OR DL,0x1
        MOV byte ptr [rts_profile_guard_10058f36],DL
        CALL rts_register_exit_100167b9
        ADD ESP,0x4
    L10010b32:
        PUSH ESI
        CALL rts_memory_free_1000c5b0
        ADD ESP,0x4
    L10010b3b:
        TEST EBX,EBX
        JZ L10010b48
        PUSH EBX
        CALL rts_memory_free_1000c5b0
        ADD ESP,0x4
    L10010b48:
        POP EDI
        POP ESI
        POP EBP
        MOV AL,0x1
        POP EBX
        RET
    }
}

}
