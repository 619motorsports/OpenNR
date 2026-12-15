#include "../core/scope_exit.h"
#include "rts_native_heap_resize.h"
#include <intrin.h>

#ifdef _WIN32
extern "C" decltype(&::HeapAlloc) volatile rts_resize_heap_alloc_import;
extern "C" decltype(&::HeapReAlloc) volatile rts_resize_heap_realloc_import;
#pragma comment(linker, "/alternatename:_rts_resize_heap_alloc_import=__imp__HeapAlloc@12")
#pragma comment(linker, "/alternatename:_rts_resize_heap_realloc_import=__imp__HeapReAlloc@16")
#else
static constexpr decltype(&::HeapAlloc) rts_resize_heap_alloc_import = &::HeapAlloc;
static constexpr decltype(&::HeapReAlloc) rts_resize_heap_realloc_import = &::HeapReAlloc;
#endif

namespace nr::physics {

// RTS 10018DA1..100190CF, 815 bytes. Preserve cached values and the original argument writes.
__declspec(noinline) void* __cdecl rts_reallocate_10018da1(void* ptr, std::uint32_t size_arg) {
#ifndef _WIN32
    if (ptr == nullptr) return rts_profile_crt_malloc_100191be(size_arg);
    if (size_arg == 0) {
        rts_profile_crt_free_1001a9b6(ptr);
        return nullptr;
    }
    std::uint32_t size = size_arg;
    for (;;) {
        void* result = nullptr;
        if (size <= 0xffffffe0u) {
            size = (size + 15u) & 0xfffffff0u;
            const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
            result = rts_resize_heap_realloc_import(heap, 0, ptr, size);
        }
        if (result != nullptr) return result;
        if (*reinterpret_cast<const volatile std::uint32_t*>(&rts_profile_new_handler_mode_10058d54) == 0) return nullptr;
        if (rts_callnewh(size) == 0) return nullptr;
    }
#else
    (void)ptr; (void)size_arg;
    using Word = std::uint32_t;
    auto* home = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word pointer = home[0];
    if (pointer == 0) {
        void* volatile result = rts_profile_crt_malloc_100191be(home[1]);
        return result;
    }
    Word size = home[1];
    if (size == 0) {
        rts_profile_crt_free_1001a9b6(reinterpret_cast<void*>(pointer));
        return nullptr;
    }
    const Word mode = *reinterpret_cast<const volatile Word*>(&rts_profile_heap_mode_1005924c);
    if (mode == 3u) {
        for (;;) {
            void* volatile result = nullptr;
            if (size <= 0xffffffe0u) {
                rts_profile_lock_1001a7ec(9);
                void* found;
                {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
                    
                    rts_profile_unlock_1001a84d(9);
                });
                    found = rts_profile_small_heap_find_1001cea4(reinterpret_cast<void*>(pointer));
                    if (found != nullptr) {
                        if (size <= *reinterpret_cast<const volatile Word*>(&rts_profile_small_heap_threshold_10059244)) {
                            if (rts_resize_small_block_1001d6ad(found, reinterpret_cast<void*>(pointer), size) != 0) {
                                result = reinterpret_cast<void*>(pointer);
                            } else {
                                result = rts_profile_small_heap_allocate_1001d1f8(size);
                                if (result != nullptr) {
                                    const Word length = *reinterpret_cast<const volatile Word*>(pointer - 4u) - 1u;
                                    rts_memcpy_1001b3f0(result, reinterpret_cast<const void*>(pointer), length < size ? length : size);
                                    found = rts_profile_small_heap_find_1001cea4(reinterpret_cast<void*>(pointer));
                                    rts_profile_small_heap_free_1001cecf(found, reinterpret_cast<void*>(pointer));
                                }
                            }
                        }
                        if (result == nullptr) {
                            if (size == 0) {
                                size = 1;
                                home[1] = size;
                            }
                            size = (size + 15u) & 0xfffffff0u;
                            home[1] = size;
                            const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
                            result = rts_resize_heap_alloc_import(heap, 0, size);
                            if (result != nullptr) {
                                const Word length = *reinterpret_cast<const volatile Word*>(pointer - 4u) - 1u;
                                rts_memcpy_1001b3f0(result, reinterpret_cast<const void*>(pointer), length < size ? length : size);
                                rts_profile_small_heap_free_1001cecf(found, reinterpret_cast<void*>(pointer));
                            }
                        }
                    }
                }
                if (found == nullptr) {
                    if (size == 0) size = 1;
                    size = (size + 15u) & 0xfffffff0u;
                    home[1] = size;
                    const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
                    result = rts_resize_heap_realloc_import(heap, 0, reinterpret_cast<void*>(pointer), size);
                }
            }
            if (result != nullptr) return result;
            if (*reinterpret_cast<const volatile Word*>(&rts_profile_new_handler_mode_10058d54) == 0) return result;
            if (rts_callnewh(size) == 0) return nullptr;
        }
    }
    if (mode == 2u) {
        if (size <= 0xffffffe0u) {
            size = size == 0 ? 16u : (size + 15u) & 0xfffffff0u;
            home[1] = size;
        }
        for (;;) {
            void* volatile result = nullptr;
            if (size <= 0xffffffe0u) {
                rts_profile_lock_1001a7ec(9);
                void* region;
                void* page;
                {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
                    
                    rts_profile_unlock_1001a84d(9);
                });
                    void* const found = rts_profile_old_heap_find_1001e021(reinterpret_cast<void*>(pointer), &region, &page);
                    if (found != nullptr) {
                        if (size < *reinterpret_cast<const volatile Word*>(&rts_profile_old_heap_threshold_1002ef44)) {
                            const Word blocks = size >> 4u;
                            if (rts_resize_old_small_block_1001e3e9(region, page, found, blocks) != 0) {
                                result = reinterpret_cast<void*>(home[0]);
                            } else {
                                result = rts_profile_old_heap_allocate_1001e0bd(blocks);
                                if (result != nullptr) {
                                    const Word length = static_cast<Word>(*static_cast<const volatile std::uint8_t*>(found)) << 4u;
                                    const Word source = home[0];
                                    rts_memcpy_1001b3f0(result, reinterpret_cast<const void*>(source), length < size ? length : size);
                                    rts_profile_old_heap_free_1001e078(region, page, found);
                                }
                            }
                            pointer = home[0];
                        }
                        if (result == nullptr) {
                            const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
                            result = rts_resize_heap_alloc_import(heap, 0, size);
                            if (result != nullptr) {
                                const Word length = static_cast<Word>(*static_cast<const volatile std::uint8_t*>(found)) << 4u;
                                rts_memcpy_1001b3f0(result, reinterpret_cast<const void*>(pointer), length < size ? length : size);
                                rts_profile_old_heap_free_1001e078(region, page, found);
                            }
                        }
                    } else {
                        const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
                        result = rts_resize_heap_realloc_import(heap, 0, reinterpret_cast<void*>(pointer), size);
                    }
                }
            }
            if (result != nullptr) return result;
            if (*reinterpret_cast<const volatile Word*>(&rts_profile_new_handler_mode_10058d54) == 0) return result;
            if (rts_callnewh(size) == 0) return nullptr;
        }
    }
    for (;;) {
        void* volatile result = nullptr;
        if (size <= 0xffffffe0u) {
            if (size == 0) size = 1;
            size = (size + 15u) & 0xfffffff0u;
            const HANDLE heap = *reinterpret_cast<HANDLE volatile*>(&rts_profile_heap_handle_10059248);
            result = rts_resize_heap_realloc_import(heap, 0, reinterpret_cast<void*>(pointer), size);
        }
        if (result != nullptr) return result;
        if (*reinterpret_cast<const volatile Word*>(&rts_profile_new_handler_mode_10058d54) == 0) return result;
        if (rts_callnewh(size) == 0) return nullptr;
    }
#endif
}

}
