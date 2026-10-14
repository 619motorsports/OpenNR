#include "ogl_texture_runtime.h"
#include <Windows.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x1005b751. See docs/graphics.md.
__declspec(naked) void __cdecl initialize_ogl_locks_1005b751() {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [InitializeCriticalSection]
        PUSH dword ptr [ogl_lock_table_100728a0 + 044h]
        CALL ESI
        PUSH dword ptr [ogl_lock_table_100728a0 + 034h]
        CALL ESI
        PUSH dword ptr [ogl_lock_table_100728a0 + 024h]
        CALL ESI
        PUSH dword ptr [ogl_lock_table_100728a0 + 004h]
        CALL ESI
        POP ESI
        _emit 0c3h
    }
}

// rend_ogl.dll 0x1005b77a. See docs/graphics.md.
__declspec(naked) void __cdecl destroy_ogl_locks_1005b77a() {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [DeleteCriticalSection]
        MOV ESI,offset ogl_lock_table_100728a0
    loc_1005b787:
        MOV EAX,dword ptr [ESI]
        TEST EAX,EAX
        JZ loc_1005b7b8
        CMP ESI,offset ogl_lock_table_100728a0 + 044h
        JZ loc_1005b7b8
        CMP ESI,offset ogl_lock_table_100728a0 + 034h
        JZ loc_1005b7b8
        CMP ESI,offset ogl_lock_table_100728a0 + 024h
        JZ loc_1005b7b8
        CMP ESI,offset ogl_lock_table_100728a0 + 004h
        JZ loc_1005b7b8
        PUSH EAX
        CALL EDI
        PUSH dword ptr [ESI]
        CALL free_ogl_crt_heap_100618c5
        POP ECX
    loc_1005b7b8:
        ADD ESI,04h
        CMP ESI,offset ogl_lock_table_100728a0 + 0c0h
        JL loc_1005b787
        PUSH dword ptr [ogl_lock_table_100728a0 + 024h]
        CALL EDI
        PUSH dword ptr [ogl_lock_table_100728a0 + 034h]
        CALL EDI
        PUSH dword ptr [ogl_lock_table_100728a0 + 044h]
        CALL EDI
        PUSH dword ptr [ogl_lock_table_100728a0 + 004h]
        CALL EDI
        POP EDI
        POP ESI
        _emit 0c3h
    }
}

}
