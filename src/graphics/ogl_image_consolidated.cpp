#include "ogl_texture_refresh.h"
#include <cstring>
#include <intrin.h>
#include "ogl_image_cache_lifecycle.h"

// === src/graphics/ogl_image_paths.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10010AB0, 267 bytes. The third caller word is unused.
char* __cdecl make_ogl_image_name_10010ab0(PapyFile* file, const char* name, const char*) {
    char path[1028];
    copy_ogl_image_text(path, fileName(file));
    const char* relative = ogl_image_slash_10070d3c;
    if (static_cast<std::int32_t>(scan_ogl_image_text(path) - 2u) > 0) {
        const auto home = fileGetHomeDir();
        std::uint32_t position = 0;
        auto byte = *reinterpret_cast<volatile std::uint8_t*>(path);
        while (byte) {
            const auto home_byte = *reinterpret_cast<const volatile std::uint8_t*>(home + position);
            if (!home_byte || *reinterpret_cast<volatile std::uint8_t*>(path + position) != home_byte) break;
            byte = *reinterpret_cast<volatile std::uint8_t*>(path + position + 1u);
            ++position;
        }
        if (*reinterpret_cast<volatile char*>(path + position) == '\\') ++position;
        relative = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(path) + position);
        if (!relative) relative = ogl_image_slash_10070d3c;
    }
    void* volatile allocation;
    const auto allocated = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocation), scan_ogl_image_text(relative) + 11u);
    if (!allocated) return nullptr;
    auto output = static_cast<char*>(allocation);
    if (output) {
        copy_ogl_image_text(output, relative);
        auto suffix = find_ogl_image_last_10059e80(name, '|');
        if (suffix) {
            const auto count = scan_ogl_image_text(suffix);
            const auto end = scan_ogl_image_text(output);
            copy_ogl_tile_row(reinterpret_cast<std::uintptr_t>(output) + end - 1u, reinterpret_cast<std::uintptr_t>(suffix), count);
        }
    }
    return output;
}

// rend_ogl.dll 10010BC0, 418 bytes.
void __fastcall set_ogl_image_paths_10010bc0(void* image, void*, PapyFile* file, const char* name) {
    auto previous = ogl_frame_field<void*>(image, 0x10);
    if (previous) ogl_mem_free_10057d08(previous);
    previous = ogl_frame_field<void*>(image, 0x14);
    if (previous) ogl_mem_free_10057d08(previous);
    ogl_frame_field<void*>(image, 0x10) = nullptr;
    ogl_frame_field<void*>(image, 0x14) = nullptr;
    char path[1028];
    char* relative = nullptr;
    copy_ogl_image_text(path, fileName(file));
    if (static_cast<std::int32_t>(scan_ogl_image_text(path) - 2u) > 0) {
        const auto home = fileGetHomeDir();
        std::uint32_t position = 0;
        auto byte = *reinterpret_cast<volatile std::uint8_t*>(path);
        while (byte) {
            const auto home_byte = *reinterpret_cast<const volatile std::uint8_t*>(home + position);
            if (!home_byte || *reinterpret_cast<volatile std::uint8_t*>(path + position) != home_byte) break;
            byte = *reinterpret_cast<volatile std::uint8_t*>(path + position + 1u);
            ++position;
        }
        if (*reinterpret_cast<volatile char*>(path + position) == '\\') ++position;
        relative = reinterpret_cast<char*>(reinterpret_cast<std::uintptr_t>(path) + position);
    }
    auto end = static_cast<std::int32_t>(scan_ogl_image_text(path) - 2u);
    if (end > 0) {
        auto name_end = static_cast<std::int32_t>(scan_ogl_image_text(name) - 2u);
        const auto suffix = find_ogl_image_last_10059e80(name, '|');
        if (suffix) name_end = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(suffix) - reinterpret_cast<std::uintptr_t>(name) - 1u);
        while (name_end >= 0) {
            const auto path_byte = *reinterpret_cast<volatile char*>(path + end);
            const auto name_byte = *reinterpret_cast<const volatile char*>(name + name_end);
            if (path_byte != name_byte) break;
            end = static_cast<std::int32_t>(static_cast<std::uint32_t>(end) - 1u);
            name_end = static_cast<std::int32_t>(static_cast<std::uint32_t>(name_end) - 1u);
            if (end < 0) break;
        }
        if (end > 0 && *reinterpret_cast<volatile char*>(path + end) == '\\') *reinterpret_cast<volatile char*>(path + end) = 0;
    }
    if (!relative) relative = ogl_image_slash_10070d3e;
    void* volatile allocation;
    auto allocated = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocation), scan_ogl_image_text(relative));
    auto captured = allocation;
    auto output = allocated != 0 ? static_cast<char*>(captured) : nullptr;
    ogl_frame_field<char*>(image, 0x14) = output;
    copy_ogl_image_text(output, relative);
    allocated = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocation), scan_ogl_image_text(name));
    captured = allocation;
    output = allocated != 0 ? static_cast<char*>(captured) : nullptr;
    ogl_frame_field<char*>(image, 0x10) = output;
    copy_ogl_image_text(output, name);
}
}

