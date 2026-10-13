#include "session_contexts.h"

#include <cassert>
#include <cstring>

namespace nr2003::network {

void check_session_context_primitives() {
    auto* context = socket_context_storage_00f0d698[43];
    std::uint8_t saved[0x128D];
    std::memcpy(saved, context, sizeof(saved));
    const decltype(&release_primary_context_005c28c0) releases[] = {
        release_primary_context_005c28c0, release_alternative_context_005c29d0};
    for (auto release : releases) {
        std::memset(context, 0xA5, sizeof(saved));
        release(context);
        for (std::size_t i = 0; i < sizeof(saved); ++i)
            assert(context[i] == ((i == 0 || (i >= 9 && i < 13)) ? 0 : 0xA5));
    }
    std::memset(context, 0xA5, sizeof(saved));
    request_context_close_005c2ce0(context);
    request_context_close_005c2ce0(context);
    for (std::size_t i = 0; i < sizeof(saved); ++i)
        assert(context[i] == (i == 0x24 ? 1 : 0xA5));
    std::memcpy(context, saved, sizeof(saved));
    for (const auto& record : context_message_storage_00f406d8)
        for (auto byte : record) assert(byte == 0);
    for (const auto& record : context_transfer_storage_00f45ef0)
        for (auto byte : record) assert(byte == 0);
}

}
