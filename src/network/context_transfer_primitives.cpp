#include "context_transfers.h"
#include "context_protocol_internal.h"

namespace nr2003::network {

// Main 005C3FF0..005C4001. Copy the acknowledged position before rereading retries.
__declspec(noinline) void __cdecl rewind_transfer_005c3ff0(std::uint8_t*, std::uint8_t* transfer) {
    using Word = std::uint32_t;
    const Word object = reinterpret_cast<Word>(transfer);
    const Word acknowledged = *reinterpret_cast<const volatile Word*>(object + 0x0Cu);
    *reinterpret_cast<volatile Word*>(object + 4u) = acknowledged;
    auto* const retries = reinterpret_cast<volatile Word*>(object + 0x10u);
    *retries += 1u;
}

void __cdecl acknowledge_transfer_position_005c4010(std::uint8_t*, std::uint8_t* transfer, std::uint32_t position) {
    if (context_load<std::uint32_t>(transfer, 0xC) < position)
        context_store(transfer, 0x1C, interrupt_count_005f7cd0());
    context_store(transfer, 0xC, position);
    context_store(transfer, 0x10, 0u);
}

void __cdecl advance_context_copy_005c4040(std::uint8_t* context, std::uint32_t bytes) {
    context_add(context, 0x5E3, bytes);
    const auto count = alternative_context_005c2e00(context) ? server_count_005f7cc0() : background_count_005f7cb0();
    context_store(context, 0x11ED, count10_005cebb0(count));
}

void __cdecl flush_context_copy_005c3e60(std::uint8_t* context) {
    if (context_load<std::int32_t>(context, 0x11F1) != 1 || context[0x5EB] == 0) return;
    const auto bytes = context_load<std::uint32_t>(context, 0x5E3);
    if (bytes != 0) {
        auto* destination = context_load<std::uint8_t*>(context, 0x5E7);
        const auto* source = context + 0x5ED;
        for (auto words = bytes >> 2; words != 0; --words) {
            context_store(destination, 0, context_load<std::uint32_t>(source, 0));
            source += 4;
            destination += 4;
        }
        for (auto tail = bytes & 3; tail != 0; --tail) *destination++ = *source++;
    }
    const auto received = context_load<std::uint32_t>(context, 0x5E3);
    const auto expected = context_load<std::uint32_t>(context, 0x5DF);
    context_store(context, 0x11F1, 3u - static_cast<std::uint32_t>(received != expected));
}

}
