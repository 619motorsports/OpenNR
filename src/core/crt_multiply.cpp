#include "crt_c_initializers.h"

namespace nr2003::core {

__declspec(naked) std::uint64_t __stdcall crt_multiply_006c69f0(std::uint64_t, std::uint64_t) {
    __asm {
            MOV EAX,dword ptr [ESP + 0x8]
            MOV ECX,dword ptr [ESP + 0x10]
            OR ECX,EAX
            MOV ECX,dword ptr [ESP + 0xc]
            JNZ loc_006c6a09
            MOV EAX,dword ptr [ESP + 0x4]
            MUL ECX
            RET 0x10
        loc_006c6a09:
            PUSH EBX
            MUL ECX
            MOV EBX,EAX
            MOV EAX,dword ptr [ESP + 0x8]
            MUL dword ptr [ESP + 0x14]
            ADD EBX,EAX
            MOV EAX,dword ptr [ESP + 0x8]
            MUL ECX
            ADD EDX,EBX
            POP EBX
            RET 0x10
    }
}

}
