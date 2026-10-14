#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_wide_character_native_006d719d(char*, std::uint16_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        MOV EAX,dword ptr [EBP + 0x8]
        TEST EAX,EAX
        JNZ output_006d71a9
        POP EBP
        RET
    output_006d71a9:
        CMP dword ptr [locale_identifier_00f9f3a8],0x0
        JNZ output_006d71c4
        MOV CX,word ptr [EBP + 0xc]
        CMP CX,0xff
        JA output_006d71f6
        PUSH 0x1
        MOV byte ptr [EAX],CL
        POP EAX
        POP EBP
        RET
    output_006d71c4:
        LEA ECX,[EBP + 0x8]
        AND dword ptr [EBP + 0x8],0x0
        PUSH ECX
        PUSH 0x0
        PUSH dword ptr [multibyte_width_0075d45c]
        PUSH EAX
        LEA EAX,[EBP + 0xc]
        PUSH 0x1
        PUSH EAX
        PUSH 0x220
        PUSH dword ptr [locale_codepage_00f9f3b8]
        CALL dword ptr [WideCharToMultiByte]
        TEST EAX,EAX
        JZ output_006d71f6
        CMP dword ptr [EBP + 0x8],0x0
        JZ output_006d7204
    output_006d71f6:
        CALL thread_errno_006d0586
        MOV dword ptr [EAX],0x2a
        OR EAX,0xffffffff
    output_006d7204:
        POP EBP
        RET
    }
}

}
