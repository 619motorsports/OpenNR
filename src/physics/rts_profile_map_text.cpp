#include "rts_profile_locale_wrappers.h"
#include <malloc.h>

namespace nr::physics {

// rts.dll 0x1001bd9e, CRT __crtLCMapStringA, including both allocation filters.
std::int32_t __cdecl rts_crtLCMapStringA(std::uint32_t locale, std::uint32_t flags,
                                       const char* source, std::int32_t sourceCount,
                                       char* destination, std::int32_t destinationCount,
                                       std::uint32_t codepage, std::int32_t rejectInvalid) {
    if (rts_lcmap_api == 0) {
        if (LCMapStringW(0, LCMAP_LOWERCASE, rts_locale_probe_w, 1, nullptr, 0) != 0) {
            rts_lcmap_api = 1;
        } else if (LCMapStringA(0, LCMAP_LOWERCASE, rts_locale_probe_a, 1, nullptr, 0) != 0) {
            rts_lcmap_api = 2;
        } else {
            return 0;
        }
    }
    if (sourceCount > 0) sourceCount = rts_strncnt(source, sourceCount);
    const auto api = rts_lcmap_api;
    if (api == 2) return LCMapStringA(locale, flags, source, sourceCount, destination, destinationCount);
    if (api != 1) return 0;
    if (codepage == 0) codepage = rts_locale_codepage;

    const auto conversionFlags = MB_PRECOMPOSED | (rejectInvalid != 0 ? MB_ERR_INVALID_CHARS : 0);
    const auto wideCount = MultiByteToWideChar(codepage, conversionFlags, source, sourceCount, nullptr, 0);
    if (wideCount == 0) return 0;
    wchar_t* wideSource;
    __try {
        const auto bytes = (std::uint32_t(wideCount) * 2 + 3) & 0xfffffffc;
        wideSource = static_cast<wchar_t*>(_alloca(bytes));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        wideSource = nullptr;
    }
    if (wideSource == nullptr) return 0;
    if (MultiByteToWideChar(codepage, MB_PRECOMPOSED, source, sourceCount, wideSource, wideCount) == 0) return 0;

    const auto mappedCount = LCMapStringW(locale, flags, wideSource, wideCount, nullptr, 0);
    if (mappedCount == 0) return 0;
    if ((flags & LCMAP_SORTKEY) != 0) {
        if (destinationCount == 0) return mappedCount;
        if (mappedCount > destinationCount) return 0;
        if (LCMapStringW(locale, flags, wideSource, wideCount,
                         reinterpret_cast<wchar_t*>(destination), destinationCount) == 0) return 0;
        return mappedCount;
    }

    wchar_t* wideDestination;
    __try {
        const auto bytes = (std::uint32_t(mappedCount) * 2 + 3) & 0xfffffffc;
        wideDestination = static_cast<wchar_t*>(_alloca(bytes));
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        wideDestination = nullptr;
    }
    if (wideDestination == nullptr) return 0;
    if (LCMapStringW(locale, flags, wideSource, wideCount, wideDestination, mappedCount) == 0) return 0;
    if (destinationCount == 0) destination = nullptr;
    return WideCharToMultiByte(codepage, WC_COMPOSITECHECK | WC_SEPCHARS,
                               wideDestination, mappedCount, destination, destinationCount, nullptr, nullptr);
}

}
