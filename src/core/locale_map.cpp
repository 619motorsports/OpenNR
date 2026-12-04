#include "locale_native.h"
#include <cstdlib>

namespace nr2003::core {

// NR2003.exe 0x006D02C4.
std::int32_t __cdecl locale_map_006d02c4(
    std::uint32_t lcid,
    std::uint32_t map_flags,
    const char* src,
    std::int32_t src_len,
    void* dst,
    std::int32_t dst_len,
    std::uint32_t code_page,
    std::int32_t err_flag) {
    if (locale_map_api_00f9f3c0 == 0) {
        if (::LCMapStringW(0, LCMAP_LOWERCASE, locale_empty_wide_006fffd4, 1, nullptr, 0)) {
            locale_map_api_00f9f3c0 = 1;
        } else if (::LCMapStringA(0, LCMAP_LOWERCASE, locale_empty_006fffd0, 1, nullptr, 0)) {
            locale_map_api_00f9f3c0 = 2;
        } else {
            return 0;
        }
    }

    if (src_len > 0) {
        src_len = locale_text_length_006d04e8(src, src_len);
    }

    if (locale_map_api_00f9f3c0 == 2) {
        return ::LCMapStringA(lcid, map_flags, src, src_len, static_cast<char*>(dst), dst_len);
    }

    if (locale_map_api_00f9f3c0 != 1) {
        return 0;
    }

    if (code_page == 0) {
        code_page = locale_codepage_00f9f3b8;
    }

    const DWORD flags = err_flag ? (MB_PRECOMPOSED | MB_ERR_INVALID_CHARS) : MB_PRECOMPOSED;
    const int in_len = ::MultiByteToWideChar(code_page, flags, src, src_len, nullptr, 0);
    if (in_len == 0) {
        return 0;
    }

    auto* in_buf = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(in_len) * sizeof(wchar_t)));
    if (!in_buf) {
        return 0;
    }

    int result = 0;
    if (::MultiByteToWideChar(code_page, MB_PRECOMPOSED, src, src_len, in_buf, in_len) != 0) {
        const int out_len = ::LCMapStringW(lcid, map_flags, in_buf, in_len, nullptr, 0);
        if (out_len != 0) {
            if ((map_flags & LCMAP_SORTKEY) != 0) {
                if (dst_len == 0) {
                    result = out_len;
                } else if (out_len <= dst_len &&
                           ::LCMapStringW(lcid, map_flags, in_buf, in_len, static_cast<wchar_t*>(dst), dst_len) != 0) {
                    result = out_len;
                }
            } else {
                auto* out_buf = static_cast<wchar_t*>(std::malloc(static_cast<std::size_t>(out_len) * sizeof(wchar_t)));
                if (out_buf) {
                    if (::LCMapStringW(lcid, map_flags, in_buf, in_len, out_buf, out_len) != 0) {
                        result = ::WideCharToMultiByte(
                            code_page,
                            0x220u,
                            out_buf,
                            out_len,
                            dst_len == 0 ? nullptr : static_cast<char*>(dst),
                            dst_len == 0 ? 0 : dst_len,
                            nullptr,
                            nullptr);
                    }
                    std::free(out_buf);
                }
            }
        }
    }

    std::free(in_buf);
    return result;
}

}

