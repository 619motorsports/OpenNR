#include "rts_profile_thread_allocation.h"

namespace nr::physics {

// rts.dll 0x1001c05f, CRT initptd. These are the original two field writes.
void __cdecl rts_initptd(void* thread) {
    auto* bytes = static_cast<unsigned char*>(thread);
    *reinterpret_cast<std::uint32_t**>(bytes + 0x50) = rts_XcptActTab;
    *reinterpret_cast<std::uint32_t*>(bytes + 0x14) = 1;
}

}
