#include "crt_seh.h"

namespace nr2003::core {

__declspec(naked) void __stdcall crt_seh_notify_006c810e(std::int32_t) {
    __asm {
        push ebx
        push ecx
        mov ebx, offset crt_seh_notification_0075cf10
        mov ecx, dword ptr [ebp + 0x8]
        mov dword ptr [ebx + 0x8], ecx
        mov dword ptr [ebx + 0x4], eax
        mov dword ptr [ebx + 0xc], ebp
        pop ecx
        pop ebx
        ret 0x4
    }
}

}
