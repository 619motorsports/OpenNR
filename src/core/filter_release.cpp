#include "filter_startup.h"

namespace nr2003::core {

// NR2003.exe 00469990..004699A1.
__declspec(naked) void __cdecl release_filter_00469990(void*) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        TEST EAX,EAX
        JZ filter_004699a1
        MOV dword ptr [ESP + 0x4],EAX
        JMP memory_free_005cfccc
    filter_004699a1:
        RET
    }
}

}
