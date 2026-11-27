#include "crt_multibyte.h"

#include <cstring>

namespace nr2003::core {

void __cdecl crt_reset_multibyte_006d61fb() {
    std::memset(crt_multibyte_type_00faea40, 0, sizeof(crt_multibyte_type_00faea40));
    crt_multibyte_codepage_00fae910 = 0;
    crt_multibyte_active_00fae92c = 0;
    crt_multibyte_lcid_00faeb44 = 0;
    std::memset(crt_multibyte_fullwidth_00fae920, 0, sizeof(crt_multibyte_fullwidth_00fae920));
}

}

