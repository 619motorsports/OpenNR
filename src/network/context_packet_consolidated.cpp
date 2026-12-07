#include "../platform/msvc_alias.h"
#include "context_packets.h"
#include "context_protocol_internal.h"
#include "runtime/rts.h"
#include "core/task_clock_math.h"

// === src/network/context_packet_primitives.cpp ===
namespace nr2003::network {

std::uint32_t __cdecl packet_slots_005c34b0(std::uint32_t bytes) {
    return bytes > 4 ? (bytes - 4) >> 4 : 0;
}

std::int32_t __cdecl packet_type_005c3650(const std::uint8_t* packet) {
    const auto word = context_load<std::uint16_t>(packet, 0);
    return word & 1 ? ((word & 0x3E) >> 1) + 1 : 0;
}

std::uint8_t __cdecl context_copy_pending_005c40b0(const std::uint8_t* context) {
    return context[0x11F7];
}

}

// === src/network/context_packet_limits.cpp ===
namespace nr2003::network {

std::uint32_t __cdecl context_send_capacity_005c31a0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2) return 0;
    const auto bytes = socket->dispatch->send_capacity(socket);
    return bytes > 0x404 ? 0x404 : bytes;
}

std::uint32_t __cdecl context_receive_size_005c31e0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2) return 0;
    const auto bytes = socket->dispatch->receive_size(socket);
    return bytes > 0x404 ? 0x404 : bytes;
}

std::uint32_t __cdecl reserve_context_slots_005c3ec0(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x2A) < 1) {
        const auto transfer = context_transfer_slots_005c3f00(context);
        const auto slots = packet_slots_005c34b0(context_send_capacity_005c31a0(context));
        return static_cast<std::int32_t>(transfer) <= static_cast<std::int32_t>(slots) ? transfer : slots;
    }
    return context_copy_pending_005c40b0(context) != 0;
}

std::uint32_t __cdecl context_transfer_slots_005c3f00(std::uint8_t* context) {
    const auto pending = context_copy_pending_005c40b0(context) != 0;
    auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
    if (transfer == nullptr) return pending;
    update_transfer_timeout_005c3f60(context, transfer);
    const auto position = context_load<std::uint32_t>(transfer, 4);
    auto remaining = context_load<std::uint32_t>(transfer, 0) - position;
    if (position == 0) remaining += 4;
    return pending + 1 + ((remaining + 7) >> 4);
}

void __cdecl read_context_address_005c3410(std::uint8_t* context, std::uint8_t* packet) {
    auto* socket = context_socket(context);
    socket->dispatch->read_address(socket, packet);
}

}

