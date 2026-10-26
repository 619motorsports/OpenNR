#include "rts_profile_locale.h"
#include <intrin.h>

namespace nr::physics {

// RTS 100191BE..100191CF, 18 bytes. Capture the mode before the original size word.
__declspec(noinline) void* __cdecl rts_profile_crt_malloc_100191be(std::uint32_t) {
    const auto mode = *reinterpret_cast<const volatile std::int32_t*>(&rts_profile_new_handler_mode_10058d54);
    const auto size = *(static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1);
    return rts_profile_allocate_retry_100191d0(size, mode);
}

}
