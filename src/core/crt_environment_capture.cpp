#include "../platform/ptr32.h"
#include "crt_environment.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D0A6E..006D0B9F. Keep the native cached API targets and scan widths.
__declspec(noinline) char* __cdecl crt_get_environment_006d0a6e() {
    using Word = std::uint32_t;
    auto* const selected = reinterpret_cast<volatile Word*>(&crt_environment_api_00f9f4c8);
    const Word mode = *selected;
    auto* const volatile get_wide = &GetEnvironmentStringsW;
    Word wide = 0;
    Word narrow = 0;
    if (mode == 0) {
        wide = nr::platform::ptr_to_u32(get_wide());
        if (wide != 0) *selected = 1;
        else {
            narrow = nr::platform::ptr_to_u32(GetEnvironmentStringsA());
            if (narrow == 0) return nullptr;
            *selected = 2;
        }
    }
    if (wide != 0 || mode == 1) {
        if (wide == 0) {
            wide = nr::platform::ptr_to_u32(get_wide());
            if (wide == 0) return nullptr;
        }
        Word cursor = wide;
        if (*reinterpret_cast<const volatile std::uint16_t*>(cursor) != 0) {
            do {
                do { cursor += 2u; } while (*reinterpret_cast<const volatile std::uint16_t*>(cursor) != 0);
                cursor += 2u;
            } while (*reinterpret_cast<const volatile std::uint16_t*>(cursor) != 0);
        }
        const Word units = static_cast<Word>((static_cast<std::int32_t>(cursor - wide) >> 1) + 1);
        int (WINAPI* const volatile convert)(UINT, DWORD, LPCWSTR, int, LPSTR, int, LPCSTR, LPBOOL) = &WideCharToMultiByte;
        const Word size = static_cast<Word>(convert(0, 0, reinterpret_cast<LPCWCH>(wide),
            static_cast<std::int32_t>(units), nullptr, 0, nullptr, nullptr));
        Word result = 0;
        if (size != 0) {
            result = nr::platform::ptr_to_u32(crt_allocate_006c683a(size));
            if (result != 0 && convert(0, 0, reinterpret_cast<LPCWCH>(wide), static_cast<std::int32_t>(units),
                reinterpret_cast<LPSTR>(result), static_cast<std::int32_t>(size), nullptr, nullptr) == 0) {
                crt_free_006c6751(reinterpret_cast<void*>(result));
                result = 0;
            }
        }
        FreeEnvironmentStringsW(reinterpret_cast<LPWCH>(wide));
        return reinterpret_cast<char*>(result);
    }
    if (narrow != 0 || mode == 2) {
        if (narrow == 0) {
            narrow = nr::platform::ptr_to_u32(GetEnvironmentStringsA());
            if (narrow == 0) return nullptr;
        }
        Word cursor = narrow;
        if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) {
            do {
                do { ++cursor; } while (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0);
                ++cursor;
            } while (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0);
        }
        const Word size = cursor - narrow + 1u;
        const Word result = nr::platform::ptr_to_u32(crt_allocate_006c683a(size));
        if (result != 0) crt_move_006d3fa0(reinterpret_cast<void*>(result), reinterpret_cast<const void*>(narrow), size);
        FreeEnvironmentStringsA(reinterpret_cast<LPCH>(narrow));
        return reinterpret_cast<char*>(result);
    }
    return nullptr;
}

}
#pragma runtime_checks("", restore)
