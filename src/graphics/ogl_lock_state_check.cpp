#include "ogl_texture_runtime.h"
#include <array>
#include <cassert>

namespace nr::graphics {

void check_ogl_lock_state() {
    const std::array<std::uint32_t, 8> sizes{
        0, 1, 24, 4096, 0x7fffffff, 0xffffffe0, 0xffffffe1, 0xffffffff
    };
    assert(ogl_new_handler_1017ab58 == nullptr);
    assert(ogl_malloc_retry_1017ab5c == 0);
    for (const auto size : sizes) {
        assert(call_ogl_new_handler_10061572(size) == 0);
        assert(ogl_new_handler_1017ab58 == nullptr);
    }
    const std::array<CRITICAL_SECTION*, 4> locks{
        &ogl_static_lock_1017a9e0, &ogl_static_lock_1017a9f8,
        &ogl_static_lock_1017aa10, &ogl_static_lock_1017aa28
    };
    for (const auto lock : locks) {
        const auto bytes = reinterpret_cast<const unsigned char*>(lock);
        for (std::size_t index = 0; index != sizeof(*lock); ++index) assert(bytes[index] == 0);
    }
    for (std::size_t index = 0; index != 48; ++index) {
        void* expected = nullptr;
        if (index == 1) expected = locks[0];
        if (index == 17) expected = locks[1];
        if (index == 9) expected = locks[2];
        if (index == 13) expected = locks[3];
        assert(ogl_lock_table_100728a0[index] == expected);
    }
}

}
