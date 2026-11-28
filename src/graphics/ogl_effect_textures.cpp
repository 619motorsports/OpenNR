#include "ogl_effect_textures.h"

namespace nr::graphics {

// rend_ogl.dll 1006EC64..1006ECC7. The repeated names have separate addresses.
alignas(4) char ogl_effect_directory_1006ec64[8] = "effects";
alignas(4) char ogl_effect_dirt_1006ec6c[8] = "dirt";
alignas(4) char ogl_effect_spark_1006ec74[8] = "spark";
alignas(4) char ogl_effect_smoke_1006ec7c[8] = "smoke";
alignas(4) char ogl_effect_glow_1006ec84[8] = "glow";
alignas(4) char ogl_effect_directory_1006ec8c[8] = "effects";
alignas(4) char ogl_effect_format_1006ec94[12] = "%02d.mip";
alignas(4) char ogl_effect_directory_1006eca0[8] = "effects";
alignas(4) char ogl_effect_skidmark_file_1006eca8[16] = "skidmark.mip";
alignas(4) char ogl_effect_skidmark_name_1006ecb8[16] = "skidmark.mip";

// rend_ogl.dll 1000C9A0, 167 bytes.
std::uint32_t __fastcall load_ogl_effect_textures_1000c9a0(void* object) {
    const auto home = fileGetHomeDir();
    if (detail::change_effect_directory(home) && detail::change_effect_directory(ogl_effect_directory_1006ec64)) {
        auto bytes = static_cast<std::uint8_t*>(object);
        if (load_ogl_effect_sequence_1000ca50(object, nullptr, ogl_effect_dirt_1006ec6c, reinterpret_cast<void**>(bytes + 0x3025), 16) &&
            load_ogl_effect_sequence_1000ca50(object, nullptr, ogl_effect_spark_1006ec74, reinterpret_cast<void**>(bytes + 0x2FE5), 1) &&
            load_ogl_effect_sequence_1000ca50(object, nullptr, ogl_effect_smoke_1006ec7c, reinterpret_cast<void**>(bytes + 0x2FE1), 1) &&
            load_ogl_effect_sequence_1000ca50(object, nullptr, ogl_effect_glow_1006ec84, reinterpret_cast<void**>(bytes + 0x2FDD), 1)) {
            ogl_frame_field<std::uint8_t>(object, 0x2FDC) = 1;
            return 1;
        }
    }
    release_ogl_effect_textures_1000cc10(object);
    return 0;
}

// rend_ogl.dll 1000CC10, 162 bytes. Capture the first field before clearing readiness.
std::uint32_t __fastcall release_ogl_effect_textures_1000cc10(void* object) {
    using Release = std::uint32_t (__thiscall*)(void*);
    auto texture = ogl_frame_field<void*>(object, 0x2FDD);
    ogl_frame_field<std::uint8_t>(object, 0x2FDC) = 0;
    if (texture) {
        auto reference = static_cast<std::uint8_t*>(texture) + 8;
        auto table = ogl_frame_field<void**>(texture, 8);
        reinterpret_cast<Release>(table[1])(reference);
        ogl_frame_field<std::uint32_t>(object, 0x2FDD) = 0;
    }
    for (std::uint32_t offset = 0x2FE1; offset <= 0x2FE5; offset += 4) {
        texture = ogl_frame_field<void*>(object, offset);
        if (texture) {
            auto table = ogl_frame_field<void**>(texture, 8);
            reinterpret_cast<Release>(table[1])(static_cast<std::uint8_t*>(texture) + 8);
            ogl_frame_field<std::uint32_t>(object, offset) = 0;
        }
    }
    for (std::uint32_t offset = 0x3061; offset != 0x3021; offset -= 4) {
        texture = ogl_frame_field<void*>(object, offset);
        if (texture) {
            auto table = ogl_frame_field<void**>(texture, 8);
            reinterpret_cast<Release>(table[1])(static_cast<std::uint8_t*>(texture) + 8);
            ogl_frame_field<std::uint32_t>(object, offset) = 0;
        }
    }
    std::uint32_t result;
    for (std::uint32_t offset = 0x3021; offset != 0x2FE5; offset -= 4) {
        texture = ogl_frame_field<void*>(object, offset);
        result = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(texture));
        if (texture) {
            auto table = ogl_frame_field<void**>(texture, 8);
            result = reinterpret_cast<Release>(table[1])(static_cast<std::uint8_t*>(texture) + 8);
            ogl_frame_field<std::uint32_t>(object, offset) = 0;
        }
    }
    return result;
}

