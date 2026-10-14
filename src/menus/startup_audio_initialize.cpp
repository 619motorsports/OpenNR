#include "startup_audio.h"

namespace nr2003::menus {

__declspec(naked) void __cdecl initialize_sound_banks_005568f0() {
    __asm {
        PUSH EBX
        PUSH ESI
        MOV ESI,offset sound_banks_00bf9810
        MOV EBX,05h
    label_5568fc:
        PUSH offset initialize_sound_sample_005578d0
        PUSH 020h
        PUSH 0bdh
        PUSH ESI
        CALL construct_sound_sample_array_00401fc0
        LEA EAX,[ESI + 017a0h]
        MOV ECX,ESI
        MOV EDX,020h
        MOV dword ptr [EAX + 080h],00h
    label_556925:
        MOV dword ptr [EAX],ECX
        ADD EAX,04h
        ADD ECX,0bdh
        DEC EDX
        JNZ label_556925
        ADD ESI,01880h
        DEC EBX
        JNZ label_5568fc
        POP ESI
        POP EBX
        RET
    }
}

__declspec(naked) void __cdecl initialize_engine_sound_bank_00556990() {
    __asm {
        PUSH ESI
        PUSH EDI
        MOV EAX,offset engine_sound_bank_00bf7268 + 06ch
        MOV EDI,020h
        MOV ESI,03h
        XOR ECX,ECX
        MOV EDX,offset sound_sample_table_006ec874
    label_5569a8:
        MOV dword ptr [EAX + -028h],ESI
        MOV dword ptr [EAX + -018h],ECX
        MOV dword ptr [EAX + -02ch],EDX
        MOV dword ptr [EAX + -010h],ESI
        MOV dword ptr [EAX],ECX
        MOV dword ptr [EAX + -014h],EDX
        MOV dword ptr [EAX + 08h],ESI
        MOV dword ptr [EAX + 018h],ECX
        MOV dword ptr [EAX + 04h],EDX
        MOV dword ptr [EAX + 020h],ESI
        MOV dword ptr [EAX + 030h],ECX
        MOV dword ptr [EAX + 01ch],EDX
        MOV byte ptr [EAX + -06ch],CL
        MOV dword ptr [EAX + 034h],ECX
        MOV dword ptr [EAX + 038h],ECX
        MOV dword ptr [EAX + 048h],ECX
        MOV byte ptr [EAX + 04ch],01h
        MOV dword ptr [EAX + 04dh],ECX
        MOV dword ptr [EAX + 044h],ECX
        MOV dword ptr [EAX + 040h],ECX
        ADD EAX,0bdh
        DEC EDI
        JNZ label_5569a8
        MOV dword ptr [engine_sound_bank_00bf7268 + 01820h],ECX
        POP EDI
        MOV ECX,offset engine_sound_bank_00bf7268
        MOV EAX,017a0h
        POP ESI
    label_5569fe:
        MOV dword ptr [EAX + engine_sound_bank_00bf7268],ECX
        ADD EAX,04h
        ADD ECX,0bdh
        CMP EAX,01820h
        JL label_5569fe
        RET
    }
}

__declspec(naked) void* __fastcall initialize_sound_sample_005578d0(void*, void*) {
    __asm {
        PUSH ESI
        MOV EAX,ECX
        MOV ESI,03h
        XOR ECX,ECX
        MOV EDX,offset sound_sample_table_006ec874
        MOV dword ptr [EAX + 044h],ESI
        MOV dword ptr [EAX + 054h],ECX
        MOV dword ptr [EAX + 040h],EDX
        MOV dword ptr [EAX + 05ch],ESI
        MOV dword ptr [EAX + 06ch],ECX
        MOV dword ptr [EAX + 058h],EDX
        MOV dword ptr [EAX + 074h],ESI
        MOV dword ptr [EAX + 084h],ECX
        MOV dword ptr [EAX + 070h],EDX
        MOV dword ptr [EAX + 08ch],ESI
        MOV dword ptr [EAX + 09ch],ECX
        MOV dword ptr [EAX + 088h],EDX
        MOV byte ptr [EAX],CL
        MOV dword ptr [EAX + 0a0h],ECX
        MOV dword ptr [EAX + 0a4h],ECX
        MOV dword ptr [EAX + 0b4h],ECX
        MOV byte ptr [EAX + 0b8h],01h
        MOV dword ptr [EAX + 0b9h],ECX
        MOV dword ptr [EAX + 0b0h],ECX
        MOV dword ptr [EAX + 0ach],ECX
        POP ESI
        RET
    }
}

}
