#include "ogl_texture_refresh.h"

namespace nr::graphics {
// rend_ogl.dll 10034B90, 400 bytes.
std::uint32_t __fastcall refresh_ogl_texture_10034b90(void* texture) {
    void* volatile allocation;
    const auto allocated = ogl_mem_allocate_10057d0e(const_cast<void**>(&allocation), 0x42);
    if (!allocated) return 0;
    auto image = allocation;
    if (!image) return 0;
    ogl_frame_field<std::uint32_t>(image, 8) = 0;
    ogl_frame_field<std::uint32_t>(image, 0xC) = 0;
    ogl_frame_field<std::uint32_t>(image, 4) = 1;
    ogl_frame_field<std::uint32_t>(image, 0x10) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x14) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x18) = 0;
    ogl_frame_field<std::uint16_t>(image, 0x24) = 1;
    ogl_frame_field<std::uint16_t>(image, 0x26) = 1;
    ogl_frame_field<std::uint32_t>(image, 0x28) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x30) = 0;
    ogl_frame_field<std::uint8_t>(image, 0x34) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x35) = 0;
    ogl_frame_field<std::uint32_t>(image, 0x3D) = 0;
    ogl_frame_field<std::uint8_t>(image, 0x41) = 0;
    ogl_frame_field<const void*>(image, 0) = ogl_image_table_10065830;
    filePushDir();
    const auto home = fileGetHomeDir();
    if (fileChDir(home)) {
        const auto directory = ogl_frame_field<const char*>(texture, 0x58);
        if (fileChDir(directory)) {
            char path[256];
            const auto source = ogl_frame_field<const char*>(texture, 0x54);
            copy_ogl_image_text(path, source);
            auto separator = find_ogl_image_last_10059e80(path, '|');
            if (separator) *reinterpret_cast<volatile char*>(separator) = 0;
            PapyFile* file;
            if (libfileOpenRead(&file, path) == 1) {
                const auto position = ogl_frame_field<std::int32_t>(texture, 0x5C);
                if (position > 0) fileSeekFromStart(file, position);
                const auto name = ogl_frame_field<const char*>(texture, 0x54);
                if (load_ogl_image_100114e0(image, nullptr, name, file, 1, 0, 1) == 1 &&
                    update_ogl_texture_100347e0(texture, nullptr, image, 0) == 1) {
                    const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
                    ogl_frame_field<std::uint32_t>(image, 4) = remaining;
                    if (static_cast<std::int32_t>(remaining) <= 0) {
                        const auto table = ogl_frame_field<std::uintptr_t>(image, 0);
                        const auto destroy = *reinterpret_cast<void* (__thiscall* volatile*)(void*, std::uint32_t)>(table);
                        destroy(image, 1);
                    }
                    fileClose(file);
                    const auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
                    if (!ogl_frame_field<std::uint8_t>(renderer, 0x4F)) process_ogl_textures_10035f80();
                    filePopDir();
                    return 1;
                }
                fileClose(file);
            }
        }
    }
    filePopDir();
    const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
    ogl_frame_field<std::uint32_t>(image, 4) = remaining;
    if (static_cast<std::int32_t>(remaining) <= 0) {
        const auto table = ogl_frame_field<std::uintptr_t>(image, 0);
        const auto destroy = *reinterpret_cast<void* (__thiscall* volatile*)(void*, std::uint32_t)>(table);
        destroy(image, 1);
    }
    return 0;
}
}
