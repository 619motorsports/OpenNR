#include "crt_math_startup.h"

namespace nr2003::core {

// 006C4E62. Publish the conversion callbacks before selecting x87 precision.
void __cdecl crt_initialize_math_006c4e62() {
    crt_install_float_entries_006c4e7a();
    crt_fdiv_flag_00f9f1d0 = crt_processor_fdiv_flag_006cbc40();
    crt_initialize_precision_006cbbf0();
    __asm { fnclex }
}

}

