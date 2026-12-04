#include "server_context_protocol.h"
#include "context_protocol_internal.h"
#include "context_protected_values.h"
#include "core/game_main.h"
#include "core/random.h"
#include "core/x87_integer.h"
#include "runtime/rts.h"

namespace nr2003::server {

void __cdecl set_context_state_005c2f90(std::uint8_t*, std::uint32_t);
void __cdecl report_context_status_005c2c00(void*, std::int32_t, const char*);
void __cdecl write_context_status_005c2c40(void*, const char*);
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl background_count_005f77c0();
std::int32_t __cdecl server_count_005f77d0();
void __cdecl set_background_count_005f7810(std::int32_t);
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
std::uint32_t __cdecl count16_005ce6f0(std::uint32_t);
std::int32_t __cdecl difference16_005ce6d0(std::uint32_t, std::uint32_t);
extern std::uint8_t socket_contexts_00f0c708[44][0x128D];
extern std::uint8_t connection_log_flag_00f44f49;

namespace {

using network::context_load;
using network::context_store;
using network::context_add;
using network::context_socket;
using network::copy_close_timeout;

bool alternative_context(const std::uint8_t* context) {
    // The strict address comparison in Server 005C2910 distinguishes row zero.
    return reinterpret_cast<std::uintptr_t>(context) >
        reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[0]);
}

bool should_report(bool alternative) {
    return !alternative || static_cast<const volatile std::uint8_t&>(connection_log_flag_00f44f49) != 0;
}

void report_status(std::uint8_t* context, std::int32_t status) {
    report_context_status_005c2c00(context, status, nullptr);
}

void report_if_enabled(std::uint8_t* context, std::int32_t status) {
    if (should_report(alternative_context(context))) report_status(context, status);
}

void set_context_error(std::uint8_t* context, std::uint32_t status) {
    context_store(context, 0x1289, status);
}

void set_context_phase(std::uint8_t* context, std::uint32_t phase) {
    context_store(context, 5, phase);
}

void set_record_type(std::uint8_t* record, std::uint16_t type) {
    const auto bits = context_load<std::uint16_t>(record, 0) & 0xFFC0;
    context_store(record, 0, static_cast<std::uint16_t>(bits | (type * 2 - 1)));
}

int record_type(const std::uint8_t* record) {
    const auto word = context_load<std::uint16_t>(record, 0);
    return (word & 1) != 0 ? ((word >> 1) & 0x1F) + 1 : 0;
}

int continuation_slots(const std::uint8_t* record) {
    return (context_load<std::uint16_t>(record, 0) & 0x3C0) >> 6;
}

std::int32_t rate_multiple(std::uint32_t multiplier) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(task_get_rate_005f7760()) * multiplier);
}

std::uint16_t primary_sequence(std::uint8_t* context, std::uint32_t backstep) {
    const auto baseline = context_load<std::uint32_t>(context, 0x1D);
    const auto count = count16_005ce6f0(interrupt_count_005f77e0() - backstep);
    const auto delta = difference16_005ce6d0(count, baseline);
    return static_cast<std::uint16_t>(count16_005ce6f0(static_cast<std::uint32_t>(delta) +
        context_load<std::uint32_t>(context, 0x19)));
}

// Server 005CDFE0 and 005CE020 use the live dedicated scheduler rate.
void reset_rates(std::uint8_t* context) {
    auto* socket = context_socket(context);
    context_store(context, 0x32, socket->dispatch->send_interval(socket));
    context_store(context, 0x36, socket->dispatch->receive_interval(socket));
    context_store(context, 0x3A, 0u);
    context_store(context, 0x3E, 0u);
    context_store(context, 0x42, rate_multiple(25));
}

bool check_rates(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto send = context_load<std::int32_t>(context, 0x32);
    if (socket->dispatch->send_interval(socket) == send) {
        const auto receive = context_load<std::int32_t>(context, 0x36);
        if (socket->dispatch->receive_interval(socket) == receive) {
            if (send == 0 || receive == 0) {
                write_context_status_005c2c40(context, "Device 'send/recv every' invalid");
                return false;
            }
            if (context_add(context, 0x42, UINT32_MAX) > 0) return true;
            const auto send_threshold = (rate_multiple(25) / send) / 3;
            if (context_load<std::int32_t>(context, 0x3A) < send_threshold) {
                set_context_error(context, 0x3F6);
                report_if_enabled(context, 0x3F6);
                return false;
            }
            const auto receive_threshold = (rate_multiple(25) / receive) / 3;
            if (context_load<std::int32_t>(context, 0x3E) < receive_threshold) {
                set_context_error(context, 0x3F5);
                report_if_enabled(context, 0x3F5);
                return false;
            }
        }
    }
    reset_rates(context);
    return true;
}

