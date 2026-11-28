#include "crt_environment.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D63B9..006D63D4. Publish readiness even when codepage setup fails.
__declspec(noinline) void __cdecl crt_initialize_multibyte_006d63b9() {
    auto* const ready = static_cast<volatile std::int32_t*>(&crt_multibyte_initialized_00fafca8);
    if (*ready == 0) {
        crt_set_multibyte_codepage_006d5fd1(-3);
        *ready = 1;
    }
}

}
#pragma runtime_checks("", restore)
