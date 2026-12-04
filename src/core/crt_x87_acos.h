#pragma once
#include "crt_x87.h"

namespace nr2003::core {
// Original intrinsic entries consume ST0, EAX, EFLAGS, and the existing math frame.
void __cdecl crt_x87_acos_006c72b0();
void __cdecl crt_x87_acos_kernel_006c72cd();
extern char crt_x87_name_acos_0075cc80[5];
}

namespace nr2003::server {
void __cdecl crt_x87_acos_006c6dc0();
void __cdecl crt_x87_acos_kernel_006c6ddd();
extern char crt_x87_name_acos_0075bcf0[5];
}