// === src/graphics/ogl_image_load.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100114E0, 213 bytes, RET20. Retain the native argument-read epochs.
__declspec(noinline) std::uint32_t __fastcall load_ogl_image_100114e0(void* image, void*, const char*, PapyFile*, std::uint8_t, std::uint8_t, std::uint8_t) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    const auto name = reinterpret_cast<const char*>(homes[0]);
    const auto file = reinterpret_cast<PapyFile*>(homes[1]);
    set_ogl_image_paths_10010bc0(image, nullptr, file, name);
    const auto old_name = ogl_frame_field<void*>(image, 8);
    if (old_name) ogl_mem_free_10057d08(old_name);
    const auto directory = ogl_frame_field<const char*>(image, 0x14);
    const auto filename = ogl_frame_field<const char*>(image, 0x10);
    const auto cached_name = make_ogl_image_name_10010ab0(file, filename, directory);
    ogl_frame_field<const char*>(image, 8) = cached_name;
    if (!cached_name) return 0;
    const auto position = fileGetCurrentPosition(file);
    if (static_cast<std::int32_t>(position) > 0) ogl_frame_field<std::uint32_t>(image, 0xC) = position;
    const auto renderer = ogl_frame_field<void*>(&renderer_10079e88, 0);
    const auto force_file = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
    if (renderer && !force_file) {
        const auto text = ogl_frame_field<void*>(image, 8);
        const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
        const auto acquire = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, void*, void*, std::uint32_t)>(table + 0xF8);
        if (acquire(renderer, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(image) + 0x18u), text, 1) == 1) {
            const auto advance = *reinterpret_cast<const volatile std::uint8_t*>(homes + 3);
            if (!advance) return 1;
            const auto skip = *reinterpret_cast<const volatile std::uint8_t*>(homes + 4);
            if (!skip) return 1;
            if (!file) return 0;
            return skip_surface_stream(file) ? 1u : 0u;
        }
    }
    if (file && read_ogl_image_stream_100115c0(image, nullptr, file, force_file == 0) == 1) return 1;
    release_surface_set(static_cast<SurfaceSet*>(image));
    return 0;
}