void copy_forward(std::uint8_t* destination, const std::uint8_t* source, std::uint32_t bytes) {
    for (auto words = bytes >> 2; words != 0; --words) {
        context_store(destination, 0, context_load<std::uint32_t>(source, 0));
        destination += 4;
        source += 4;
    }
    for (auto tail = bytes & 3; tail != 0; --tail) *destination++ = *source++;
}

// Server 005C3970 publishes the prefetched block after its owner binds a destination.
void flush_context_copy(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x11F1) != 1 || context[0x5EB] == 0) return;
    if (const auto bytes = context_load<std::uint32_t>(context, 0x5E3); bytes != 0)
        copy_forward(context_load<std::uint8_t*>(context, 0x5E7), context + 0x5ED, bytes);
    const auto received = context_load<std::uint32_t>(context, 0x5E3);
    const auto expected = context_load<std::uint32_t>(context, 0x5DF);
    context_store(context, 0x11F1, received == expected ? 3u : 2u);
}

std::uint32_t transfer_clock(std::uint8_t* context) {
    const auto count = alternative_context(context) ? server_count_005f77d0() : background_count_005f77c0();
    return count10_005ce6c0(static_cast<std::uint32_t>(count));
}

void advance_copy(std::uint8_t* context, std::uint32_t bytes) {
    context_add(context, 0x5E3, bytes);
    context_store(context, 0x11ED, transfer_clock(context));
}

void rewind_transfer(std::uint8_t* transfer) {
    context_store(transfer, 4, context_load<std::uint32_t>(transfer, 0xC));
    context_add(transfer, 0x10, 1);
}

void acknowledge_position(std::uint8_t* transfer, std::uint32_t position) {
    if (context_load<std::uint32_t>(transfer, 0xC) < position)
        context_store(transfer, 0x1C, interrupt_count_005f77e0());
    context_store(transfer, 0xC, position);
    context_store(transfer, 0x10, 0u);
}

// Server 005C38F0: a mismatched tag rewinds instead of acknowledging data.
void receive_transfer_ack(std::uint8_t* context, const std::uint8_t* record) {
    const auto complete = (record[0] & 0x40) != 0;
    auto position = context_load<std::uint32_t>(record, 4);
    const auto tag = record[2];
    auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
    if (transfer == nullptr) return;
    if (tag != transfer[0x22]) {
        acknowledge_position(transfer, 0);
        rewind_transfer(transfer);
        return;
    }
    if (complete) {
        context_store(transfer, 4, position);
        context_store(transfer, 8, position);
    } else {
        const auto high = context_load<std::uint32_t>(transfer, 8);
        if (high < position) position = high;
    }
    acknowledge_position(transfer, position);
    transfer[0x20] = 1;
}

// Server 005C36C0: pending transfers buffer locally until the receiver is bound.
void receive_transfer_bytes(std::uint8_t* context, const std::uint8_t* record) {
    const auto bytes = static_cast<std::uint32_t>(context_load<std::uint16_t>(record, 0) >> 6);
    const auto position = context_load<std::uint32_t>(record, 4);
    const auto tag = record[2];
    const auto target = record[3];
    auto* source = record + 8;
    switch (context_load<std::uint32_t>(context, 0x11F1)) {
    case 0:
        goto begin_transfer;
    case 1:
        goto inspect_transfer;
    case 2:
        if (context[0x11F6] == tag && position == context_load<std::uint32_t>(context, 0x5E3)) {
            if (bytes != 0) {
                copy_forward(context_load<std::uint8_t*>(context, 0x5E7) + position, source, bytes);
                advance_copy(context, bytes);
            }
            if (context_load<std::uint32_t>(context, 0x5E3) == context_load<std::uint32_t>(context, 0x5DF))
                context_store(context, 0x11F1, 3u);
        }
        break;
    case 3:
        break;
    default:
        return;
    }
    context[0x11F7] = 1;
    return;

begin_transfer:
    if (context[0x11F6] == tag || position != 0) {
        context[0x11F7] = 1;
        return;
    }
    context_store(context, 0x5DF, context_load<std::uint32_t>(source, 0));
    source += 4;
    context_store(context, 0x5E3, 0u);
    context_store(context, 0x11ED, transfer_clock(context));
    context_store(context, 0x5E7, 0u);
    context[0x5EB] = 0;
    context[0x5EC] = 0;
    context[0x11F5] = target;
    context[0x11F6] = tag;
    context[0x11F7] = 1;
    context[0x11F8] = 1;
    context_store(context, 0x11F1, 1u);

inspect_transfer:
    if (context[0x11F6] != tag) {
        if (context[0x5EC] != 0) {
            context_store(context, 0x11F1, 0u);
            context[0x5EC] = 0;
            goto begin_transfer;
        }
    } else if (context[0x5EC] != 0) {
        const auto received = context_load<std::uint32_t>(context, 0x5E3);
        const auto expected = context_load<std::uint32_t>(context, 0x5DF);
        if (received != expected) advance_copy(context, expected - received);
        if (bytes + position == context_load<std::uint32_t>(context, 0x5DF)) {
            context_store(context, 0x11F1, 0u);
            context[0x5EC] = 0;
        }
        context[0x11F7] = 1;
        return;
    }
    if (context[0x11F6] == tag && position == context_load<std::uint32_t>(context, 0x5E3)) {
        auto amount = static_cast<std::int32_t>(0xC00u - context_load<std::uint32_t>(context, 0x5E3));
        if (static_cast<std::int32_t>(bytes) <= amount) amount = static_cast<std::int32_t>(bytes);
        if (amount > 0) {
            copy_forward(context + position + 0x5ED, source, amount);
            advance_copy(context, amount);
        }
    }
    context[0x11F7] = 1;
}

