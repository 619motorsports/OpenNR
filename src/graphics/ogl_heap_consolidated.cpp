#include "../core/scope_exit.h"
#include "../platform/msvc_alias.h"
#include "ogl_heap_producers.h"
#include "ogl_heap_realloc.h"
#include "ogl_heap_size.h"
#include "ogl_heap_runtime.h"
#include <intrin.h>
#include "ogl_texture_runtime.h"
#include "ogl_heap_selector.h"

// === src/graphics/ogl_heap_producers_initialize.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1006035E, 72 bytes.
int __cdecl initialize_ogl_small_heap_1006035e(std::uint32_t limit) {
    const auto headers = static_cast<std::uint8_t*>(HeapAlloc(ogl_heap_handle_101943e4, 0, 0x140));
    ogl_small_headers_101943dc = headers;
    if (!headers) return 0;
    ogl_small_field_101943d4 &= 0;
    ogl_small_count_101943d8 &= 0;
    ogl_small_current_101943d0 = headers;
    ogl_small_heap_limit_101943e0 = limit;
    ogl_small_capacity_101943c8 = 16;
    return 1;
}

// rend_ogl.dll 10060EA5, 324 bytes.
void* __cdecl initialize_ogl_legacy_heap_10060ea5() {
    OglLegacyRegion* region;
    if (ogl_legacy_region_10072f00.base == reinterpret_cast<std::uint8_t*>(0xffffffffu))
        region = &ogl_legacy_region_10072f00;
    else {
        region = static_cast<OglLegacyRegion*>(HeapAlloc(ogl_heap_handle_101943e4, 0, 0x2020));
        if (!region) return nullptr;
    }
    const auto base = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x400000, 0x2000, 4));
    if (base) {
        if (VirtualAlloc(base, 0x10000, 0x1000, 4)) {
            if (region == &ogl_legacy_region_10072f00) {
                if (!ogl_legacy_region_10072f00.next) ogl_legacy_region_10072f00.next = region;
                if (!ogl_legacy_region_10072f00.previous) ogl_legacy_region_10072f00.previous = region;
            } else {
                region->next = &ogl_legacy_region_10072f00;
                region->previous = ogl_legacy_region_10072f00.previous;
                ogl_legacy_region_10072f00.previous = region;
                region->previous->next = region;
            }
            region->end = base + 0x400000;
            region->hint = &region->pairs[16];
            region->base = base;
            region->cursor = region->pairs;
            for (unsigned index = 0; index < 1024; ++index) {
                region->pairs[index].first = index < 16 ? 0xf0u : 0xffffffffu;
                region->pairs[index].second = 0xf1;
            }
            zero_ogl_memory_1005ffc0(base, 0, 0x10000);
            auto page = base;
            while (reinterpret_cast<std::uintptr_t>(page) < reinterpret_cast<std::uintptr_t>(region->base) + 0x10000u) {
                ogl_heap_field<std::uint8_t>(page, 0xf8) |= 0xff;
                ogl_heap_field<void*>(page, 0) = page + 8;
                ogl_heap_field<std::uint32_t>(page, 4) = 0xf0;
                page += 0x1000;
            }
            return region;
        }
        VirtualFree(base, 0, 0x8000);
    }
    if (region != &ogl_legacy_region_10072f00) HeapFree(ogl_heap_handle_101943e4, 0, region);
    return nullptr;
}

}