// rend_ogl.dll 100115C0, 496 bytes, RET8.
__declspec(noinline) std::uint32_t __fastcall read_ogl_image_stream_100115c0(void* image, void*, PapyFile* file, std::uint8_t adjust) {
    std::uint32_t header[8]{};
    if (_fileReadExact(file, header, 2) != 1) return 0;
    const auto version = static_cast<std::uint16_t>(ogl_frame_field<std::uint32_t>(header, 0));
    if (version != 2 && version != 3 && version != 4) return 0;
    if (_fileReadExact(file, reinterpret_cast<std::uint8_t*>(header) + 2, 30) != 1) return 0;
    if (adjust != 0) {
        double priority = ogl_image_zero_10065820;
        if (auto* renderer = ogl_frame_field<void*>(&renderer_10079e88, 0)) {
            using GetPriority = float (__thiscall*)(void*);
            auto* vtable = ogl_frame_field<void*>(renderer, 0);
            priority = ogl_frame_field<GetPriority>(vtable, 0xF0)(renderer);
        }
        priority -= ogl_frame_field<float>(header, 0x18);
        ogl_frame_field<std::uint32_t>(image, 0x3D) = 0;
        if (priority > ogl_image_zero_10065820) {
            auto height_shift = ogl_frame_field<std::int32_t>(header, 8);
            auto width_shift = ogl_frame_field<std::int32_t>(header, 4);
            auto mip_count = ogl_frame_field<std::int32_t>(header, 0x10);
            while (mip_count > 1 && width_shift > 2 && height_shift > 2) {
                priority -= ogl_upload_one_100653d0;
                --mip_count;
                --width_shift;
                --height_shift;
                ogl_frame_field<std::uint32_t>(image, 0x3D) = ogl_frame_field<std::uint32_t>(image, 0x3D) + 1u;
                if (!(priority > ogl_image_zero_10065820)) break;
            }
            ogl_frame_field<std::int32_t>(header, 8) = height_shift;
            ogl_frame_field<std::int32_t>(header, 4) = width_shift;
            ogl_frame_field<std::int32_t>(header, 0x10) = mip_count;
        }
    }
    const auto count = ogl_frame_field<std::uint32_t>(header, 0x10);
    const auto bytes = count * 4u;
    void* surfaces = nullptr;
    if (!ogl_mem_allocate_10057d0e(&surfaces, bytes) || !surfaces) return 0;
    std::uint32_t current = 0;
    auto actual_count = ogl_frame_field<std::int32_t>(header, 0x10);
    while (static_cast<std::int32_t>(current) < actual_count) {
        ogl_frame_field<std::uint32_t>(surfaces, current * 4u) = 0;
        actual_count = ogl_frame_field<std::int32_t>(header, 0x10);
        ++current;
    }
    ogl_frame_field<void*>(image, 0x30) = surfaces;
    const auto width_shift = ogl_frame_field<std::uint32_t>(header, 4);
    const auto height_shift = ogl_frame_field<std::uint32_t>(header, 8);
    ogl_frame_field<std::int32_t>(image, 0x28) = actual_count;
    ogl_frame_field<std::uint32_t>(image, 0x1C) = 1u << (width_shift & 31);
    ogl_frame_field<std::uint32_t>(image, 0x20) = 1u << (height_shift & 31);
    const auto flags = ogl_frame_field<std::uint8_t>(header, 3);
    ogl_frame_field<std::uint16_t>(image, 0x26) = (flags >> 1) & 1;
    const auto bias = ogl_frame_field<std::uint32_t>(header, 0x18);
    ogl_frame_field<std::uint32_t>(image, 0x35) = bias;
    const auto modes = ogl_frame_field<std::uint32_t>(header, 0x1C);
    ogl_frame_field<std::uint16_t>(image, 0x24) = flags & 1;
    const auto extra = ogl_frame_field<std::uint32_t>(header, 0x14);
    ogl_frame_field<std::uint32_t>(image, 0x2C) = extra;
    ogl_frame_field<std::uint8_t>(image, 0x41) = static_cast<std::uint8_t>(modes >> 8);
    ogl_frame_field<std::uint8_t>(image, 0x34) = static_cast<std::uint8_t>(modes) != 0;
    auto level = static_cast<std::int32_t>(static_cast<std::uint32_t>(actual_count) - 1u);
    while (level >= 0) {
        const auto images = ogl_frame_field<std::uintptr_t>(image, 0x30);
        if (read_surface(reinterpret_cast<PixelSurface**>(images + static_cast<std::uint32_t>(level) * 4u), file) != 1) return 0;
        level = static_cast<std::int32_t>(static_cast<std::uint32_t>(level) - 1u);
    }
    auto skipped = ogl_frame_field<std::int32_t>(image, 0x3D);
    std::uint32_t index = 0;
    while (static_cast<std::int32_t>(index) < skipped) {
        if (skip_surface(file) != 1) return 0;
        skipped = ogl_frame_field<std::int32_t>(image, 0x3D);
        ++index;
    }
    return 1;
}
}

// === src/graphics/ogl_image_cache.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100313D0, 118 bytes.
void** __fastcall find_ogl_image_cache_100313d0(void* cache, void*, void** output, const char* key) {
    void* candidate = nullptr;
    auto node = ogl_frame_field<void*>(cache, 0xC);
    if (node) {
        do {
            const auto text = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(node) + 0x10u);
            if (text == key || compare_ogl_image_bytes_10059db0(text, key, 0x100) < 0) node = ogl_frame_field<void*>(node, 0xC);
            else {
                candidate = node;
                node = ogl_frame_field<void*>(node, 8);
            }
        } while (node);
        if (candidate) {
            const auto text = reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(candidate) + 0x10u);
            if (key != text && compare_ogl_image_bytes_10059db0(key, text, 0x100) >= 0) {
                *reinterpret_cast<void* volatile*>(output) = candidate;
                return output;
            }
        }
    }
    *reinterpret_cast<void* volatile*>(output) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
    return output;
}

