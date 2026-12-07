#include "crt_seh.h"

namespace nr2003::core {

#if !defined(NR2003_CONFIG_SEH_IMPORT)
void __cdecl crt_seh_global_unwind_006c8038(void*) {}
#endif

std::int32_t __cdecl crt_seh_handler_006ca5d0(EXCEPTION_RECORD*, void*, CONTEXT*, void*) {
    return 1; // ExceptionContinueSearch
}

}
