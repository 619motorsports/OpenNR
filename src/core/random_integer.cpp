#include "random.h"

namespace nr2003::core {

// NR2003.exe 0x005F5670, complete original body.
__declspec(naked) std::int32_t __cdecl random_integer_005f5670(std::uint32_t) {
    __asm {
        MOV ECX,dword ptr [ESP + 0x4]
        CMP ECX,0x2
        JNC L005f5693
        MOV EAX,dword ptr [ECX*0x4 + random_seeds_00f6eae4]
        IMUL EAX,EAX,0x19660d
        ADD EAX,0x3c6ef35f
        MOV dword ptr [ECX*0x4 + random_seeds_00f6eae4],EAX
        RET
    L005f5693:
        MOV EAX,[random_seeds_00f6eae4]
        IMUL EAX,EAX,0x19660d
        ADD EAX,0x3c6ef35f
        MOV [random_seeds_00f6eae4],EAX
        RET
    }
}

}