// rend_ogl.dll 10011C00, 179 bytes.
void** __fastcall erase_ogl_image_cache_10011c00(void* cache, void*, void** output, void* node) {
    if (ogl_frame_field<std::uint32_t>(cache, 0)) {
        void* next;
        const auto right = ogl_frame_field<void*>(node, 0xC);
        if (right) next = leftmost_ogl_node_10011cc0(right);
        else {
            next = ogl_frame_field<void*>(node, 4);
            if (node == ogl_frame_field<void*>(next, 0xC)) {
                void* previous;
                do {
                    previous = next;
                    next = ogl_frame_field<void*>(next, 4);
                } while (previous == ogl_frame_field<void*>(next, 0xC));
            }
        }
        const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
        ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
        remove_ogl_node_10057dce(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u), nullptr, node);
        auto guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
        ogl_frame_field<std::uint32_t>(node, 8) = 0;
        ogl_frame_field<std::uint32_t>(node, 0xC) = 0;
        ogl_frame_field<std::uint32_t>(node, 4) = 0;
        if (!(guard & 1)) {
            ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
            guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
            if (!(guard & 1)) {
                ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
                register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
            }
        }
        ogl_mem_free_10057d08(node);
        *reinterpret_cast<void* volatile*>(output) = next;
        return output;
    }
    *reinterpret_cast<void* volatile*>(output) = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
    return output;
}
}

// === src/graphics/ogl_image_lifetime.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10065830: one image slot.
void* const ogl_image_table_10065830[1] = {reinterpret_cast<void*>(&delete_ogl_image_1000cd10)};

// rend_ogl.dll 1000CD10, 34 bytes.
void* __fastcall delete_ogl_image_1000cd10(void* image, void*, std::uint8_t flags) {
    destroy_ogl_image_10010510(image);
    if ((flags & 1) && image) ogl_mem_free_10057d08(image);
    return image;
}

// rend_ogl.dll 10010510, 256 bytes.
void __fastcall destroy_ogl_image_10010510(void* image) {
    char name[256];
    const auto text = ogl_frame_field<const char*>(image, 8);
    ogl_frame_field<const void*>(image, 0) = ogl_image_table_10065830;
    if (text) {
        ogl_strncpy_10059c00(name, text, 256);
        void* node;
        if (ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0)) {
            const auto root = ogl_frame_field<void*>(ogl_image_cache_10079e40, 0xC);
            std::uint32_t key[65];
            ogl_strncpy_10059c00(reinterpret_cast<char*>(key), name, 256);
            const auto metadata = ogl_frame_field<std::uint32_t>(root, 0x110);
            ogl_frame_field<std::uint32_t>(key, 0x100) = metadata;
            void* result;
            auto output = find_ogl_image_cache_100313d0(ogl_image_cache_10079e40, nullptr, &result, reinterpret_cast<const char*>(key));
            node = *reinterpret_cast<void* volatile*>(output);
        } else end_ogl_texture_cache_10006140(ogl_image_cache_10079e40, nullptr, &node);
        if (node != ogl_image_cache_10079e40 + 4) {
            void* next;
            erase_ogl_image_cache_10011c00(ogl_image_cache_10079e40, nullptr, &next, node);
        }
        const auto current_text = ogl_frame_field<void*>(image, 8);
        if (current_text) ogl_mem_free_10057d08(current_text);
    }
    auto allocation = ogl_frame_field<void*>(image, 0x10);
    if (allocation) ogl_mem_free_10057d08(allocation);
    allocation = ogl_frame_field<void*>(image, 0x14);
    if (allocation) ogl_mem_free_10057d08(allocation);
    const auto resource = ogl_frame_field<void*>(image, 0x18);
    if (resource) {
        const auto table = ogl_frame_field<std::uintptr_t>(resource, 0);
        const auto release = *reinterpret_cast<bool (__thiscall* volatile*)(void*)>(table + 4u);
        release(resource);
    }
    ogl_frame_field<void*>(image, 0x18) = nullptr;
    release_surface_set(static_cast<SurfaceSet*>(image));
}
}

