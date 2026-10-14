#include "ogl_heap_size.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native SEH frame requires MSVC x86.
#endif

namespace nr::graphics {
const OglTextScope ogl_heap_size_scopes_10067468[2] = {
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&size_ogl_crt_heap_1005adbb) + 0x67},
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&size_ogl_crt_heap_1005adbb) + 0xe2},
};

// 1005ADBB: 214 main bytes and two complete 12-byte native unwind entries.
__declspec(naked) std::uint32_t __cdecl size_ogl_crt_heap_1005adbb(const void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -0x1
        PUSH offset ogl_heap_size_scopes_10067468
        PUSH offset ogl_exception_handler_10061aa8
        MOV EAX,dword ptr FS:[0x0]
        PUSH EAX
        MOV dword ptr FS:[0x0],ESP
        SUB ESP,0x1c
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,[ogl_heap_mode_101943e8]
        CMP EAX,0x3
        JNZ loc_1005ae2e
        PUSH 0x9
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        AND dword ptr [EBP + -0x4],0x0
        MOV ESI,dword ptr [EBP + 0x8]
        PUSH ESI
        CALL find_ogl_small_block_100603a6
        POP ECX
        MOV dword ptr [EBP + -0x1c],EAX
        TEST EAX,EAX
        JZ loc_1005ae10
        MOV ESI,dword ptr [ESI + -0x4]
        SUB ESI,0x9
        MOV dword ptr [EBP + -0x20],ESI
        JMP loc_1005ae13
    loc_1005ae10:
        MOV ESI,dword ptr [EBP + -0x20]
    loc_1005ae13:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL loc_1005ae25
        CMP dword ptr [EBP + -0x1c],0x0
        JMP loc_1005ae77
    loc_1005ae22:
        MOV ESI,dword ptr [EBP + -0x20]
    loc_1005ae25:
        PUSH 0x9
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    loc_1005ae2e:
        CMP EAX,0x2
        JNZ loc_1005ae79
        PUSH 0x9
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        MOV dword ptr [EBP + -0x4],0x1
        LEA EAX,[EBP + -0x24]
        PUSH EAX
        LEA EAX,[EBP + -0x2c]
        PUSH EAX
        PUSH dword ptr [EBP + 0x8]
        CALL find_ogl_legacy_block_10061101
        ADD ESP,0xc
        MOV dword ptr [EBP + -0x28],EAX
        TEST EAX,EAX
        JZ loc_1005ae67
        MOVZX ESI,byte ptr [EAX]
        SHL ESI,0x4
        MOV dword ptr [EBP + -0x20],ESI
        JMP loc_1005ae6a
    loc_1005ae67:
        MOV ESI,dword ptr [EBP + -0x20]
    loc_1005ae6a:
        OR dword ptr [EBP + -0x4],0xffffffff
        CALL loc_1005aea0
        CMP dword ptr [EBP + -0x28],0x0
    loc_1005ae77:
        JNZ loc_1005ae8c
    loc_1005ae79:
        PUSH dword ptr [EBP + 0x8]
        PUSH 0x0
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL HeapSize
        MOV ESI,EAX
    loc_1005ae8c:
        MOV EAX,ESI
        MOV ECX,dword ptr [EBP + -0x10]
        MOV dword ptr FS:[0x0],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        _emit 0c3h
    loc_1005ae9d:
        MOV ESI,dword ptr [EBP + -0x20]
    loc_1005aea0:
        PUSH 0x9
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    }
}
}

