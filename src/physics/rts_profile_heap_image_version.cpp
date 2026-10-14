#include "rts_profile_heap_startup.h"

namespace nr::physics {

// rts.dll 0x1001c5bd, complete original body.
__declspec(naked) void __cdecl rts_profile_heap_image_version_1001c5bd(std::uint32_t*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        PUSH 0x0
        AND dword ptr [ESI],0x0
        CALL dword ptr [GetModuleHandleA]
        CMP word ptr [EAX],0x5a4d
        JNZ L1001c5e8
        MOV ECX,dword ptr [EAX + 0x3c]
        TEST ECX,ECX
        JZ L1001c5e8
        ADD EAX,ECX
        MOV CL,byte ptr [EAX + 0x1a]
        MOV byte ptr [ESI],CL
        MOV AL,byte ptr [EAX + 0x1b]
        MOV byte ptr [ESI + 0x1],AL
    L1001c5e8:
        POP ESI
        RET
    }
}

}