// === src/graphics/ogl_image_strings.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10059DB0, 56 bytes.
int __cdecl compare_ogl_image_bytes_10059db0(const char* first, const char* second, std::uint32_t limit) {
    for (std::uint32_t i = 0; i < limit; ++i) {
        const auto a = static_cast<std::uint8_t>(first[i]);
        const auto b = static_cast<std::uint8_t>(second[i]);
        if (a != b) return a < b ? -1 : 1;
        if (a == 0) return 0;
    }
    return 0;
}

// rend_ogl.dll 10059E80, 39 bytes.
char* __cdecl find_ogl_image_last_10059e80(const char* text, int target) {
    const auto ch = static_cast<char>(target);
    const char* last = nullptr;
    for (const char* p = text; ; ++p) {
        if (*p == ch) last = p;
        if (*p == '\0') return const_cast<char*>(last);
    }
}
}

// === src/graphics/ogl_image_cache_startup.cpp ===
namespace nr::graphics {
alignas(4) std::uint8_t ogl_image_cache_10079e40[0x15]{};

// rend_ogl.dll 10010430, 10 bytes. Initialize the cache before registering cleanup.
std::int32_t __cdecl initialize_ogl_image_cache_10010430() {
    reset_ogl_image_cache_10010440();
    return register_ogl_image_cache_exit_10010470();
}

// rend_ogl.dll 10010440, 33 bytes.
void __cdecl reset_ogl_image_cache_10010440() {
    ogl_frame_field<void*>(ogl_image_cache_10079e40, 8) = ogl_image_cache_10079e40 + 4;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0x10) = 0;
}

// rend_ogl.dll 10010470, 12 bytes.
std::int32_t __cdecl register_ogl_image_cache_exit_10010470() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_image_cache_10010480);
}
}

// === src/graphics/ogl_image_cache_teardown.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10010480, 140 bytes.
void __cdecl destroy_ogl_image_cache_10010480() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_image_cache_10079e40, 0x14);
    if (guard & 1) return;
    const auto root = ogl_frame_field<void*>(ogl_image_cache_10079e40, 0xC);
    ogl_frame_field<std::uint8_t>(ogl_image_cache_10079e40, 0x14) = guard | 1;
    if (root) {
        const auto left = ogl_frame_field<void*>(root, 8);
        if (left) clear_ogl_image_subtree_10011ce0(ogl_image_cache_10079e40, nullptr, left);
        const auto right = ogl_frame_field<void*>(root, 0xC);
        ogl_frame_field<std::uint32_t>(root, 8) = 0;
        if (right) clear_ogl_image_subtree_10011ce0(ogl_image_cache_10079e40, nullptr, right);
        ogl_frame_field<std::uint32_t>(root, 0xC) = 0;
        get_ogl_image_allocator_10011d70();
        const auto allocator_guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
        if (!(allocator_guard & 1)) {
            ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = allocator_guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
        ogl_mem_free_10057d08(root);
    }
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(ogl_image_cache_10079e40, 0) = 0;
}

// rend_ogl.dll 10011CE0, 139 bytes.
void __fastcall clear_ogl_image_subtree_10011ce0(void* cache, void*, void* node) {
    if (!node) return;
    const auto left = ogl_frame_field<void*>(node, 8);
    if (left) clear_ogl_image_subtree_10011ce0(cache, nullptr, left);
    const auto right = ogl_frame_field<void*>(node, 0xC);
    ogl_frame_field<std::uint32_t>(node, 8) = 0;
    if (right) clear_ogl_image_subtree_10011ce0(cache, nullptr, right);
    auto guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
    ogl_frame_field<std::uint32_t>(node, 0xC) = 0;
    if (!(guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
        if (!(guard & 1)) {
            ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(node);
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
}
}

// === src/graphics/ogl_image_cache_allocator.cpp ===
namespace nr::graphics {
alignas(4) std::uint8_t ogl_image_allocator_1018efe0[0x116]{};

// rend_ogl.dll 10011D70, 41 bytes.
void* __cdecl get_ogl_image_allocator_10011d70() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset);
    if (!(guard & 1)) {
        ogl_frame_field<std::uint8_t>(ogl_image_allocator_1018efe0, ogl_image_allocator_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_image_allocator_1018efe0;
}
}

// === src/graphics/ogl_image_acquire.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10010D70, 166 bytes.
std::uint32_t __fastcall acquire_ogl_image_10010d70(void* image, void*, PapyFile* file, const char* name, std::uint32_t flags) {
    if (!ogl_frame_field<void*>(&renderer_10079e88, 0)) return 0;
    set_ogl_image_paths_10010bc0(image, nullptr, file, name);
    const auto directory = ogl_frame_field<const char*>(image, 0x14);
    const auto filename = ogl_frame_field<const char*>(image, 0x10);
    const auto key = make_ogl_image_name_10010ab0(file, filename, directory);
    ogl_frame_field<const char*>(image, 8) = key;
    if (key) {
        const auto renderer = ogl_frame_field<void*>(&renderer_10079e88, 0);
        const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
        const auto acquire = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, void*, const char*, std::uint32_t)>(table + 0xF8);
        if (acquire(renderer, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(image) + 0x18u), key, flags) == 1) return 1;
        const auto previous = ogl_frame_field<void*>(image, 8);
        if (previous) ogl_mem_free_10057d08(previous);
        ogl_frame_field<void*>(image, 8) = nullptr;
    }
    auto previous = ogl_frame_field<void*>(image, 0x10);
    if (previous) ogl_mem_free_10057d08(previous);
    previous = ogl_frame_field<void*>(image, 0x14);
    if (previous) ogl_mem_free_10057d08(previous);
    ogl_frame_field<void*>(image, 0x10) = nullptr;
    ogl_frame_field<void*>(image, 0x14) = nullptr;
    return 0;
}
}

