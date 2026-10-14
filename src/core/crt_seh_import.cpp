#include "crt_seh.h"

namespace nr2003::core {

__declspec(naked) void __stdcall crt_seh_rtl_unwind_006da0da(void*, void*, EXCEPTION_RECORD*, void*) {
    __asm { jmp dword ptr [RtlUnwind] }
}

}
