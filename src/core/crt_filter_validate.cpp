#include "crt_environment.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D770C..006D7723. Retain the full DWORD result.
__declspec(noinline) std::int32_t __cdecl crt_validate_filter_006d770c(void* code) {
    return IsBadCodePtr(reinterpret_cast<FARPROC>(code)) == 0 ? 1 : 0;
}

}
#pragma runtime_checks("", restore)
