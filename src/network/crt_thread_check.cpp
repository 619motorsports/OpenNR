#include "crt_thread.h"

#include <cassert>

namespace nr2003::core {

void check_crt_thread_initialization() {
    assert(crt_tls_index_0075d74c == TLS_OUT_OF_INDEXES);
    assert(crt_thread_begin_hook_0075cb9c == crt_empty_thread_hook_006c4e79);
    assert(crt_thread_end_hook_0075cba0 == crt_empty_thread_hook_006c4e79);
    CrtThreadData data;
    auto* bytes = reinterpret_cast<std::uint8_t*>(&data);
    for (std::size_t i = 0; i < sizeof(data); ++i) bytes[i] = 0xA5;
    initialize_thread_data_006cfae6(&data);
    assert(data.random_seed == 1);
    assert(data.actions == crt_default_actions_0075d9d8);
    for (std::size_t i = 0; i < sizeof(data); ++i) {
        if ((i >= 0x14 && i < 0x18) || (i >= 0x50 && i < 0x54)) continue;
        assert(bytes[i] == 0xA5);
    }
    const std::uint32_t codes[10] = {0xC0000005UL, 0xC000001DUL, 0xC0000096UL,
        0xC000008DUL, 0xC000008EUL, 0xC000008FUL, 0xC0000090UL, 0xC0000091UL,
        0xC0000092UL, 0xC0000093UL};
    for (std::size_t i = 0; i < 10; ++i) {
        assert(crt_default_actions_0075d9d8[i].exception_code == codes[i]);
        assert(crt_default_actions_0075d9d8[i].signal_number == (i == 0 ? 11 : i < 3 ? 4 : 8));
        assert(crt_default_actions_0075d9d8[i].action == 0);
    }
    assert(crt_error_map_0075d870[0].os_error == 1);
    assert(crt_error_map_0075d870[5].os_error == 6);
    assert(crt_error_map_0075d870[5].errno_value == 9);
    assert(crt_error_map_0075d870[30].os_error == 6);
    assert(crt_error_map_0075d870[30].errno_value == 22);
    assert(crt_error_map_0075d870[44].os_error == 1816);
    assert(crt_error_map_0075d870[44].errno_value == 12);
}

}