// === src/graphics/ogl_heap_producers_lifetime.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005F480, 168 bytes.
void __cdecl terminate_ogl_heap_1005f480() {
    const auto mode = *static_cast<volatile int*>(&ogl_heap_mode_101943e8);
    if (mode == 3) {
        if (ogl_small_count_101943d8 > 0) {
            auto fields = ogl_small_headers_101943dc + 12;
            std::int32_t index = 0;
            do {
                VirtualFree(ogl_heap_field<void*>(fields, 0), 0x100000, 0x4000);
                VirtualFree(ogl_heap_field<void*>(fields, 0), 0, 0x8000);
                HeapFree(ogl_heap_handle_101943e4, 0, ogl_heap_field<void*>(fields, 4));
                fields += 20;
                ++index;
            } while (index < ogl_small_count_101943d8);
        }
        HeapFree(ogl_heap_handle_101943e4, 0, ogl_small_headers_101943dc);
    } else if (mode == 2) {
        auto region = &ogl_legacy_region_10072f00;
        do {
            const auto base = region->base;
            if (base) VirtualFree(base, 0, 0x8000);
            region = region->next;
        } while (region != &ogl_legacy_region_10072f00);
    }
    HeapDestroy(ogl_heap_handle_101943e4);
}

// rend_ogl.dll 10060FE9, 86 bytes.
void __cdecl release_ogl_legacy_region_10060fe9(OglLegacyRegion* region) {
    VirtualFree(region->base, 0, 0x8000);
    if (ogl_legacy_current_10074f20 == region) ogl_legacy_current_10074f20 = region->previous;
    if (region != &ogl_legacy_region_10072f00) {
        auto previous = region->previous;
        auto next = region->next;
        previous->next = next;
        next = region->next;
        previous = region->previous;
        next->previous = previous;
        HeapFree(ogl_heap_handle_101943e4, 0, region);
    } else {
        *reinterpret_cast<volatile std::uintptr_t*>(&region->base) |= 0xffffffffu;
    }
}

// rend_ogl.dll 1006103F, 194 bytes.
void __cdecl decommit_ogl_legacy_pages_1006103f(std::int32_t requested) {
    auto remaining = static_cast<std::uint32_t>(requested);
    auto region = ogl_legacy_region_10072f00.previous;
    for (;;) {
        if (region->base != reinterpret_cast<std::uint8_t*>(0xffffffffu)) {
            unsigned released = 0;
            auto pair = &region->pairs[1023];
            std::int32_t offset = 0x3ff000;
            do {
                if (pair->first == 0xf0 && VirtualFree(region->base + offset, 0x1000, 0x4000)) {
                    pair->first |= 0xffffffffu;
                    --ogl_legacy_committed_1017ab54;
                    const auto hint = region->hint;
                    if (!hint || reinterpret_cast<std::uintptr_t>(pair) < reinterpret_cast<std::uintptr_t>(hint)) region->hint = pair;
                    ++released;
                    if (--remaining == 0) break;
                }
                offset -= 0x1000;
                pair = reinterpret_cast<OglLegacyPair*>(reinterpret_cast<std::uintptr_t>(pair) - 8);
            } while (offset >= 0);
            auto completed = region;
            region = region->previous;
            if (released && completed->pairs[0].first == 0xffffffffu) {
                unsigned index = 1;
                while (index < 1024 && completed->pairs[index].first == 0xffffffffu) ++index;
                if (index == 1024) release_ogl_legacy_region_10060fe9(completed);
            }
        }
        if (region == ogl_legacy_region_10072f00.previous || static_cast<std::int32_t>(remaining) <= 0) return;
    }
}

}

// === src/graphics/ogl_heap_producers_data.cpp ===
namespace nr::graphics {
OglLegacyRegion ogl_legacy_region_10072f00 = {
    &ogl_legacy_region_10072f00, &ogl_legacy_region_10072f00,
    ogl_legacy_region_10072f00.pairs, ogl_legacy_region_10072f00.pairs,
    reinterpret_cast<std::uint8_t*>(0xffffffffu), reinterpret_cast<std::uint8_t*>(0xffffffffu),
    {{0xf0, 0xf1}}, {}
};
OglLegacyRegion* volatile ogl_legacy_current_10074f20 = &ogl_legacy_region_10072f00;
volatile std::uint32_t ogl_legacy_committed_1017ab54;
volatile std::uint32_t ogl_small_capacity_101943c8;
std::uint8_t* volatile ogl_small_current_101943d0;
volatile std::uint32_t ogl_small_field_101943d4;
volatile std::int32_t ogl_small_count_101943d8;
std::uint8_t* volatile ogl_small_headers_101943dc;
}

