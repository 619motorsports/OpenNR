#include "context_protected.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) void __cdecl initialize_protected_lock_005f5870(void*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push eax
        call InitializeCriticalSection
        ret
    }
}

__declspec(naked) void __cdecl destroy_protected_lock_005f5880(void*) {
    __asm {
        mov eax, dword ptr [esp + 04h]
        push eax
        call DeleteCriticalSection
        ret
    }
}

}
