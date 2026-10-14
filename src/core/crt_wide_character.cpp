#include "crt_formatted_output.h"

#undef InterlockedIncrement
#undef InterlockedDecrement
extern "C" __declspec(dllimport) LONG WINAPI InterlockedIncrement(volatile LONG*);
extern "C" __declspec(dllimport) LONG WINAPI InterlockedDecrement(volatile LONG*);

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_wide_character_006d7144(char*, std::uint16_t) {
    __asm {
        PUSH EBP
        MOV EBP,ESP
        PUSH EBX
        PUSH ESI
        MOV ESI,offset locale_readers_00faec90
        PUSH EDI
        PUSH ESI
        CALL dword ptr [InterlockedIncrement]
        MOV EDI,dword ptr [InterlockedDecrement]
        XOR EBX,EBX
        CMP dword ptr [locale_writers_00faec8c],EBX
        JZ output_006d7174
        PUSH ESI
        CALL EDI
        PUSH 0x13
        CALL crt_lock_006d0236
        POP ECX
        PUSH 0x1
        POP EBX
    output_006d7174:
        PUSH dword ptr [EBP + 0xc]
        PUSH dword ptr [EBP + 0x8]
        CALL crt_wide_character_native_006d719d
        POP ECX
        MOV dword ptr [EBP + 0xc],EAX
        TEST EBX,EBX
        POP ECX
        JZ output_006d7192
        PUSH 0x13
        CALL crt_unlock_006d0297
        POP ECX
        JMP output_006d7195
    output_006d7192:
        PUSH ESI
        CALL EDI
    output_006d7195:
        MOV EAX,dword ptr [EBP + 0xc]
        POP EDI
        POP ESI
        POP EBX
        POP EBP
        RET
    }
}

}
