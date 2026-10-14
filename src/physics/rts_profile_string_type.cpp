#include "rts_profile_locale_wrappers.h"
#include <malloc.h>

namespace nr::physics {

// rts.dll 0x1001ea46, CRT __crtGetStringTypeA, including its allocation filter.
std::int32_t __cdecl rts_crtGetStringTypeA(std::uint32_t type, const char* source,
                                         std::int32_t sourceCount, std::uint16_t* classification,
                                         std::uint32_t codepage, std::uint32_t locale,
                                         std::int32_t rejectInvalid) {
    if (rts_string_type_api == 0) {
        WORD probe;
        if (GetStringTypeW(CT_CTYPE1, rts_locale_probe_w, 1, &probe) != 0) {
            rts_string_type_api = 1;
        } else if (GetStringTypeA(0, CT_CTYPE1, rts_locale_probe_a, 1, &probe) != 0) {
            rts_string_type_api = 2;
        } else {
            return 0;
        }
    }
    const auto api = rts_string_type_api;
    if (api == 2) {
        if (locale == 0) locale = rts_profile_locale_ids_10058c1c[2];
        return GetStringTypeA(locale, type, source, sourceCount, classification);
    }
    if (api != 1) return 0;
    if (codepage == 0) codepage = rts_locale_codepage;

    const auto conversionFlags = MB_PRECOMPOSED | (rejectInvalid != 0 ? MB_ERR_INVALID_CHARS : 0);
    const auto wideCount = MultiByteToWideChar(codepage, conversionFlags, source, sourceCount, nullptr, 0);
    if (wideCount == 0) return 0;
    wchar_t* wideSource;
    __try {
        const auto count = std::uint32_t(wideCount) * 2;
        wideSource = static_cast<wchar_t*>(_alloca((count + 3) & 0xfffffffc));
        rts_profile_fill_bytes_1001e930(wideSource, 0, count);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        wideSource = nullptr;
    }
    if (wideSource == nullptr) return 0;
    const auto converted = MultiByteToWideChar(codepage, MB_PRECOMPOSED, source, sourceCount, wideSource, wideCount);
    if (converted == 0) return 0;
    return GetStringTypeW(type, wideSource, converted, classification);
}

}
