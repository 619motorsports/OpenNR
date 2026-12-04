#include "session_queues.h"
#include "core/task_feedback.h"

namespace nr2003::network {

void __cdecl start_primary_session_005c28d0(std::uint8_t* context, float first_rate,
                                          float second_rate, SocketObject* socket) {
    start_context_session_005c2a50(context, first_rate, second_rate, socket);
    core::reset_task_rate_adjust_005f7ae0();
    report_context_005c30f0(context, 0x401, nullptr);
}

void __cdecl start_alternative_session_005c29e0(std::uint8_t* context, float first_rate,
                                              float second_rate, SocketObject* socket) {
    start_context_session_005c2a50(context, first_rate, second_rate, socket);
    if (static_cast<volatile std::uint8_t&>(connection_log_flag_00f45ed9) != 0)
        report_context_005c30f0(context, 0x401, nullptr);
}

}

