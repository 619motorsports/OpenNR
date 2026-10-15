#include "rts_native_heap_resize.h"

namespace nr::physics {

// rts.dll 0x10018da1, 815 bytes. Keep the native SEH frame and both register-restoring unwind entries.
__declspec(naked) void* __cdecl rts_reallocate_10018da1(void*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -0x1
        PUSH offset rts_resize_scopes_10025568
        PUSH offset rts_profile_seh_handler_1001e730
        MOV EAX,FS:[0x0]
        PUSH EAX
        MOV dword ptr FS:[0x0],ESP
        SUB ESP,0x28
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EBX,dword ptr [EBP + 0x8]
        XOR EDI,EDI
        CMP EBX,EDI
        JNZ L10018ddb
        PUSH dword ptr [EBP + 0xc]
        CALL rts_profile_crt_malloc_100191be
        POP ECX
        JMP L100190c1
    L10018ddb:
        MOV ESI,dword ptr [EBP + 0xc]
        CMP ESI,EDI
        JNZ L10018dee
        PUSH EBX
        CALL rts_profile_crt_free_1001a9b6
        POP ECX
        JMP L100190bf
    L10018dee:
        MOV EAX,[rts_profile_heap_mode_1005924c]
        CMP EAX,0x3
        JNZ L10018f35
    L10018dfc:
        MOV dword ptr [EBP + -0x24],EDI
        CMP ESI,-0x20
        JA L10018ef9
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        MOV dword ptr [EBP + -0x4],EDI
        PUSH EBX
        CALL rts_profile_small_heap_find_1001cea4
        POP ECX
        MOV dword ptr [EBP + -0x28],EAX
        CMP EAX,EDI
        JZ L10018ec9
        CMP ESI,dword ptr [rts_profile_small_heap_threshold_10059244]
        JA L10018e79
        PUSH ESI
        PUSH EBX
        PUSH EAX
        CALL rts_resize_small_block_1001d6ad
        ADD ESP,0xc
        TEST EAX,EAX
        JZ L10018e41
        MOV dword ptr [EBP + -0x24],EBX
        JMP L10018e79
    L10018e41:
        PUSH ESI
        CALL rts_profile_small_heap_allocate_1001d1f8
        POP ECX
        MOV dword ptr [EBP + -0x24],EAX
        CMP EAX,EDI
        JZ L10018e79
        MOV EAX,dword ptr [EBX + -0x4]
        DEC EAX
        MOV dword ptr [EBP + -0x20],EAX
        CMP EAX,ESI
        JC L10018e5c
        MOV EAX,ESI
    L10018e5c:
        PUSH EAX
        PUSH EBX
        PUSH dword ptr [EBP + -0x24]
        CALL rts_memcpy_1001b3f0
        PUSH EBX
        CALL rts_profile_small_heap_find_1001cea4
        MOV dword ptr [EBP + -0x28],EAX
        PUSH EBX
        PUSH EAX
        CALL rts_profile_small_heap_free_1001cecf
        ADD ESP,0x18
    L10018e79:
        CMP dword ptr [EBP + -0x24],EDI
        JNZ L10018ec9
        CMP ESI,EDI
        JNZ L10018e88
        PUSH 0x1
        POP ESI
        MOV dword ptr [EBP + 0xc],ESI
    L10018e88:
        ADD ESI,0xf
        AND ESI,0xfffffff0
        MOV dword ptr [EBP + 0xc],ESI
        PUSH ESI
        PUSH EDI
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapAlloc]
        MOV dword ptr [EBP + -0x24],EAX
        CMP EAX,EDI
        JZ L10018ec9
        MOV EAX,dword ptr [EBX + -0x4]
        DEC EAX
        MOV dword ptr [EBP + -0x20],EAX
        CMP EAX,ESI
        JC L10018eb3
        MOV EAX,ESI
    L10018eb3:
        PUSH EAX
        PUSH EBX
        PUSH dword ptr [EBP + -0x24]
        CALL rts_memcpy_1001b3f0
        PUSH EBX
        PUSH dword ptr [EBP + -0x28]
        CALL rts_profile_small_heap_free_1001cecf
        ADD ESP,0x14
    L10018ec9:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L10018f2c
        CMP dword ptr [EBP + -0x28],EDI
        JNZ L10018ef9
        CMP ESI,EDI
        JNZ L10018ede
        PUSH 0x1
        POP ESI
    L10018ede:
        ADD ESI,0xf
        AND ESI,0xfffffff0
        MOV dword ptr [EBP + 0xc],ESI
        PUSH ESI
        PUSH EBX
        PUSH EDI
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapReAlloc]
        MOV dword ptr [EBP + -0x24],EAX
    L10018ef9:
        MOV EAX,dword ptr [EBP + -0x24]
        CMP EAX,EDI
        JNZ L100190c1
        CMP dword ptr [rts_profile_new_handler_mode_10058d54],EDI
        JZ L100190c1
        PUSH ESI
        CALL rts_callnewh
        POP ECX
        TEST EAX,EAX
        JNZ L10018dfc
        JMP L100190bf
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EBX,dword ptr [EBP + 0x8]
        XOR EDI,EDI
    L10018f2c:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        RET
    L10018f35:
        CMP EAX,0x2
        JNZ L10019085
        CMP ESI,-0x20
        JA L10018f55
        CMP ESI,EDI
        JBE L10018f4f
        ADD ESI,0xf
        AND ESI,0xfffffff0
        JMP L10018f52
    L10018f4f:
        PUSH 0x10
        POP ESI
    L10018f52:
        MOV dword ptr [EBP + 0xc],ESI
    L10018f55:
        MOV dword ptr [EBP + -0x24],EDI
        CMP ESI,-0x20
        JA L10019054
        PUSH 0x9
        CALL rts_profile_lock_1001a7ec
        POP ECX
        MOV dword ptr [EBP + -0x4],0x1
        LEA EAX,[EBP + -0x2c]
        PUSH EAX
        LEA EAX,[EBP + -0x38]
        PUSH EAX
        PUSH EBX
        CALL rts_profile_old_heap_find_1001e021
        ADD ESP,0xc
        MOV EDI,EAX
        MOV dword ptr [EBP + -0x30],EDI
        TEST EDI,EDI
        JZ L10019038
        CMP ESI,dword ptr [rts_profile_old_heap_threshold_1002ef44]
        JNC L10018ff2
        MOV EBX,ESI
        SHR EBX,0x4
        PUSH EBX
        PUSH EDI
        PUSH dword ptr [EBP + -0x2c]
        PUSH dword ptr [EBP + -0x38]
        CALL rts_resize_old_small_block_1001e3e9
        ADD ESP,0x10
        TEST EAX,EAX
        JZ L10018fb7
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + -0x24],EAX
        JMP L10018fef
    L10018fb7:
        PUSH EBX
        CALL rts_profile_old_heap_allocate_1001e0bd
        POP ECX
        MOV dword ptr [EBP + -0x24],EAX
        TEST EAX,EAX
        JZ L10018fef
        MOVZX EAX,byte ptr [EDI]
        SHL EAX,0x4
        MOV dword ptr [EBP + -0x34],EAX
        CMP EAX,ESI
        JC L10018fd4
        MOV EAX,ESI
    L10018fd4:
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        PUSH dword ptr [EBP + -0x24]
        CALL rts_memcpy_1001b3f0
        PUSH EDI
        PUSH dword ptr [EBP + -0x2c]
        PUSH dword ptr [EBP + -0x38]
        CALL rts_profile_old_heap_free_1001e078
        ADD ESP,0x18
    L10018fef:
        MOV EBX,dword ptr [EBP + 0x8]
    L10018ff2:
        CMP dword ptr [EBP + -0x24],0x0
        JNZ L1001904b
        PUSH ESI
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapAlloc]
        MOV dword ptr [EBP + -0x24],EAX
        TEST EAX,EAX
        JZ L1001904b
        MOVZX EAX,byte ptr [EDI]
        SHL EAX,0x4
        MOV dword ptr [EBP + -0x34],EAX
        CMP EAX,ESI
        JC L1001901d
        MOV EAX,ESI
    L1001901d:
        PUSH EAX
        PUSH EBX
        PUSH dword ptr [EBP + -0x24]
        CALL rts_memcpy_1001b3f0
        PUSH EDI
        PUSH dword ptr [EBP + -0x2c]
        PUSH dword ptr [EBP + -0x38]
        CALL rts_profile_old_heap_free_1001e078
        ADD ESP,0x18
        JMP L1001904b
    L10019038:
        PUSH ESI
        PUSH EBX
        PUSH 0x0
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapReAlloc]
        MOV dword ptr [EBP + -0x24],EAX
    L1001904b:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL L1001907a
    L10019054:
        MOV EAX,dword ptr [EBP + -0x24]
        CMP EAX,EDI
        JNZ L100190c1
        CMP dword ptr [rts_profile_new_handler_mode_10058d54],EDI
        JZ L100190c1
        PUSH ESI
        CALL rts_callnewh
        POP ECX
        TEST EAX,EAX
        JNZ L10018f55
        JMP L100190bf
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EBX,dword ptr [EBP + 0x8]
    L1001907a:
        PUSH 0x9
        CALL rts_profile_unlock_1001a84d
        POP ECX
        XOR EDI,EDI
        RET
    L10019085:
        XOR EAX,EAX
        CMP ESI,-0x20
        JA L100190a8
        CMP ESI,EDI
        JNZ L10019093
        PUSH 0x1
        POP ESI
    L10019093:
        ADD ESI,0xf
        AND ESI,0xfffffff0
        PUSH ESI
        PUSH EBX
        PUSH EDI
        PUSH dword ptr [rts_profile_heap_handle_10059248]
        CALL dword ptr [HeapReAlloc]
    L100190a8:
        CMP EAX,EDI
        JNZ L100190c1
        CMP dword ptr [rts_profile_new_handler_mode_10058d54],EDI
        JZ L100190c1
        PUSH ESI
        CALL rts_callnewh
        POP ECX
        TEST EAX,EAX
        JNZ L10019085
    L100190bf:
        XOR EAX,EAX
    L100190c1:
        MOV ECX,dword ptr [EBP + -0x10]
        MOV dword ptr FS:[0x0],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
