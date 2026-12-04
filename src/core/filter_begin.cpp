#include "filter_startup.h"

namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 00469800..00469883, 132 bytes. Reload each name and output at its native epoch.
__declspec(noinline) void __cdecl begin_00469800() {
    using Word = std::uint32_t;
    *reinterpret_cast<volatile FilterAllocator*>(&filter_allocator_00747b0c) = allocate_filter_004697b0;
    *reinterpret_cast<volatile FilterDeallocator*>(&filter_deallocator_00747b10) = free_filter_004697d0;
    auto* filters = reinterpret_cast<void* volatile*>(filters_008b82ac);
    auto* exclusions = reinterpret_cast<void* volatile*>(exclusion_filters_008b82e0);
    for (Word index = 0; index < 2; ++index) {
        const auto name = *reinterpret_cast<const char* volatile*>(filter_names_00735828 + index);
        filters[index] = nullptr;
        exclusions[index] = nullptr;
        if (load_filter_00469890(const_cast<void**>(filters + index), name) != 0) {
            const auto excluded_name = *reinterpret_cast<const char* volatile*>(filter_exclusion_names_00735858 + index);
            if (load_filter_00469890(const_cast<void**>(exclusions + index), excluded_name) != 0) continue;
        }
        release_filter_00469990(filters[index]);
        release_filter_00469990(exclusions[index]);
        filters[index] = nullptr;
        exclusions[index] = nullptr;
    }
}
#pragma optimize("", on)

}
