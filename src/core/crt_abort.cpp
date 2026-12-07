#include "../platform/msvc_alias.h"
#include "crt_error.h"

namespace nr2003::core {

// Alias of the loader-zero Main image, not a second allocation.
extern volatile std::uint32_t crt_sigabrt_action_00f9f580;

namespace {
using AbortSignalHandler = void (__cdecl*)(std::int32_t);
NR_ASSERT_LAYOUT_32((sizeof(AbortSignalHandler) == sizeof(std::uint32_t)), "");

// The only incoming stock raise edge passes 22. Keep the action sample before lock 1.
__declspec(noinline) std::int32_t __cdecl raise_sigabrt_006d8375() {
    const auto action = crt_sigabrt_action_00f9f580;
    crt_lock_006d0236(1);
    if (action == 1) {
        crt_unlock_006d0297(1);
        return 0;
    }
    if (action == 0) {
        crt_unlock_006d0297(1);
        crt_immediate_exit_006c7ad0(3);
        __assume(0);
    }
    crt_sigabrt_action_00f9f580 = 0;
    crt_unlock_006d0297(1);
    reinterpret_cast<AbortSignalHandler>(action)(22);
    return 0;
}
} // namespace

// The SEH3 finally funclet jumps here; there is no exception barrier on this side.
extern "C" __declspec(noreturn) void __cdecl crt_abort_006d7724() {
    crt_error_write_006d1063(10);
    raise_sigabrt_006d8375();
    crt_immediate_exit_006c7ad0(3);
    __assume(0);
}

} // namespace nr2003::core
