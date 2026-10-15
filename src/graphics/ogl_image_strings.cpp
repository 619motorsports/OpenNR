#include "ogl_texture_refresh.h"

namespace nr::graphics {
// rend_ogl.dll 10059DB0, 56 bytes.
__declspec(naked) int __cdecl compare_ogl_image_bytes_10059db0(const char*, const char*, std::uint32_t) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        PUSH EDI
        PUSH ESI
        PUSH EBX
        MOV ECX, DWORD PTR [EBP + 0x10]
        JECXZ compare_done
        MOV EBX, ECX
        MOV EDI, DWORD PTR [EBP + 8]
        MOV ESI, EDI
        XOR EAX, EAX
        REPNE SCASB
        NEG ECX
        ADD ECX, EBX
        MOV EDI, ESI
        MOV ESI, DWORD PTR [EBP + 0xC]
        REPE CMPSB
        MOV AL, BYTE PTR [ESI - 1]
        XOR ECX, ECX
        CMP AL, BYTE PTR [EDI - 1]
        JA compare_invert
        JZ compare_done
        DEC ECX
        DEC ECX
    compare_invert:
        NOT ECX
    compare_done:
        MOV EAX, ECX
        POP EBX
        POP ESI
        POP EDI
        LEAVE
        RET
    }
}

// rend_ogl.dll 10059E80, 39 bytes.
__declspec(naked) char* __cdecl find_ogl_image_last_10059e80(const char*, int) {
    __asm {
        PUSH EBP
        MOV EBP, ESP
        PUSH EDI
        MOV EDI, DWORD PTR [EBP + 8]
        XOR EAX, EAX
        OR ECX, -1
        REPNE SCASB
        INC ECX
        NEG ECX
        DEC EDI
        MOV AL, BYTE PTR [EBP + 0xC]
        STD
        REPNE SCASB
        INC EDI
        CMP BYTE PTR [EDI], AL
        JZ found_last
        XOR EAX, EAX
        JMP last_done
    found_last:
        MOV EAX, EDI
    last_done:
        CLD
        POP EDI
        LEAVE
        RET
    }
}
}
