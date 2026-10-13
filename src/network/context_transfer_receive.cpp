#include "context_transfers.h"
#include "context_protocol_internal.h"

namespace nr2003::network {

void __cdecl receive_transfer_bytes_005c3bb0(std::uint8_t* context, std::uint8_t tag,
    std::uint8_t target, std::uint32_t position, std::uint32_t encoded_bytes, const std::uint8_t* source) {
    const auto bytes = encoded_bytes & 0xFFFF;
    auto copy_forward = [](std::uint8_t* destination, const std::uint8_t* input, std::uint32_t count) {
        for (auto words = count >> 2; words != 0; --words) {
            context_store(destination, 0, context_load<std::uint32_t>(input, 0));
            destination += 4;
            input += 4;
        }
        for (auto tail = count & 3; tail != 0; --tail) *destination++ = *input++;
    };
    switch (context_load<std::uint32_t>(context, 0x11F1)) {
    case 0:
        goto begin_transfer;
    case 1:
        goto inspect_transfer;
    case 2:
        if (context[0x11F6] == tag && position == context_load<std::uint32_t>(context, 0x5E3)) {
            if (bytes != 0) {
                auto* destination = context_load<std::uint8_t*>(context, 0x5E7) + position;
                copy_forward(destination, source, bytes);
                advance_context_copy_005c4040(context, bytes);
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
    {
        const auto count = alternative_context_005c2e00(context) ? server_count_005f7cc0() : background_count_005f7cb0();
        context_store(context, 0x11ED, count10_005cebb0(count));
    }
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
        if (received != expected) advance_context_copy_005c4040(context, expected - received);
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
            advance_context_copy_005c4040(context, amount);
        }
    }
    context[0x11F7] = 1;
}

}
