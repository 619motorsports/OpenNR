#include "ogl_heap_realloc.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native SEH frame requires MSVC x86.
#endif

namespace nr::graphics {
const OglTextScope ogl_realloc_scopes_10067450[2] = {
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&resize_ogl_crt_heap_1005aa8c) + 0x183},
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&resize_ogl_crt_heap_1005aa8c) + 0x2d3},
};

// 1005AA8C: 781 main bytes and two complete 17-byte native unwind entries.
__declspec(naked) void* __cdecl resize_ogl_crt_heap_1005aa8c(void*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -0x1
        PUSH offset ogl_realloc_scopes_10067450
        PUSH offset ogl_exception_handler_10061aa8
        MOV EAX,dword ptr FS:[0x0]
        PUSH EAX
        MOV dword ptr FS:[0x0],ESP
        SUB ESP,0x28
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EBX,dword ptr [EBP + 0x8]
        XOR EDI,EDI
        CMP EBX,EDI
        JNZ loc_1005aac6
        PUSH dword ptr [EBP + 0xc]
        CALL allocate_ogl_crt_heap_1005aea9
        POP ECX
        JMP loc_1005adac
    loc_1005aac6:
        MOV ESI,dword ptr [EBP + 0xc]
        CMP ESI,EDI
        JNZ loc_1005aad9
        PUSH EBX
        CALL free_ogl_crt_heap_100618c5
        POP ECX
        JMP loc_1005adaa
    loc_1005aad9:
        MOV EAX,[ogl_heap_mode_101943e8]
        CMP EAX,0x3
        JNZ loc_1005ac20
    loc_1005aae7:
        MOV dword ptr [EBP + -0x24],EDI
        CMP ESI,-0x20
        JA loc_1005abe4
        PUSH 0x9
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        MOV dword ptr [EBP + -0x4],EDI
        PUSH EBX
        CALL find_ogl_small_block_100603a6
        POP ECX
        MOV dword ptr [EBP + -0x28],EAX
        CMP EAX,EDI
        JZ loc_1005abb4
        CMP ESI,dword ptr [ogl_small_heap_limit_101943e0]
        JA loc_1005ab64
        PUSH ESI
        PUSH EBX
        PUSH EAX
        CALL resize_ogl_small_block_10060baf
        ADD ESP,0xc
        TEST EAX,EAX
        JZ loc_1005ab2c
        MOV dword ptr [EBP + -0x24],EBX
        JMP loc_1005ab64
    loc_1005ab2c:
        PUSH ESI
        CALL allocate_ogl_small_block_100606fa
        POP ECX
        MOV dword ptr [EBP + -0x24],EAX
        CMP EAX,EDI
        JZ loc_1005ab64
        MOV EAX,dword ptr [EBX + -0x4]
        DEC EAX
        MOV dword ptr [EBP + -0x20],EAX
        CMP EAX,ESI
        JC loc_1005ab47
        MOV EAX,ESI
    loc_1005ab47:
        PUSH EAX
        PUSH EBX
        PUSH dword ptr [EBP + -0x24]
        CALL copy_ogl_memory_10061590
        PUSH EBX
        CALL find_ogl_small_block_100603a6
        MOV dword ptr [EBP + -0x28],EAX
        PUSH EBX
        PUSH EAX
        CALL free_ogl_small_block_100603d1
        ADD ESP,0x18
    loc_1005ab64:
        CMP dword ptr [EBP + -0x24],EDI
        JNZ loc_1005abb4
        CMP ESI,EDI
        JNZ loc_1005ab73
        PUSH 0x1
        POP ESI
        MOV dword ptr [EBP + 0xc],ESI
    loc_1005ab73:
        ADD ESI,0xf
        AND ESI,0xfffffff0
        MOV dword ptr [EBP + 0xc],ESI
        PUSH ESI
        PUSH EDI
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL HeapAlloc
        MOV dword ptr [EBP + -0x24],EAX
        CMP EAX,EDI
        JZ loc_1005abb4
        MOV EAX,dword ptr [EBX + -0x4]
        DEC EAX
        MOV dword ptr [EBP + -0x20],EAX
        CMP EAX,ESI
        JC loc_1005ab9e
        MOV EAX,ESI
    loc_1005ab9e:
        PUSH EAX
        PUSH EBX
        PUSH dword ptr [EBP + -0x24]
        CALL copy_ogl_memory_10061590
        PUSH EBX
        PUSH dword ptr [EBP + -0x28]
        CALL free_ogl_small_block_100603d1
        ADD ESP,0x14
    loc_1005abb4:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL loc_1005ac17
        CMP dword ptr [EBP + -0x28],EDI
        JNZ loc_1005abe4
        CMP ESI,EDI
        JNZ loc_1005abc9
        PUSH 0x1
        POP ESI
    loc_1005abc9:
        ADD ESI,0xf
        AND ESI,0xfffffff0
        MOV dword ptr [EBP + 0xc],ESI
        PUSH ESI
        PUSH EBX
        PUSH EDI
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL HeapReAlloc
        MOV dword ptr [EBP + -0x24],EAX
    loc_1005abe4:
        MOV EAX,dword ptr [EBP + -0x24]
        CMP EAX,EDI
        JNZ loc_1005adac
        CMP dword ptr [ogl_malloc_retry_1017ab5c],EDI
        JZ loc_1005adac
        PUSH ESI
        CALL call_ogl_new_handler_10061572
        POP ECX
        TEST EAX,EAX
        JNZ loc_1005aae7
        JMP loc_1005adaa
    loc_1005ac0f:
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EBX,dword ptr [EBP + 0x8]
        XOR EDI,EDI
    loc_1005ac17:
        PUSH 0x9
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    loc_1005ac20:
        CMP EAX,0x2
        JNZ loc_1005ad70
        CMP ESI,-0x20
        JA loc_1005ac40
        CMP ESI,EDI
        JBE loc_1005ac3a
        ADD ESI,0xf
        AND ESI,0xfffffff0
        JMP loc_1005ac3d
    loc_1005ac3a:
        PUSH 0x10
        POP ESI
    loc_1005ac3d:
        MOV dword ptr [EBP + 0xc],ESI
    loc_1005ac40:
        MOV dword ptr [EBP + -0x24],EDI
        CMP ESI,-0x20
        JA loc_1005ad3f
        PUSH 0x9
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        MOV dword ptr [EBP + -0x4],0x1
        LEA EAX,[EBP + -0x2c]
        PUSH EAX
        LEA EAX,[EBP + -0x38]
        PUSH EAX
        PUSH EBX
        CALL find_ogl_legacy_block_10061101
        ADD ESP,0xc
        MOV EDI,EAX
        MOV dword ptr [EBP + -0x30],EDI
        TEST EDI,EDI
        JZ loc_1005ad23
        CMP ESI,dword ptr [ogl_legacy_small_limit_10074f24]
        JNC loc_1005acdd
        MOV EBX,ESI
        SHR EBX,0x4
        PUSH EBX
        PUSH EDI
        PUSH dword ptr [EBP + -0x2c]
        PUSH dword ptr [EBP + -0x38]
        CALL resize_ogl_legacy_block_100614c9
        ADD ESP,0x10
        TEST EAX,EAX
        JZ loc_1005aca2
        MOV EAX,dword ptr [EBP + 0x8]
        MOV dword ptr [EBP + -0x24],EAX
        JMP loc_1005acda
    loc_1005aca2:
        PUSH EBX
        CALL allocate_ogl_legacy_block_1006119d
        POP ECX
        MOV dword ptr [EBP + -0x24],EAX
        TEST EAX,EAX
        JZ loc_1005acda
        MOVZX EAX,byte ptr [EDI]
        SHL EAX,0x4
        MOV dword ptr [EBP + -0x34],EAX
        CMP EAX,ESI
        JC loc_1005acbf
        MOV EAX,ESI
    loc_1005acbf:
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        PUSH dword ptr [EBP + -0x24]
        CALL copy_ogl_memory_10061590
        PUSH EDI
        PUSH dword ptr [EBP + -0x2c]
        PUSH dword ptr [EBP + -0x38]
        CALL free_ogl_legacy_block_10061158
        ADD ESP,0x18
    loc_1005acda:
        MOV EBX,dword ptr [EBP + 0x8]
    loc_1005acdd:
        CMP dword ptr [EBP + -0x24],0x0
        JNZ loc_1005ad36
        PUSH ESI
        PUSH 0x0
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL HeapAlloc
        MOV dword ptr [EBP + -0x24],EAX
        TEST EAX,EAX
        JZ loc_1005ad36
        MOVZX EAX,byte ptr [EDI]
        SHL EAX,0x4
        MOV dword ptr [EBP + -0x34],EAX
        CMP EAX,ESI
        JC loc_1005ad08
        MOV EAX,ESI
    loc_1005ad08:
        PUSH EAX
        PUSH EBX
        PUSH dword ptr [EBP + -0x24]
        CALL copy_ogl_memory_10061590
        PUSH EDI
        PUSH dword ptr [EBP + -0x2c]
        PUSH dword ptr [EBP + -0x38]
        CALL free_ogl_legacy_block_10061158
        ADD ESP,0x18
        JMP loc_1005ad36
    loc_1005ad23:
        PUSH ESI
        PUSH EBX
        PUSH 0x0
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL HeapReAlloc
        MOV dword ptr [EBP + -0x24],EAX
    loc_1005ad36:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL loc_1005ad65
    loc_1005ad3f:
        MOV EAX,dword ptr [EBP + -0x24]
        CMP EAX,EDI
        JNZ loc_1005adac
        CMP dword ptr [ogl_malloc_retry_1017ab5c],EDI
        JZ loc_1005adac
        PUSH ESI
        CALL call_ogl_new_handler_10061572
        POP ECX
        TEST EAX,EAX
        JNZ loc_1005ac40
        JMP loc_1005adaa
    loc_1005ad5f:
        MOV ESI,dword ptr [EBP + 0xc]
        MOV EBX,dword ptr [EBP + 0x8]
    loc_1005ad65:
        PUSH 0x9
        CALL unlock_ogl_locale_1005b847
        POP ECX
        XOR EDI,EDI
        _emit 0c3h
    loc_1005ad70:
        XOR EAX,EAX
        CMP ESI,-0x20
        JA loc_1005ad93
        CMP ESI,EDI
        JNZ loc_1005ad7e
        PUSH 0x1
        POP ESI
    loc_1005ad7e:
        ADD ESI,0xf
        AND ESI,0xfffffff0
        PUSH ESI
        PUSH EBX
        PUSH EDI
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL HeapReAlloc
    loc_1005ad93:
        CMP EAX,EDI
        JNZ loc_1005adac
        CMP dword ptr [ogl_malloc_retry_1017ab5c],EDI
        JZ loc_1005adac
        PUSH ESI
        CALL call_ogl_new_handler_10061572
        POP ECX
        TEST EAX,EAX
        JNZ loc_1005ad70
    loc_1005adaa:
        XOR EAX,EAX
    loc_1005adac:
        MOV ECX,dword ptr [EBP + -0x10]
        MOV dword ptr FS:[0x0],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        _emit 0c3h
    }
}
}

