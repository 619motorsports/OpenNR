#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_allocate_stream_buffer_006d646f(CrtStream*) {
    __asm {
        INC dword ptr [crt_stream_buffer_requests_00f9f240]
        PUSH 0x1000
        CALL crt_allocate_006c683a
        POP ECX
        MOV ECX,dword ptr [ESP + 0x4]
        TEST EAX,EAX
        MOV dword ptr [ECX + 0x8],EAX
        JZ output_006d6498
        OR dword ptr [ECX + 0xc],0x8
        MOV dword ptr [ECX + 0x18],0x1000
        JMP output_006d64a9
    output_006d6498:
        OR dword ptr [ECX + 0xc],0x4
        LEA EAX,[ECX + 0x14]
        MOV dword ptr [ECX + 0x8],EAX
        MOV dword ptr [ECX + 0x18],0x2
    output_006d64a9:
        MOV EAX,dword ptr [ECX + 0x8]
        AND dword ptr [ECX + 0x4],0x0
        MOV dword ptr [ECX],EAX
        RET
    }
}

}
