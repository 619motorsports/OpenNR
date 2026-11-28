#include "rts_native_multibyte.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 100167CB, 47 bytes. Publish before failure handling and reload after writes.
__declspec(noinline) void __cdecl rts_initialize_onexit_100167cb() {
    auto* volatile& begin = rts_onexit_begin_1005a390;
    auto* volatile& end = rts_onexit_end_1005a38c;
    auto* buffer = static_cast<RtsTermFunction*>(rts_profile_crt_malloc_100191be(0x80));
    begin = buffer;
    if (buffer == nullptr) {
        rts_profile_crt_fatal_10017da5(0x18);
        buffer = begin;
    }
    *reinterpret_cast<volatile std::uint32_t*>(buffer) &= 0u;
    end = begin;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
