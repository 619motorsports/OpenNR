#include "../core/scope_exit.h"
#include "rts_profile_heap.h"
#include <intrin.h>

#ifdef _WIN32
extern "C" decltype(&::HeapFree) volatile rts_profile_free_heap_import;
#pragma comment(linker, "/alternatename:_rts_profile_free_heap_import=__imp__HeapFree@12")
#else
static constexpr decltype(&::HeapFree) rts_profile_free_heap_import = &::HeapFree;
#endif

namespace nr::physics {

// RTS 1001A9B6..1001AA9E, 233 bytes. Both protected heaps release lock 9 on unwind.
__declspec(noinline) void __cdecl rts_profile_crt_free_1001a9b6(void* ptr) {
#ifndef _WIN32
    if (ptr == nullptr) return;
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    (void)rts_profile_free_heap_import(heap, 0, ptr);
#else
    (void)ptr;
    using Word = std::uint32_t;
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* const captured = reinterpret_cast<void*>(*home);
    if (captured == nullptr) return;
    const Word mode = *reinterpret_cast<const volatile Word*>(&rts_profile_heap_mode_1005924c);
    void* fallback = captured;
    if (mode == 3u) {
        rts_profile_lock_1001a7ec(9);
        void* found = nullptr;
        {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
            rts_profile_unlock_1001a84d(9);
        });
            found = rts_profile_small_heap_find_1001cea4(captured);
            if (found != nullptr) rts_profile_small_heap_free_1001cecf(found, captured);
        }
        if (found != nullptr) return;
        fallback = reinterpret_cast<void*>(*home);
    } else if (mode == 2u) {
        rts_profile_lock_1001a7ec(9);
        void* region;
        void* page;
        void* found = nullptr;
        {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
            rts_profile_unlock_1001a84d(9);
        });
            found = rts_profile_old_heap_find_1001e021(captured, &region, &page);
            if (found != nullptr) rts_profile_old_heap_free_1001e078(region, page, found);
        }
        if (found != nullptr) return;
        fallback = reinterpret_cast<void*>(*home);
    }
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    (void)rts_profile_free_heap_import(heap, 0, fallback);
#endif
}

}
