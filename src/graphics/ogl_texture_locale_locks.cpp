#include "ogl_texture_runtime.h"
#include <Windows.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

static_assert(sizeof(CRITICAL_SECTION) == 0x18);

// rend_ogl.dll 0x1005b7e6. See docs/graphics.md.
__declspec(naked) void __cdecl lock_ogl_locale_1005b7e6(int) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,dword ptr [EBP + 08h]
        PUSH ESI
        CMP dword ptr [EAX*04h + ogl_lock_table_100728a0],00h
        LEA ESI,[EAX*04h + ogl_lock_table_100728a0]
        JNZ loc_1005b83c
        PUSH EDI
        PUSH 018h
        CALL allocate_ogl_crt_heap_1005aea9
        MOV EDI,EAX
        POP ECX
        TEST EDI,EDI
        JNZ loc_1005b815
        PUSH 011h
        CALL fatal_ogl_crt_error_1005a5ba
        POP ECX
    loc_1005b815:
        PUSH 011h
        CALL lock_ogl_locale_1005b7e6
        CMP dword ptr [ESI],00h
        POP ECX
        PUSH EDI
        JNZ loc_1005b82d
        CALL dword ptr [InitializeCriticalSection]
        MOV dword ptr [ESI],EDI
        JMP loc_1005b833
    loc_1005b82d:
        CALL free_ogl_crt_heap_100618c5
        POP ECX
    loc_1005b833:
        PUSH 011h
        CALL unlock_ogl_locale_1005b847
        POP ECX
        POP EDI
    loc_1005b83c:
        PUSH dword ptr [ESI]
        CALL dword ptr [EnterCriticalSection]
        POP ESI
        POP EBP
        RET
    }
}

// rend_ogl.dll 0x1005b847. See docs/graphics.md.
__declspec(naked) void __cdecl unlock_ogl_locale_1005b847(int) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,dword ptr [EBP + 08h]
        PUSH dword ptr [EAX*04h + ogl_lock_table_100728a0]
        CALL dword ptr [LeaveCriticalSection]
        POP EBP
        RET
    }
}

}
