#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include "ogl_text_wrappers.h"
#include <Windows.h>
#include <cstdlib>

namespace nr::graphics {

const std::uint32_t ogl_probe_ansi_100679a8 = 0;
const std::uint32_t ogl_probe_wide_100679ac = 0;

const OglTextScope ogl_classify_scopes_100679b0[1] = {
    {-1, nullptr, nullptr},
};

// rend_ogl.dll 100624F9..1006263F.
int __cdecl classify_ogl_text_100624f9(
    std::uint32_t info_type,
    const char* src,
    int src_len,
    void* char_type,
    std::uint32_t code_page,
    std::uint32_t lcid,
    int err_flag) {
    std::uint32_t mode = ogl_classify_mode_1017ab60;
    if (mode == 0) {
        WORD probe_out = 0;
        if (GetStringTypeW(CT_CTYPE1, reinterpret_cast<LPCWSTR>(&ogl_probe_wide_100679ac), 1, &probe_out) != 0) {
            mode = 1;
        } else if (GetStringTypeA(0, CT_CTYPE1, reinterpret_cast<LPCSTR>(&ogl_probe_ansi_100679a8), 1, &probe_out) != 0) {
            mode = 2;
        } else {
            return 0;
        }
        ogl_classify_mode_1017ab60 = mode;
    }

    if (mode == 2) {
        if (lcid == 0) {
            lcid = ogl_locale_lcid_1017ab9c;
        }
        return GetStringTypeA(lcid, info_type, src, src_len, static_cast<LPWORD>(char_type));
    }

    if (mode != 1) {
        return 0;
    }

    if (code_page == 0) {
        code_page = ogl_locale_codepage_1017abac;
    }

    const DWORD mb_flags = err_flag != 0 ? (MB_PRECOMPOSED | MB_ERR_INVALID_CHARS) : MB_PRECOMPOSED;
    const int wide_len = MultiByteToWideChar(code_page, mb_flags, src, src_len, nullptr, 0);
    if (wide_len == 0) {
        return 0;
    }

    const std::size_t byte_count = static_cast<std::size_t>(wide_len) * sizeof(wchar_t);
    wchar_t* wide_buf = static_cast<wchar_t*>(std::malloc(byte_count));
    auto _free_wide_buf = ::nr::make_scope_exit([&]() { std::free(wide_buf); });
    if (wide_buf != nullptr) {
        zero_ogl_memory_1005ffc0(wide_buf, 0, byte_count);
    }

    if (wide_buf == nullptr) {
        return 0;
    }

    const int converted = MultiByteToWideChar(code_page, MB_PRECOMPOSED, src, src_len, wide_buf, wide_len);
    if (converted == 0) {
        return 0;
    }

    return GetStringTypeW(info_type, wide_buf, converted, static_cast<LPWORD>(char_type));
}

const OglTextScope ogl_mapping_scopes_100679f8[2] = {
    {-1, nullptr, nullptr},
    {-1, nullptr, nullptr},
};

// rend_ogl.dll 10063234..10063457.
int __cdecl map_ogl_characters_10063234(
    std::uint32_t locale,
    std::uint32_t map_flags,
    const char* src,
    int src_len,
    void* dst,
    int dst_len,
    std::uint32_t code_page,
    int err_flag) {
    if (ogl_mapping_mode_1017abb4 == 0) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, reinterpret_cast<LPCWSTR>(&ogl_probe_wide_100679ac), 1, nullptr, 0) != 0) {
            ogl_mapping_mode_1017abb4 = 1;
        } else if (LCMapStringA(0, LCMAP_LOWERCASE, reinterpret_cast<LPCSTR>(&ogl_probe_ansi_100679a8), 1, nullptr, 0) != 0) {
            ogl_mapping_mode_1017abb4 = 2;
        } else {
            return 0;
        }
    }

    if (src_len > 0) {
        src_len = static_cast<int>(ogl_text_length_10063458(src, static_cast<std::uint32_t>(src_len)));
    }

    const std::uint32_t mode = ogl_mapping_mode_1017abb4;
    if (mode == 2) {
        return LCMapStringA(locale, map_flags, src, src_len, static_cast<LPSTR>(dst), dst_len);
    }
    if (mode != 1) {
        return 0;
    }

    if (code_page == 0) {
        code_page = ogl_locale_codepage_1017abac;
    }

    const DWORD mb_flags = err_flag != 0 ? (MB_PRECOMPOSED | MB_ERR_INVALID_CHARS) : MB_PRECOMPOSED;
    const int wide_in_len = MultiByteToWideChar(code_page, mb_flags, src, src_len, nullptr, 0);
    if (wide_in_len == 0) {
        return 0;
    }

    wchar_t* wide_in = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(wide_in_len) * sizeof(wchar_t)));
    auto _free_wide_in = ::nr::make_scope_exit([&]() { std::free(wide_in); });

    if (wide_in == nullptr) {
        return 0;
    }

    if (MultiByteToWideChar(code_page, MB_PRECOMPOSED, src, src_len, wide_in, wide_in_len) == 0) {
        return 0;
    }

    const int out_len = LCMapStringW(locale, map_flags, wide_in, wide_in_len, nullptr, 0);
    if (out_len == 0) {
        return 0;
    }

    if ((map_flags & LCMAP_SORTKEY) != 0) {
        if (dst_len == 0) {
            return out_len;
        }
        if (out_len > dst_len) {
            return 0;
        }
        if (LCMapStringW(locale, map_flags, wide_in, wide_in_len, static_cast<LPWSTR>(dst), dst_len) == 0) {
            return 0;
        }
        return out_len;
    }

    wchar_t* wide_out = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(out_len) * sizeof(wchar_t)));
    auto _free_wide_out = ::nr::make_scope_exit([&]() { std::free(wide_out); });

    if (wide_out == nullptr) {
        return 0;
    }

    if (LCMapStringW(locale, map_flags, wide_in, wide_in_len, wide_out, out_len) == 0) {
        return 0;
    }

    return WideCharToMultiByte(
        code_page,
        WC_COMPOSITECHECK | WC_SEPCHARS,
        wide_out,
        out_len,
        dst_len != 0 ? static_cast<LPSTR>(dst) : nullptr,
        dst_len != 0 ? dst_len : 0,
        nullptr,
        nullptr);
}

// Four original DWORD fields in the renderer PE's virtual zero-fill tail.
std::uint32_t ogl_classify_mode_1017ab60 = 0;
std::uint32_t ogl_mapping_mode_1017abb4 = 0;
std::uint32_t ogl_locale_lcid_1017ab9c = 0;
std::uint32_t ogl_locale_codepage_1017abac = 0;

NR_ASSERT_LAYOUT_32((sizeof(ogl_classify_mode_1017ab60) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_mapping_mode_1017abb4) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_locale_lcid_1017ab9c) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_locale_codepage_1017abac) == 4), "");

// rend_ogl.dll 10063458..10063482, 43 bytes. The final BYTE read also occurs for a zero bound.
#pragma optimize("g", off)
__declspec(noinline) std::uint32_t __cdecl ogl_text_length_10063458(
    const char* volatile text_home, std::uint32_t volatile bound_home) {
    using U = std::uint32_t;
    const U bound = bound_home;
    U cursor = reinterpret_cast<U>(text_home);
    if (bound != 0) {
        U remaining = bound - 1;
        for (;;) {
            if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == 0) break;
            ++cursor;
            const U previous = remaining;
            --remaining;
            if (previous == 0) break;
        }
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) return bound;
    return cursor - reinterpret_cast<U>(text_home);
}
#pragma optimize("", on)

}
