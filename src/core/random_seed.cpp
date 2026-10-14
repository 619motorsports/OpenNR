#include "random.h"

namespace nr2003::core {

// NR2003.exe 0x005F5650, complete original body.
__declspec(naked) void __cdecl seed_random_005f5650(std::int32_t, std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x8]
        CMP EAX,0x2
        JNC L005f5665
        MOV ECX,dword ptr [ESP + 0x4]
        MOV dword ptr [EAX*0x4 + random_seeds_00f6eae4],ECX
        RET
    L005f5665:
        MOV EDX,dword ptr [ESP + 0x4]
        MOV dword ptr [random_seeds_00f6eae4],EDX
        RET
    }
}

}

