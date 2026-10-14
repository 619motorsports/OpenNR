#include "ogl_heap_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

const OglTextScope ogl_heap_allocate_scopes_10067480[2] = {
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&allocate_ogl_heap_block_1005aee7) + 0x67},
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&allocate_ogl_heap_block_1005aee7) + 0xc3},
};

// rend_ogl.dll 0x1005aee7; includes both original inline finally entries.
__declspec(naked) void* __cdecl allocate_ogl_heap_block_1005aee7(std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -01h
        PUSH offset ogl_heap_allocate_scopes_10067480
        PUSH offset ogl_exception_handler_10061aa8
        MOV EAX,FS:[00h]
        PUSH EAX
        MOV dword ptr FS:[00h],ESP
        SUB ESP,0ch
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [ogl_heap_mode_101943e8]
        CMP EAX,03h
        JNZ loc_1005af57
        MOV ESI,dword ptr [EBP + 08h]
        CMP ESI,dword ptr [ogl_small_heap_limit_101943e0]
        JA loc_1005afb6
        PUSH 09h
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        AND dword ptr [EBP - 04h],00h
        PUSH ESI
        CALL allocate_ogl_small_block_100606fa
        POP ECX
        MOV dword ptr [EBP - 01ch],EAX
        OR dword ptr [EBP - 04h],-01h
        CALL loc_1005af4e
        MOV EAX,dword ptr [EBP - 01ch]
        TEST EAX,EAX
        JZ loc_1005afb6
        JMP loc_1005afd4
    loc_1005af4e:
        PUSH 09h
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    loc_1005af57:
        CMP EAX,02h
        JNZ loc_1005afb6
        MOV EAX,dword ptr [EBP + 08h]
        TEST EAX,EAX
        JZ loc_1005af6b
        LEA ESI,[EAX + 0fh]
        AND ESI,-010h
        JMP loc_1005af6e
    loc_1005af6b:
        PUSH 010h
        POP ESI
    loc_1005af6e:
        MOV dword ptr [EBP + 08h],ESI
        CMP ESI,dword ptr [ogl_legacy_small_limit_10074f24]
        JA loc_1005afa7
        PUSH 09h
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        MOV dword ptr [EBP - 04h],01h
        MOV EAX,ESI
        SHR EAX,04h
        PUSH EAX
        CALL allocate_ogl_legacy_block_1006119d
        POP ECX
        MOV dword ptr [EBP - 01ch],EAX
        OR dword ptr [EBP - 04h],-01h
        CALL loc_1005afad
        MOV EAX,dword ptr [EBP - 01ch]
        TEST EAX,EAX
        JNZ loc_1005afd4
    loc_1005afa7:
        PUSH ESI
        JMP loc_1005afc6
    loc_1005afaa:
        MOV ESI,dword ptr [EBP + 08h]
    loc_1005afad:
        PUSH 09h
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    loc_1005afb6:
        MOV EAX,dword ptr [EBP + 08h]
        TEST EAX,EAX
        JNZ loc_1005afc0
        PUSH 01h
        POP EAX
    loc_1005afc0:
        ADD EAX,0fh
        AND AL,0f0h
        PUSH EAX
    loc_1005afc6:
        PUSH 00h
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL dword ptr [HeapAlloc]
    loc_1005afd4:
        MOV ECX,dword ptr [EBP - 010h]
        MOV dword ptr FS:[00h],ECX
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        _emit 0c3h
    }
}

}
