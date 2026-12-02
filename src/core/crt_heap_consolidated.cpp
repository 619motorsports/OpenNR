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
            __try { allocation = crt_small_heap_allocate_006d1655(size); }
            __finally { crt_unlock_006d0297(9); }
            if (allocation) return allocation;
        }
    } else if (mode == 2) {
        size = size == 0 ? 16 : (size + 15) & 0xFFFFFFF0;
        if (size <= crt_old_small_heap_threshold_0075fb3c) {
            crt_lock_006d0236(9);
            __try { allocation = crt_old_small_heap_allocate_006d251a(size >> 4); }
            __finally { crt_unlock_006d0297(9); }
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
        __try {
            owner = crt_small_heap_find_006d1301(allocation);
            if (owner) crt_small_heap_free_006d132c(owner, allocation);
        } __finally { crt_unlock_006d0297(9); }
        if (owner) return;
    } else if (mode == 2) {
        void* region;
        void* map;
        crt_lock_006d0236(9);
        __try {
            owner = crt_old_small_heap_find_006d247e(allocation, &region, &map);
            if (owner) crt_old_small_heap_free_006d24d5(region, map, owner);
        } __finally { crt_unlock_006d0297(9); }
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
                    __try { allocation = crt_small_heap_allocate_006d1655(requested); }
                    __finally { crt_unlock_006d0297(9); }
                    if (allocation) crt_fill_006d5d40(allocation, 0, requested);
                }
            } else if (mode == 2 && rounded <= crt_old_small_heap_threshold_0075fb3c) {
                crt_lock_006d0236(9);
                __try { allocation = crt_old_small_heap_allocate_006d251a(rounded >> 4); }
                __finally { crt_unlock_006d0297(9); }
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
        __try {
            owner = crt_small_heap_find_006d1301(allocation);
            if (owner) {
                const auto* size_field = reinterpret_cast<const std::uint32_t*>(
                    static_cast<const std::uint8_t*>(allocation) - sizeof(std::uint32_t));
                size = *size_field - 9;
            }
        } __finally {
            crt_unlock_006d0297(9);
        }
        if (owner) return size;
    } else if (mode == 2) {
        void* region = nullptr;
        void* page = nullptr;
        void* metadata = nullptr;
        std::uint32_t size = 0;
        crt_lock_006d0236(9);
        __try {
            metadata = crt_old_small_heap_find_006d247e(allocation, &region, &page);
            if (metadata) {
                size = static_cast<std::uint32_t>(
                    *static_cast<const std::uint8_t*>(metadata)) << 4;
            }
        } __finally {
            crt_unlock_006d0297(9);
        }
        if (metadata) return size;
    }
    return static_cast<std::uint32_t>(HeapSize(crt_heap_handle_00faeb68, 0, allocation));
}

}