template<network::SocketSizeGetter network::SocketDispatch::*Slot>
std::uint32_t context_capacity(std::uint8_t* context) {
    auto* socket = context_socket(context);
    if (socket->dispatch->state(socket) != 2) return 0;
    const auto size = (socket->dispatch->*Slot)(socket);
    return size > 0x404 ? 0x404 : size;
}

std::int32_t packet_slots(std::uint32_t capacity) {
    return capacity > 4 ? (capacity - 4) >> 4 : 0;
}

// Server 005CE580, including the terminal acknowledgement/data pair of 005C3640.
void process_packet(std::uint8_t* context) {
    const auto slots = packet_slots(context_capacity<&network::SocketDispatch::receive_size>(context));
    auto* socket = context_socket(context);
    auto* packet = socket->dispatch->receive_buffer(socket);
    auto cursor = reinterpret_cast<std::uintptr_t>(packet) + 4;
    const auto end = cursor + slots * 16;
    while (cursor < end) {
        auto* record = reinterpret_cast<std::uint8_t*>(cursor);
        const auto type = record_type(record);
        if (type == 0x20) {
            const auto extra = continuation_slots(record);
            const auto count = extra + 1;
            if (cursor + count * 16 <= end && ::ringbufAvail(context + 0x11F9) > extra)
                ::ringbufWrite(context + 0x11F9, count, record);
            cursor += (continuation_slots(record) + 1) * 16;
            continue;
        }
        if (type == 1) return;
        if (type == 2) {
            receive_transfer_bytes(context, record);
            return;
        }
        if (type == 3) {
            receive_transfer_ack(context, record);
            record += 16;
            if (cursor + 16 < end && record_type(record) == 2) receive_transfer_bytes(context, record);
            return;
        }
        if (type == 0x11) {
            socket = context_socket(context);
            socket->dispatch->read_address(socket, record);
        } else if (::ringbufAvail(context + 0x11F9) > 0) {
            ::ringbufWrite(context + 0x11F9, 1, record);
        }
        cursor += 16;
    }
}

float context_transfer_ratio(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 1) != 2) return 0.0f;
    const auto divisor = rate_multiple(3);
    const auto ratio = static_cast<float>(static_cast<long double>(context_load<float>(context, 0x46)) / divisor);
    const auto rate = task_get_rate_005f7760();
    return static_cast<float>(static_cast<long double>(ratio) / rate);
}

// Server 005C3A70 truncates the x87 timeout bias before the integer interval test.
void update_transfer_timeout(std::uint8_t* context, std::uint8_t* transfer) {
    auto* socket = context_socket(context);
    const auto ratio = context_transfer_ratio(context);
    const auto rate = task_get_rate_005f7760();
    const auto adjustment = (static_cast<long double>(rate) * ratio + 1.0L) * -3.0L;
    const auto bias = static_cast<std::uint32_t>(core::binding_truncate_integer(adjustment));
    const auto send = socket->dispatch->send_interval(socket);
    const auto receive = socket->dispatch->receive_interval(socket);
    const auto retries = context_load<std::uint32_t>(transfer, 0x10);
    const auto acknowledged = context_load<std::uint32_t>(transfer, 0xC);
    const auto position = context_load<std::uint32_t>(transfer, 4);
    const auto interval = (static_cast<std::uint32_t>(send) - bias + receive) * (retries + 1);
    if (acknowledged != position) {
        const auto elapsed = interrupt_count_005f77e0() - context_load<std::uint32_t>(transfer, 0x1C);
        if (static_cast<std::int32_t>(interval) < static_cast<std::int32_t>(elapsed)) rewind_transfer(transfer);
    }
}

