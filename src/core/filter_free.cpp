#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 004697D0..004697E1.
__declspec(naked) void __cdecl free_filter_004697d0(void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        TEST EAX,EAX
        JZ filter_004697e1
        MOV dword ptr [ESP + 0x4],EAX
        JMP memory_free_005cfccc
    filter_004697e1:
        RET
    }
}

}