// === src/core/crt_heap_resize.cpp ===
namespace nr2003::core {

__declspec(naked) void* __cdecl crt_reallocate_006cc08f(void*, std::uint32_t) {
    __asm {
        push ebp
        mov ebp, esp
        push -0x1
        push offset crt_resize_scopes_006ffde0
        push offset crt_seh_handler_006ca5d0
        mov eax, dword ptr fs:[0x0]
        push eax
        mov dword ptr fs:[0x0], esp
        sub esp, 0x28
        push ebx
        push esi
        push edi
        mov ebx, dword ptr [ebp + 0x8]
        xor edi, edi
        cmp ebx, edi
        jne short loc_6cc0c9
        push dword ptr [ebp + 0xc]
        call crt_allocate_006c683a
        pop ecx
        jmp loc_6cc3af
    loc_6cc0c9:
        mov esi, dword ptr [ebp + 0xc]
        cmp esi, edi
        jne short loc_6cc0dc
        push ebx
        call crt_free_006c6751
        pop ecx
        jmp loc_6cc3ad
    loc_6cc0dc:
        mov eax, dword ptr [crt_heap_mode_00faeb6c]
        cmp eax, 0x3
        jne loc_6cc223
    loc_6cc0ea:
        mov dword ptr [ebp - 0x24], edi
        cmp esi, -0x20
        ja loc_6cc1e7
        push 0x9
        call crt_lock_006d0236
        pop ecx
        mov dword ptr [ebp - 0x4], edi
        push ebx
        call crt_small_heap_find_006d1301
        pop ecx
        mov dword ptr [ebp - 0x28], eax
        cmp eax, edi
        je loc_6cc1b7
        cmp esi, dword ptr [crt_small_heap_threshold_00faeb64]
        ja short loc_6cc167
        push esi
        push ebx
        push eax
        call resize_small_block_006d1b0a
        add esp, 0xc
        test eax, eax
        je short loc_6cc12f
        mov dword ptr [ebp - 0x24], ebx
        jmp short loc_6cc167
    loc_6cc12f:
        push esi
        call crt_small_heap_allocate_006d1655
        pop ecx
        mov dword ptr [ebp - 0x24], eax
        cmp eax, edi
        je short loc_6cc167
        mov eax, dword ptr [ebx - 0x4]
        dec eax
        mov dword ptr [ebp - 0x20], eax
        cmp eax, esi
        jb short loc_6cc14a
        mov eax, esi
    loc_6cc14a:
        push eax
        push ebx
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push ebx
        call crt_small_heap_find_006d1301
        mov dword ptr [ebp - 0x28], eax
        push ebx
        push eax
        call crt_small_heap_free_006d132c
        add esp, 0x18
    loc_6cc167:
        cmp dword ptr [ebp - 0x24], edi
        jne short loc_6cc1b7
        cmp esi, edi
        jne short loc_6cc176
        push 0x1
        pop esi
        mov dword ptr [ebp + 0xc], esi
    loc_6cc176:
        add esi, 0xf
        and esi, -0x10
        mov dword ptr [ebp + 0xc], esi
        push esi
        push edi
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapAlloc]
        mov dword ptr [ebp - 0x24], eax
        cmp eax, edi
        je short loc_6cc1b7
        mov eax, dword ptr [ebx - 0x4]
        dec eax
        mov dword ptr [ebp - 0x20], eax
        cmp eax, esi
        jb short loc_6cc1a1
        mov eax, esi
    loc_6cc1a1:
        push eax
        push ebx
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push ebx
        push dword ptr [ebp - 0x28]
        call crt_small_heap_free_006d132c
        add esp, 0x14
    loc_6cc1b7:
        or dword ptr [ebp - 0x4], -0x1
        call loc_6cc21a
        cmp dword ptr [ebp - 0x28], edi
        jne short loc_6cc1e7
        cmp esi, edi
        jne short loc_6cc1cc
        push 0x1
        pop esi
    loc_6cc1cc:
        add esi, 0xf
        and esi, -0x10
        mov dword ptr [ebp + 0xc], esi
        push esi
        push ebx
        push edi
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapReAlloc]
        mov dword ptr [ebp - 0x24], eax
    loc_6cc1e7:
        mov eax, dword ptr [ebp - 0x24]
        cmp eax, edi
        jne loc_6cc3af
        cmp dword ptr [crt_new_handler_mode_00f9f4d4], edi
        je loc_6cc3af
        push esi
        call crt_call_new_handler_006d2a77
        pop ecx
        test eax, eax
        jne loc_6cc0ea
        jmp loc_6cc3ad
        mov esi, dword ptr [ebp + 0xc]
        mov ebx, dword ptr [ebp + 0x8]
        xor edi, edi
    loc_6cc21a:
        push 0x9
        call crt_unlock_006d0297
        pop ecx
        ret
    loc_6cc223:
        cmp eax, 0x2
        jne loc_6cc373
        cmp esi, -0x20
        ja short loc_6cc243
        cmp esi, edi
        jbe short loc_6cc23d
        add esi, 0xf
        and esi, -0x10
        jmp short loc_6cc240
    loc_6cc23d:
        push 0x10
        pop esi
    loc_6cc240:
        mov dword ptr [ebp + 0xc], esi
    loc_6cc243:
        mov dword ptr [ebp - 0x24], edi
        cmp esi, -0x20
        ja loc_6cc342
        push 0x9
        call crt_lock_006d0236
        pop ecx
        mov dword ptr [ebp - 0x4], 0x1
        lea eax, [ebp - 0x2c]
        push eax
        lea eax, [ebp - 0x38]
        push eax
        push ebx
        call crt_old_small_heap_find_006d247e
        add esp, 0xc
        mov edi, eax
        mov dword ptr [ebp - 0x30], edi
        test edi, edi
        je loc_6cc326
        cmp esi, dword ptr [crt_old_small_heap_threshold_0075fb3c]
        jae short loc_6cc2e0
        mov ebx, esi
        shr ebx, 0x4
        push ebx
        push edi
        push dword ptr [ebp - 0x2c]
        push dword ptr [ebp - 0x38]
        call resize_old_small_block_006d2846
        add esp, 0x10
        test eax, eax
        je short loc_6cc2a5
        mov eax, dword ptr [ebp + 0x8]
        mov dword ptr [ebp - 0x24], eax
        jmp short loc_6cc2dd
    loc_6cc2a5:
        push ebx
        call crt_old_small_heap_allocate_006d251a
        pop ecx
        mov dword ptr [ebp - 0x24], eax
        test eax, eax
        je short loc_6cc2dd
        movzx eax, byte ptr [edi]
        shl eax, 0x4
        mov dword ptr [ebp - 0x34], eax
        cmp eax, esi
        jb short loc_6cc2c2
        mov eax, esi
    loc_6cc2c2:
        push eax
        push dword ptr [ebp + 0x8]
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push edi
        push dword ptr [ebp - 0x2c]
        push dword ptr [ebp - 0x38]
        call crt_old_small_heap_free_006d24d5
        add esp, 0x18
    loc_6cc2dd:
        mov ebx, dword ptr [ebp + 0x8]
    loc_6cc2e0:
        cmp dword ptr [ebp - 0x24], 0x0
        jne short loc_6cc339
        push esi
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapAlloc]
        mov dword ptr [ebp - 0x24], eax
        test eax, eax
        je short loc_6cc339
        movzx eax, byte ptr [edi]
        shl eax, 0x4
        mov dword ptr [ebp - 0x34], eax
        cmp eax, esi
        jb short loc_6cc30b
        mov eax, esi
    loc_6cc30b:
        push eax
        push ebx
        push dword ptr [ebp - 0x24]
        call crt_move_006d3fa0
        push edi
        push dword ptr [ebp - 0x2c]
        push dword ptr [ebp - 0x38]
        call crt_old_small_heap_free_006d24d5
        add esp, 0x18
        jmp short loc_6cc339
    loc_6cc326:
        push esi
        push ebx
        push 0x0
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapReAlloc]
        mov dword ptr [ebp - 0x24], eax
    loc_6cc339:
        or dword ptr [ebp - 0x4], -0x1
        call loc_6cc368
    loc_6cc342:
        mov eax, dword ptr [ebp - 0x24]
        cmp eax, edi
        jne short loc_6cc3af
        cmp dword ptr [crt_new_handler_mode_00f9f4d4], edi
        je short loc_6cc3af
        push esi
        call crt_call_new_handler_006d2a77
        pop ecx
        test eax, eax
        jne loc_6cc243
        jmp short loc_6cc3ad
        mov esi, dword ptr [ebp + 0xc]
        mov ebx, dword ptr [ebp + 0x8]
    loc_6cc368:
        push 0x9
        call crt_unlock_006d0297
        pop ecx
        xor edi, edi
        ret
    loc_6cc373:
        xor eax, eax
        cmp esi, -0x20
        ja short loc_6cc396
        cmp esi, edi
        jne short loc_6cc381
        push 0x1
        pop esi
    loc_6cc381:
        add esi, 0xf
        and esi, -0x10
        push esi
        push ebx
        push edi
        push dword ptr [crt_heap_handle_00faeb68]
        call dword ptr [HeapReAlloc]
    loc_6cc396:
        cmp eax, edi
        jne short loc_6cc3af
        cmp dword ptr [crt_new_handler_mode_00f9f4d4], edi
        je short loc_6cc3af
        push esi
        call crt_call_new_handler_006d2a77
        pop ecx
        test eax, eax
        jne short loc_6cc373
    loc_6cc3ad:
        xor eax, eax
    loc_6cc3af:
        mov ecx, dword ptr [ebp - 0x10]
        mov dword ptr fs:[0x0], ecx
        pop edi
        pop esi
        pop ebx
        leave
        ret
    }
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