std::int32_t transfer_slots(std::uint8_t* context) {
    const auto pending = context[0x11F7] != 0;
    auto* transfer = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
    if (transfer == nullptr) return pending;
    update_transfer_timeout(context, transfer);
    const auto position = context_load<std::uint32_t>(transfer, 4);
    const auto remaining = context_load<std::uint32_t>(transfer, 0) - position + (position == 0 ? 4u : 0u);
    return pending + 1 + ((remaining + 7) >> 4);
}

std::int32_t reserve_slots(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x2A) > 0) return context[0x11F7] != 0;
    const auto transfer = transfer_slots(context);
    const auto slots = packet_slots(context_capacity<&network::SocketDispatch::send_capacity>(context));
    return transfer <= slots ? transfer : slots;
}

// Server 005CD9E0: send ordinary records first, then ACK and transfer data.
void build_packet(std::uint8_t* context, std::uint8_t* packet,
                  std::uint32_t& length, std::int32_t& special_count) {
    length = 0;
    special_count = 0;
    std::int32_t used = 0;
    if (alternative_context(context)) {
        packet[0] = 3;
        packet[1] = context[0x22];
        context_store(packet, 2, static_cast<std::uint16_t>(count16_005ce6f0(server_count_005f77d0())));
    } else {
        packet[0] = 4;
        packet[1] = 0;
        context_store(packet, 2, primary_sequence(context, 1));
    }
    length = 4;
    const auto capacity = context_capacity<&network::SocketDispatch::send_capacity>(context);
    const auto slots = packet_slots(capacity);
    const auto reserve = reserve_slots(context);
    auto* queue = context + 0xA2;
    const auto available = ::ringbufUsed(queue);
    auto ordinary = slots - reserve;
    if (available < ordinary) ordinary = available;
    const auto discarded = static_cast<std::int32_t>(static_cast<std::uint32_t>(available) - ordinary);
    const auto transfer = transfer_slots(context);
    auto remaining = slots - ordinary;
    if (transfer <= remaining) remaining = transfer;

    while (ordinary > 0) {
        auto* record = packet + used * 16 + 4;
        ::ringbufRead(record, 1, queue);
        int count = 1;
        if (record_type(record) == 0x20) {
            const auto extra = continuation_slots(record);
            count += extra;
            if (extra >= ordinary) {
                ordinary -= count;
                ::ringbufAdvanceTail(queue, extra);
                continue;
            }
            ::ringbufRead(record + 16, extra, queue);
        }
        ordinary -= count;
        used += count;
        length += count * 16;
    }
    if (discarded > 0) ::ringbufAdvanceTail(queue, discarded);
    if (context[0x11F7] != 0) {
        auto* record = packet + used * 16 + 4;
        set_record_type(record, 3);
        const auto complete = context[0x5EC] != 0;
        auto word = context_load<std::uint16_t>(record, 0);
        context[0x11F7] = 0;
        context_store(record, 4, context_load<std::uint32_t>(context, 0x5E3));
        const auto tag = context[0x11F6];
        word ^= ((static_cast<unsigned>(complete) << 6) ^ word) & 0x40;
        context_store(record, 0, word);
        record[2] = tag;
        --remaining;
        ++used;
        length += 16;
    }
    if (remaining > 0) {
        auto* entry = static_cast<std::uint8_t*>(::ringbufTail(context + 0xB6));
        auto* record = packet + used * 16 + 4;
        set_record_type(record, 2);
        const auto target = entry[0x21];
        record[2] = entry[0x22];
        const auto position = context_load<std::uint32_t>(entry, 4);
        record[3] = target;
        length += 8;
        context_store(record, 4, position);
        auto* destination = record + 8;
        if (position == 0) {
            context_store(destination, 0, context_load<std::uint32_t>(entry, 0));
            destination += 4;
            length += 4;
        }
        const auto space = static_cast<std::int32_t>(capacity - length);
        auto amount = static_cast<std::int32_t>(context_load<std::uint32_t>(entry, 0) -
                                                context_load<std::uint32_t>(entry, 4));
        if (space <= amount) amount = space;
        const auto encoded = static_cast<std::uint16_t>((record[0] & 0x3F) ^ (static_cast<std::uint32_t>(amount) << 6));
        context_store(record, 0, encoded);
        if ((encoded & 0xFFC0) != 0) {
            const auto* source = context_load<std::uint8_t*>(entry, 0x14) + context_load<std::uint32_t>(entry, 4);
            copy_forward(destination, source, encoded >> 6);
        }
        const auto copied = context_load<std::uint16_t>(record, 0) >> 6;
        const auto advanced = context_load<std::uint32_t>(entry, 4) + copied;
        context_store(entry, 4, advanced);
        if (context_load<std::uint32_t>(entry, 8) < advanced) context_store(entry, 8, advanced);
        length += copied;
        special_count = copied;
    }
    if (remaining == 0 && used < slots) {
        set_record_type(packet + used * 16 + 4, 1);
        length += 16;
    }
}