// rend_ogl.dll 1000DF80, 351 bytes.
__declspec(noinline) std::uint32_t __fastcall load_ogl_skidmark_texture_1000df80(void* object) {
    struct Scratch {
        PapyFile* volatile file;
        void* volatile output;
        void* volatile receiver;
        void* volatile allocation;
    } scratch;
    static_assert(sizeof(Scratch) == 16);
    static_assert(offsetof(Scratch, file) == 0 && offsetof(Scratch, output) == 4);
    static_assert(offsetof(Scratch, receiver) == 8 && offsetof(Scratch, allocation) == 12);
    scratch.receiver = object;
    const auto home = fileGetHomeDir();
    if (detail::change_effect_directory(home) && detail::change_effect_directory(ogl_effect_directory_1006eca0) &&
        ogl_mem_allocate_10057d0e(const_cast<void**>(&scratch.allocation), 0x42)) {
        auto image = scratch.allocation;
        if (image) {
            auto file_output = const_cast<PapyFile**>(&scratch.file);
            __asm {
                push offset ogl_effect_skidmark_file_1006eca8
                push file_output
            }
            ogl_frame_field<std::uint32_t>(image, 4) = 1;
            ogl_frame_field<std::uint32_t>(image, 8) = 0;
            ogl_frame_field<std::uint32_t>(image, 0xC) = 0;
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
            std::uint32_t opened;
            __asm {
                call libfileOpenRead
                add esp, 8
                mov opened, eax
            }
            if (opened) {
                if (load_ogl_image_100114e0(image, nullptr, ogl_effect_skidmark_name_1006ecb8, scratch.file, 0, 0, 1)) {
                    auto renderer = ogl_renderer_interface_10079e64;
                    scratch.output = nullptr;
                    auto table = ogl_frame_field<void**>(renderer, 0);
                    using Bind = std::uint32_t (__thiscall*)(void*, void**, void*, std::uint32_t);
                    if (reinterpret_cast<Bind>(table[0x3D])(renderer, const_cast<void**>(&scratch.output), image, 1)) {
                        auto output = reinterpret_cast<std::uintptr_t>(scratch.output);
                        if (output) output -= 0x34u;
                        auto receiver = scratch.receiver;
                        auto file = scratch.file;
                        ogl_frame_field<std::uint32_t>(receiver, 0x1D000) = static_cast<std::uint32_t>(output);
                        detail::close_effect_file(file);
                        const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
                        ogl_frame_field<std::uint32_t>(image, 4) = remaining;
                        if (static_cast<std::int32_t>(remaining) <= 0) {
                            auto image_table = ogl_frame_field<void**>(image, 0);
                            using Delete = void* (__thiscall*)(void*, std::uint32_t);
                            reinterpret_cast<Delete>(image_table[0])(image, 1);
                        }
                        return 1;
                    }
                }
                detail::close_effect_file(scratch.file);
            }
            const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
            ogl_frame_field<std::uint32_t>(image, 4) = remaining;
            if (static_cast<std::int32_t>(remaining) <= 0) {
                auto image_table = ogl_frame_field<void**>(image, 0);
                using Delete = void* (__thiscall*)(void*, std::uint32_t);
                reinterpret_cast<Delete>(image_table[0])(image, 1);
            }
        }
    }
    ogl_frame_field<std::uint32_t>(scratch.receiver, 0x1D000) = 0;
    return 0;
}
}