// === src/network/context_packet_process.cpp ===
namespace nr2003::network {

void __cdecl process_context_packet_005cea70(std::uint8_t* context) {
    const auto slots = packet_slots_005c34b0(context_receive_size_005c31e0(context));
    auto* socket = context_socket(context);
    auto* packet = socket->dispatch->receive_buffer(socket);
    auto cursor = reinterpret_cast<std::uintptr_t>(packet) + 4;
    const auto end = cursor + slots * 16;
    while (cursor < end) {
        auto* record = reinterpret_cast<std::uint8_t*>(cursor);
        const auto type = packet_type_005c3650(record);
        if (type == 0x20) {
            const auto extra = (context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6;
            const auto count = extra + 1;
            if (cursor + count * 16 <= end && ::ringbufAvail(context + 0x11F9) > extra)
                ::ringbufWrite(context + 0x11F9, count, record);
            // The native write can affect the record. Reload the length field.
            cursor += (((context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6) + 1) * 16;
        } else {
            if (type == 1 || type == 2 || type == 3) {
                if (cursor >= end) return;
                if (packet_type_005c3650(record) != 2 && packet_type_005c3650(record) != 3) return;
                const auto bytes = static_cast<std::int32_t>(static_cast<std::uint32_t>(end - cursor));
                receive_context_transfer_005c3b30(context, record, bytes >> 4);
                return;
            }
            if (type == 0x11) read_context_address_005c3410(context, record);
            else if (::ringbufAvail(context + 0x11F9) > 0) ::ringbufWrite(context + 0x11F9, 1, record);
            cursor += 16;
        }
    }
}

}

// === src/network/context_packet_build.cpp ===
namespace nr2003::network {

void __cdecl build_context_packet_005cded0(std::uint8_t* context, std::uint8_t* packet,
    std::uint32_t* length, std::int32_t* special_count) {
    *length = 0;
    *special_count = 0;
    std::uint32_t used_slots = 0;
    std::uint32_t sequence;
    if (alternative_context_005c2e00(context)) {
        const auto adjustment = context[0x22];
        packet[0] = 3;
        packet[1] = adjustment;
        sequence = count16_005cebe0(server_count_005f7cc0());
    } else {
        const auto baseline = context_load<std::uint32_t>(context, 0x1D);
        packet[0] = 4;
        packet[1] = 0;
        const auto interrupt = static_cast<std::uint32_t>(interrupt_count_005f7cd0()) - 1;
        const auto delta = difference16_005cebc0(count16_005cebe0(interrupt), baseline);
        sequence = count16_005cebe0(static_cast<std::uint32_t>(delta) + context_load<std::uint32_t>(context, 0x19));
    }
    context_store(packet, 2, static_cast<std::uint16_t>(sequence));
    *length = 4;
    const auto capacity = context_send_capacity_005c31a0(context);
    const auto slots = packet_slots_005c34b0(capacity);
    const auto reserve = reserve_context_slots_005c3ec0(context);
    const auto available = ::ringbufUsed(context + 0xA2);
    auto ordinary = static_cast<std::int32_t>(slots - reserve);
    if (available < ordinary) ordinary = available;
    const auto discarded = static_cast<std::int32_t>(static_cast<std::uint32_t>(available) - ordinary);
    const auto transfer_slots = context_transfer_slots_005c3f00(context);
    auto remaining = static_cast<std::int32_t>(slots - ordinary);
    if (static_cast<std::int32_t>(transfer_slots) <= remaining) remaining = static_cast<std::int32_t>(transfer_slots);
    while (ordinary > 0) {
        auto* record = packet + used_slots * 16 + 4;
        ::ringbufRead(record, 1, context + 0xA2);
        if (packet_type_005c3650(record) == 0x20) {
            const auto extra = (context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6;
            if (extra < ordinary) {
                ::ringbufRead(record + 16, extra, context + 0xA2);
                *length += (extra + 1) * 16;
                used_slots += extra + 1;
            } else {
                ordinary = static_cast<std::int32_t>(static_cast<std::uint32_t>(ordinary) - 1 - extra);
                ::ringbufAdvanceTail(context + 0xA2, extra);
                continue;
            }
            ordinary = static_cast<std::int32_t>(static_cast<std::uint32_t>(ordinary) - 1 - extra);
        } else {
            ++used_slots;
            *length += 16;
            ordinary = static_cast<std::int32_t>(static_cast<std::uint32_t>(ordinary) - 1);
        }
    }
    if (discarded > 0) ::ringbufAdvanceTail(context + 0xA2, discarded);
    if (context_copy_pending_005c40b0(context) != 0) {
        auto* record = packet + used_slots * 16 + 4;
        set_packet_count_005c3670(record, 3);
        const auto complete = context[0x5EC] != 0;
        auto word = context_load<std::uint16_t>(record, 0);
        context[0x11F7] = 0;
        context_store(record, 4, context_load<std::uint32_t>(context, 0x5E3));
        const auto tag = context[0x11F6];
        word ^= ((static_cast<std::uint32_t>(complete) << 6) ^ word) & 0x40;
        context_store(record, 0, word);
        record[2] = tag;
        remaining = static_cast<std::int32_t>(static_cast<std::uint32_t>(remaining) - 1);
        ++used_slots;
        *length += 16;
    }
    if (remaining > 0) {
        auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
        auto* record = packet + used_slots * 16 + 4;
        set_packet_count_005c3670(record, 2);
        const auto old_length = *length;
        const auto first_tag = transfer[0x21];
        record[2] = transfer[0x22];
        const auto position = context_load<std::uint32_t>(transfer, 4);
        record[3] = first_tag;
        *length = old_length + 8;
        context_store(record, 4, position);
        auto* destination = record + 8;
        if (position == 0) {
            context_store(destination, 0, context_load<std::uint32_t>(transfer, 0));
            destination += 4;
            *length = old_length + 12;
        }
        const auto header_length = *length;
        const auto space = static_cast<std::int32_t>(capacity - header_length);
        auto amount = static_cast<std::int32_t>(context_load<std::uint32_t>(transfer, 0) - context_load<std::uint32_t>(transfer, 4));
        if (space <= amount) amount = space;
        const auto encoded = static_cast<std::uint16_t>((record[0] & 0x3F) ^ (static_cast<std::uint32_t>(amount) << 6));
        context_store(record, 0, encoded);
        if ((encoded & 0xFFC0) != 0) {
            auto* source = context_load<std::uint8_t*>(transfer, 0x14) + context_load<std::uint32_t>(transfer, 4);
            auto words = (encoded >> 6) >> 2;
            while (words-- != 0) {
                context_store(destination, 0, context_load<std::uint32_t>(source, 0));
                destination += 4;
                source += 4;
            }
            auto bytes = (encoded >> 6) & 3;
            while (bytes-- != 0) *destination++ = *source++;
        }
        const auto copied = context_load<std::uint16_t>(record, 0) >> 6;
        const auto advanced = context_load<std::uint32_t>(transfer, 4) + copied;
        context_store(transfer, 4, advanced);
        if (context_load<std::uint32_t>(transfer, 8) < advanced) context_store(transfer, 8, advanced);
        *length = header_length + copied;
        *special_count = copied;
    }
    if (remaining == 0 && static_cast<std::int32_t>(used_slots) < static_cast<std::int32_t>(slots)) {
        set_packet_count_005c3670(packet + used_slots * 16 + 4, 1);
        *length += 16;
    }
}

}

// === src/network/context_packet_decode.cpp ===
namespace nr2003::network {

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
        const auto average = context_decay(context, 0x46, divisor);
        context_store(context, 0x46, static_cast<float>(average + addend));
        return true;
    }
    context_store(context, 0x1D, count16_005cebe0(interrupt_count_005f7cd0()));
    if ((packet[0] & 2) != 0) {
        const auto adjustment = packet[1];
        context[0x22] = adjustment;
        const auto divisor = static_cast<std::int32_t>(static_cast<std::uint32_t>(task_rate_005f7c50()) * 3);
        const auto addend = static_cast<std::int32_t>(adjustment);
        const auto average = context_decay(context, 0x46, divisor);
        context_store(context, 0x46, static_cast<float>(average + addend));
        const auto target = count16_005cebe0(sequence + adjustment);
        const auto background = count16_005cebe0(static_cast<std::uint32_t>(background_count_005f7cb0()) + 1);
        const auto delta = difference16_005cebc0(background, target);
        context_store(context, 0x52, delta);
        auto rate = task_rate_005f7c50();
        const float lower_scale = -1.5f; // Original bits at 006EFE50: BFC00000.
        const float upper_scale = 1.5f; // Original bits at 006EA494: 3FC00000.
        auto limit_value = static_cast<std::int32_t>(static_cast<double>(rate) * lower_scale);
        if (delta >= limit_value) {
            rate = task_rate_005f7c50();
            limit_value = static_cast<std::int32_t>(static_cast<double>(rate) * upper_scale);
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

// === src/network/context_packet_task.cpp ===
namespace nr2003::network {

NR_ASSERT_LAYOUT_32((offsetof(core::TaskSignals, third_signal) == 0x48), "");

void __cdecl set_background_count_005f7d00(std::int32_t count) {
    core::task_signals_007559b8.counter_bc = count;
    core::acquire_task_signal_005f8f3e(&core::task_signals_007559b8.third_signal);
}

}
