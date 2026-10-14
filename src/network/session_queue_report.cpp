#include "session_queues.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

__declspec(naked) bool __cdecl read_context_report_005c2fd0(std::uint8_t*, char*, unsigned long) {
    __asm {
        mov eax, dword ptr [esp + 0xc]
        mov ecx, dword ptr [esp + 0x8]
        push eax
        mov eax, dword ptr [esp + 0x8]
        lea edx, [esp + 0x10]
        push ecx
        push edx
        lea ecx, [eax + 0x86]
        call message_read_005cfe2e
        ret
    }
}

}

