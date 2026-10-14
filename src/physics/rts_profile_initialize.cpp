#include "rts_profile.h"

namespace nr2003::core {
using namespace nr::physics;

// rts.dll 0x100127B0, complete original body.
__declspec(naked) void __thiscall SeriesProfileValue::initialize_rts_100127b0(std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t) {
    __asm {
        PUSH ESI
        MOV ESI,ECX
        PUSH ESI
        CALL rts_unregister_profile_10010a20
        MOV EAX,dword ptr [ESP + 0xc]
        MOV ECX,dword ptr [ESP + 0x10]
        MOV EDX,dword ptr [ESP + 0x14]
        MOV dword ptr [ESI + 0x4],EAX
        MOV EAX,dword ptr [ESP + 0x18]
        MOV dword ptr [ESI + 0x8],ECX
        MOV ECX,dword ptr [ESP + 0x1c]
        MOV dword ptr [ESI + 0xc],EDX
        MOV EDX,dword ptr [ESP + 0x20]
        MOV dword ptr [ESI + 0x10],EAX
        XOR EAX,EAX
        PUSH ESI
        MOV dword ptr [ESI + 0x14],ECX
        MOV dword ptr [ESI + 0x18],EDX
        MOV byte ptr [ESI + 0x1c],AL
        MOV dword ptr [ESI + 0x1e],EAX
        CALL rts_register_profile_10010500
        ADD ESP,0x8
        POP ESI
        RET 0x18
    }
}

}
