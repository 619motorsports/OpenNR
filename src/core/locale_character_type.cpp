#include "locale_native.h"
#include <cstdlib>

namespace nr2003::core {

// NR2003.exe 0x006D67BF.
std::int32_t __cdecl locale_character_type_006d67bf(
    std::uint32_t info_type,
    const char* src,
    std::int32_t src_len,
    std::uint16_t* char_type,
    std::uint32_t code_page,
    std::uint32_t lcid,
    std::int32_t err_flag) {
    if (locale_type_api_00f9f558 == 0) {
        WORD dummy = 0;
        if (::GetStringTypeW(CT_CTYPE1, locale_empty_wide_006fffd4, 1, &dummy)) {
            locale_type_api_00f9f558 = 1;
        } else if (::GetStringTypeA(0, CT_CTYPE1, locale_empty_006fffd0, 1, &dummy)) {
            locale_type_api_00f9f558 = 2;
        } else {
            return 0;
        }
    }

    if (locale_type_api_00f9f558 == 2) {
        if (lcid == 0) {
            lcid = locale_identifier_00f9f3a8;
        }
        return ::GetStringTypeA(lcid, info_type, src, src_len, char_type);
    }

    if (locale_type_api_00f9f558 != 1) {
        return 0;
    }

    if (code_page == 0) {
        code_page = locale_codepage_00f9f3b8;
    }

    const DWORD flags = err_flag ? (MB_PRECOMPOSED | MB_ERR_INVALID_CHARS) : MB_PRECOMPOSED;
    const int wide_len = ::MultiByteToWideChar(code_page, flags, src, src_len, nullptr, 0);
    if (wide_len == 0) {
        return 0;
    }

    auto* wide_buf = static_cast<wchar_t*>(std::calloc(static_cast<std::size_t>(wide_len), sizeof(wchar_t)));
    if (!wide_buf) {
        return 0;
    }

    int result = 0;
    const int converted = ::MultiByteToWideChar(code_page, MB_PRECOMPOSED, src, src_len, wide_buf, wide_len);
    if (converted != 0) {
        result = ::GetStringTypeW(info_type, wide_buf, converted, char_type);
    }
    std::free(wide_buf);
    return result;
}

}

