#include "crt_heap.h"

#include <cassert>

namespace nr2003::core {
namespace {
std::uint32_t received_size;
std::int32_t handler_result;
std::int32_t __cdecl input_handler(std::uint32_t size) {
    received_size = size;
    return handler_result;
}
}

void check_crt_heap_data() {
    assert(crt_small_heap_threshold_00faeb64 == 0);
    assert(crt_heap_handle_00faeb68 == nullptr && crt_heap_mode_00faeb6c == 0);
    assert(crt_old_small_heap_threshold_0075fb3c == 0x1E0);
    assert(crt_new_handler_mode_00f9f4d4 == 0 && crt_new_handler_00f9f4d8 == nullptr);
    assert(crt_call_new_handler_006d2a77(0) == 0);
    assert(crt_call_new_handler_006d2a77(0xFFFFFFFF) == 0);
    const auto saved_handler = crt_new_handler_00f9f4d8;
    crt_new_handler_00f9f4d8 = input_handler;
    const std::int32_t results[] = {0, 7, -1};
    for (const auto result : results) {
        handler_result = result;
        assert(crt_call_new_handler_006d2a77(0xFFFFFFF1) == (result != 0));
        assert(received_size == 0xFFFFFFF1);
    }
    crt_new_handler_00f9f4d8 = saved_handler;
}

void check_crt_fill() {
    assert(crt_fill_006d5d40(nullptr, 7, 0) == nullptr);
    for (unsigned alignment = 0; alignment < 4; ++alignment) {
        for (unsigned count = 0; count <= 64; ++count) {
            for (int value = 0; value < 256; ++value) {
                alignas(4) unsigned char buffer[72];
                for (auto& byte : buffer) byte = 0xA5;
                auto* start = buffer + 4 + alignment;
                assert(crt_fill_006d5d40(start, value + 0x123400, count) == start);
                for (unsigned i = 0; i < sizeof(buffer); ++i)
                    assert(buffer[i] == (i >= 4 + alignment && i < 4 + alignment + count ? value : 0xA5));
            }
        }
    }
}

}