void update_packet_adjustment(std::uint8_t* context, std::int32_t sample) {
    const auto divisor = rate_multiple(3);
    const auto average = network::context_decay(context, 0x46, divisor);
    context_store(context, 0x46, static_cast<float>(average + sample));
}

std::int32_t rate_limit(float scale) {
    const auto rate = task_get_rate_005f7760();
    const auto value = core::binding_truncate_integer(static_cast<long double>(rate) * scale);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(value));
}

// Server 005CE230: address/version exchange, remote close and serial-number window.
bool decode_packet(std::uint8_t* context) {
    const auto alternative = alternative_context(context);
    auto* socket = context_socket(context);
    auto* packet = socket->dispatch->receive_buffer(socket);
    if (packet[0] == 0xE1) {
        socket->dispatch->read_address(socket, packet + 4);
        const auto* version = reinterpret_cast<const char*>(packet + 0x14);
        char product[64];
        int major, minor, first, second;
        if (std::strlen(version) > 62 ||
            static_cast<int>(::productFromVersionString(product, &major, &minor, &first, &second, version)) == 0 ||
            ::productMajorVersion() != major || ::productMinorVersion() != minor) {
            report_status(context, 0x420);
            set_context_error(context, 0x420);
            set_context_state_005c2f90(context, 4);
        }
    }
    const volatile auto flags = context_load<std::uint32_t>(packet, 0);
    if (static_cast<std::uint8_t>(flags) == 0xF0) {
        context[0x25] = 1;
        set_context_state_005c2f90(context, 3);
        copy_close_timeout(context);
        context_store(context, 0x26, 0u);
        const auto status = alternative ? 0x3F9 : 0x407;
        set_context_error(context, status);
        if (should_report(alternative)) report_status(context, status);
        return false;
    }
    if (alternative ? (flags & 4) == 0 : (flags & 1) == 0) return false;
    if (context[0x21] == 0 && alternative && record_type(packet + 4) == 0x11) {
        socket = context_socket(context);
        socket->dispatch->read_address(socket, packet + 4);
    }
    bool future = false;
    if (alternative) {
        const auto next = count16_005ce6f0(static_cast<std::uint32_t>(server_count_005f77d0()) + 1);
        future = difference16_005ce6d0(count16_005ce6f0(context_load<std::uint16_t>(packet, 2)), next) >= 0;
    }
    if (context[0x21] != 0) {
        const auto previous = context_load<std::uint32_t>(context, 0x19);
        if (difference16_005ce6d0(count16_005ce6f0(context_load<std::uint16_t>(packet, 2)), previous) < 1 || future)
            return false;
    }
    context[0x21] = 1;
    const auto sequence = count16_005ce6f0(context_load<std::uint16_t>(packet, 2));
    context_store(context, 0x19, sequence);
    if (alternative) {
        const auto next = count16_005ce6f0(static_cast<std::uint32_t>(server_count_005f77d0()) + 1);
        context_store(context, 0x1D, next);
        const auto difference = difference16_005ce6d0(next, sequence);
        const auto adjustment = static_cast<std::uint8_t>(difference < 0 ? 0 : difference / 2);
        context[0x22] = adjustment;
        update_packet_adjustment(context, adjustment);
        return true;
    }
    context_store(context, 0x1D, count16_005ce6f0(interrupt_count_005f77e0()));
    if ((packet[0] & 2) == 0) return true;
    const auto adjustment = packet[1];
    context[0x22] = adjustment;
    update_packet_adjustment(context, adjustment);
    const auto target = count16_005ce6f0(sequence + adjustment);
    const auto background = count16_005ce6f0(static_cast<std::uint32_t>(background_count_005f77c0()) + 1);
    const auto delta = difference16_005ce6d0(background, target);
    context_store(context, 0x52, delta);
    if (delta >= rate_limit(-1.5f) && delta <= rate_limit(1.5f)) {
        context_store(context, 0x56, 0u);
        return true;
    }
    const auto previous = context_load<std::uint32_t>(context, 0x56);
    auto now = interrupt_count_005f77e0();
    if (previous != 0) {
        if (static_cast<std::int32_t>(now - previous) <= rate_multiple(2)) return true;
        set_background_count_005f7810(static_cast<std::int32_t>(count16_005ce6f0(target - 1)));
        now = interrupt_count_005f77e0();
    }
    context_store(context, 0x56, now);
    return true;
}

float read_receive_threshold(std::uint8_t* context) {
    auto* lock = context + 0x66;
    lock_protected_005f53a0(lock);
    const auto bits = *context_load<std::uint32_t*>(context, 0x5A) ^ *context_load<std::uint32_t*>(context, 0x62);
    unlock_protected_005f53b0(lock);
    float threshold;
    std::memcpy(&threshold, &bits, sizeof threshold);
    return threshold;
}

