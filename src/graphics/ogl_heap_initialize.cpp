#include "ogl_heap_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x1005f423. See docs/graphics.md.
__declspec(naked) int __cdecl initialize_ogl_heap_1005f423(int) {
    __asm {
        XOR EAX,EAX
        PUSH 00h
        CMP dword ptr [ESP + 08h],EAX
        PUSH 01000h
        SETZ AL
        PUSH EAX
        CALL dword ptr [HeapCreate]
        TEST EAX,EAX
        MOV dword ptr [ogl_heap_handle_101943e4],EAX
        JZ loc_1005f479
        CALL select_ogl_heap_mode_1005f2db
        CMP EAX,03h
        MOV dword ptr [ogl_heap_mode_101943e8],EAX
        JNZ loc_1005f45f
        PUSH 03f8h
        CALL initialize_ogl_small_heap_1006035e
        POP ECX
        JMP loc_1005f469
    loc_1005f45f:
        CMP EAX,02h
        JNZ loc_1005f47c
        CALL initialize_ogl_legacy_heap_10060ea5
    loc_1005f469:
        TEST EAX,EAX
        JNZ loc_1005f47c
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL dword ptr [HeapDestroy]
    loc_1005f479:
        XOR EAX,EAX
        _emit 0c3h
    loc_1005f47c:
        PUSH 01h
        POP EAX
        _emit 0c3h
    }
}

}
