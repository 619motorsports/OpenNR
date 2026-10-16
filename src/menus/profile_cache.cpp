#include "application_profile.h"
#include "../core/filter_startup.h"

namespace nr2003::menus {
using pump_detail::field;
const char* __cdecl file_home_005cfd1a();
std::int32_t __cdecl file_chdir_005cfd14(const char*);
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile**, const char*);
std::int32_t __cdecl file_close_005cfd08(PapyFile*);

// NR2003.exe 005FC5A0..005FC711.
__declspec(noinline) std::uint8_t __cdecl load_profile_cache_005fc5a0(void*) {
    struct Capture { void* cache; const char* name; void* header; void* view; }; volatile Capture saved;
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.cache, eax
    }
    saved.name = field<const char*>(saved.cache, 0);
    if (!saved.name) return 0;
    if (!file_chdir_005cfd14(file_home_005cfd1a())) return 0;
    if (!file_chdir_005cfd14(profile_directory_00755e60)) return 0;
    PapyFile** incoming;
    // The native open callback replaces the actual incoming cache word with its file handle.
    __asm {
        lea eax, [ebp+8]
        mov incoming, eax
    }
    if (file_open_read_005cfd0e(incoming, saved.name) != 1) return 0;
    void* allocation;
    saved.header = mem_allocate_005cfce4(&allocation, 0x8C) && allocation ? allocation : nullptr;
    field<void*>(saved.cache, 4) = saved.header;
    PapyFile* file;
    if (saved.header) {
        __asm {
        mov eax, dword ptr [ebp+8]
        mov file, eax
    }
        if (core::file_read_exact_005cfdb6(reinterpret_cast<core::PapyFile*>(file), saved.header, 0x8C)) {
            __asm {
        mov eax, dword ptr [ebp+8]
        mov file, eax
    }
            file_close_005cfd08(file);
            field<std::uint8_t>(saved.header, 0x7B) = 0;
            auto mode = field<std::uint32_t>(saved.header, 0x77);
            if (mode == 2) {
                if (mem_allocate_005cfce4(&allocation, 0x88) && allocation) {
                    field<void*>(saved.header, 0x7C) = initialize_nine_image_view_00614750(allocation, nullptr, profile_image_name_00755e68, 0);
                } else {
                    field<void*>(saved.header, 0x7C) = nullptr;
                }
            } else if (mode == 0) {
                if (mem_allocate_005cfce4(&allocation, 0x4F) && allocation) {
                    saved.view = allocation;
                    initialize_view_resource_base_00614fd0(saved.view, nullptr, 0, 0, 0, 0, 0, 0);
                    field<std::uint32_t>(saved.view, 0x47) = 0;
                    field<std::uint32_t>(saved.view, 0x4B) = 0;
                    field<void* const*>(saved.view, 0) = cached_view_base_table_006f8e90;
                } else {
                    saved.view = nullptr;
                }
                field<void*>(saved.header, 0x7C) = saved.view;
            } else {
                // Native failure retains the loaded header in the cache.
                return 0;
            }
            if (!field<std::uint32_t>(saved.header, 0x88)) field<std::uint32_t>(saved.header, 0x88) = 0x80;
            return 1;
        }
        mem_free_005cfccc(saved.header);
        field<void*>(saved.cache, 4) = nullptr;
    }
    __asm {
        mov eax, dword ptr [ebp+8]
        mov file, eax
    }
    file_close_005cfd08(file);
    return 0;
}

// NR2003.exe 005FC720..005FC764.
__declspec(noinline) void __cdecl unload_profile_cache_005fc720(void* cache) {
    struct Capture { void* cache; void* header; }; volatile Capture saved;
    saved.cache = cache;
    saved.header = field<void*>(saved.cache, 4);
    if (!saved.header) return;
    auto* bitmap = field<void*>(saved.header, 0x80);
    if (bitmap) release_profile_bitmap_0061aa50(bitmap);
    auto* view = field<void*>(saved.header, 0x7C);
    if (view) {
        auto* table = field<const volatile std::uintptr_t*>(view, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t)>(table[1])(view, 1);
    }
    mem_free_005cfccc(saved.header);
    field<void*>(saved.cache, 4) = nullptr;
}
}
