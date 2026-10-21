#include "race_result_submission.h"
#include "../core/game_server.h"
#include "../core/game_server_receive.h"
#include "../runtime/rts.h"
#include <cstring>
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
namespace nr2003::menus {
// Main 0061CE50, 18 bytes. Preserve the complete return register from the real queue method.
std::uint32_t __cdecl write_race_result_report_0061ce50(const char* text) {
    using Write=bool (__thiscall messageQueue::*)(unsigned long,const char*);
    const Write method=static_cast<Write>(&messageQueue::write);
    static_assert(sizeof(method)==4);
    std::uintptr_t target;
    std::memcpy(&target,&method,4);
    std::uint32_t result;
    __asm { mov eax,text
        mov ecx,offset race_result_queue_00f78594
        push eax
        push 1
        call target
        mov result,eax }
    return result;
}
static std::uint32_t __cdecl submit_body(volatile std::uint32_t* home) {
    if (!core::game_server_view_active_0061f420()) return 0;
    const auto state=*reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238);
    if (state==0) {
        const auto source=home[0];
        __movsd(reinterpret_cast<unsigned long*>(race_result_packet_00f95254),reinterpret_cast<const unsigned long*>(source),0xd5);
        *reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238)=1;
        *reinterpret_cast<volatile std::uint32_t*>(race_result_progress_00f95240)=0;
        *reinterpret_cast<volatile std::uint32_t*>(race_result_result_00f95248)=0;
        *reinterpret_cast<volatile std::uint8_t*>(core::server_messages_pending_00f96ea8)=0;
        return 0;
    }
    if (*reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238)==7) return 0;
    *reinterpret_cast<volatile std::uint32_t*>(core::server_messages_blocked_00f95238)=7;
    home[0]=reinterpret_cast<std::uintptr_t>(race_result_busy_00756c68);
    return 1;
}
// Main 00625C80, 100 bytes. The busy path tail-calls with the original rewritten public word.
__declspec(naked) void __cdecl submit_race_result_packet_00625c80(const void*) {
    __asm { lea eax,[esp+4]
        push eax
        call submit_body
        add esp,4
        test eax,eax
        jnz report_busy
        ret
    report_busy:
        jmp write_race_result_report_0061ce50 }
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
