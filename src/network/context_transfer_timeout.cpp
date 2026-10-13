#include "context_transfers.h"
#include "context_protocol_internal.h"
#include "core/task_clock_math.h"

namespace nr2003::network {
using core::ftol_006c5018;

__declspec(naked) double __cdecl context_latency_005c32d0(std::uint8_t*) {
    __asm {
        push ecx
        push esi
        mov esi, dword ptr [esp + 0Ch]
        push esi
        call context_state_005c2d40
        add esp, 4
        cmp eax, 2
        jnz inactive_context
        call task_rate_005f7c50
        lea eax, [eax + eax * 2]
        mov dword ptr [esp + 0Ch], eax
        fild dword ptr [esp + 0Ch]
        fdivr dword ptr [esi + 46h]
        fstp dword ptr [esp + 4]
        call task_rate_005f7c50
        mov dword ptr [esp + 0Ch], eax
        pop esi
        fild dword ptr [esp + 8]
        fdivr dword ptr [esp]
        pop ecx
        ret
    inactive_context:
        fldz
        pop esi
        pop ecx
        ret
    }
}

void __cdecl update_transfer_timeout_005c3f60(std::uint8_t* context, std::uint8_t* transfer) {
    auto* socket = context_socket(context);
    float latency;
    __asm {
        push context
        call context_latency_005c32d0
        add esp, 4
        fstp latency
    }
    const auto rate = task_rate_005f7c50();
    const float one = 1.0f;
    const float negative_three = -3.0f;
    std::int32_t correction;
    __asm {
        fild rate
        fmul latency
        fadd one
        fmul negative_three
        call ftol_006c5018
        mov correction, eax
    }
    const auto send_interval = static_cast<std::uint32_t>(socket->dispatch->send_interval(socket)) - correction;
    const auto receive_interval = static_cast<std::uint32_t>(socket->dispatch->receive_interval(socket));
    const auto retries = context_load<std::uint32_t>(transfer, 0x10) + 1;
    const auto acknowledged = context_load<std::uint32_t>(transfer, 0xC);
    const auto sent = context_load<std::uint32_t>(transfer, 4);
    const auto threshold = static_cast<std::int32_t>((send_interval + receive_interval) * retries);
    if (acknowledged != sent) {
        const auto now = static_cast<std::uint32_t>(interrupt_count_005f7cd0());
        const auto elapsed = static_cast<std::int32_t>(now - context_load<std::uint32_t>(transfer, 0x1C));
        if (elapsed > threshold) rewind_transfer_005c3ff0(context, transfer);
    }
}

}