// === src/graphics/ogl_heap_realloc.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This native SEH frame requires MSVC x86.
#endif

namespace nr::graphics {
const OglTextScope ogl_realloc_scopes_10067450[2] = {
    {-1, nullptr, nullptr},
    {-1, nullptr, nullptr},
};

// rend_ogl.dll 1005AA8C..1005ADB9.
void* __cdecl resize_ogl_crt_heap_1005aa8c(void* block, std::uint32_t new_size) {
    if (block == nullptr) {
        return allocate_ogl_crt_heap_1005aea9(new_size);
    }
    if (new_size == 0) {
        free_ogl_crt_heap_100618c5(block);
        return nullptr;
    }

    const int mode = ogl_heap_mode_101943e8;
    if (mode == 3) {
        for (;;) {
            void* result = nullptr;
            if (new_size <= 0xFFFFFFE0u) {
                void* sbh_header = nullptr;
                lock_ogl_locale_1005b7e6(9);
                {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() {
                    unlock_ogl_locale_1005b847(9);
                });
                    sbh_header = find_ogl_small_block_100603a6(block);
                    if (sbh_header != nullptr) {
                        if (new_size <= ogl_small_heap_limit_101943e0) {
                            if (resize_ogl_small_block_10060baf(sbh_header, block, new_size) != 0) {
                                result = block;
                            } else {
                                result = allocate_ogl_small_block_100606fa(new_size);
                                if (result != nullptr) {
                                    const std::uint32_t old_size = *(static_cast<const std::uint32_t*>(block) - 1) - 1;
                                    const std::uint32_t copy_size = old_size < new_size ? old_size : new_size;
                                    copy_ogl_memory_10061590(result, block, copy_size);
                                    sbh_header = find_ogl_small_block_100603a6(block);
                                    free_ogl_small_block_100603d1(sbh_header, block);
                                }
                            }
                        }
                        if (result == nullptr) {
                            if (new_size == 0) {
                                new_size = 1;
                            }
                            new_size = (new_size + 0xFu) & ~0xFu;
                            result = HeapAlloc(ogl_heap_handle_101943e4, 0, new_size);
                            if (result != nullptr) {
                                const std::uint32_t old_size = *(static_cast<const std::uint32_t*>(block) - 1) - 1;
                                const std::uint32_t copy_size = old_size < new_size ? old_size : new_size;
                                copy_ogl_memory_10061590(result, block, copy_size);
                                free_ogl_small_block_100603d1(sbh_header, block);
                            }
                        }
                    }
                }

                if (sbh_header == nullptr) {
                    if (new_size == 0) {
                        new_size = 1;
                    }
                    new_size = (new_size + 0xFu) & ~0xFu;
                    result = HeapReAlloc(ogl_heap_handle_101943e4, 0, block, new_size);
                }
            }

            if (result != nullptr || ogl_malloc_retry_1017ab5c == 0) {
                return result;
            }
            if (call_ogl_new_handler_10061572(new_size) == 0) {
                return nullptr;
            }
        }
    }

