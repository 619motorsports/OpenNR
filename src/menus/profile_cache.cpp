#include "application_profile.h"
#include "../core/filter_startup.h"

namespace nr2003::menus {
using pump_detail::field;
const char* __cdecl file_home_005cfd1a();
std::int32_t __cdecl file_chdir_005cfd14(const char*);
std::int32_t __cdecl file_open_read_005cfd0e(PapyFile**, const char*);
std::int32_t __cdecl file_close_005cfd08(PapyFile*);

// NR2003.exe 005FC5A0..005FC711.
__declspec(noinline) std::uint8_t __cdecl load_profile_cache_005fc5a0(void* cache) {
    const auto* name = field<const char*>(cache, 0);
    if (!name) return 0;
    if (!file_chdir_005cfd14(file_home_005cfd1a())) return 0;
    if (!file_chdir_005cfd14(profile_directory_00755e60)) return 0;
    PapyFile* file = nullptr;
    if (file_open_read_005cfd0e(&file, name) != 1) return 0;
    void* allocation = nullptr;
    void* header = mem_allocate_005cfce4(&allocation, 0x8C) && allocation ? allocation : nullptr;
    field<void*>(cache, 4) = header;
    if (header) {
        if (core::file_read_exact_005cfdb6(reinterpret_cast<core::PapyFile*>(file), header, 0x8C)) {
            file_close_005cfd08(file);
            field<std::uint8_t>(header, 0x7B) = 0;
            const auto mode = field<std::uint32_t>(header, 0x77);
            if (mode == 2) {
                if (mem_allocate_005cfce4(&allocation, 0x88) && allocation) {
                    field<void*>(header, 0x7C) = initialize_nine_image_view_00614750(allocation, nullptr, profile_image_name_00755e68, 0);
                } else {
                    field<void*>(header, 0x7C) = nullptr;
                }
            } else if (mode == 0) {
                void* view = nullptr;
                if (mem_allocate_005cfce4(&allocation, 0x4F) && allocation) {
                    view = allocation;
                    initialize_view_resource_base_00614fd0(view, nullptr, 0, 0, 0, 0, 0, 0);
                    field<std::uint32_t>(view, 0x47) = 0;
                    field<std::uint32_t>(view, 0x4B) = 0;
                    field<void* const*>(view, 0) = cached_view_base_table_006f8e90;
                }
                field<void*>(header, 0x7C) = view;
            } else {
                // Native failure retains the loaded header in the cache.
                return 0;
            }
            if (!field<std::uint32_t>(header, 0x88)) field<std::uint32_t>(header, 0x88) = 0x80;
            return 1;
        }
        mem_free_005cfccc(header);
        field<void*>(cache, 4) = nullptr;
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
