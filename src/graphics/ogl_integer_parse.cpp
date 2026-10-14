#include "ogl_integer_runtime.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10062fa6. See docs/graphics.md.
__declspec(naked) std::int32_t __cdecl parse_ogl_integer_core_10062fa6(const char*, char**, int, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        SUB ESP,0ch
        PUSH EBX
        AND dword ptr [EBP - 08h],00h
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [EBP + 08h]
        MOV BL,byte ptr [EDI]
        LEA ESI,[EDI + 01h]
        MOV dword ptr [EBP - 04h],ESI
    loc_10062fbe:
        CMP dword ptr [ogl_multibyte_width_10072bac],01h
        JLE loc_10062fd6
        MOVZX EAX,BL
        PUSH 08h
        PUSH EAX
        CALL classify_ogl_character_1005d34b
        POP ECX
        POP ECX
        JMP loc_10062fe5
    loc_10062fd6:
        MOV ECX,dword ptr [ogl_character_types_100729a0]
        MOVZX EAX,BL
        MOV AL,byte ptr [ECX + EAX*02h]
        AND EAX,08h
    loc_10062fe5:
        TEST EAX,EAX
        JZ loc_10062fee
        MOV BL,byte ptr [ESI]
        INC ESI
        JMP loc_10062fbe
    loc_10062fee:
        CMP BL,02dh
        MOV dword ptr [EBP - 04h],ESI
        JNZ loc_10062ffc
        OR dword ptr [EBP + 014h],02h
        JMP loc_10063001
    loc_10062ffc:
        CMP BL,02bh
        JNZ loc_10063007
    loc_10063001:
        MOV BL,byte ptr [ESI]
        INC ESI
        MOV dword ptr [EBP - 04h],ESI
    loc_10063007:
        MOV EAX,dword ptr [EBP + 010h]
        TEST EAX,EAX
        JL loc_1006319b
        CMP EAX,01h
        JZ loc_1006319b
        CMP EAX,024h
        JG loc_1006319b
        PUSH 010h
        TEST EAX,EAX
        POP ECX
        JNZ loc_1006304f
        CMP BL,030h
        JZ loc_10063039
        MOV dword ptr [EBP + 010h],0ah
        JMP loc_1006306b
    loc_10063039:
        MOV AL,byte ptr [ESI]
        CMP AL,078h
        JZ loc_1006304c
        CMP AL,058h
        JZ loc_1006304c
        MOV dword ptr [EBP + 010h],08h
        JMP loc_1006306b
    loc_1006304c:
        MOV dword ptr [EBP + 010h],ECX
    loc_1006304f:
        CMP dword ptr [EBP + 010h],ECX
        JNZ loc_1006306b
        CMP BL,030h
        JNZ loc_1006306b
        MOV AL,byte ptr [ESI]
        CMP AL,078h
        JZ loc_10063063
        CMP AL,058h
        JNZ loc_1006306b
    loc_10063063:
        MOV BL,byte ptr [ESI + 01h]
        INC ESI
        INC ESI
        MOV dword ptr [EBP - 04h],ESI
    loc_1006306b:
        OR EAX,-01h
        XOR EDX,EDX
        DIV dword ptr [EBP + 010h]
        MOV EDI,0103h
        MOV dword ptr [EBP - 0ch],EAX
    loc_1006307b:
        CMP dword ptr [ogl_multibyte_width_10072bac],01h
        MOVZX ESI,BL
        JLE loc_10063093
        PUSH 04h
        PUSH ESI
        CALL classify_ogl_character_1005d34b
        POP ECX
        POP ECX
        JMP loc_1006309e
    loc_10063093:
        MOV EAX,dword ptr [ogl_character_types_100729a0]
        MOV AL,byte ptr [EAX + ESI*02h]
        AND EAX,04h
    loc_1006309e:
        TEST EAX,EAX
        JZ loc_100630aa
        MOVSX ECX,BL
        SUB ECX,030h
        JMP loc_100630dc
    loc_100630aa:
        CMP dword ptr [ogl_multibyte_width_10072bac],01h
        JLE loc_100630be
        PUSH EDI
        PUSH ESI
        CALL classify_ogl_character_1005d34b
        POP ECX
        POP ECX
        JMP loc_100630c9
    loc_100630be:
        MOV EAX,dword ptr [ogl_character_types_100729a0]
        MOV AX,word ptr [EAX + ESI*02h]
        AND EAX,EDI
    loc_100630c9:
        TEST EAX,EAX
        JZ loc_10063117
        MOVSX EAX,BL
        PUSH EAX
        CALL upper_ogl_character_10063fde
        POP ECX
        MOV ECX,EAX
        SUB ECX,037h
    loc_100630dc:
        CMP ECX,dword ptr [EBP + 010h]
        JNC loc_10063117
        MOV ESI,dword ptr [EBP - 08h]
        OR dword ptr [EBP + 014h],08h
        CMP ESI,dword ptr [EBP - 0ch]
        JC loc_10063101
        JNZ loc_100630fb
        OR EAX,-01h
        XOR EDX,EDX
        DIV dword ptr [EBP + 010h]
        CMP ECX,EDX
        JBE loc_10063101
    loc_100630fb:
        OR dword ptr [EBP + 014h],04h
        JMP loc_1006310a
    loc_10063101:
        IMUL ESI,dword ptr [EBP + 010h]
        ADD ESI,ECX
        MOV dword ptr [EBP - 08h],ESI
    loc_1006310a:
        MOV EAX,dword ptr [EBP - 04h]
        INC dword ptr [EBP - 04h]
        MOV BL,byte ptr [EAX]
        JMP loc_1006307b
    loc_10063117:
        MOV EAX,dword ptr [EBP + 014h]
        DEC dword ptr [EBP - 04h]
        MOV EBX,dword ptr [EBP + 0ch]
        TEST AL,08h
        JNZ loc_10063134
        TEST EBX,EBX
        JZ loc_1006312e
        MOV EAX,dword ptr [EBP + 08h]
        MOV dword ptr [EBP - 04h],EAX
    loc_1006312e:
        AND dword ptr [EBP - 08h],00h
        JMP loc_1006317f
    loc_10063134:
        TEST AL,04h
        MOV ESI,07fffffffh
        JNZ loc_10063158
        TEST AL,01h
        JNZ loc_1006317f
        AND EAX,02h
        JZ loc_1006314f
        CMP dword ptr [EBP - 08h],080000000h
        JA loc_10063158
    loc_1006314f:
        TEST EAX,EAX
        JNZ loc_1006317f
        CMP dword ptr [EBP - 08h],ESI
        JBE loc_1006317f
    loc_10063158:
        CALL ogl_error_pointer_100626b5
        TEST byte ptr [EBP + 014h],01h
        MOV dword ptr [EAX],022h
        JZ loc_1006316f
        OR dword ptr [EBP - 08h],-01h
        JMP loc_1006317f
    loc_1006316f:
        MOV EAX,dword ptr [EBP + 014h]
        AND AL,02h
        NEG AL
        SBB EAX,EAX
        NEG EAX
        ADD EAX,ESI
        MOV dword ptr [EBP - 08h],EAX
    loc_1006317f:
        TEST EBX,EBX
        JZ loc_10063188
        MOV EAX,dword ptr [EBP - 04h]
        MOV dword ptr [EBX],EAX
    loc_10063188:
        TEST byte ptr [EBP + 014h],02h
        JZ loc_10063196
        MOV EAX,dword ptr [EBP - 08h]
        NEG EAX
        MOV dword ptr [EBP - 08h],EAX
    loc_10063196:
        MOV EAX,dword ptr [EBP - 08h]
        JMP loc_100631a6
    loc_1006319b:
        MOV EAX,dword ptr [EBP + 0ch]
        TEST EAX,EAX
        JZ loc_100631a4
        MOV dword ptr [EAX],EDI
    loc_100631a4:
        XOR EAX,EAX
    loc_100631a6:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        _emit 0c3h
    }
}

}
