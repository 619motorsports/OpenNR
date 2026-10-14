#include "random.h"

namespace nr2003::core {

// NR2003.exe 0x005F56B0, complete original body.
__declspec(naked) void __cdecl random_uniform_005f56b0(std::uint32_t) {
    __asm {
        MOV EAX,dword ptr [ESP + 0x4]
        PUSH EAX
        CALL random_integer_005f5670
        AND EAX,0x7ffffffe
        ADD ESP,0x4
        OR AL,0x1
        MOV dword ptr [ESP + 0x4],EAX
        FILD dword ptr [ESP + 0x4]
        FMUL qword ptr [random_scale_006f8b68]
        RET
    }
}

}

