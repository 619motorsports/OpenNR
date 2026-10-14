#include "audio_buffer_layout.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_audio_buffer_pool() {
    auto saved = audio_buffer_storage_00f9ddf8;
    auto* saved_pointer = audio_buffer_pool_00f9ddf0;
    std::memset(&audio_buffer_storage_00f9ddf8, 0xa5, sizeof(audio_buffer_storage_00f9ddf8));
    initialize_audio_buffer_pool_006c3c10();
    bind_audio_buffer_pool_006c3c90();
    auto& pool = audio_buffer_storage_00f9ddf8;
    assert(pool.begin == reinterpret_cast<std::uint8_t*>(pool.entries));
    assert(pool.bytes == 5056 && pool.stride == 79);
    for (std::uint32_t index = 0; index < 64; ++index) {
        void* link;
        std::memcpy(&link, &pool.entries[index], 4);
        assert(link == (index == 63 ? nullptr : &pool.entries[index + 1]));
        const auto* raw = reinterpret_cast<const std::uint8_t*>(&pool.entries[index]);
        for (std::uint32_t byte = 4; byte < 79; ++byte) assert(raw[byte] == 0xa5);
    }
    for (std::uint32_t index = 0; index < 63; ++index) assert(allocate_backend_two_buffer_004f42b0(0) == &pool.entries[index]);
    assert(allocate_backend_two_buffer_004f42b0(79) == nullptr);
    free_backend_two_buffer_004f42d0(&pool.entries[0], 79);
    assert(allocate_backend_two_buffer_004f42b0(79) == &pool.entries[63]);
    assert(allocate_backend_two_buffer_004f42b0(79) == nullptr);
    free_native_audio_buffer_006c3fd0(&pool.entries[1], 0);
    assert(allocate_backend_two_buffer_004f42b0(0) == &pool.entries[0]);
    assert(allocate_backend_two_buffer_004f42b0(0) == nullptr);
    audio_buffer_storage_00f9ddf8 = saved;
    audio_buffer_pool_00f9ddf0 = saved_pointer;

    std::uint8_t guard[17];
    std::memset(guard, 0xa5, sizeof(guard));
    zero_audio_words_004ed030(guard + 1, 5);
    assert(guard[0] == 0xa5);
    for (std::uint32_t index = 1; index < 11; ++index) assert(guard[index] == 0);
    for (std::uint32_t index = 11; index < 17; ++index) assert(guard[index] == 0xa5);
    zero_audio_words_004ed030(guard, 0x80000000);
    assert(guard[0] == 0xa5 && guard[16] == 0xa5);
}

void check_audio_listener_transform() {
    alignas(16) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    const std::uint16_t controls[] = {0x007f, 0x027f, 0x037f};
    for (const auto control : controls) {
        __asm { fldcw control }
        const float matrix[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        const float input[] = {2, 3, 4};
        float output[] = {-1, -1, -1, -1};
        transform_listener_vector_005f6dc0(output, matrix, input);
        assert(output[0] == 42 && output[1] == 51 && output[2] == 60 && output[3] == -1);
        float alias[] = {2, 3, 4, -1};
        transform_listener_vector_005f6dc0(alias, matrix, alias);
        assert(alias[0] == 42 && alias[1] == 51 && alias[2] == 60 && alias[3] == -1);
        float partial[] = {2, 3, 4, -1, -1};
        transform_listener_vector_005f6dc0(partial + 1, matrix, partial);
        assert(partial[0] == 2 && partial[1] == 42 && partial[2] == 246 && partial[3] == 2472 && partial[4] == -1);
    }
    __asm { frstor saved_x87 }
}

}
