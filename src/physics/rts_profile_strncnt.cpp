#include "rts_profile_locale_wrappers.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace nr::physics {

// RTS 1001BFC2..1001BFEC. The NUL path rereads the original source home.
std::uint32_t __cdecl rts_strncnt(const char*, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word count = homes[1];
    Word cursor = homes[0];
    Word remaining = count;
    while (remaining != 0 && *reinterpret_cast<const volatile std::uint8_t*>(cursor) != 0) {
        ++cursor;
        --remaining;
    }
    // Keep the final byte read separate from the loop test.
    _ReadWriteBarrier();
    if (*reinterpret_cast<const volatile std::uint8_t*>(cursor) == 0)
        return cursor - homes[0];
    return count;
}

}
