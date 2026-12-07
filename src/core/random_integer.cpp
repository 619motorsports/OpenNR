#include "random.h"

#if defined(_WIN32) && (!defined(__clang__) || !defined(_M_IX86))
#error This function requires the pinned Clang x86 rule.
#endif

namespace nr2003::core {

// Main 005F5670, 57 bytes.
// shortcut: EDX needs the pinned rule. Recheck before compiler upgrades.
__declspec(noinline) std::int32_t __cdecl random_integer_005f5670(std::uint32_t index) {
    if (index>=2u) index=0;
    auto* seed=static_cast<volatile std::uint32_t*>(random_seeds_00f6eae4)+index;
    const std::uint32_t value=*seed*0x19660du+0x3c6ef35fu;
    *seed=value;
    return static_cast<std::int32_t>(value);
}

}
