#include "crt_small_heap.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D12B9..006D1300. Capture the late threshold before both read-and-clear operations.
__declspec(noinline) std::int32_t __cdecl initialize_small_heap_006d12b9(volatile std::uint32_t threshold) {
    using Word = std::uint32_t;
    const auto handle = *static_cast<HANDLE const volatile*>(&crt_heap_handle_00faeb68);
    auto* const storage = static_cast<CrtSmallHeader*>(HeapAlloc(handle, 0, 0x140));
    *static_cast<CrtSmallHeader* volatile*>(&crt_small_headers_00faeb60) = storage;
    if (storage == nullptr) return 0;
    const Word wanted = threshold;
    auto* const deferred = reinterpret_cast<volatile Word*>(&crt_small_deferred_00faeb58);
    const auto previous_deferred = *deferred;
    (void)previous_deferred;
    *deferred = 0;
    auto* const count = static_cast<volatile Word*>(&crt_small_count_00faeb5c);
    const auto previous_count = *count;
    (void)previous_count;
    *count = 0;
    *static_cast<CrtSmallHeader* volatile*>(&crt_small_cursor_00faeb50) = storage;
    crt_small_heap_threshold_00faeb64 = wanted;
    *static_cast<volatile Word*>(&crt_small_capacity_00faeb48) = 16;
    return 1;
}

}
#pragma runtime_checks("", restore)
