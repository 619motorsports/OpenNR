#include "crt_math_startup.h"

namespace nr2003::core {

// 006CBBF0 and SierraUp 00493271 select 53-bit precision.
void __cdecl crt_initialize_precision_006cbbf0() {
    crt_control_fp_006d6964(0x10000, 0x30000);
}

}

