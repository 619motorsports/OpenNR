#include "../core/scope_exit.h"
#include <cstring>
#include "crt_heap.h"
#include "crt_heap_resize.h"
#include "crt_memory.h"
#include "crt_small_heap.h"
#include "crt_old_small_heap.h"
#include "crt_heap_startup.h"
#include "crt_integer_parse.h"
#include "crt_strings.h"

// === src/core/crt_heap_data.cpp ===
namespace nr2003::core {

std::uint32_t crt_old_small_heap_threshold_0075fb3c = 0x1E0;

}

// === src/core/crt_heap_allocate.cpp ===
namespace nr2003::core {

void* __cdecl crt_allocate_006c683a(std::uint32_t size) {
    return crt_allocate_with_handler_006c684c(size, crt_new_handler_mode_00f9f4d4);
}

void* __cdecl crt_allocate_with_handler_006c684c(std::uint32_t size, std::int32_t enabled) {
    if (size > 0xFFFFFFE0) return nullptr;
    do {
        auto* allocation = crt_heap_allocate_006c6878(size);
        if (allocation) return allocation;
        if (enabled == 0) return nullptr;
    } while (crt_call_new_handler_006d2a77(size) != 0);
    return nullptr;
}

void* __cdecl crt_heap_allocate_006c6878(std::uint32_t size) {
    void* allocation = nullptr;
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        if (size <= crt_small_heap_threshold_00faeb64) {
            crt_lock_006d0236(9);
            {
    auto _nr_finally_0 = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); }); allocation = crt_small_heap_allocate_006d1655(size); }
            if (allocation) return allocation;
        }
    } else if (mode == 2) {
        size = size == 0 ? 16 : (size + 15) & 0xFFFFFFF0;
        if (size <= crt_old_small_heap_threshold_0075fb3c) {
            crt_lock_006d0236(9);
            {
    auto _nr_finally_1 = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); }); allocation = crt_old_small_heap_allocate_006d251a(size >> 4); }
            if (allocation) return allocation;
        }
        return HeapAlloc(crt_heap_handle_00faeb68, 0, size);
    }
    if (size == 0) size = 1;
    return HeapAlloc(crt_heap_handle_00faeb68, 0, (size + 15) & 0xFFFFFFF0);
}

}

// === src/core/crt_heap_free.cpp ===
namespace nr2003::core {

void __cdecl crt_free_006c6751(void* allocation) {
    if (!allocation) return;
    void* owner = nullptr;
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        crt_lock_006d0236(9);
        {
    auto _nr_finally_2 = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); });
            owner = crt_small_heap_find_006d1301(allocation);
            if (owner) crt_small_heap_free_006d132c(owner, allocation);
        }
        if (owner) return;
    } else if (mode == 2) {
        void* region;
        void* map;
        crt_lock_006d0236(9);
        {
    auto _nr_finally_3 = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); });
            owner = crt_old_small_heap_find_006d247e(allocation, &region, &map);
            if (owner) crt_old_small_heap_free_006d24d5(region, map, owner);
        }
        if (owner) return;
    }
    HeapFree(crt_heap_handle_00faeb68, 0, allocation);
}

}

// === src/core/crt_heap_callocate.cpp ===
namespace nr2003::core {

void* __cdecl crt_callocate_006d2a92(std::uint32_t count, std::uint32_t size) {
    const auto requested = count * size;
    auto rounded = requested;
    if (rounded <= 0xFFFFFFE0) {
        if (rounded == 0) rounded = 1;
        rounded = (rounded + 15) & 0xFFFFFFF0;
    }
    do {
        void* allocation = nullptr;
        if (rounded <= 0xFFFFFFE0) {
            const auto mode = crt_heap_mode_00faeb6c;
            if (mode == 3) {
                if (requested <= crt_small_heap_threshold_00faeb64) {
                    crt_lock_006d0236(9);
                    {
    auto _nr_finally_4 = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); }); allocation = crt_small_heap_allocate_006d1655(requested); }
                    if (allocation) crt_fill_006d5d40(allocation, 0, requested);
                }
            } else if (mode == 2 && rounded <= crt_old_small_heap_threshold_0075fb3c) {
                crt_lock_006d0236(9);
                {
    auto _nr_finally_5 = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); }); allocation = crt_old_small_heap_allocate_006d251a(rounded >> 4); }
                if (allocation) crt_fill_006d5d40(allocation, 0, rounded);
            }
            if (allocation) return allocation;
            allocation = HeapAlloc(crt_heap_handle_00faeb68, HEAP_ZERO_MEMORY, rounded);
        }
        if (allocation) return allocation;
        if (crt_new_handler_mode_00f9f4d4 == 0) return nullptr;
    } while (crt_call_new_handler_006d2a77(rounded) != 0);
    return nullptr;
}

}

