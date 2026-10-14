#include "ogl_texture_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x1005d34b. See docs/graphics.md.
__declspec(naked) std::uint32_t __cdecl classify_ogl_character_1005d34b(int, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        MOV EAX,dword ptr [EBP + 08h]
        LEA ECX,[EAX + 01h]
        CMP ECX,0100h
        JA loc_1005d369
        MOV ECX,dword ptr [ogl_character_types_100729a0]
        MOVZX EAX,word ptr [ECX + EAX*02h]
        JMP loc_1005d3bb
    loc_1005d369:
        MOV ECX,EAX
        PUSH ESI
        MOV ESI,dword ptr [ogl_character_types_100729a0]
        SAR ECX,08h
        MOVZX EDX,CL
        TEST byte ptr [ESI + EDX*02h + 01h],080h
        POP ESI
        JZ loc_1005d38e
        AND byte ptr [EBP + -02h],00h
        MOV byte ptr [EBP + -04h],CL
        MOV byte ptr [EBP + -03h],AL
        PUSH 02h
        JMP loc_1005d397
    loc_1005d38e:
        AND byte ptr [EBP + -03h],00h
        MOV byte ptr [EBP + -04h],AL
        PUSH 01h
    loc_1005d397:
        POP EAX
        LEA ECX,[EBP + 0ah]
        PUSH 01h
        PUSH 00h
        PUSH 00h
        PUSH ECX
        PUSH EAX
        LEA EAX,[EBP + -04h]
        PUSH EAX
        PUSH 01h
        CALL classify_ogl_text_100624f9
        ADD ESP,01ch
        TEST EAX,EAX
        JNZ loc_1005d3b7
        LEAVE
        RET
    loc_1005d3b7:
        MOVZX EAX,word ptr [EBP + 0ah]
    loc_1005d3bb:
        AND EAX,dword ptr [EBP + 0ch]
        LEAVE
        RET
    }
}

}