    if (mode == 2) {
        if (new_size <= 0xFFFFFFE0u) {
            new_size = (new_size > 0) ? ((new_size + 0xFu) & ~0xFu) : 0x10u;
        }
        for (;;) {
            void* result = nullptr;
            if (new_size <= 0xFFFFFFE0u) {
                lock_ogl_locale_1005b7e6(9);
                {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() {
                    unlock_ogl_locale_1005b847(9);
                });
                    void* page = nullptr;
                    std::uint32_t region = 0;
                    void* map_entry = find_ogl_legacy_block_10061101(block, &page, &region);
                    if (map_entry != nullptr) {
                        if (new_size < ogl_legacy_small_limit_10074f24) {
                            const std::uint32_t paras = new_size >> 4;
                            if (resize_ogl_legacy_block_100614c9(page, region, map_entry, paras) != 0) {
                                result = block;
                            } else {
                                result = allocate_ogl_legacy_block_1006119d(paras);
                                if (result != nullptr) {
                                    const std::uint32_t old_size =
                                        static_cast<std::uint32_t>(*static_cast<const std::uint8_t*>(map_entry)) << 4;
                                    const std::uint32_t copy_size = old_size < new_size ? old_size : new_size;
                                    copy_ogl_memory_10061590(result, block, copy_size);
                                    free_ogl_legacy_block_10061158(page, region, map_entry);
                                }
                            }
                        }
                        if (result == nullptr) {
                            result = HeapAlloc(ogl_heap_handle_101943e4, 0, new_size);
                            if (result != nullptr) {
                                const std::uint32_t old_size =
                                    static_cast<std::uint32_t>(*static_cast<const std::uint8_t*>(map_entry)) << 4;
                                const std::uint32_t copy_size = old_size < new_size ? old_size : new_size;
                                copy_ogl_memory_10061590(result, block, copy_size);
                                free_ogl_legacy_block_10061158(page, region, map_entry);
                            }
                        }
                    } else {
                        result = HeapReAlloc(ogl_heap_handle_101943e4, 0, block, new_size);
                    }
                }
            }

            if (result != nullptr || ogl_malloc_retry_1017ab5c == 0) {
                return result;
            }
            if (call_ogl_new_handler_10061572(new_size) == 0) {
                return nullptr;
            }
        }
    }

    for (;;) {
        void* result = nullptr;
        if (new_size <= 0xFFFFFFE0u) {
            if (new_size == 0) {
                new_size = 1;
            }
            new_size = (new_size + 0xFu) & ~0xFu;
            result = HeapReAlloc(ogl_heap_handle_101943e4, 0, block, new_size);
        }
        if (result != nullptr || ogl_malloc_retry_1017ab5c == 0) {
            return result;
        }
        if (call_ogl_new_handler_10061572(new_size) == 0) {
            return nullptr;
        }
    }
}
}

// === src/graphics/ogl_heap_size.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error This recovered heap function requires MSVC x86.
#endif

namespace nr::graphics {

// rend_ogl.dll 1005ADBB..1005AEA8, including both native cleanup entries.
__declspec(noinline) std::uint32_t __cdecl size_ogl_crt_heap_1005adbb(const void*) {
    const auto* const arguments =
        static_cast<const volatile std::uintptr_t*>(_AddressOfReturnAddress()) + 1;
    const int mode = *static_cast<volatile int*>(&ogl_heap_mode_101943e8);
    void* found;
    std::uint32_t size;
    if (mode == 3) {
        lock_ogl_locale_1005b7e6(9);
        {
    auto _nr_finally_2 = ::nr::make_scope_exit([&]() {
            unlock_ogl_locale_1005b847(9);
        });
            const auto allocation = arguments[0];
            found = find_ogl_small_block_100603a6(reinterpret_cast<const void*>(allocation));
            if (found != nullptr) {
                size = *reinterpret_cast<const volatile std::uint32_t*>(allocation - 4u) - 9u;
            }
        }
        if (found != nullptr) return size;
    } else if (mode == 2) {
        void* region;
        std::uint32_t page;
        lock_ogl_locale_1005b7e6(9);
        {
    auto _nr_finally_3 = ::nr::make_scope_exit([&]() {
            unlock_ogl_locale_1005b847(9);
        });
            found = find_ogl_legacy_block_10061101(
                reinterpret_cast<const void*>(arguments[0]), &region, &page);
            if (found != nullptr) {
                size = static_cast<std::uint32_t>(
                    *static_cast<const volatile std::uint8_t*>(found)) << 4;
            }
        }
        if (found != nullptr) return size;
    }
    const auto allocation = reinterpret_cast<const void*>(arguments[0]);
    const HANDLE heap = *static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4);
    return static_cast<std::uint32_t>(::HeapSize(heap, 0, allocation));
}
}

