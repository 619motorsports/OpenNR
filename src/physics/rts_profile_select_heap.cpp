#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001c5ea, complete original body.
__declspec(naked) std::int32_t __cdecl rts_profile_select_heap_1001c5ea() {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,0x122c
        CALL rts_profile_stack_probe_10016bd0
        LEA EAX,[EBP + 0xffffff68]
        PUSH EBX
        PUSH EAX
        MOV dword ptr [EBP + 0xffffff68],0x94
        CALL dword ptr [GetVersionExA]
        TEST EAX,EAX
        JZ L1001c62d
        CMP dword ptr [EBP + 0xffffff78],0x2
        JNZ L1001c62d
        CMP dword ptr [EBP + 0xffffff6c],0x5
        JC L1001c62d
        PUSH 0x1
        POP EAX
        JMP L1001c72f
    L1001c62d:
        LEA EAX,[EBP + 0xffffedd4]
        PUSH 0x1090
        PUSH EAX
        PUSH offset rts_profile_heap_selection_name_100256a8
        CALL dword ptr [GetEnvironmentVariableA]
        TEST EAX,EAX
        JZ L1001c71c
        XOR EBX,EBX
        LEA ECX,[EBP + 0xffffedd4]
        CMP byte ptr [EBP + 0xffffedd4],BL
        JZ L1001c66f
    L1001c65c:
        MOV AL,byte ptr [ECX]
        CMP AL,0x61
        JL L1001c66a
        CMP AL,0x7a
        JG L1001c66a
        SUB AL,0x20
        MOV byte ptr [ECX],AL
    L1001c66a:
        INC ECX
        CMP byte ptr [ECX],BL
        JNZ L1001c65c
    L1001c66f:
        LEA EAX,[EBP + 0xffffedd4]
        PUSH 0x16
        PUSH EAX
        PUSH offset rts_profile_heap_global_selection_10025690
        CALL rts_profile_compare_span_10016900
        ADD ESP,0xc
        TEST EAX,EAX
        JNZ L1001c691
        LEA EAX,[EBP + 0xffffedd4]
        JMP L1001c6da
    L1001c691:
        LEA EAX,[EBP + 0xfffffe64]
        PUSH 0x104
        PUSH EAX
        PUSH EBX
        CALL dword ptr [GetModuleFileNameA]
        CMP byte ptr [EBP + 0xfffffe64],BL
        LEA ECX,[EBP + 0xfffffe64]
        JZ L1001c6c5
    L1001c6b2:
        MOV AL,byte ptr [ECX]
        CMP AL,0x61
        JL L1001c6c0
        CMP AL,0x7a
        JG L1001c6c0
        SUB AL,0x20
        MOV byte ptr [ECX],AL
    L1001c6c0:
        INC ECX
        CMP byte ptr [ECX],BL
        JNZ L1001c6b2
    L1001c6c5:
        LEA EAX,[EBP + 0xfffffe64]
        PUSH EAX
        LEA EAX,[EBP + 0xffffedd4]
        PUSH EAX
        CALL rts_profile_find_text_100178e0
        POP ECX
        POP ECX
    L1001c6da:
        CMP EAX,EBX
        JZ L1001c71c
        PUSH 0x2c
        PUSH EAX
        CALL rts_profile_find_character_10016c70
        POP ECX
        CMP EAX,EBX
        POP ECX
        JZ L1001c71c
        INC EAX
        MOV ECX,EAX
        CMP byte ptr [EAX],BL
        JZ L1001c701
    L1001c6f3:
        CMP byte ptr [ECX],0x3b
        JNZ L1001c6fc
        MOV byte ptr [ECX],BL
        JMP L1001c6fd
    L1001c6fc:
        INC ECX
    L1001c6fd:
        CMP byte ptr [ECX],BL
        JNZ L1001c6f3
    L1001c701:
        PUSH 0xa
        PUSH EBX
        PUSH EAX
        CALL rts_profile_parse_integer_10021a31
        ADD ESP,0xc
        CMP EAX,0x2
        JZ L1001c72f
        CMP EAX,0x3
        JZ L1001c72f
        CMP EAX,0x1
        JZ L1001c72f
    L1001c71c:
        LEA EAX,[EBP + -0x4]
        PUSH EAX
        CALL rts_profile_heap_image_version_1001c5bd
        CMP byte ptr [EBP + -0x4],0x6
        POP ECX
        SBB EAX,EAX
        ADD EAX,0x3
    L1001c72f:
        POP EBX
        LEAVE
        RET
    }
}

}
