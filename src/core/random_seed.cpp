#include "random.h"

#if defined(_WIN32) && (!defined(__clang__) || !defined(_M_IX86))
#error This function requires the pinned Clang x86 rule.
#endif

namespace nr2003::core {

// Main 005F5650, 32 bytes. Read the index before the raw seed word.
__declspec(noinline) void __cdecl seed_random_005f5650(std::int32_t,std::uint32_t) {
    auto* homes=reinterpret_cast<const volatile std::uint32_t*>(
        static_cast<unsigned char*>(__builtin_frame_address(0))+8);
    std::uint32_t index=homes[1];
    if (index>=2u) index=0;
    const std::uint32_t value=homes[0];
    static_cast<volatile std::uint32_t*>(random_seeds_00f6eae4)[index]=value;
}

}