// === src/graphics/ogl_heap_retry.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005AEA9..1005AEBA, 18 bytes. Capture retry policy before the public size word.
__declspec(noinline) void* __cdecl allocate_ogl_crt_heap_1005aea9(std::uint32_t volatile size_home) {
    const auto retry = *static_cast<volatile int*>(&ogl_malloc_retry_1017ab5c);
    const auto size = size_home;
    return allocate_ogl_with_retry_1005aebb(size, retry);
}

// rend_ogl.dll 1005AEBB..1005AEE6, 44 bytes. Callback changes remain visible through both public words.
__declspec(noinline) void* __cdecl allocate_ogl_with_retry_1005aebb(
    std::uint32_t volatile size_home, int volatile retry_home) {
    if (size_home > 0xFFFFFFE0u) return nullptr;
    for (;;) {
        auto* allocated = allocate_ogl_heap_block_1005aee7(size_home);
        if (allocated) return allocated;
        if (retry_home == 0) return nullptr;
        if (call_ogl_new_handler_10061572(size_home) == 0) return nullptr;
    }
}

}

// === src/graphics/ogl_heap_allocate.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

const OglTextScope ogl_heap_allocate_scopes_10067480[2] = {
    {-1, nullptr, nullptr},
    {-1, nullptr, nullptr},
};

// rend_ogl.dll 1005AEE7..1005AFDF.
void* __cdecl allocate_ogl_heap_block_1005aee7(std::uint32_t size) {
    const int mode = ogl_heap_mode_101943e8;
    if (mode == 3) {
        if (size <= ogl_small_heap_limit_101943e0) {
            void* result = nullptr;
            lock_ogl_locale_1005b7e6(9);
            {
    auto _nr_finally_4 = ::nr::make_scope_exit([&]() {
                unlock_ogl_locale_1005b847(9);
            });
                result = allocate_ogl_small_block_100606fa(size);
            }
            if (result != nullptr) {
                return result;
            }
        }
    } else if (mode == 2) {
        size = (size != 0) ? ((size + 0xFu) & ~0xFu) : 0x10u;
        if (size <= ogl_legacy_small_limit_10074f24) {
            void* result = nullptr;
            lock_ogl_locale_1005b7e6(9);
            {
    auto _nr_finally_5 = ::nr::make_scope_exit([&]() {
                unlock_ogl_locale_1005b847(9);
            });
                result = allocate_ogl_legacy_block_1006119d(size >> 4);
            }
            if (result != nullptr) {
                return result;
            }
        }
        return HeapAlloc(ogl_heap_handle_101943e4, 0, size);
    }

    if (size == 0) {
        size = 1;
    }
    size = (size + 0xFu) & ~0xFu;
    return HeapAlloc(ogl_heap_handle_101943e4, 0, size);
}

}

// === src/graphics/ogl_heap_free.cpp ===
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr::graphics {

const OglTextScope ogl_heap_free_scopes_10067990[2] = {
    {-1, nullptr, nullptr},
    {-1, nullptr, nullptr},
};

// rend_ogl.dll 100618C5..100619AA.
void __cdecl free_ogl_crt_heap_100618c5(void* block) {
    if (block == nullptr) {
        return;
    }

    const int mode = ogl_heap_mode_101943e8;
    if (mode == 3) {
        void* sbh_header = nullptr;
        lock_ogl_locale_1005b7e6(9);
        {
    auto _nr_finally_6 = ::nr::make_scope_exit([&]() {
            unlock_ogl_locale_1005b847(9);
        });
            sbh_header = find_ogl_small_block_100603a6(block);
            if (sbh_header != nullptr) {
                free_ogl_small_block_100603d1(sbh_header, block);
            }
        }
        if (sbh_header != nullptr) {
            return;
        }
    } else if (mode == 2) {
        void* map_entry = nullptr;
        lock_ogl_locale_1005b7e6(9);
        {
    auto _nr_finally_7 = ::nr::make_scope_exit([&]() {
            unlock_ogl_locale_1005b847(9);
        });
            void* page = nullptr;
            std::uint32_t region = 0;
            map_entry = find_ogl_legacy_block_10061101(block, &page, &region);
            if (map_entry != nullptr) {
                free_ogl_legacy_block_10061158(page, region, map_entry);
            }
        }
        if (map_entry != nullptr) {
            return;
        }
    }

    HeapFree(ogl_heap_handle_101943e4, 0, block);
}

}

