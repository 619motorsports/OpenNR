#include "ogl_texture_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10059555. See docs/graphics.md.
__declspec(naked) OglExitCallback __cdecl append_ogl_exit_callback_10059555(OglExitCallback) {
    __asm {
        PUSH ESI
        CALL lock_ogl_exit_list_10059a2e
        PUSH dword ptr [ogl_exit_list_begin_10195530]
        CALL size_ogl_crt_heap_1005adbb
        MOV EDX,dword ptr [ogl_exit_list_begin_10195530]
        POP ECX
        MOV ECX,dword ptr [ogl_exit_list_current_1019552c]
        MOV ESI,ECX
        SUB ESI,EDX
        ADD ESI,04h
        CMP EAX,ESI
        JNC loc_100595bb
        PUSH EDX
        CALL size_ogl_crt_heap_1005adbb
        ADD EAX,010h
        PUSH EAX
        PUSH dword ptr [ogl_exit_list_begin_10195530]
        CALL resize_ogl_crt_heap_1005aa8c
        ADD ESP,0ch
        TEST EAX,EAX
        JNZ loc_1005959e
        XOR ESI,ESI
        JMP loc_100595ca
    loc_1005959e:
        MOV ECX,dword ptr [ogl_exit_list_current_1019552c]
        SUB ECX,dword ptr [ogl_exit_list_begin_10195530]
        MOV [ogl_exit_list_begin_10195530],EAX
        SAR ECX,02h
        LEA ECX,[EAX + ECX*04h]
        MOV dword ptr [ogl_exit_list_current_1019552c],ECX
    loc_100595bb:
        MOV EAX,dword ptr [ESP + 08h]
        MOV dword ptr [ECX],EAX
        ADD dword ptr [ogl_exit_list_current_1019552c],04h
        MOV ESI,EAX
    loc_100595ca:
        CALL unlock_ogl_exit_list_10059a37
        MOV EAX,ESI
        POP ESI
        RET
    }
}

// rend_ogl.dll 0x10059a2e. See docs/graphics.md.
__declspec(naked) void __cdecl lock_ogl_exit_list_10059a2e() {
    __asm {
        PUSH 0dh
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        _emit 0c3h
    }
}

// rend_ogl.dll 0x10059a37. See docs/graphics.md.
__declspec(naked) void __cdecl unlock_ogl_exit_list_10059a37() {
    __asm {
        PUSH 0dh
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    }
}

}
