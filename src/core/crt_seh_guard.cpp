#include "crt_seh.h"

namespace nr2003::core {

__declspec(naked) std::int32_t __cdecl crt_seh_guard_006c8058(EXCEPTION_RECORD*, void*, CONTEXT*, void**) {
    __asm {
        mov ecx, dword ptr [esp + 0x4]
        test dword ptr [ecx + 0x4], 0x6
        mov eax, 0x1
        je short loc_6c8079
        mov eax, dword ptr [esp + 0x8]
        mov edx, dword ptr [esp + 0x10]
        mov dword ptr [edx], eax
        mov eax, 0x3
    loc_6c8079:
        ret
    }
}

}
