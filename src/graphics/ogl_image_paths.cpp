#include "ogl_texture_refresh.h"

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
