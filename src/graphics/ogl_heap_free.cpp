#include "ogl_heap_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

const OglTextScope ogl_heap_free_scopes_10067990[2] = {
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&free_ogl_crt_heap_100618c5) + 0x6a},
    {-1, nullptr, reinterpret_cast<const unsigned char*>(&free_ogl_crt_heap_100618c5) + 0xc2},
};

// rend_ogl.dll 0x100618c5; includes both original inline finally entries.
__declspec(naked) void __cdecl free_ogl_crt_heap_100618c5(void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH -01h
        PUSH offset ogl_heap_free_scopes_10067990
        PUSH offset ogl_exception_handler_10061aa8
        MOV EAX,FS:[00h]
        PUSH EAX
        MOV dword ptr FS:[00h],ESP
        SUB ESP,018h
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV ESI,dword ptr [EBP + 08h]
        TEST ESI,ESI
        JZ loc_1006199f
        MOV EAX,dword ptr [ogl_heap_mode_101943e8]
        CMP EAX,03h
        JNZ loc_10061938
        PUSH 09h
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        AND dword ptr [EBP - 04h],00h
        PUSH ESI
        CALL find_ogl_small_block_100603a6
        POP ECX
        MOV dword ptr [EBP - 01ch],EAX
        TEST EAX,EAX
        JZ loc_10061920
        PUSH ESI
        PUSH EAX
        CALL free_ogl_small_block_100603d1
        POP ECX
        POP ECX
    loc_10061920:
        OR dword ptr [EBP - 04h],-01h
        CALL loc_1006192f
        CMP dword ptr [EBP - 01ch],00h
        JMP loc_10061980
    loc_1006192f:
        PUSH 09h
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    loc_10061938:
        CMP EAX,02h
        JNZ loc_10061990
        PUSH 09h
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        MOV dword ptr [EBP - 04h],01h
        LEA EAX,[EBP - 020h]
        PUSH EAX
        LEA EAX,[EBP - 028h]
        PUSH EAX
        PUSH ESI
        CALL find_ogl_legacy_block_10061101
        ADD ESP,0ch
        MOV dword ptr [EBP - 024h],EAX
        TEST EAX,EAX
        JZ loc_10061973
        PUSH EAX
        PUSH dword ptr [EBP - 020h]
        PUSH dword ptr [EBP - 028h]
        CALL free_ogl_legacy_block_10061158
        ADD ESP,0ch
    loc_10061973:
        OR dword ptr [EBP - 04h],-01h
        CALL loc_10061987
        CMP dword ptr [EBP - 024h],00h
    loc_10061980:
        JNZ loc_1006199f
        PUSH dword ptr [EBP + 08h]
        JMP loc_10061991
    loc_10061987:
        PUSH 09h
        CALL unlock_ogl_locale_1005b847
        POP ECX
        _emit 0c3h
    loc_10061990:
        PUSH ESI
    loc_10061991:
        PUSH 00h
        PUSH dword ptr [ogl_heap_handle_101943e4]
        CALL dword ptr [HeapFree]
    loc_1006199f:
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
