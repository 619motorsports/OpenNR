#include "../platform/ptr32.h"
#include "crt_c_initializers.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006C7BD0..006C7C77. Publish each allocation before testing its result.
__declspec(noinline) void __cdecl crt_initialize_stream_table_006c7bd0() {
#ifndef _WIN32
    std::uint32_t count = static_cast<std::uint32_t>(crt_stream_count_00fafca0);
    if (count == 0) {
        count = 512;
        crt_stream_count_00fafca0 = 512;
    } else if (static_cast<std::int32_t>(count) < 20) {
        count = 20;
        crt_stream_count_00fafca0 = 20;
    }
    auto* table = static_cast<CrtStream**>(crt_callocate_006d2a92(count, static_cast<std::uint32_t>(sizeof(CrtStream*))));
    crt_stream_table_00faec94 = table;
    if (table == nullptr) {
        crt_stream_count_00fafca0 = 20;
        table = static_cast<CrtStream**>(crt_callocate_006d2a92(20, static_cast<std::uint32_t>(sizeof(CrtStream*))));
        crt_stream_table_00faec94 = table;
        if (table == nullptr) crt_message_exit_006c6708(26);
    }
    for (std::uint32_t index = 0; index < 20u; ++index) {
        crt_stream_table_00faec94[index] = &crt_static_streams_0075cc90[index];
    }
    for (std::uint32_t index = 0; index < 3u; ++index) {
        const auto handle = crt_descriptor_blocks_00faeb80[index >> 5][index & 31u].handle;
        if (handle == INVALID_HANDLE_VALUE || handle == nullptr) {
            crt_static_streams_0075cc90[index].descriptor = -1;
        }
    }
#else
    using Word = std::uint32_t;
    Word count = static_cast<Word>(crt_stream_count_00fafca0);
    if (count == 0) {
        count = 512;
        crt_stream_count_00fafca0 = 512;
    } else if (static_cast<std::int32_t>(count) < 20) {
        count = 20;
        crt_stream_count_00fafca0 = 20;
    }
    auto* table = static_cast<CrtStream**>(crt_callocate_006d2a92(count, 4));
    crt_stream_table_00faec94 = table;
    if (table == nullptr) {
        crt_stream_count_00fafca0 = 20;
        table = static_cast<CrtStream**>(crt_callocate_006d2a92(20, 4));
        crt_stream_table_00faec94 = table;
        if (table == nullptr) crt_message_exit_006c6708(26);
    }
    const Word streams = nr::platform::ptr_to_u32(crt_static_streams_0075cc90);
    for (Word index = 0; index < 20u; ++index) {
        const Word current = nr::platform::ptr_to_u32(crt_stream_table_00faec94);
        *reinterpret_cast<volatile Word*>(current + index * 4u) = streams + index * 32u;
    }
    const Word blocks = nr::platform::ptr_to_u32(crt_descriptor_blocks_00faeb80);
    for (Word index = 0; index < 3u; ++index) {
        const Word block = *reinterpret_cast<const volatile Word*>(blocks + (index >> 5) * 4u);
        const Word handle = *reinterpret_cast<const volatile Word*>(block + (index & 31u) * 36u);
        if (handle == 0xffffffffu || handle == 0)
            *reinterpret_cast<volatile Word*>(streams + index * 32u + 16u) |= 0xffffffffu;
    }
#endif
}

}
#pragma runtime_checks("", restore)