// === src/graphics/ogl_heap_initialize.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005F423..1005F47F, 93 bytes. Failed mode setup destroys the live global handle.
int __cdecl initialize_ogl_heap_1005f423(int volatile serialized_home) {
    auto& handle = *static_cast<HANDLE volatile*>(&ogl_heap_handle_101943e4);
    auto& policy = *static_cast<volatile int*>(&ogl_heap_mode_101943e8);
    const auto created = HeapCreate(serialized_home == 0 ? 1u : 0u, 0x1000, 0);
    handle = created;
    if (!created) return 0;
    const auto mode = select_ogl_heap_mode_1005f2db();
    policy = mode;
    if (mode == 3) {
        if (initialize_ogl_small_heap_1006035e(0x3F8) != 0) return 1;
    } else if (mode == 2) {
        if (initialize_ogl_legacy_heap_10060ea5() != nullptr) return 1;
    } else {
        return 1;
    }
    HeapDestroy(handle);
    return 0;
}

}

// === src/graphics/ogl_heap_state.cpp ===
namespace nr::graphics {

// Original writable loader-zero DWORD fields, not a larger heap-state object.
std::uint32_t ogl_small_heap_limit_101943e0 = 0;
HANDLE ogl_heap_handle_101943e4 = nullptr;
int ogl_heap_mode_101943e8 = 0;

// rend_ogl.dll 0x10074f24, an original writable DWORD value.
std::uint32_t ogl_legacy_small_limit_10074f24 = 0x1e0;

NR_ASSERT_LAYOUT_32((sizeof(ogl_small_heap_limit_101943e0) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_heap_handle_101943e4) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_heap_mode_101943e8) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_legacy_small_limit_10074f24) == 4), "");

}

// === src/graphics/ogl_heap_linker_version.cpp ===
namespace nr::graphics {

NR_ASSERT_LAYOUT_32((offsetof(IMAGE_DOS_HEADER, e_lfanew) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(IMAGE_NT_HEADERS32, OptionalHeader) +
    offsetof(IMAGE_OPTIONAL_HEADER32, MajorLinkerVersion) == 0x1a), "");
NR_ASSERT_LAYOUT_32((offsetof(IMAGE_NT_HEADERS32, OptionalHeader) +
    offsetof(IMAGE_OPTIONAL_HEADER32, MinorLinkerVersion) == 0x1b), "");

// rend_ogl.dll 1005F2AE..1005F2DA, 45 bytes. Store major before loading minor, including aliases.
void __cdecl read_ogl_linker_version_1005f2ae(std::uint32_t* volatile output_home) {
    auto* destination = reinterpret_cast<volatile std::uint8_t*>(output_home);
    *reinterpret_cast<volatile std::uint32_t*>(destination) &= 0u;
    const auto module = reinterpret_cast<std::uintptr_t>(GetModuleHandleA(nullptr));
    if (*reinterpret_cast<const volatile std::uint16_t*>(module) != 0x5A4D) return;
    const auto offset = *reinterpret_cast<const volatile std::uint32_t*>(module + 0x3Cu);
    if (offset == 0) return;
    const auto header = module + offset;
    const auto major = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1Au);
    destination[0] = major;
    const auto minor = *reinterpret_cast<const volatile std::uint8_t*>(header + 0x1Bu);
    destination[1] = minor;
}

}

