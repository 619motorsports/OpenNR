#include "../platform/ptr32.h"
#include "crt_environment.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D0768..006D0820. Keep both block reads and the original vector cursor.
__declspec(noinline) void __cdecl crt_initialize_environment_006d0768() {
#ifndef _WIN32
    if (*static_cast<const volatile std::int32_t*>(&crt_multibyte_initialized_00fafca8) == 0)
        crt_initialize_multibyte_006d63b9();
    char* const env_block = crt_environment_block_00f9f1f0;
    if (env_block == nullptr) crt_message_exit_006c6708(9);
    std::uint32_t count = 0;
    for (const char* cursor = env_block; *cursor != '\0'; cursor += crt_strlen_006cbb00(cursor) + 1u) {
        if (*cursor != '=') ++count;
    }
    auto** output = static_cast<char**>(crt_allocate_006c683a(
        static_cast<std::uint32_t>((count + 1u) * sizeof(char*))));
    crt_environment_vector_00f9f21c = output;
    if (output == nullptr) crt_message_exit_006c6708(9);
    for (const char* cursor = env_block; *cursor != '\0';) {
        const auto length = static_cast<std::uint32_t>(crt_strlen_006cbb00(cursor) + 1u);
        if (*cursor != '=') {
            auto* const copy = static_cast<char*>(crt_allocate_006c683a(length));
            *output = copy;
            if (copy == nullptr) crt_message_exit_006c6708(9);
            crt_strcpy_006d3a20(copy, cursor);
            ++output;
        }
        cursor += length;
    }
    crt_free_006c6751(env_block);
    crt_environment_block_00f9f1f0 = nullptr;
    *output = nullptr;
    crt_environment_ready_00fafca4 = 1;
#else
    using Word = std::uint32_t;
    auto* const block = reinterpret_cast<volatile Word*>(&crt_environment_block_00f9f1f0);
    if (*reinterpret_cast<const volatile Word*>(&crt_multibyte_initialized_00fafca8) == 0)
        crt_initialize_multibyte_006d63b9();
    Word cursor = *block;
    Word count = 0;
    for (;;) {
        const auto first = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        if (first == 0) break;
        if (first != '=') ++count;
        cursor += crt_strlen_006cbb00(reinterpret_cast<const char*>(cursor)) + 1u;
    }
    Word output = nr::platform::ptr_to_u32(crt_allocate_006c683a(count * 4u + 4u));
    *reinterpret_cast<volatile Word*>(&crt_environment_vector_00f9f21c) = output;
    if (output == 0) crt_message_exit_006c6708(9);
    cursor = *block;
    while (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) {
        const Word length = crt_strlen_006cbb00(reinterpret_cast<const char*>(cursor)) + 1u;
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != '=') {
            const Word allocation = nr::platform::ptr_to_u32(crt_allocate_006c683a(length));
            *reinterpret_cast<volatile Word*>(output) = allocation;
            if (allocation == 0) crt_message_exit_006c6708(9);
            const Word destination = *reinterpret_cast<const volatile Word*>(output);
            crt_strcpy_006d3a20(reinterpret_cast<char*>(destination), reinterpret_cast<const char*>(cursor));
            output += 4u;
        }
        cursor += length;
    }
    crt_free_006c6751(reinterpret_cast<void*>(*block));
    *block = 0;
    *reinterpret_cast<volatile Word*>(output) = 0;
    *reinterpret_cast<volatile Word*>(&crt_environment_ready_00fafca4) = 1;
#endif
}

}
#pragma runtime_checks("", restore)
