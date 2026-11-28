#include "crt_c_initializers.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D3B56..006D3B66. Publish the returned previous filter after registration.
__declspec(noinline) void __cdecl crt_install_exception_filter_006d3b56() {
    const auto previous = SetUnhandledExceptionFilter(crt_unhandled_filter_006d3b10);
    *static_cast<LPTOP_LEVEL_EXCEPTION_FILTER volatile*>(&crt_previous_exception_filter_00f9f4e4) = previous;
}

}
#pragma runtime_checks("", restore)
