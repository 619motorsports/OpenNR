#include "rts_native_heap_resize.h"
#include "runtime/crt_exit_registration.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)

namespace nr::physics {

// RTS 1001673B. Keep the old vector when growth fails.
__declspec(noinline) RtsTermFunction __cdecl rts_onexit_1001673b(volatile RtsTermFunction callback) {
    return nr::runtime::append_exit<
        rts_lockexit, rts_unlockexit, rts_heap_size_100190d0, rts_reallocate_10018da1>(
        callback, rts_onexit_begin_1005a390, rts_onexit_end_1005a38c);
}

// RTS 100167B9. The C wrapper reports failure as minus one.
__declspec(noinline) std::int32_t __cdecl rts_register_exit_100167b9(RtsTermFunction callback) {
    return rts_onexit_1001673b(callback) != nullptr ? 0 : -1;
}

}

#pragma optimize("", on)
#pragma runtime_checks("", restore)
