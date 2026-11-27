#include "crt_multibyte.h"

namespace nr2003::core {

std::int32_t __cdecl crt_multibyte_locale_006d61c8(std::int32_t codepage) {
    switch (codepage) {
    case 0x3a4: return 0x411;
    case 0x3a8: return 0x804;
    case 0x3b5: return 0x412;
    case 0x3b6: return 0x404;
    default: return 0;
    }
}

}

