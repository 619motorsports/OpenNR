#include "context_protocol_internal.h"

namespace nr2003::network {

void __cdecl reset_context_rates_005ce4d0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto send_interval = socket->dispatch->send_interval(socket);
    auto* receive_dispatch = socket->dispatch;
    context_store(context, 0x32, send_interval);
    context_store(context, 0x36, receive_dispatch->receive_interval(socket));
    context_store(context, 0x3A, 0u);
    context_store(context, 0x3E, 0u);
    context_store(context, 0x42, static_cast<std::uint32_t>(task_rate_005f7c50()) * 25);
}

bool __cdecl check_context_rates_005ce510(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto send_interval = context_load<std::int32_t>(context, 0x32);
    if (socket->dispatch->send_interval(socket) == send_interval) {
        const auto receive_interval = context_load<std::int32_t>(context, 0x36);
        if (socket->dispatch->receive_interval(socket) == receive_interval) {
            if (send_interval == 0 || receive_interval == 0) {
                append_socket_report_005c3130(context, "Device 'send/recv every' invalid");
                return false;
            }
            if (context_add(context, 0x42, UINT32_MAX) > 0) return true;
            auto rate = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 25);
            if (context_load<std::int32_t>(context, 0x3A) < (rate / send_interval) / 3) {
                set_context_error_005c3160(context, 0x3F6);
                if (context_reports(context)) report_context_005c30f0(context, 0x3F6, nullptr);
                return false;
            }
            rate = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 25);
            if (context_load<std::int32_t>(context, 0x3E) < (rate / receive_interval) / 3) {
                set_context_error_005c3160(context, 0x3F5);
                if (context_reports(context)) report_context_005c30f0(context, 0x3F5, nullptr);
                return false;
            }
        }
    }
    reset_context_rates_005ce4d0(context);
    return true;
}

}
