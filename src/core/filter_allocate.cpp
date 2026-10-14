#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 004697B0..004697CC.
__declspec(naked) void* __cdecl allocate_filter_004697b0(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        LEA ECX,[ESP + 0x4]
        PUSH EAX
        PUSH ECX
        CALL mem_allocate_005cfce4
        MOV ECX,dword ptr [ESP + 0xc]
        ADD ESP,0x8
        NEG EAX
        SBB EAX,EAX
        AND EAX,ECX
        RET
    }
}

}
