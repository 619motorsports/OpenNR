#include "ogl_integer_runtime.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

// rend_ogl.dll 0x10063fde. See docs/graphics.md.
__declspec(naked) int __cdecl upper_ogl_character_10063fde(int) {
    __asm {
        PUSH EBX
        XOR EBX,EBX
        CMP dword ptr [ogl_locale_lcid_1017ab9c],EBX
        JNZ loc_10063ffc
        MOV EAX,dword ptr [ESP + 08h]
        CMP EAX,061h
        JL loc_1006404b
        CMP EAX,07ah
        JG loc_1006404b
        SUB EAX,020h
        POP EBX
        _emit 0c3h
    loc_10063ffc:
        PUSH ESI
        MOV ESI,offset ogl_locale_readers_1019419c
        PUSH EDI
        PUSH ESI
        CALL dword ptr [InterlockedIncrement]
        CMP dword ptr [ogl_locale_writers_10194198],EBX
        MOV EDI,dword ptr [InterlockedDecrement]
        JZ loc_10064026
        PUSH ESI
        CALL EDI
        PUSH 013h
        CALL lock_ogl_locale_1005b7e6
        POP ECX
        PUSH 01h
        POP EBX
    loc_10064026:
        PUSH dword ptr [ESP + 010h]
        CALL upper_ogl_character_private_1006404d
        TEST EBX,EBX
        POP ECX
        MOV dword ptr [ESP + 010h],EAX
        JZ loc_10064042
        PUSH 013h
        CALL unlock_ogl_locale_1005b847
        POP ECX
        JMP loc_10064045
    loc_10064042:
        PUSH ESI
        CALL EDI
    loc_10064045:
        MOV EAX,dword ptr [ESP + 010h]
        POP EDI
        POP ESI
    loc_1006404b:
        POP EBX
        _emit 0c3h
    }
}

// rend_ogl.dll 0x1006404d. See docs/graphics.md.
__declspec(naked) int __cdecl upper_ogl_character_private_1006404d(int) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH ECX
        CMP dword ptr [ogl_locale_lcid_1017ab9c],00h
        PUSH EBX
        JNZ loc_10064078
        MOV EAX,dword ptr [EBP + 08h]
        CMP EAX,061h
        JL loc_10064116
        CMP EAX,07ah
        JG loc_10064116
        SUB EAX,020h
        JMP loc_10064116
    loc_10064078:
        MOV EBX,dword ptr [EBP + 08h]
        CMP EBX,0100h
        JGE loc_100640ab
        CMP dword ptr [ogl_multibyte_width_10072bac],01h
        JLE loc_10064098
        PUSH 02h
        PUSH EBX
        CALL classify_ogl_character_1005d34b
        POP ECX
        POP ECX
        JMP loc_100640a3
    loc_10064098:
        MOV EAX,dword ptr [ogl_character_types_100729a0]
        MOV AL,byte ptr [EAX + EBX*02h]
        AND EAX,02h
    loc_100640a3:
        TEST EAX,EAX
        JNZ loc_100640ab
    loc_100640a7:
        MOV EAX,EBX
        JMP loc_10064116
    loc_100640ab:
        MOV EDX,dword ptr [ogl_character_types_100729a0]
        MOV EAX,EBX
        SAR EAX,08h
        MOVZX ECX,AL
        TEST byte ptr [EDX + ECX*02h + 01h],080h
        JZ loc_100640ce
        AND byte ptr [EBP + 0ah],00h
        MOV byte ptr [EBP + 08h],AL
        MOV byte ptr [EBP + 09h],BL
        PUSH 02h
        JMP loc_100640d7
    loc_100640ce:
        AND byte ptr [EBP + 09h],00h
        MOV byte ptr [EBP + 08h],BL
        PUSH 01h
    loc_100640d7:
        POP EAX
        LEA ECX,[EBP - 04h]
        PUSH 01h
        PUSH 00h
        PUSH 03h
        PUSH ECX
        PUSH EAX
        LEA EAX,[EBP + 08h]
        PUSH EAX
        PUSH 0200h
        PUSH dword ptr [ogl_locale_lcid_1017ab9c]
        CALL map_ogl_characters_10063234
        ADD ESP,020h
        TEST EAX,EAX
        JZ loc_100640a7
        CMP EAX,01h
        JNZ loc_10064109
        MOVZX EAX,byte ptr [EBP - 04h]
        JMP loc_10064116
    loc_10064109:
        MOVZX EAX,byte ptr [EBP - 03h]
        MOVZX ECX,byte ptr [EBP - 04h]
        SHL EAX,08h
        OR EAX,ECX
    loc_10064116:
        POP EBX
        LEAVE
        _emit 0c3h
    }
}

}
