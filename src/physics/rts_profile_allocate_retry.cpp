#include "rts_profile_locale.h"
#include <intrin.h>

namespace nr::physics {

// RTS 100191D0..100191FB, 44 bytes. The size guard runs only before the first attempt.
__declspec(noinline) void* __cdecl rts_profile_allocate_retry_100191d0(std::uint32_t, std::int32_t) {
    const auto* homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[0] > 0xffffffe0u) return nullptr;
    for (;;) {
        void* const result = rts_profile_allocate_heap_100191fc(homes[0]);
        if (result != nullptr) return result;
        if (homes[1] == 0) return nullptr;
        const auto pending = homes[0];
        if (rts_callnewh(pending) == 0) return nullptr;
    }
}

}
