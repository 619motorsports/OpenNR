#include "ogl_exception_runtime.h"
#include "core/crt_seh.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10061aa8. See docs/graphics.md.
__declspec(naked) int __cdecl ogl_exception_handler_10061aa8(EXCEPTION_RECORD*, void*, CONTEXT*, void*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,08h
        PUSH EBX
        PUSH ESI
        PUSH EDI
        PUSH EBP
        CLD
        MOV EBX,dword ptr [EBP + 0ch]
        MOV EAX,dword ptr [EBP + 08h]
        TEST dword ptr [EAX + 04h],06h
        JNZ loc_10061b48
        MOV dword ptr [EBP + -08h],EAX
        MOV EAX,dword ptr [EBP + 010h]
        MOV dword ptr [EBP + -04h],EAX
        LEA EAX,[EBP + -08h]
        MOV dword ptr [EBX + -04h],EAX
        MOV ESI,dword ptr [EBX + 0ch]
        MOV EDI,dword ptr [EBX + 08h]
    loc_10061adb:
        CMP ESI,-01h
        JZ loc_10061b41
        LEA ECX,[ESI + ESI*02h]
        CMP dword ptr [EDI + ECX*04h + 04h],00h
        JZ loc_10061b2f
        PUSH ESI
        PUSH EBP
        LEA EBP,[EBX + 010h]
        CALL dword ptr [EDI + ECX*04h + 04h]
        POP EBP
        POP ESI
        MOV EBX,dword ptr [EBP + 0ch]
        OR EAX,EAX
        JZ loc_10061b2f
        JS loc_10061b3a
        MOV EDI,dword ptr [EBX + 08h]
        PUSH EBX
        CALL nr2003::core::_global_unwind2
        ADD ESP,04h
        LEA EBP,[EBX + 010h]
        PUSH ESI
        PUSH EBX
        CALL local_ogl_unwind_100619f2
        ADD ESP,08h
        LEA ECX,[ESI + ESI*02h]
        PUSH 01h
        MOV EAX,dword ptr [EDI + ECX*04h + 08h]
        CALL notify_ogl_jump_10061a86
        MOV EAX,dword ptr [EDI + ECX*04h]
        MOV dword ptr [EBX + 0ch],EAX
        CALL dword ptr [EDI + ECX*04h + 08h]
    loc_10061b2f:
        MOV EDI,dword ptr [EBX + 08h]
        LEA ECX,[ESI + ESI*02h]
        MOV ESI,dword ptr [EDI + ECX*04h]
        JMP loc_10061adb
    loc_10061b3a:
        MOV EAX,00h
        JMP loc_10061b5d
    loc_10061b41:
        MOV EAX,01h
        JMP loc_10061b5d
    loc_10061b48:
        PUSH EBP
        LEA EBP,[EBX + 010h]
        PUSH -01h
        PUSH EBX
        CALL local_ogl_unwind_100619f2
        ADD ESP,08h
        POP EBP
        MOV EAX,01h
    loc_10061b5d:
        POP EBP
        POP EDI
        POP ESI
        POP EBX
        MOV ESP,EBP
        POP EBP
        RET
    }
}

}
