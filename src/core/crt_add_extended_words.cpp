#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_add_extended_words_006d8567(std::uint32_t*, const std::uint32_t*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0x10]
        PUSH ESI
        PUSH dword ptr [EDI]
        PUSH dword ptr [ESI]
        CALL crt_add_mantissa_word_006d8546
        ADD ESP,0xc
        TEST EAX,EAX
        JZ producer_006d8599
        LEA EAX,[ESI + 0x4]
        PUSH EAX
        PUSH 0x1
        PUSH dword ptr [EAX]
        CALL crt_add_mantissa_word_006d8546
        ADD ESP,0xc
        TEST EAX,EAX
        JZ producer_006d8599
        INC dword ptr [ESI + 0x8]
    producer_006d8599:
        LEA EAX,[ESI + 0x4]
        PUSH EAX
        PUSH dword ptr [EDI + 0x4]
        PUSH dword ptr [EAX]
        CALL crt_add_mantissa_word_006d8546
        ADD ESP,0xc
        TEST EAX,EAX
        JZ producer_006d85b1
        INC dword ptr [ESI + 0x8]
    producer_006d85b1:
        LEA EAX,[ESI + 0x8]
        PUSH EAX
        PUSH dword ptr [EDI + 0x8]
        PUSH dword ptr [EAX]
        CALL crt_add_mantissa_word_006d8546
        ADD ESP,0xc
        POP EDI
        POP ESI
        RET
    }
}

}
