#include "context_packets.h"
#include "context_protocol_internal.h"
#include "core/task_clock_math.h"
#include "runtime/rts.h"

namespace nr2003::network {
using core::ftol_006c5018;

bool __cdecl decode_context_packet_005ce720(std::uint8_t* context) {
    const bool alternative = alternative_context_005c2e00(context);
    auto* socket = context_socket(context);
    auto* packet = socket->dispatch->receive_buffer(socket);
    if (packet[0] == 0xE1) {
        socket->dispatch->read_address(socket, packet + 4);
        const char* version = reinterpret_cast<const char*>(packet + 0x14);
        char product[64];
        int major, minor, first, second;
        if (std::strlen(version) >= 63 || static_cast<int>(::productFromVersionString(product, &major, &minor, &first, &second, version)) == 0
            || ::productMajorVersion() != major || ::productMinorVersion() != minor) {
            report_context_005c30f0(context, 0x420, nullptr);
            set_context_error_005c3160(context, 0x420);
            set_context_state_005c3480(context, 4);
        }
    }
    const volatile auto flags = context_load<std::uint32_t>(packet, 0);
    if (static_cast<std::uint8_t>(flags) == 0xF0) {
        context[0x25] = 1;
        set_context_state_005c3480(context, 3);
        copy_close_timeout(context);
        context_store(context, 0x26, 0u);
        const auto error = alternative ? 0x3F9 : 0x407;
        set_context_error_005c3160(context, error);
        if (!alternative || connection_log_flag_00f45ed9 != 0) report_context_005c30f0(context, error, nullptr);
        return false;
    }
    if (alternative ? (flags & 4) == 0 : (flags & 1) == 0) return false;
    if (context[0x21] == 0 && alternative && packet_type_005c3650(packet + 4) == 0x11) {
        socket = context_socket(context);
        socket->dispatch->read_address(socket, packet + 4);
    }
    bool future = false;
    if (alternative) {
        const auto next = count16_005cebe0(static_cast<std::uint32_t>(server_count_005f7cc0()) + 1);
        const auto sequence = count16_005cebe0(context_load<std::uint16_t>(packet, 2));
        future = difference16_005cebc0(sequence, next) >= 0;
    }
    if (context[0x21] != 0) {
        const auto previous = context_load<std::uint32_t>(context, 0x19);
        const auto sequence = count16_005cebe0(context_load<std::uint16_t>(packet, 2));
        if (difference16_005cebc0(sequence, previous) < 1 || future) return false;
    }
    context[0x21] = 1;
    const auto sequence = count16_005cebe0(context_load<std::uint16_t>(packet, 2));
    context_store(context, 0x19, sequence);
    if (alternative) {
        const auto next = count16_005cebe0(static_cast<std::uint32_t>(server_count_005f7cc0()) + 1);
        context_store(context, 0x1D, next);
        auto difference = difference16_005cebc0(next, sequence);
        if (difference < 0) difference = 0;
        const auto adjustment = static_cast<std::uint8_t>(difference / 2);
        context[0x22] = adjustment;
        const auto divisor = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 3);
        const auto addend = static_cast<std::int32_t>(adjustment);
        __asm {
            mov ecx, context
            fild divisor
            fdivr dword ptr [ecx + 46h]
            fsubr dword ptr [ecx + 46h]
            fiadd addend
            fstp dword ptr [ecx + 46h]
        }
        return true;
    }
    context_store(context, 0x1D, count16_005cebe0(interrupt_count_005f7cd0()));
    if ((packet[0] & 2) != 0) {
        const auto adjustment = packet[1];
        context[0x22] = adjustment;
        const auto divisor = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 3);
        const auto addend = static_cast<std::int32_t>(adjustment);
        __asm {
            mov ecx, context
            fild divisor
            fdivr dword ptr [ecx + 46h]
            fsubr dword ptr [ecx + 46h]
            fiadd addend
            fstp dword ptr [ecx + 46h]
        }
        const auto target = count16_005cebe0(sequence + adjustment);
        const auto background = count16_005cebe0(static_cast<std::uint32_t>(background_count_005f7cb0()) + 1);
        const auto delta = difference16_005cebc0(background, target);
        context_store(context, 0x52, delta);
        auto rate = task_rate_005f7c50();
        const float lower_scale = -1.5f; // Original bits at 006EFE50: BFC00000.
        const float upper_scale = 1.5f; // Original bits at 006EA494: 3FC00000.
        std::int32_t limit_value;
        __asm {
            fild rate
            fmul lower_scale
            call ftol_006c5018
            mov limit_value, eax
        }
        if (delta >= limit_value) {
            rate = task_rate_005f7c50();
            __asm {
                fild rate
                fmul upper_scale
                call ftol_006c5018
                mov limit_value, eax
            }
            if (delta <= limit_value) {
                context_store(context, 0x56, 0u);
                return true;
            }
        }
        const auto previous = context_load<std::uint32_t>(context, 0x56);
        auto now = interrupt_count_005f7cd0();
        if (previous != 0) {
            const auto elapsed = static_cast<std::int32_t>(static_cast<std::uint32_t>(now) - previous);
            const auto limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 2);
            if (elapsed <= limit) return true;
            set_background_count_005f7d00(count16_005cebe0(target - 1));
            now = interrupt_count_005f7cd0();
        }
        context_store(context, 0x56, now);
    }
    return true;
}

}
