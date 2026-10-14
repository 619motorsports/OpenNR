#include "ogl_exception_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x100619b0. See docs/graphics.md.
__declspec(naked) void __cdecl global_ogl_unwind_100619b0(void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EBX
        PUSH ESI
        PUSH EDI
        PUSH EBP
        PUSH 00h
        PUSH 00h
        PUSH offset loc_100619c8
        PUSH dword ptr [EBP + 08h]
        CALL native_ogl_unwind_100643d0
    loc_100619c8:
        POP EBP
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

// rend_ogl.dll 0x100619f2. See docs/graphics.md.
__declspec(naked) void __cdecl local_ogl_unwind_100619f2(void*, std::int32_t) {
    __asm {
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [ESP + 010h]
        PUSH EAX
        PUSH -02h
        PUSH offset guard_ogl_unwind_100619d0
        PUSH dword ptr FS:[00h]
        MOV dword ptr FS:[00h],ESP
    loc_10061a0f:
        MOV EAX,dword ptr [ESP + 020h]
        MOV EBX,dword ptr [EAX + 08h]
        MOV ESI,dword ptr [EAX + 0ch]
        CMP ESI,-01h
        JZ loc_10061a4c
        CMP ESI,dword ptr [ESP + 024h]
        JZ loc_10061a4c
        LEA ESI,[ESI + ESI*02h]
        MOV ECX,dword ptr [EBX + ESI*04h]
        MOV dword ptr [ESP + 08h],ECX
        MOV dword ptr [EAX + 0ch],ECX
        CMP dword ptr [EBX + ESI*04h + 04h],00h
        JNZ loc_10061a4a
        PUSH 0101h
        MOV EAX,dword ptr [EBX + ESI*04h + 08h]
        CALL notify_ogl_jump_10061a86
        CALL dword ptr [EBX + ESI*04h + 08h]
    loc_10061a4a:
        JMP loc_10061a0f
    loc_10061a4c:
        POP dword ptr FS:[00h]
        ADD ESP,0ch
        POP EDI
        POP ESI
        POP EBX
        RET
    }
}

// rend_ogl.dll 0x100619d0. See docs/graphics.md.
__declspec(naked) int __cdecl guard_ogl_unwind_100619d0(EXCEPTION_RECORD*, void*, CONTEXT*, void**) {
    __asm {
        MOV ECX,dword ptr [ESP + 04h]
        TEST dword ptr [ECX + 04h],06h
        MOV EAX,01h
        JZ loc_100619f1
        MOV EAX,dword ptr [ESP + 08h]
        MOV EDX,dword ptr [ESP + 010h]
        MOV dword ptr [EDX],EAX
        MOV EAX,03h
    loc_100619f1:
        RET
    }
}

// rend_ogl.dll 0x100643d0. See docs/graphics.md.
__declspec(naked) void __stdcall native_ogl_unwind_100643d0(void*, void*, EXCEPTION_RECORD*, void*) {
    __asm {
        JMP dword ptr [RtlUnwind]
    }
}

}
