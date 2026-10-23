#include "rts_native_lowio.h"

namespace nr::physics {

// rts.dll 0x1001fba3, 95 bytes (_lock_fhandle). No original exception handler surrounds initialization.
#pragma runtime_checks("", off)
__declspec(naked) void __cdecl rts_lock_handle_1001fba3(std::uint32_t descriptor){
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push ebx
        mov ecx, eax
        and eax, 0x1f
        sar ecx, 0x5
        push esi
        push edi
        mov esi, dword ptr [4*ecx + rts_lowio_pages_10059260]
        lea ebx, [4*ecx + rts_lowio_pages_10059260]
        lea edi, [eax + 8*eax]
        shl edi, 0x2
        add esi, edi
        cmp dword ptr [esi + 0x8], 0x0
        jne native_1001fbf1
        push 0x11
        call rts_profile_lock_1001a7ec
        cmp dword ptr [esi + 0x8], 0x0
        pop ecx
        jne native_1001fbe9
        lea eax, [esi + 0xc]
        push eax
        call dword ptr [InitializeCriticalSection]
        inc dword ptr [esi + 0x8]
    native_1001fbe9:
        push 0x11
        call rts_profile_unlock_1001a84d
        pop ecx
    native_1001fbf1:
        mov eax, dword ptr [ebx]
        lea eax, [eax + edi + 0xc]
        push eax
        call dword ptr [EnterCriticalSection]
        pop edi
        pop esi
        pop ebx
        ret
    }
}
#pragma runtime_checks("", restore)

// rts.dll 0x1001fc02, 34 bytes (_unlock_fhandle).
#pragma runtime_checks("", off)
__declspec(naked) void __cdecl rts_unlock_handle_1001fc02(std::uint32_t descriptor){
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, eax
        and eax, 0x1f
        sar ecx, 0x5
        lea eax, [eax + 8*eax]
        mov ecx, dword ptr [4*ecx + rts_lowio_pages_10059260]
        lea eax, [ecx + 4*eax + 0xc]
        push eax
        call dword ptr [LeaveCriticalSection]
        ret
    }
}
#pragma runtime_checks("", restore)

}
