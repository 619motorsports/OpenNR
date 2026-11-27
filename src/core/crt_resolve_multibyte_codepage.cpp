#include "crt_multibyte.h"

namespace nr2003::core {

std::int32_t __cdecl crt_resolve_multibyte_codepage_006d617e(std::int32_t codepage) {
    crt_multibyte_default_00f9f550 = 0;

    switch (codepage) {
    case -2:
        crt_multibyte_default_00f9f550 = 1;
        return static_cast<std::int32_t>(GetOEMCP());
    case -3:
        crt_multibyte_default_00f9f550 = 1;
        return static_cast<std::int32_t>(GetACP());
    case -4: {
        const auto resolved_codepage = locale_codepage_00f9f3b8;
        crt_multibyte_default_00f9f550 = 1;
        return static_cast<std::int32_t>(resolved_codepage);
    }
    default:
        return codepage;
    }
}

}