// === src/core/crt_heap_size.cpp ===
namespace nr2003::core {

std::uint32_t __cdecl crt_heap_size_006cc3be(void* allocation) {
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 3) {
        void* owner = nullptr;
        std::uint32_t size = 0;
        crt_lock_006d0236(9);
        {
    auto _nr_finally_6 = ::nr::make_scope_exit([&]() {
            crt_unlock_006d0297(9);
        });
            owner = crt_small_heap_find_006d1301(allocation);
            if (owner) {
                const auto* size_field = reinterpret_cast<const std::uint32_t*>(
                    static_cast<const std::uint8_t*>(allocation) - sizeof(std::uint32_t));
                size = *size_field - 9;
            }
        }
        if (owner) return size;
    } else if (mode == 2) {
        void* region = nullptr;
        void* page = nullptr;
        void* metadata = nullptr;
        std::uint32_t size = 0;
        crt_lock_006d0236(9);
        {
    auto _nr_finally_7 = ::nr::make_scope_exit([&]() {
            crt_unlock_006d0297(9);
        });
            metadata = crt_old_small_heap_find_006d247e(allocation, &region, &page);
            if (metadata) {
                size = static_cast<std::uint32_t>(
                    *static_cast<const std::uint8_t*>(metadata)) << 4;
            }
        }
        if (metadata) return size;
    }
    return static_cast<std::uint32_t>(HeapSize(crt_heap_handle_00faeb68, 0, allocation));
}

}

// === src/core/crt_heap_resize.cpp ===
namespace nr2003::core {

void* __cdecl crt_reallocate_006cc08f(void* allocation, std::uint32_t size) {
    if (!allocation) return crt_allocate_006c683a(size);
    if (!size) {
        crt_free_006c6751(allocation);
        return nullptr;
    }

    auto round_heap_bytes = [](std::uint32_t bytes) -> std::uint32_t {
        return bytes == 0 ? 16u : (bytes + 15u) & 0xFFFFFFF0u;
    };
    const auto mode = crt_heap_mode_00faeb6c;
    if (mode == 2 && size <= 0xFFFFFFE0u) size = round_heap_bytes(size);
    do {
        void* output = nullptr;
        if (size <= 0xFFFFFFE0u) {
            if (mode == 3) {
                CrtSmallHeader* owner = nullptr;
                crt_lock_006d0236(9);
                {
                    auto _unlock = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); });
                    owner = static_cast<CrtSmallHeader*>(crt_small_heap_find_006d1301(allocation));
                    if (owner) {
                        if (size <= crt_small_heap_threshold_00faeb64) {
                            if (resize_small_block_006d1b0a(owner, allocation, size)) return allocation;
                            output = crt_small_heap_allocate_006d1655(size);
                            if (output) {
                                const auto old_span = *reinterpret_cast<const std::uint32_t*>(
                                    static_cast<const std::uint8_t*>(allocation) - 4) - 1u;
                                std::memcpy(output, allocation, size < old_span ? size : old_span);
                                owner = static_cast<CrtSmallHeader*>(crt_small_heap_find_006d1301(allocation));
                                crt_small_heap_free_006d132c(owner, allocation);
                            }
                        }
                        if (!output) {
                            size = round_heap_bytes(size);
                            output = HeapAlloc(crt_heap_handle_00faeb68, 0, size);
                            if (output) {
                                const auto old_span = *reinterpret_cast<const std::uint32_t*>(
                                    static_cast<const std::uint8_t*>(allocation) - 4) - 1u;
                                std::memcpy(output, allocation, size < old_span ? size : old_span);
                                crt_small_heap_free_006d132c(owner, allocation);
                            }
                        }
                    }
                }
                if (!owner) {
                    size = round_heap_bytes(size);
                    output = HeapReAlloc(crt_heap_handle_00faeb68, 0, allocation, size);
                }
            } else if (mode == 2) {
                void* region = nullptr;
                void* page = nullptr;
                crt_lock_006d0236(9);
                {
                    auto _unlock = ::nr::make_scope_exit([&]() { crt_unlock_006d0297(9); });
                    if (auto* cell = static_cast<std::uint8_t*>(crt_old_small_heap_find_006d247e(allocation, &region, &page))) {
                        if (size < crt_old_small_heap_threshold_0075fb3c) {
                            if (resize_old_small_block_006d2846(static_cast<CrtOldSmallHeader*>(region), page, cell, size >> 4)) {
                                return allocation;
                            }
                            output = crt_old_small_heap_allocate_006d251a(size >> 4);
                        }
                        if (!output) output = HeapAlloc(crt_heap_handle_00faeb68, 0, size);
                        if (output) {
                            const auto old_span = static_cast<std::uint32_t>(*cell) << 4;
                            std::memcpy(output, allocation, size < old_span ? size : old_span);
                            crt_old_small_heap_free_006d24d5(region, page, cell);
                        }
                    } else {
                        output = HeapReAlloc(crt_heap_handle_00faeb68, 0, allocation, size);
                    }
                }
            } else {
                size = round_heap_bytes(size);
                output = HeapReAlloc(crt_heap_handle_00faeb68, 0, allocation, size);
            }
        }
        if (output) return output;
    } while (crt_new_handler_mode_00f9f4d4 && crt_call_new_handler_006d2a77(size));
    return nullptr;
}

}

