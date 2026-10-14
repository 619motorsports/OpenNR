#pragma once

#include "rts_native_lowio.h"

namespace nr::physics {

void __cdecl rts_ioinit();
void __cdecl rts_ioterm();
void __cdecl rts_initstdio();

}