void update_receive_threshold(std::uint8_t* context) {
    auto* record = context + 0x5A;
    auto* lock = context + 0x66;
    if (read_receive_threshold(context) == 0.0f) {
        if (context[0x23] == 0) return;
        const float initial = 0.01f; // Server immediate 3C23D70A.
        auto* mask = protected_values::mask();
        auto* fault = protected_values::fault();
        lock_protected_005f53a0(lock);
        const auto bits = *context_load<std::uint32_t*>(context, 0x5E) ^ *mask;
        if (bits != *context_load<std::uint32_t*>(context, 0x5A)) {
            std::uint32_t stamp;
            do {
                stamp = static_cast<std::uint32_t>(rdtsc_005cf80c());
                *fault = stamp;
            } while (stamp == 0);
        }
        if ((rdtsc_005cf80c() & 0x3F) == 0)
            refill_key_004f63d0(record, nullptr, context_load<void*>(context, 0x62), 4);
        network::xor_bytes_00425e80(record, nullptr, context_load<void*>(context, 0x5A),
                                   &initial, context_load<void*>(context, 0x62), 4);
        network::xor_bytes_00425e80(record, nullptr, context_load<void*>(context, 0x5E),
                                   mask, context_load<void*>(context, 0x5A), 4);
        if ((rdtsc_005cf80c() & 0x3FF) == 0) {
            auto* moved = relocate_protected_0051c0e0(record, nullptr, context_load<void*>(context, 0x62));
            context_store(context, 0x62, moved);
        }
        if ((rdtsc_005cf80c() & 0x1FF) == 0) {
            auto* moved = relocate_protected_0051c0e0(record, nullptr, context_load<void*>(context, 0x5A));
            context_store(context, 0x5A, moved);
        }
        if ((rdtsc_005cf80c() & 0x7FF) == 0) {
            auto* moved = relocate_protected_0051c0e0(record, nullptr, context_load<void*>(context, 0x5E));
            context_store(context, 0x5E, moved);
        }
        unlock_protected_005f53b0(lock);
        return;
    }
    const auto draw = static_cast<long double>(core::server_random_uniform_005f51c0(0));
    const auto jitter = static_cast<float>(draw * 0.001f); // 006E967C.
    float threshold;
    lock_protected_005f53a0(lock);
    network::xor_bytes_00425e80(record, nullptr, &threshold, context_load<void*>(context, 0x5A),
                               context_load<void*>(context, 0x62), 4);
    unlock_protected_005f53b0(lock);
    float replacement = static_cast<float>(static_cast<long double>(threshold) + jitter);
    store_protected_float_0051bf00(record, nullptr, &replacement);
}

bool accept_packet(std::uint8_t* context) {
    if (read_receive_threshold(context) == 0.0f) return true;
    const auto threshold = read_receive_threshold(context);
    return static_cast<long double>(threshold) < core::server_random_uniform_005f51c0(0);
}

} // namespace

// Server 005C2950. Transfers reserve space before ordinary records can use it.
std::int32_t __cdecl context_send_available_005c2950(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 1) != 2 ||
        context_load<std::int32_t>(context, 0x2e) > 0) return 0;
    const auto capacity = packet_slots(context_capacity<&network::SocketDispatch::send_capacity>(context));
    const auto used = static_cast<std::uint32_t>(::ringbufUsed(context + 0xa2));
    const auto occupied = static_cast<std::int32_t>(used + static_cast<std::uint32_t>(reserve_slots(context)));
    if (capacity <= occupied) return 0;
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) - occupied);
}

// Server 005C29D0. A multi-record packet is queued in full or skipped.
void __cdecl enqueue_context_packets_005c29d0(std::uint8_t* context, std::int32_t count,
                                             const std::uint8_t* packets) {
    std::uint32_t index = 0;
    while (static_cast<std::int32_t>(index) < count) {
        const auto* packet = packets + (index << 4);
        if (record_type(packet) == 0x20) {
            const auto extra = continuation_slots(packet);
            if (context_send_available_005c2950(context) > extra)
                ::ringbufWrite(context + 0xa2, extra + 1, packet);
            index += continuation_slots(packet) + 1u;
        } else {
            if (record_type(packet) != 1 && context_send_available_005c2950(context) >= 1)
                ::ringbufWrite(context + 0xa2, 1, packet);
            ++index;
        }
    }
}