// === src/graphics/ogl_heap_selector_strings.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10059DB0..10059DE7, 56 bytes. Scan left before reading the right public word.
__declspec(noinline) int __cdecl compare_ogl_selector_prefix_10059db0(
    const char* volatile left_home, const char* volatile right_home, std::uint32_t volatile count_home) {
    const auto limit = count_home;
    if (limit == 0) return 0;
    const auto left = reinterpret_cast<std::uintptr_t>(left_home);
    auto scanned = left;
    std::uint32_t length = 0;
    do {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(scanned);
        ++scanned;
        ++length;
        if (byte == 0) break;
    } while (length != limit);
    auto first = left;
    auto second = reinterpret_cast<std::uintptr_t>(right_home);
    do {
        const auto right = *reinterpret_cast<const volatile std::uint8_t*>(second);
        const auto left_byte = *reinterpret_cast<const volatile std::uint8_t*>(first);
        ++second;
        ++first;
        --length;
        if (right != left_byte) break;
    } while (length != 0);
    const auto right = *reinterpret_cast<const volatile std::uint8_t*>(second - 1u);
    const auto left_byte = *reinterpret_cast<const volatile std::uint8_t*>(first - 1u);
    return right > left_byte ? -1 : right < left_byte ? 1 : 0;
}

// rend_ogl.dll 10059D00..10059D7F, 128 bytes. Keep candidate and public needle reloads.
#pragma optimize("g",off)
__declspec(noinline) const char* __cdecl find_ogl_substring_10059d00(
    const char* volatile text_home, const char* volatile needle_home) {
    using U = std::uintptr_t;
    const U needle = reinterpret_cast<U>(needle_home);
    const auto first = *reinterpret_cast<const volatile std::uint8_t*>(needle);
    U candidate = reinterpret_cast<U>(text_home);
    if (first == 0) return reinterpret_cast<const char*>(candidate);
    const auto second = *reinterpret_cast<const volatile std::uint8_t*>(needle + 1u);
    if (second == 0) {
        // Keep the canonical call from rewriting the public needle home.
        const char* volatile result = find_ogl_character_1005c640(text_home, first);
        return result;
    }
    U cursor;
    U pattern;
    std::uint8_t byte;
    std::uint8_t following;
next_candidate:
    cursor = candidate;
    pattern = reinterpret_cast<U>(needle_home);
    byte = *reinterpret_cast<const volatile std::uint8_t*>(candidate);
    ++cursor;
compare_first:
    if (byte == first) goto compare_second;
    if (byte == 0) return nullptr;
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    ++cursor;
    goto compare_first;
compare_second:
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    ++cursor;
    if (byte != second) goto compare_first;
    candidate = cursor - 1u;
compare_pair:
    following = *reinterpret_cast<const volatile std::uint8_t*>(pattern + 2u);
    if (following == 0) return reinterpret_cast<const char*>(candidate - 1u);
    byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
    cursor += 2u;
    if (byte != following) goto next_candidate;
    byte = *reinterpret_cast<const volatile std::uint8_t*>(pattern + 3u);
    if (byte == 0) return reinterpret_cast<const char*>(candidate - 1u);
    following = *reinterpret_cast<const volatile std::uint8_t*>(cursor - 1u);
    pattern += 2u;
    if (byte == following) goto compare_pair;
    goto next_candidate;
}
#pragma optimize("",on)

}
#pragma optimize("", on)

// === src/graphics/ogl_heap_integer_entry.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10062F8F..10062FA5, 23 bytes. Capture radix, end, then text.
__declspec(noinline) std::int32_t __cdecl parse_ogl_heap_integer_10062f8f(
    const char* volatile text_home, char** volatile end_home, int volatile radix_home) {
    const auto radix = radix_home;
    auto* end = end_home;
    const auto text = text_home;
    return parse_ogl_integer_core_10062fa6(text, end, radix, 0);
}

}
