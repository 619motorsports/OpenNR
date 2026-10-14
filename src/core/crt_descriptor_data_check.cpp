#include "crt_descriptor_state.h"

#include <cassert>

namespace nr2003::core {

void check_crt_descriptor_data() {
    assert(crt_descriptor_count_00faec80 == 0);
    for (auto* block : crt_descriptor_blocks_00faeb80) assert(block == nullptr);
    for (auto byte : crt_stdin_buffer_00faeca0) assert(byte == 0);
    const auto& input = crt_static_streams_0075cc90[0];
    assert(input.current == crt_stdin_buffer_00faeca0 && input.buffer == input.current);
    assert(input.remaining == 0 && input.flags == 0x101 && input.descriptor == 0);
    for (std::size_t i = 0; i < 12; ++i) assert(input.unknown_14[i] == (i == 5 ? 0x10 : 0));
    for (std::size_t i = 1; i < 20; ++i) {
        const auto& stream = crt_static_streams_0075cc90[i];
        assert(stream.current == nullptr && stream.remaining == 0 && stream.buffer == nullptr);
        assert(stream.flags == (i < 3 ? 2u : 0u));
        assert(stream.descriptor == (i < 3 ? static_cast<std::int32_t>(i) : 0));
        for (auto byte : stream.unknown_14) assert(byte == 0);
    }
}

}