void __cdecl context_first_state1_005cd1c0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    const auto alternative = alternative_context(context);
    if (state == 4) {
        set_context_state_005c2f90(context, 4);
        copy_close_timeout(context);
        return;
    }
    if (context_load<std::int32_t>(context, 0xD) != 0) {
        socket = context_socket(context);
        if (socket->dispatch->progress(socket) && context_add(context, 0x15, UINT32_MAX) < 1) {
            if (should_report(alternative)) report_status(context, 0x3F3);
            set_context_state_005c2f90(context, 4);
            set_context_error(context, 0x3F3);
            copy_close_timeout(context);
            return;
        }
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 0u);
        copy_close_timeout(context);
        set_context_state_005c2f90(context, 3);
        return;
    }
    socket = context_socket(context);
    auto* packet = socket->dispatch->send_buffer(socket);
    const auto phase = context_load<std::int32_t>(context, 5);
    if (phase == 0) {
        socket->dispatch->begin(socket);
        set_context_phase(context, 1);
    } else if ((phase == 1 && state == 2) || phase == 2) {
        if (phase == 1) {
            set_context_phase(context, 2);
            socket = context_socket(context);
            context_store(context, 0x2E, socket->dispatch->send_interval(socket));
            if (!alternative) report_status(context, 0x405);
        }
        bool sent = false;
        if (alternative) {
            packet[0] = 0xE1;
            packet[1] = 0;
            context_store(packet, 2, static_cast<std::uint16_t>(count16_005ce6f0(server_count_005f77d0())));
            socket->dispatch->write_address(socket, packet + 4);
            auto* version = ::productVersionString();
            auto* destination = packet + 0x14;
            char character;
            do {
                character = *version++;
                *destination++ = static_cast<std::uint8_t>(character);
            } while (character != 0);
            if (context_load<std::int32_t>(context, 0x2E) <= 0 && socket->dispatch->ready(socket)) {
                auto send = socket->dispatch->send;
                const auto length = static_cast<std::uint32_t>(std::strlen(::productVersionString())) + 0x15;
                sent = send(socket, length);
            }
        } else {
            socket = context_socket(context);
            socket->dispatch->write_address(socket, packet + 4);
            std::memset(packet + 0x14, 0, 16);
            set_record_type(packet + 0x14, 1);
            if (context[0x21] != 0) {
                packet[0] = 4;
                context_store(packet, 2, primary_sequence(context, 0));
                packet[1] = 0;
                if (context_load<std::int32_t>(context, 0x2E) <= 0 && socket->dispatch->ready(socket))
                    sent = socket->dispatch->send(socket, 0x24);
            }
        }
        if (sent) context_store(context, 0x2E, socket->dispatch->send_interval(socket));
    }
    context_add(context, 0x2E, UINT32_MAX);
}

void __cdecl context_second_state1_005cd420(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    const auto alternative = alternative_context(context);
    if (state == 4) {
        set_context_state_005c2f90(context, 4);
        copy_close_timeout(context);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 0u);
        copy_close_timeout(context);
        set_context_state_005c2f90(context, 3);
        return;
    }
    const auto phase = context_load<std::int32_t>(context, 5);
    if (phase == 1) {
        if (state != 2) return;
        set_context_phase(context, 2);
        if (!alternative) report_status(context, 0x405);
    } else if (phase != 2) {
        return;
    }
    std::uint32_t length;
    while (context_load<std::int32_t>(context, 1) == 1 && context_load<std::int32_t>(context, 5) == 2) {
        socket = context_socket(context);
        if (!socket->dispatch->receive(socket, &length)) return;
        decode_packet(context);
        socket = context_socket(context);
        auto* packet = socket->dispatch->receive_buffer(socket);
        const volatile auto flags = alternative ? packet[0] : context_load<std::uint32_t>(packet, 0);
        if (alternative ? (flags & 4) != 0 : (flags & 3) == 3) {
            set_context_state_005c2f90(context, 2);
            if (should_report(alternative)) report_status(context, 0x402);
            reset_rates(context);
            const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
            socket = context_socket(context);
            auto receive = socket->dispatch->receive_interval;
            const auto period = static_cast<std::int32_t>(rate * context[0x22] * 3);
            context_store(context, 0x46, static_cast<float>(period));
            const auto interval = receive(socket);
            const auto scale = rate_multiple(10) / 2;
            auto send = socket->dispatch->send_interval;
            const auto window = static_cast<std::int32_t>(static_cast<std::uint32_t>(interval) * scale);
            context_store(context, 0x4A, static_cast<float>(window));
            context_store(context, 0x2E, send(socket));
            context_store(context, 0x2A, socket->dispatch->send_interval(socket));
            process_packet(context);
        }
    }
}

