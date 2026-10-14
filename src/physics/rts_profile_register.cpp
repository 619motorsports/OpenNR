#include "rts_profile.h"

namespace nr::physics {

// rts.dll 0x10010500, complete original body.
__declspec(naked) std::uint8_t __cdecl rts_register_profile_10010500(nr2003::core::SeriesProfileValue*) {
    __asm {
        MOV AL,[rts_profiles_initialized_1004ce74]
        SUB ESP,0x10
        TEST AL,AL
        PUSH EBP
        PUSH ESI
        PUSH EDI
        JNZ L1001052c
        MOV AL,[rts_profiles_initializing_1004ce75]
        TEST AL,AL
        JNZ L1001052c
        MOV EAX,dword ptr [ESP + 0x20]
        PUSH EAX
        CALL rts_defer_profile_10010960
        ADD ESP,0x4
        POP EDI
        POP ESI
        POP EBP
        ADD ESP,0x10
        RET
    L1001052c:
        MOV EBP,dword ptr [ESP + 0x20]
        TEST EBP,EBP
        JZ L100108a4
        MOV EAX,dword ptr [EBP + 0x8]
        MOV EDI,dword ptr [EBP + 0xc]
        MOV ESI,dword ptr [EBP + 0x4]
        PUSH EAX
        MOV dword ptr [ESP + 0x1c],EDI
        CALL rts_valid_profile_name_100108b0
        ADD ESP,0x4
        TEST AL,AL
        JZ L100108a4
        PUSH EDI
        CALL rts_valid_profile_name_100108b0
        ADD ESP,0x4
        TEST AL,AL
        JZ L100108a4
        MOV EDI,dword ptr [rts_cached_profile_file_1004ce78]
        PUSH EBX
        XOR EBX,EBX
        CMP EDI,EBX
        JZ L10010580
        CMP dword ptr [rts_cached_profile_id_1004ce7c],ESI
        JZ L10010760
    L10010580:
        PUSH ESI
        CALL rts_find_profile_file_100110f0
        MOV EDI,EAX
        ADD ESP,0x4
        CMP EDI,EBX
        JNZ L10010760
        LEA ECX,[ESP + 0x18]
        PUSH 0xc
        PUSH ECX
        CALL rts_memory_allocate_1000c530
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L100105c0
        MOV EAX,dword ptr [ESP + 0x18]
        CMP EAX,EBX
        JZ L100105c0
        MOV dword ptr [EAX + 0x4],ESI
        MOV dword ptr [EAX + 0x8],EBX
        MOV dword ptr [EAX],offset rts_profile_file_table_10025420
        MOV dword ptr [ESP + 0x10],EAX
        JMP L100105c4
    L100105c0:
        MOV dword ptr [ESP + 0x10],EBX
    L100105c4:
        LEA EDX,[ESP + 0x18]
        PUSH 0x14
        PUSH EDX
        CALL rts_memory_allocate_1000c530
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L100105f0
        MOV ESI,dword ptr [ESP + 0x18]
        CMP ESI,EBX
        JZ L100105f0
        LEA EDI,[ESI + 0x4]
        MOV dword ptr [ESI],EBX
        MOV ECX,EDI
        CALL RtsProfileOpaque::construct_tree_100027f0
        MOV dword ptr [ESI + 0x8],EDI
        JMP L100105f2
    L100105f0:
        XOR ESI,ESI
    L100105f2:
        MOV EAX,dword ptr [ESP + 0x10]
        MOV dword ptr [EAX + 0x8],ESI
        CALL rts_profile_file_tree_10010350
        MOV EBX,EAX
        CALL rts_profile_node_pool_10012700
        PUSH offset rts_profile_node_name_1002b190
        PUSH 0x1
        PUSH 0x14
        LEA ECX,[EAX + 0x14]
        CALL RtsProfileOpaque::allocate_node_100027c0
        TEST EAX,EAX
        JZ L1001074d
        LEA ECX,[ESP + 0x10]
        PUSH ECX
        MOV ECX,EAX
        CALL RtsProfileOpaque::construct_node_10012680
        MOV ESI,EAX
        TEST ESI,ESI
        JZ L1001074d
        MOV EAX,dword ptr [EBX + 0xc]
        LEA EBP,[EBX + 0x4]
        TEST EAX,EAX
        MOV EDX,EBP
        MOV CL,0x1
        JZ L10010663
        MOV EDX,dword ptr [ESP + 0x10]
        MOV EDI,dword ptr [EDX + 0x4]
    L10010649:
        MOV ECX,dword ptr [EAX + 0x10]
        MOV EDX,EAX
        CMP EDI,dword ptr [ECX + 0x4]
        JGE L1001065a
        MOV EAX,dword ptr [EAX + 0x8]
        MOV CL,0x1
        JMP L1001065f
    L1001065a:
        MOV EAX,dword ptr [EAX + 0xc]
        XOR CL,CL
    L1001065f:
        TEST EAX,EAX
        JNZ L10010649
    L10010663:
        TEST CL,CL
        MOV dword ptr [ESI + 0x4],EDX
        JZ L1001066f
        MOV dword ptr [EDX + 0x8],ESI
        JMP L10010672
    L1001066f:
        MOV dword ptr [EDX + 0xc],ESI
    L10010672:
        MOV dword ptr [ESI],0x1
        MOV EAX,dword ptr [ESI + 0x4]
        CMP EAX,EBP
        JZ L10010739
    L10010683:
        CMP dword ptr [EAX],0x1
        JNZ L10010739
        MOV EDX,dword ptr [EAX + 0x4]
        MOV ECX,dword ptr [EDX + 0x8]
        CMP EAX,ECX
        MOV ECX,EDX
        JNZ L100106f4
        MOV ECX,dword ptr [ECX + 0xc]
        TEST ECX,ECX
        JZ L100106c4
        CMP dword ptr [ECX],0x1
        JNZ L100106c4
    L100106a4:
        MOV dword ptr [EAX],0x0
        MOV dword ptr [ECX],0x0
        MOV EDX,dword ptr [ESI + 0x4]
        MOV EAX,dword ptr [EDX + 0x4]
        MOV dword ptr [EAX],0x1
        MOV ECX,dword ptr [ESI + 0x4]
        MOV ESI,dword ptr [ECX + 0x4]
        JMP L1001072e
    L100106c4:
        CMP ESI,dword ptr [EAX + 0xc]
        JNZ L100106d2
        MOV ESI,EAX
        MOV ECX,ESI
        CALL RtsProfileOpaque::rotate_left_10011f20
    L100106d2:
        MOV EDX,dword ptr [ESI + 0x4]
        MOV dword ptr [EDX],0x0
        MOV EAX,dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [EAX + 0x4]
        MOV dword ptr [ECX],0x1
        MOV EDX,dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [EDX + 0x4]
        CALL RtsProfileOpaque::rotate_right_10011f60
        JMP L1001072e
    L100106f4:
        MOV ECX,dword ptr [ECX + 0x8]
        TEST ECX,ECX
        JZ L10010700
        CMP dword ptr [ECX],0x1
        JZ L100106a4
    L10010700:
        CMP ESI,dword ptr [EAX + 0x8]
        JNZ L1001070e
        MOV ESI,EAX
        MOV ECX,ESI
        CALL RtsProfileOpaque::rotate_right_10011f60
    L1001070e:
        MOV EDX,dword ptr [ESI + 0x4]
        MOV dword ptr [EDX],0x0
        MOV EAX,dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [EAX + 0x4]
        MOV dword ptr [ECX],0x1
        MOV EDX,dword ptr [ESI + 0x4]
        MOV ECX,dword ptr [EDX + 0x4]
        CALL RtsProfileOpaque::rotate_left_10011f20
    L1001072e:
        MOV EAX,dword ptr [ESI + 0x4]
        CMP EAX,EBP
        JNZ L10010683
    L10010739:
        MOV EAX,dword ptr [EBX + 0xc]
        MOV EBP,dword ptr [ESP + 0x24]
        MOV dword ptr [EAX],0x0
        MOV EAX,dword ptr [EBX]
        INC EAX
        MOV dword ptr [EBX],EAX
        JMP L10010759
    L1001074d:
        LEA ECX,[ESP + 0x18]
        PUSH ECX
        MOV ECX,EBX
        CALL RtsProfileOpaque::tree_end_100124c0
    L10010759:
        MOV EDX,dword ptr [ESP + 0x10]
        MOV EDI,dword ptr [EDX + 0x8]
    L10010760:
        MOV EAX,[rts_cached_profile_file_1004ce78]
        TEST EAX,EAX
        JZ L1001078e
        MOV EAX,[rts_cached_profile_id_1004ce7c]
        MOV ECX,dword ptr [EBP + 0x4]
        CMP EAX,ECX
        JNZ L1001078e
        MOV EAX,[rts_cached_profile_section_1004ce80]
        TEST EAX,EAX
        JZ L1001078e
        MOV EAX,[rts_cached_profile_section_name_1004ce84]
        MOV EBX,dword ptr [EBP + 0x8]
        TEST EAX,EAX
        JNZ L100107d5
        TEST EBX,EBX
        JZ L100107e3
    L1001078e:
        MOV EBX,dword ptr [EBP + 0x8]
        PUSH EBX
        PUSH EDI
        CALL rts_find_profile_section_10011180
        MOV ESI,EAX
        ADD ESP,0x8
        TEST ESI,ESI
        JNZ L10010836
        PUSH 0x1ee
        PUSH offset rts_profile_source_name_1002ba2c
        PUSH offset rts_profile_manager_name_1002ba60
        PUSH 0x20000
        PUSH 0xc
        CALL rts_profile_allocate_1000ab10
        ADD ESP,0x14
        TEST EAX,EAX
        JZ L100107eb
        PUSH EBX
        MOV ECX,EAX
        CALL RtsProfileOpaque::construct_section_10011fa0
        MOV dword ptr [ESP + 0x24],EAX
        JMP L100107f3
    L100107d5:
        PUSH EBX
        PUSH EAX
        CALL rts_compare_profile_names_100180e0
        ADD ESP,0x8
        TEST EAX,EAX
        JNZ L1001078e
    L100107e3:
        MOV ESI,dword ptr [rts_cached_profile_section_1004ce80]
        JMP L10010836
    L100107eb:
        MOV dword ptr [ESP + 0x24],0x0
    L100107f3:
        LEA ECX,[ESP + 0x18]
        PUSH 0x14
        PUSH ECX
        CALL rts_memory_allocate_1000c530
        ADD ESP,0x8
        TEST EAX,EAX
        JZ L10010815
        MOV ECX,dword ptr [ESP + 0x18]
        TEST ECX,ECX
        JZ L10010815
        CALL RtsProfileOpaque::construct_section_tree_10011fc0
        JMP L10010817
    L10010815:
        XOR EAX,EAX
    L10010817:
        MOV EDX,dword ptr [ESP + 0x24]
        LEA ECX,[ESP + 0x18]
        MOV dword ptr [EDX + 0x8],EAX
        LEA EAX,[ESP + 0x24]
        PUSH EAX
        PUSH ECX
        MOV ECX,EDI
        CALL RtsProfileOpaque::insert_section_10012260
        MOV EDX,dword ptr [ESP + 0x24]
        MOV ESI,dword ptr [EDX + 0x8]
    L10010836:
        MOV EAX,dword ptr [EBP + 0x4]
        PUSH 0x1fb
        PUSH offset rts_profile_source_name_1002ba70
        PUSH offset rts_profile_manager_name_1002baa4
        PUSH 0x20000
        PUSH 0x8
        MOV dword ptr [rts_cached_profile_file_1004ce78],EDI
        MOV [rts_cached_profile_id_1004ce7c],EAX
        MOV dword ptr [rts_cached_profile_section_1004ce80],ESI
        MOV dword ptr [rts_cached_profile_section_name_1004ce84],EBX
        CALL rts_profile_allocate_1000ab10
        ADD ESP,0x14
        TEST EAX,EAX
        POP EBX
        JZ L10010882
        MOV ECX,dword ptr [ESP + 0x18]
        MOV dword ptr [EAX],EBP
        MOV dword ptr [EAX + 0x4],ECX
        MOV dword ptr [ESP + 0x10],EAX
        JMP L1001088a
    L10010882:
        MOV dword ptr [ESP + 0x10],0x0
    L1001088a:
        LEA EDX,[ESP + 0x10]
        LEA EAX,[ESP + 0x20]
        PUSH EDX
        PUSH EAX
        MOV ECX,ESI
        CALL RtsProfileOpaque::insert_value_10012010
        POP EDI
        POP ESI
        MOV AL,0x1
        POP EBP
        ADD ESP,0x10
        RET
    L100108a4:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBP
        ADD ESP,0x10
        RET
    }
}

}
