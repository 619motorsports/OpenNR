#include "crt_formatted_output.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_seek_descriptor_006d46fa(std::int32_t, LONG, DWORD) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        CMP ESI,dword ptr [crt_descriptor_count_00faec80]
        JNC output_006d4747
        MOV ECX,ESI
        MOV EAX,ESI
        SAR ECX,0x5
        AND EAX,0x1f
        MOV ECX,dword ptr [ECX*4 + crt_descriptor_blocks_00faeb80]
        LEA EAX,[EAX + EAX*8]
        TEST byte ptr [ECX + EAX*4 + 0x4],0x1
        JZ output_006d4747
        PUSH EDI
        PUSH ESI
        CALL crt_lock_descriptor_006d7d28
        PUSH dword ptr [ESP + 0x18]
        PUSH dword ptr [ESP + 0x18]
        PUSH ESI
        CALL crt_seek_descriptor_locked_006d475f
        PUSH ESI
        MOV EDI,EAX
        CALL crt_unlock_descriptor_006d7d87
        ADD ESP,0x14
        MOV EAX,EDI
        POP EDI
        POP ESI
        RET
    output_006d4747:
        CALL thread_errno_006d0586
        MOV dword ptr [EAX],0x9
        CALL thread_dos_errno_006d058f
        AND dword ptr [EAX],0x0
        OR EAX,0xffffffff
        POP ESI
        RET
    }
}

}
