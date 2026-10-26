#include "filter_startup.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 004699C0..004699F7, 56 bytes. The second pointer is sampled after the first release.
__declspec(noinline) void __cdecl end_004699c0() {
    auto* filters = reinterpret_cast<void* volatile*>(filters_008b82ac);
    auto* exclusions = reinterpret_cast<void* volatile*>(exclusion_filters_008b82e0);
    for (std::uint32_t index = 0; index < 2; ++index) {
        release_filter_00469990(filters[index]);
        release_filter_00469990(exclusions[index]);
        filters[index] = nullptr;
        exclusions[index] = nullptr;
    }
}
#pragma optimize("", on)

}
