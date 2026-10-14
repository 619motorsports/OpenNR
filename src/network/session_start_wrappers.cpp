#include "session_queues.h"
#include "core/task_feedback.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::reset_task_rate_adjust_005f7ae0;

__declspec(naked) void __cdecl start_primary_session_005c28d0(std::uint8_t*, float, float, SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0xc]
        mov edx, dword ptr [esp + 0x8]
        push esi
        mov esi, dword ptr [esp + 0x8]
        push eax
        push ecx
        push edx
        push esi
        call start_context_session_005c2a50
        call reset_task_rate_adjust_005f7ae0
        push 0x0
        push 0x401
        push esi
        call report_context_005c30f0
        add esp, 0x1c
        pop esi
        ret
    }
}

__declspec(naked) void __cdecl start_alternative_session_005c29e0(std::uint8_t*, float, float, SocketObject*) {
    __asm {
        mov eax, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 0xc]
        mov edx, dword ptr [esp + 0x8]
        push esi
        mov esi, dword ptr [esp + 0x8]
        push eax
        push ecx
        push edx
        push esi
        call start_context_session_005c2a50
        mov al, byte ptr [connection_log_flag_00f45ed9]
        add esp, 0x10
        test al, al
        je session_5c2a16
        push 0x0
        push 0x401
        push esi
        call report_context_005c30f0
        add esp, 0xc
    session_5c2a16:
        pop esi
        ret
    }
}

}

