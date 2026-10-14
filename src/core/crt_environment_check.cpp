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

}
