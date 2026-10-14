#include "rts_native_crt_startup.h"

namespace nr::physics {

// rts.dll 0x1001c48b, 306 bytes (__crtGetEnvironmentStringsA). The first successful probe selects the API.
char* __cdecl rts_crtGetEnvironmentStringsA() {
    WCHAR* wide = nullptr;
    char* narrow = nullptr;
    const auto api = rts_environment_api;
    if (api == 0) {
        wide = GetEnvironmentStringsW();
        if (wide != nullptr) {
            rts_environment_api = 1;
        } else {
            narrow = GetEnvironmentStringsA();
            if (narrow == nullptr) return nullptr;
            rts_environment_api = 2;
        }
    } else if (api != 1 && api != 2) {
        return nullptr;
    }
    if (wide != nullptr || api == 1) {
        if (wide == nullptr) wide = GetEnvironmentStringsW();
        if (wide == nullptr) return nullptr;
        auto* end = wide;
        if (*reinterpret_cast<volatile WCHAR*>(end) != 0) {
            do {
                do { ++end; } while (*reinterpret_cast<volatile WCHAR*>(end) != 0);
                ++end;
            } while (*reinterpret_cast<volatile WCHAR*>(end) != 0);
        }
        const auto count = (static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(end) -
                            reinterpret_cast<std::uintptr_t>(wide)) >> 1) + 1;
        const auto size = WideCharToMultiByte(0, 0, wide, count, nullptr, 0, nullptr, nullptr);
        char* result = nullptr;
        if (size != 0) {
            result = static_cast<char*>(rts_profile_crt_malloc_100191be(static_cast<std::uint32_t>(size)));
            if (result != nullptr && WideCharToMultiByte(0, 0, wide, count, result, size, nullptr, nullptr) == 0) {
                rts_profile_crt_free_1001a9b6(result);
                result = nullptr;
            }
        }
        FreeEnvironmentStringsW(wide);
        return result;
    }
    if (narrow == nullptr) narrow = GetEnvironmentStringsA();
    if (narrow == nullptr) return nullptr;
    auto* end = narrow;
    if (*reinterpret_cast<volatile char*>(end) != 0) {
        do {
            do { ++end; } while (*reinterpret_cast<volatile char*>(end) != 0);
            ++end;
        } while (*reinterpret_cast<volatile char*>(end) != 0);
    }
    const auto size = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(end) -
                                               reinterpret_cast<std::uintptr_t>(narrow) + 1);
    auto* result = static_cast<char*>(rts_profile_crt_malloc_100191be(size));
    if (result != nullptr) rts_memcpy_1001b3f0(result, narrow, size);
    FreeEnvironmentStringsA(narrow);
    return result;
}

// rts.dll 0x1001c185, 185 bytes (_setenvp). The original dereferences a null environment block on failure.
void __cdecl rts_setenvp() {
    if (rts_mbctable_initialized == 0) rts_initmbctable();
    auto* cursor = rts_environment_block;
    std::uint32_t count = 0;
    for (;;) {
        const auto first = *reinterpret_cast<volatile char*>(cursor);
        if (first == 0) break;
        if (first != '=') ++count;
        cursor += rts_strlen(cursor) + 1;
    }
    auto** output = static_cast<char**>(rts_profile_crt_malloc_100191be(count * 4 + 4));
    rts_environ = output;
    if (output == nullptr) rts_profile_crt_fatal_10017da5(9);
    cursor = rts_environment_block;
    while (*reinterpret_cast<volatile char*>(cursor) != 0) {
        const auto size = rts_strlen(cursor) + 1;
        if (*reinterpret_cast<volatile char*>(cursor) != '=') {
            auto* copy = static_cast<char*>(rts_profile_crt_malloc_100191be(size));
            *output = copy;
            if (copy == nullptr) rts_profile_crt_fatal_10017da5(9);
            rts_strcpy(*output, cursor);
            ++output;
        }
        cursor += size;
    }
    rts_profile_crt_free_1001a9b6(rts_environment_block);
    rts_environment_block = nullptr;
    *output = nullptr;
    rts_environment_initialized = 1;
}

}
