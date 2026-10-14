#include "rts_profile_thread_allocation.h"

namespace nr::physics {

// rts.dll 0x10058d50, original loader-zero new-handler pointer.
RtsNewHandler volatile rts_pnhHeap{};

// rts.dll 0x1002f708, ten original 12-byte exception-action records.
std::uint32_t rts_XcptActTab[30] = {
    0xc0000005, 11, 0,
    0xc000001d, 4, 0,
    0xc0000096, 4, 0,
    0xc000008d, 8, 0,
    0xc000008e, 8, 0,
    0xc000008f, 8, 0,
    0xc0000090, 8, 0,
    0xc0000091, 8, 0,
    0xc0000092, 8, 0,
    0xc0000093, 8, 0
};
static_assert(sizeof(rts_pnhHeap) == 4, "Original native new-handler pointer span");
static_assert(sizeof(rts_XcptActTab) == 120, "Original native exception-action table span");

}
