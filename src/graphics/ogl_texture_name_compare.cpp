#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x100641f0. See docs/graphics.md.
__declspec(naked) int __cdecl compare_ogl_name_100641f0(const char*, const char*) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EDI
        PUSH ESI
        PUSH EBX
        MOV ESI,dword ptr [EBP + 0ch]
        MOV EDI,dword ptr [EBP + 08h]
        // MSVC discards negative symbol displacements. Keep the native address without another owner.
        LEA EAX,[ogl_locale_lcid_1017ab9c]
        LEA EAX,[EAX - 08h]
        CMP dword ptr [EAX + 08h],00h
        JNZ loc_10064243
        MOV AL,0ffh
        MOV EDI,EDI
    loc_1006420c:
        OR AL,AL
        JZ loc_1006423e
        MOV AL,byte ptr [ESI]
        INC ESI
        MOV AH,byte ptr [EDI]
        INC EDI
        // CMP AH,AL: retain the original register encoding.
        _emit 038h
        _emit 0c4h
        JZ loc_1006420c
        SUB AL,041h
        CMP AL,01ah
        SBB CL,CL
        AND CL,020h
        ADD AL,CL
        ADD AL,041h
        // XCHG AL,AH.
        _emit 086h
        _emit 0e0h
        SUB AL,041h
        CMP AL,01ah
        SBB CL,CL
        AND CL,020h
        ADD AL,CL
        ADD AL,041h
        // CMP AL,AH.
        _emit 038h
        _emit 0e0h
        JZ loc_1006420c
        SBB AL,AL
        SBB AL,0ffh
    loc_1006423e:
        MOVSX EAX,AL
        JMP loc_100642bb
    loc_10064243:
        LOCK INC dword ptr [ogl_locale_readers_1019419c]
        CMP dword ptr [ogl_locale_writers_10194198],00h
        JG loc_10064257
        PUSH 00h
        JMP loc_1006426c
    loc_10064257:
        LOCK DEC dword ptr [ogl_locale_readers_1019419c]
        PUSH 013h
        CALL lock_ogl_locale_1005b7e6
        MOV dword ptr [ESP],01h
    loc_1006426c:
        MOV EAX,0ffh
        XOR EBX,EBX
        NOP
    loc_10064274:
        OR AL,AL
        JZ loc_1006429f
        MOV AL,byte ptr [ESI]
        INC ESI
        MOV BL,byte ptr [EDI]
        INC EDI
        // CMP AL,BL.
        _emit 038h
        _emit 0d8h
        JZ loc_10064274
        PUSH EAX
        PUSH EBX
        CALL lower_ogl_character_1005f889
        MOV EBX,EAX
        ADD ESP,04h
        CALL lower_ogl_character_1005f889
        ADD ESP,04h
        // CMP BL,AL.
        _emit 038h
        _emit 0c3h
        JZ loc_10064274
        SBB EAX,EAX
        SBB EAX,-01h
    loc_1006429f:
        MOV EBX,EAX
        POP EAX
        OR EAX,EAX
        JNZ loc_100642af
        LOCK DEC dword ptr [ogl_locale_readers_1019419c]
        JMP loc_100642b9
    loc_100642af:
        PUSH 013h
        CALL unlock_ogl_locale_1005b847
        ADD ESP,04h
    loc_100642b9:
        MOV EAX,EBX
    loc_100642bb:
        POP EBX
        POP ESI
        POP EDI
        LEAVE
        RET
    }
}

// rend_ogl.dll 0x1005f889. See docs/graphics.md.
__declspec(naked) int __cdecl lower_ogl_character_1005f889(int) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        CMP dword ptr [ogl_locale_lcid_1017ab9c],00h
        PUSH EBX
        PUSH ESI
        PUSH EDI
        JNZ loc_1005f8b6
        MOV EAX,dword ptr [EBP + 08h]
        CMP EAX,041h
        JL loc_1005f94f
        CMP EAX,05ah
        JG loc_1005f94f
        ADD EAX,020h
        JMP loc_1005f94f
    loc_1005f8b6:
        MOV EBX,dword ptr [EBP + 08h]
        MOV EDI,0100h
        PUSH 01h
        CMP EBX,EDI
        POP ESI
        JGE loc_1005f8ea
        CMP dword ptr [ogl_multibyte_width_10072bac],ESI
        JLE loc_1005f8d8
        PUSH ESI
        PUSH EBX
        CALL classify_ogl_character_1005d34b
        POP ECX
        POP ECX
        JMP loc_1005f8e2
    loc_1005f8d8:
        MOV EAX,[ogl_character_types_100729a0]
        MOV AL,byte ptr [EAX + EBX*02h]
        AND EAX,ESI
    loc_1005f8e2:
        TEST EAX,EAX
        JNZ loc_1005f8ea
    loc_1005f8e6:
        MOV EAX,EBX
        JMP loc_1005f94f
    loc_1005f8ea:
        MOV EDX,dword ptr [ogl_character_types_100729a0]
        MOV EAX,EBX
        SAR EAX,08h
        MOVZX ECX,AL
        TEST byte ptr [EDX + ECX*02h + 01h],080h
        JZ loc_1005f90e
        AND byte ptr [EBP + 0ah],00h
        PUSH 02h
        MOV byte ptr [EBP + 08h],AL
        MOV byte ptr [EBP + 09h],BL
        POP EAX
        JMP loc_1005f917
    loc_1005f90e:
        AND byte ptr [EBP + 09h],00h
        MOV byte ptr [EBP + 08h],BL
        MOV EAX,ESI
    loc_1005f917:
        PUSH ESI
        PUSH 00h
        LEA ECX,[EBP + -04h]
        PUSH 03h
        PUSH ECX
        PUSH EAX
        LEA EAX,[EBP + 08h]
        PUSH EAX
        PUSH EDI
        PUSH dword ptr [ogl_locale_lcid_1017ab9c]
        CALL map_ogl_characters_10063234
        ADD ESP,020h
        TEST EAX,EAX
        JZ loc_1005f8e6
        CMP EAX,ESI
        JNZ loc_1005f942
        MOVZX EAX,byte ptr [EBP + -04h]
        JMP loc_1005f94f
    loc_1005f942:
        MOVZX EAX,byte ptr [EBP + -03h]
        MOVZX ECX,byte ptr [EBP + -04h]
        SHL EAX,08h
        OR EAX,ECX
    loc_1005f94f:
        POP EDI
        POP ESI
        POP EBX
        LEAVE
        RET
    }
}

}
