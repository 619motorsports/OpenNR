#include "crt_stream_state.h"

namespace nr2003::core {

// NR2003.exe 0x006D2F1C through 0x006D2F49.
__declspec(naked) std::int32_t __cdecl crt_flush_stream_006d2f1c(CrtStream*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        PUSH ESI
        CALL crt_flush_buffer_006d2f4a
        TEST EAX,EAX
        POP ECX
        JZ L006d2f31
        OR EAX,0xffffffff
        POP ESI
        RET
    L006d2f31:
        TEST byte ptr [ESI + 0xd],0x40
        JZ L006d2f46
        PUSH dword ptr [ESI + 0x10]
        CALL crt_commit_descriptor_006d7641
        NEG EAX
        POP ECX
        POP ESI
        SBB EAX,EAX
        RET
    L006d2f46:
        XOR EAX,EAX
        POP ESI
        RET
    }
}

}

