#include "rts_profile_thread_allocation.h"
#include <array>
#include <cassert>

namespace nr::physics {

void check_rts_thread_allocation() {
    // getptd requests this exact native thread-record extent.
    alignas(4) std::array<unsigned char, 116> thread;
    for (std::size_t index = 0; index < thread.size(); ++index) {
        thread[index] = static_cast<unsigned char>(index * 37 + 19);
    }
    const auto original = thread;
    rts_initptd(thread.data());
    assert(*reinterpret_cast<std::uint32_t**>(thread.data() + 0x50) == rts_XcptActTab);
    assert(*reinterpret_cast<std::uint32_t*>(thread.data() + 0x14) == 1);
    for (std::size_t index = 0; index < thread.size(); ++index) {
        if ((index >= 0x14 && index < 0x18) || (index >= 0x50 && index < 0x54)) continue;
        assert(thread[index] == original[index]);
    }

    const auto saved = rts_pnhHeap;
    rts_pnhHeap = nullptr;
    assert(rts_callnewh(0) == 0);
    assert(rts_callnewh(116) == 0);
    assert(rts_callnewh(0xffffffe0) == 0);
    assert(rts_callnewh(0xffffffff) == 0);
    rts_pnhHeap = saved;
}

}
