#include "rts_profile_thread_allocation.h"

namespace nr::physics {

// rts.dll 0x1001e61a, CRT callnewh.
std::int32_t __cdecl rts_callnewh(std::uint32_t size) {
    const auto handler = rts_pnhHeap;
    return handler != nullptr && handler(size) != 0 ? 1 : 0;
}

}
