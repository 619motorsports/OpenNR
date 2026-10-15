#include "rts_streaming_source.h"

namespace nr2003::menus {

// Preserve native stack aliases, partial EAX results, and callback reloads.
__declspec(naked) std::uint32_t __fastcall read_stream_source_10014150(void*, void*, void**, std::uint32_t, std::uint32_t, std::uint32_t*) {
    __asm {
        PUSH EBX
        PUSH EBP
        MOV EBP,ECX
        PUSH ESI
        PUSH EDI
        MOV EAX,dword ptr [EBP + 0x9ca]
        TEST EAX,EAX
        JNZ native_100142c2
        MOV AL,byte ptr [EBP + 0x9d5]
        TEST AL,AL
        JNZ native_100142c2
        MOV ESI,dword ptr [EBP + 0x14]
        TEST ESI,ESI
        JZ native_100142c2
        MOV AL,byte ptr [EBP + 0x9d3]
        TEST AL,AL
        JNZ native_100142c2
        MOV EDX,dword ptr [EBP + 0xc]
        MOV EAX,dword ptr [EBP + 0x10]
        MOV ECX,dword ptr [ESP + 0x20]
        CMP EDX,EAX
        MOV dword ptr [ECX],0x0
        JA native_100141a5
        MOV EDI,EAX
        SUB EDI,EDX
        JMP native_100141ac
    native_100141a5:
        MOV EDI,dword ptr [EBP + 0x8]
        SUB EDI,EDX
        ADD EDI,EAX
    native_100141ac:
        MOV dword ptr [ECX],EDI
        MOV EDI,dword ptr [ESP + 0x18]
        CMP dword ptr [ECX],EDI
        JBE native_100141b8
        MOV dword ptr [ECX],EDI
    native_100141b8:
        MOV EDI,dword ptr [ESP + 0x1c]
        CMP EDI,0x1
        JBE native_100141ca
        MOV EBX,dword ptr [ECX]
        DEC EDI
        NOT EDI
        AND EBX,EDI
        MOV dword ptr [ECX],EBX
    native_100141ca:
        MOV EBX,dword ptr [ECX]
        TEST EBX,EBX
        JZ native_10014295
        CMP EDX,EAX
        JNC native_10014208
        MOV EAX,dword ptr [ESP + 0x14]
        MOV EDI,dword ptr [EAX]
        TEST EDI,EDI
        JZ native_100141f8
        MOV ECX,EBX
        ADD ESI,EDX
        MOV EAX,ECX
        SHR ECX,0x2
        REP MOVSD
        MOV ECX,EAX
        AND ECX,0x3
        REP MOVSB
        MOV ECX,dword ptr [ESP + 0x20]
    native_100141f8:
        MOV EAX,dword ptr [ECX]
        POP EDI
        ADD EDX,EAX
        POP ESI
        MOV dword ptr [EBP + 0xc],EDX
        POP EBP
        MOV AL,0x1
        POP EBX
        RET 0x10
    native_10014208:
        MOV EAX,dword ptr [EBP + 0x8]
        SUB EAX,EDX
        CMP EBX,EAX
        JA native_10014246
        MOV EAX,dword ptr [ESP + 0x14]
        MOV EDI,dword ptr [EAX]
        TEST EDI,EDI
        JZ native_10014231
        MOV ECX,EBX
        ADD ESI,EDX
        MOV EAX,ECX
        SHR ECX,0x2
        REP MOVSD
        MOV ECX,EAX
        AND ECX,0x3
        REP MOVSB
        MOV ECX,dword ptr [ESP + 0x20]
    native_10014231:
        MOV EAX,dword ptr [ECX]
        POP EDI
        ADD EAX,EDX
        XOR EDX,EDX
        DIV dword ptr [EBP + 0x8]
        POP ESI
        MOV AL,0x1
        MOV dword ptr [EBP + 0xc],EDX
        POP EBP
        POP EBX
        RET 0x10
    native_10014246:
        MOV ECX,dword ptr [ESP + 0x14]
        MOV EDI,dword ptr [ECX]
        TEST EDI,EDI
        JZ native_10014285
        MOV ECX,EAX
        ADD ESI,EDX
        MOV EDX,ECX
        SHR ECX,0x2
        REP MOVSD
        MOV ECX,EDX
        MOV EDX,dword ptr [ESP + 0x14]
        AND ECX,0x3
        REP MOVSB
        MOV ECX,dword ptr [ESP + 0x20]
        MOV EDI,dword ptr [EDX]
        MOV ESI,dword ptr [EBP + 0x14]
        ADD EDI,EAX
        MOV EBX,dword ptr [ECX]
        MOV ECX,EBX
        SUB ECX,EAX
        MOV EDX,ECX
        SHR ECX,0x2
        REP MOVSD
        MOV ECX,EDX
        AND ECX,0x3
        REP MOVSB
    native_10014285:
        SUB EBX,EAX
        POP EDI
        MOV EDX,EBX
        POP ESI
        MOV dword ptr [EBP + 0xc],EDX
        POP EBP
        MOV AL,0x1
        POP EBX
        RET 0x10
    native_10014295:
        MOV EAX,dword ptr [EBP + 0x18]
        MOV dword ptr [ECX],0x0
        CMP EAX,dword ptr [EBP + 0x1c]
        JNZ native_100142b6
        MOV AL,byte ptr [EBP + 0x9d2]
        TEST AL,AL
        JNZ native_100142b6
        POP EDI
        POP ESI
        POP EBP
        XOR EAX,EAX
        POP EBX
        RET 0x10
    native_100142b6:
        POP EDI
        POP ESI
        POP EBP
        MOV EAX,0x1
        POP EBX
        RET 0x10
    native_100142c2:
        MOV ECX,dword ptr [ESP + 0x20]
        POP EDI
        POP ESI
        POP EBP
        MOV dword ptr [ECX],0x0
        MOV AL,0x1
        POP EBX
        RET 0x10
    }
}

}
