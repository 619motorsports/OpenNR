#include "rts_native_multibyte.h"

namespace nr::physics {

// rts.dll 0x100167cb, 47 bytes (__onexitinit). Only the fatal-return path reloads the block before its first write.
void __cdecl rts_initialize_onexit_100167cb() {
    auto* block = static_cast<RtsTermFunction*>(rts_profile_crt_malloc_100191be(128));
    rts_onexit_begin_1005a390 = block;
    if (block == nullptr) {
        rts_profile_crt_fatal_10017da5(24);
        block = rts_onexit_begin_1005a390;
    }
    *reinterpret_cast<volatile std::uint32_t*>(block) &= 0;
    rts_onexit_end_1005a38c = rts_onexit_begin_1005a390;
}

}