// === src/graphics/ogl_image_surface_upload.cpp ===
namespace nr::graphics {
// rend_ogl.dll 100113E0, 250 bytes. The caller keeps ownership of the supplied surfaces.
std::uint32_t __fastcall upload_ogl_image_surfaces_100113e0(void* image, void*, const char* name, std::int32_t count, PixelSurface** supplied, std::uint32_t alpha, std::uint8_t mode) {
    const auto original_name = name;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(const_cast<char**>(&name)), scan_ogl_image_text(name));
    auto text = allocated ? const_cast<char*>(name) : nullptr;
    ogl_frame_field<char*>(image, 8) = text;
    if (!text) return 0;
    copy_ogl_image_text(text, original_name);
    const auto captured_count = count;
    auto input = supplied;
    ogl_frame_field<std::int32_t>(image, 0x28) = captured_count;
    ogl_frame_field<std::uint32_t>(image, 0x35) = 0;
    const auto first = *reinterpret_cast<PixelSurface* volatile*>(input);
    const auto width = ogl_frame_field<std::uint32_t>(first, 4);
    const auto height = ogl_frame_field<std::uint32_t>(first, 8);
    ogl_frame_field<std::uint32_t>(image, 0x1C) = width;
    ogl_frame_field<std::uint32_t>(image, 0x20) = height;
    const auto opaque = static_cast<std::uint16_t>(static_cast<std::uint8_t>(alpha) == 0);
    ogl_frame_field<std::uint16_t>(image, 0x24) = opaque;
    ogl_frame_field<std::uint16_t>(image, 0x26) = opaque;
    ogl_frame_field<std::uint8_t>(image, 0x34) = mode;
    const auto success = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&alpha), static_cast<std::uint32_t>(captured_count) * 4u);
    const auto allocation = reinterpret_cast<PixelSurface**>(alpha);
    auto output = success ? allocation : nullptr;
    ogl_frame_field<PixelSurface**>(image, 0x30) = output;
    if (!output) return 0;
    if (captured_count > 0) {
        std::memcpy(output, input, static_cast<std::size_t>(captured_count) * sizeof(PixelSurface*));
    }
    const auto renderer = ogl_frame_field<void*>(&renderer_10079e88, 0);
    const auto table = ogl_frame_field<std::uintptr_t>(renderer, 0);
    const auto upload = *reinterpret_cast<std::uint32_t (__thiscall* volatile*)(void*, void*, void*, std::uint32_t)>(table + 0xF4);
    const auto result = upload(renderer, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(image) + 0x18u), image, 1);
    if (captured_count > 0) {
        output = ogl_frame_field<PixelSurface**>(image, 0x30);
        std::memset(output, 0, static_cast<std::size_t>(captured_count) * sizeof(PixelSurface*));
    }
    ogl_frame_field<std::uint32_t>(image, 0x28) = 0;
    release_surface_set(static_cast<SurfaceSet*>(image));
    return result == 1 ? 1u : 0u;
}
}
