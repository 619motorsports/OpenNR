#include "../core/scope_exit.h"
#include "rts_native_heap_resize.h"
#include <intrin.h>

#ifdef _WIN32
extern "C" decltype(&::HeapSize) volatile rts_profile_size_heap_import;
#pragma comment(linker, "/alternatename:_rts_profile_size_heap_import=__imp__HeapSize@12")
#else
static constexpr decltype(&::HeapSize) rts_profile_size_heap_import = &::HeapSize;
#endif

namespace nr::physics {

// RTS 100190D0..100191BD, 238 bytes. Both protected heaps release lock 9 on unwind.
__declspec(noinline) std::uint32_t __cdecl rts_heap_size_100190d0(void* ptr) {
#ifndef _WIN32
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    return static_cast<std::uint32_t>(rts_profile_size_heap_import(heap, 0, ptr));
#else
    (void)ptr;
    using Word = std::uint32_t;
    auto* home = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word mode = *reinterpret_cast<const volatile Word*>(&rts_profile_heap_mode_1005924c);
    if (mode == 3u) {
        rts_profile_lock_1001a7ec(9);
        {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
            rts_profile_unlock_1001a84d(9);
        });
            const Word pointer = *home;
            void* const found = rts_profile_small_heap_find_1001cea4(reinterpret_cast<void*>(pointer));
            if (found != nullptr) return *reinterpret_cast<const volatile Word*>(pointer - 4u) - 9u;
        }
    } else if (mode == 2u) {
        rts_profile_lock_1001a7ec(9);
        void* region;
        void* page;
        {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
            rts_profile_unlock_1001a84d(9);
        });
            void* const pointer = reinterpret_cast<void*>(*home);
            void* const found = rts_profile_old_heap_find_1001e021(pointer, &region, &page);
            if (found != nullptr) return static_cast<Word>(*static_cast<const volatile std::uint8_t*>(found)) << 4u;
        }
    }
    void* const pointer = reinterpret_cast<void*>(*home);
    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
    return static_cast<Word>(rts_profile_size_heap_import(heap, 0, pointer));
#endif
}

}
