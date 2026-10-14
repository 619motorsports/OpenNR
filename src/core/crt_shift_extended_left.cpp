#include "crt_float_producer.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_shift_extended_left_006d85c5(std::uint32_t*) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        PUSH ESI
        PUSH EDI
        MOV ESI,dword ptr [EAX]
        MOV EDI,dword ptr [EAX + 0x4]
        MOV ECX,ESI
        ADD ESI,ESI
        MOV dword ptr [EAX],ESI
        LEA ESI,[EDI + EDI]
        SHR ECX,0x1f
        OR ESI,ECX
        MOV ECX,dword ptr [EAX + 0x8]
        MOV EDX,EDI
        MOV dword ptr [EAX + 0x4],ESI
        SHR EDX,0x1f
        SHL ECX,0x1
        OR ECX,EDX
        POP EDI
        MOV dword ptr [EAX + 0x8],ECX
        POP ESI
        RET
    }
}

}
