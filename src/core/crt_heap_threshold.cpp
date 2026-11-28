#include "crt_small_heap.h"
#include "crt_old_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D1206..006D12B8. Version probing overwrites the actual incoming word.
__declspec(noinline) std::int32_t __cdecl crt_set_small_heap_threshold_006d1206(volatile std::uint32_t request) {
    using Word = std::uint32_t;
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        const Word wanted = request;
        if (wanted > 0x3f8u) return 0;
        crt_small_heap_threshold_00faeb64 = wanted;
        return 1;
    }
    if (mode == 2) {
        const Word rounded = (request + 15u) & 0xfffffff0u;
        if (rounded > 0x780u) return 0;
        *static_cast<volatile Word*>(&crt_old_small_heap_threshold_0075fb3c) = rounded;
        return 1;
    }
    if (mode != 1) return 0;
    Word wanted = request;
    if (wanted == 0) return 0;
    crt_module_linker_version_006d0db0(const_cast<Word*>(&request));
    const auto major = *reinterpret_cast<const volatile std::uint8_t*>(&request);
    if (major >= 6) {
        if (wanted > 0x3f8u || initialize_small_heap_006d12b9(wanted) == 0) return 0;
        crt_small_heap_threshold_00faeb64 = wanted;
        crt_heap_mode_00faeb6c = 3;
        return 1;
    }
    wanted = (wanted + 15u) & 0xfffffff0u;
    if (wanted > 0x780u || create_old_small_region_006d2222() == nullptr) return 0;
    *static_cast<volatile Word*>(&crt_old_small_heap_threshold_0075fb3c) = wanted;
    crt_heap_mode_00faeb6c = 2;
    return 1;
}

}
#pragma runtime_checks("", restore)
