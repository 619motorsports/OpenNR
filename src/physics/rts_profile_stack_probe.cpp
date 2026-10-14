#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x10016bd0, complete original body.
__declspec(naked) void __cdecl rts_profile_stack_probe_10016bd0() {
    __asm {
        PUSH ECX
        CMP EAX,0x1000
        LEA ECX,[ESP + 0x8]
        JC L10016bf0
    L10016bdc:
        SUB ECX,0x1000
        SUB EAX,0x1000
        TEST dword ptr [ECX],EAX
        CMP EAX,0x1000
        JNC L10016bdc
    L10016bf0:
        SUB ECX,EAX
        MOV EAX,ESP
        TEST dword ptr [ECX],EAX
        MOV ESP,ECX
        MOV ECX,dword ptr [EAX]
        MOV EAX,dword ptr [EAX + 0x4]
        PUSH EAX
        RET
    }
}

}