void __cdecl context_first_state2_005cd5d0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    // Stock send fault hook 005C3BA0 unconditionally clears AL.
    if (socket->dispatch->state(socket) != 2 || !check_rates(context)) {
        set_context_state_005c2f90(context, 4);
        copy_close_timeout(context);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 4u);
        copy_close_timeout(context);
        set_context_state_005c2f90(context, 3);
        return;
    }
    bool attempted = false;
    if (context_load<std::int32_t>(context, 0x2E) < 1) {
        socket = context_socket(context);
        if (socket->dispatch->ready(socket)) {
            attempted = true;
            auto* packet = socket->dispatch->send_buffer(socket);
            std::uint32_t length;
            std::int32_t special_count;
            build_packet(context, packet, length, special_count);
            socket = context_socket(context);
            if (socket->dispatch->send(socket, length)) {
                context_add(context, 0x3A, 1);
                const auto interval = socket->dispatch->send_interval(socket);
                context_store(context, 0x2E, interval);
                if (special_count > 0) context_store(context, 0x2A, static_cast<std::uint32_t>(interval) * 5);
            }
        }
    }
    if (!attempted) {
        const auto used = ::ringbufUsed(context + 0xA2);
        if (used > 0) ::ringbufAdvanceTail(context + 0xA2, used);
    }
    context_add(context, 0x2E, UINT32_MAX);
    context_add(context, 0x2A, UINT32_MAX);
}

void __cdecl context_second_state2_005cd6f0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    // Stock receive fault hook 005C3BB0 unconditionally clears AL.
    if (socket->dispatch->state(socket) != 2) {
        copy_close_timeout(context);
        set_context_state_005c2f90(context, 4);
        return;
    }
    if (context[0x24] != 0) {
        context_store(context, 0x26, 4u);
        copy_close_timeout(context);
        set_context_state_005c2f90(context, 3);
        return;
    }
    flush_context_copy(context);
    context_add(context, 0x4E, 1);
    update_receive_threshold(context);
    std::uint32_t length;
    socket = context_socket(context);
    while (socket->dispatch->receive(socket, &length)) {
        if (accept_packet(context)) {
            const auto divisor = rate_multiple(10) / 2;
            context_add(context, 0x3E, 1);
            const auto average = network::context_decay(context, 0x4a, divisor);
            const auto count = context_load<std::int32_t>(context, 0x4e);
            context_store(context, 0x4e, 0u);
            context_store(context, 0x4a, static_cast<float>(average + count));
            if (decode_packet(context)) process_packet(context);
        }
        socket = context_socket(context);
    }
}

void __cdecl context_first_state3_005cdd20(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    if (state == 4) {
        set_context_state_005c2f90(context, 4);
        copy_close_timeout(context);
        return;
    }
    switch (context_load<std::int32_t>(context, 5)) {
    case 0:
        if (state == 2 && context[0x25] == 0 && context_add(context, 0x26, UINT32_MAX) > 0) {
            if (socket->dispatch->ready(socket)) {
                auto* packet = socket->dispatch->send_buffer(socket);
                packet[0] = 0xF0;
                packet[1] = 0;
                context_store(packet, 2, std::uint16_t{0});
                set_record_type(packet + 4, 1);
                socket->dispatch->send(socket, 0x14);
            }
        } else {
            set_context_phase(context, 1);
            report_if_enabled(context, 0x406);
        }
        return;
    case 1:
        if (state != 0) {
            if (context_load<std::int32_t>(context, 0x11) != 0 && socket->dispatch->progress(socket) &&
                context_add(context, 0x15, UINT32_MAX) < 1) {
                set_context_state_005c2f90(context, 4);
                report_if_enabled(context, 0x3F4);
                return;
            }
            if (state != 3) socket->dispatch->close(socket);
            return;
        }
        if (context[0x24] == 0) {
            set_context_phase(context, 2);
            return;
        }
        break;
    case 2:
        if (context[0x24] == 0) return;
        break;
    default:
        return;
    }
    set_context_state_005c2f90(context, 0);
    report_if_enabled(context, 0x404);
}

void __cdecl context_second_state3_005cdec0(std::uint8_t* context) {
    auto* socket = context_socket(context);
    const auto state = socket->dispatch->state(socket);
    if (state == 4) {
        set_context_state_005c2f90(context, 4);
        copy_close_timeout(context);
        return;
    }
    // Stock uses the original context argument slot as the discarded receive length.
    auto length = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(context));
    if (state == 2) while (socket->dispatch->receive(socket, &length)) {}
}

void __cdecl context_state4_005cdf10(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x11) != 0) {
        auto* socket = context_socket(context);
        if (socket->dispatch->progress(socket) && context_add(context, 0x15, UINT32_MAX) < 1) {
            report_if_enabled(context, 0x3F4);
            socket = context_socket(context);
            socket->dispatch->force_close(socket);
        }
    }
    auto* socket = context_socket(context);
    switch (socket->dispatch->state(socket)) {
    case 0:
        if (context[0x24] != 0) {
            set_context_state_005c2f90(context, 0);
            report_if_enabled(context, 0x404);
        }
        return;
    case 1:
    case 2:
    case 4:
        socket->dispatch->close(socket);
    }
}

} // namespace nr2003::server