// === src/core/crt_heap_resize_data.cpp ===
namespace nr2003::core {

const CrtSehScope crt_resize_scopes_006ffde0[2] = {
    {-1, nullptr, reinterpret_cast<char*>(crt_reallocate_006cc08f) + 0x183},
    {-1, nullptr, reinterpret_cast<char*>(crt_reallocate_006cc08f) + 0x2d3}
};

}

// === src/core/crt_heap_threshold.cpp ===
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
#pragma runtime_checks("", restore)

// === src/core/crt_heap_startup_data.cpp ===
namespace nr2003::core {

const char crt_global_heap_name_006ffff0[23] = "__GLOBAL_HEAP_SELECTED";
const char crt_heap_select_name_00700008[21] = "__MSVCRT_HEAP_SELECT";

}

// === src/core/crt_heap_select.cpp ===
namespace nr2003::core {

namespace {
void upper_ascii(char* text) {
    for (; *text; ++text) {
        if (*text >= 'a' && *text <= 'z') *text -= 'a' - 'A';
    }
}
}

// NR2003.exe 006D0DDD. Newer NT selects the Windows heap before reading overrides.
std::int32_t __cdecl crt_select_heap_006d0ddd() {
    OSVERSIONINFOA windows;
    windows.dwOSVersionInfoSize = sizeof(windows);
    #pragma warning(suppress : 4996)
    if (GetVersionExA(&windows) && windows.dwPlatformId == VER_PLATFORM_WIN32_NT && windows.dwMajorVersion >= 5)
        return 1;

    char overrides[0x1090];
    if (GetEnvironmentVariableA(crt_heap_select_name_00700008, overrides, sizeof(overrides))) {
        upper_ascii(overrides);
        const char* rule = overrides;
        if (compare_n_006c4fe0(crt_global_heap_name_006ffff0, overrides, 0x16) != 0) {
            char module[MAX_PATH];
            GetModuleFileNameA(nullptr, module, sizeof(module));
            upper_ascii(module);
            rule = find_string_006c5910(overrides, module);
        }
        if (rule) {
            if (auto* comma = find_character_006c6190(rule, ',')) {
                auto* value = const_cast<char*>(comma + 1);
                for (auto* end = value; *end; ++end) {
                    if (*end == ';') {
                        *end = '\0';
                        break;
                    }
                }
                const auto mode = crt_strtol_006c702b(value, nullptr, 10);
                if (mode >= 1 && mode <= 3) return mode;
            }
        }
    }

    std::uint32_t linker_version = 0;
    crt_module_linker_version_006d0db0(&linker_version);
    return (linker_version & 0xffu) < 6 ? 2 : 3;
}

}

// === src/core/crt_heap_start.cpp ===
#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006D0F25..006D0F81. Rollback uses the current published heap handle.
__declspec(noinline) std::int32_t __cdecl crt_initialize_heap_006d0f25(std::int32_t serialize) {
    auto* const heap = static_cast<HANDLE volatile*>(&crt_heap_handle_00faeb68);
    const auto created = HeapCreate(serialize == 0 ? HEAP_NO_SERIALIZE : 0, 0x1000, 0);
    *heap = created;
    if (created == nullptr) return 0;
    const auto mode = crt_select_heap_006d0ddd();
    crt_heap_mode_00faeb6c = mode;
    bool ready = true;
    if (mode == 3) ready = initialize_small_heap_006d12b9(0x3f8) != 0;
    else if (mode == 2) ready = create_old_small_region_006d2222() != nullptr;
    if (!ready) {
        const auto current = *heap;
        HeapDestroy(current);
        return 0;
    }
    return 1;
}

}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", restore)
