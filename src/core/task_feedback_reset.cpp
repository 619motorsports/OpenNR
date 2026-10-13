#include "task_feedback.h"
#include "../network/socket_service.h"

namespace nr2003::core {

float feedback_count_00f7213c{};
float feedback_rate_00f72140{};
float feedback_previous_00f72150{};
static const float feedback_window_006f4754 = 60.0f;
using nr2003::network::task_rate_005f7c50;

__declspec(naked) void __cdecl reset_task_rate_adjust_005f7ae0() {
    __asm {
        push ecx
        mov dword ptr feedback_count_00f7213c, 0
        mov dword ptr feedback_previous_00f72150, 0
        call task_rate_005f7c50
        mov [esp], eax
        push 03f800000h
        fild dword ptr [esp + 4]
        fmul dword ptr feedback_window_006f4754
        fstp dword ptr feedback_rate_00f72140
        call set_task_rate_adjust_005f7b30
        add esp, 8
        ret
    }
}

}
