#include "crt_environment.h"
#include "network/crt_thread.h"

#include <cassert>
#include <cstring>
#include <cwchar>
#include <vector>

namespace nr2003::core {

void check_crt_environment_capture() {
    const auto saved_error = GetLastError();
    const auto saved_api = crt_environment_api_00f9f4c8;
    auto* const thread = get_thread_data_006cfaf9();
    const auto saved_errno = thread->errno_value;
    const auto saved_dos = thread->dos_errno;
    assert(saved_api == 0 && crt_heap_mode_00faeb6c == 1);
    for (unsigned repeat = 0; repeat < 2; ++repeat) {
        char* const actual = crt_get_environment_006d0a6e();
        assert(actual && crt_environment_api_00f9f4c8 == 1);
        const auto native = GetEnvironmentStringsW();
        assert(native);
        auto* end = native;
        while (*end) end += std::wcslen(end) + 1;
        const auto characters = static_cast<int>(end - native + 1);
        const auto bytes = WideCharToMultiByte(CP_ACP, 0, native, characters, nullptr, 0, nullptr, nullptr);
        assert(bytes > 0);
        std::vector<char> expected(bytes);
        assert(WideCharToMultiByte(CP_ACP, 0, native, characters, expected.data(), bytes, nullptr, nullptr) == bytes);
        assert(crt_heap_size_006cc3be(actual) >= static_cast<std::uint32_t>(bytes));
        assert(std::memcmp(actual, expected.data(), bytes) == 0);
        assert(FreeEnvironmentStringsW(native));
        crt_free_006c6751(actual);
    }
    assert(crt_validate_filter_006d770c(nullptr) == 0);
    assert(crt_validate_filter_006d770c(reinterpret_cast<void*>(crt_validate_filter_006d770c)) == 1);
    thread->errno_value = saved_errno;
    thread->dos_errno = saved_dos;
    crt_environment_api_00f9f4c8 = saved_api;
    SetLastError(saved_error);
}

void check_crt_environment_vector() {
    const auto saved_error = GetLastError();
    const auto saved_api = crt_environment_api_00f9f4c8;
    const auto saved_block = crt_environment_block_00f9f1f0;
    const auto saved_vector = crt_environment_vector_00f9f21c;
    const auto saved_ready = crt_environment_ready_00fafca4;
    auto* thread = get_thread_data_006cfaf9();
    const auto saved_errno = thread->errno_value;
    const auto saved_dos = thread->dos_errno;
    assert(saved_block == nullptr && saved_vector == nullptr && saved_ready == 0);
    assert(crt_multibyte_initialized_00fafca8 == 1);
    crt_environment_block_00f9f1f0 = crt_get_environment_006d0a6e();
    assert(crt_environment_block_00f9f1f0);
    auto* end = crt_environment_block_00f9f1f0;
    while (*end) end += std::strlen(end) + 1;
    std::vector<char> expected(crt_environment_block_00f9f1f0, end + 1);
    crt_initialize_environment_006d0768();
    assert(crt_environment_block_00f9f1f0 == nullptr && crt_environment_ready_00fafca4 == 1);
    assert(crt_environment_vector_00f9f21c);
    unsigned index = 0;
    for (const auto* value = expected.data(); *value; value += std::strlen(value) + 1) {
        if (*value == '=') continue;
        auto* copied = crt_environment_vector_00f9f21c[index++];
        assert(copied && std::strcmp(value, copied) == 0);
        assert(crt_heap_size_006cc3be(copied) >= std::strlen(value) + 1);
    }
    assert(crt_environment_vector_00f9f21c[index] == nullptr);
    for (unsigned i = 0; i < index; ++i) crt_free_006c6751(crt_environment_vector_00f9f21c[i]);
    crt_free_006c6751(crt_environment_vector_00f9f21c);
    crt_environment_api_00f9f4c8 = saved_api;
    crt_environment_block_00f9f1f0 = saved_block;
    crt_environment_vector_00f9f21c = saved_vector;
    crt_environment_ready_00fafca4 = saved_ready;
    thread->errno_value = saved_errno;
    thread->dos_errno = saved_dos;
    SetLastError(saved_error);
}

}
