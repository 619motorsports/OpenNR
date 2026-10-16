#include "ogl_effect_textures.h"

namespace nr::graphics {
// rend_ogl.dll 1000CA50, 443 bytes. The incoming base word becomes the success flag.
__declspec(noinline) std::uint32_t __fastcall load_ogl_effect_sequence_1000ca50(
    void*, void*, const char* volatile base, void**, volatile std::int32_t count) {
    struct Scratch {
        void* volatile output;
        PapyFile* volatile file;
        void* volatile allocation;
        volatile std::uint32_t length;
        volatile std::uint32_t next;
        char filename[32];
    } scratch;
    static_assert(sizeof(Scratch) == 52 && offsetof(Scratch, output) == 0);
    static_assert(offsetof(Scratch, file) == 4 && offsetof(Scratch, allocation) == 8);
    static_assert(offsetof(Scratch, length) == 12 && offsetof(Scratch, next) == 16);
    static_assert(offsetof(Scratch, filename) == 20);
    void** volatile* output_word;
    // /GS shadows pointer parameters; this word must remain the actual incoming packet.
    __asm {
        lea eax, [ebp + 0xC]
        mov output_word, eax
    }
    copy_ogl_image_text(scratch.filename, base);
    scratch.length = scan_ogl_image_text(scratch.filename) - 1u;
    const auto home = fileGetHomeDir();
    if (!detail::change_effect_directory(home) || !detail::change_effect_directory(ogl_effect_directory_1006ec8c)) return 0;
    volatile std::uint32_t index = 0;
    if (count <= 0) return 1;
    do {
        auto& succeeded = *reinterpret_cast<volatile std::uint8_t*>(&base);
        succeeded = 0;
        if (!ogl_mem_allocate_10057d0e(const_cast<void**>(&scratch.allocation), 0x42)) break;
        auto image = scratch.allocation;
        if (!image) break;
        const auto length = scratch.length;
        ogl_frame_field<std::uint32_t>(image, 8) = 0;
        ogl_frame_field<std::uint32_t>(image, 4) = 1;
        ogl_frame_field<std::uint16_t>(image, 0x24) = 1;
        ogl_frame_field<std::uint16_t>(image, 0x26) = 1;
        const auto next = index + 1u;
        auto destination = scratch.filename + length;
        auto filename = scratch.filename;
        auto file_output = const_cast<PapyFile**>(&scratch.file);
        // Keep the actual formatter words live during the remaining image stores.
        __asm {
            push next
            push offset ogl_effect_format_1006ec94
            push destination
        }
        ogl_frame_field<std::uint32_t>(image, 0xC) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x10) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x14) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x18) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x28) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x30) = 0;
        ogl_frame_field<std::uint8_t>(image, 0x34) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x35) = 0;
        ogl_frame_field<std::uint32_t>(image, 0x3D) = 0;
        ogl_frame_field<std::uint8_t>(image, 0x41) = 0;
        ogl_frame_field<const void*>(image, 0) = ogl_image_table_10065830;
        scratch.next = next;
        std::uint32_t opened;
        // The three formatter words remain pending below the two file-open words.
        __asm {
            call format_ogl_effect_name_10059e2e
            push filename
            push file_output
            call libfileOpenRead
            add esp, 0x14
            mov opened, eax
        }
        if (opened) {
            if (load_ogl_image_100114e0(image, nullptr, scratch.filename, scratch.file, 0, 0, 1)) {
                auto renderer = ogl_renderer_interface_10079e64;
                scratch.output = nullptr;
                auto table = ogl_frame_field<void**>(renderer, 0);
                using Bind = std::uint32_t (__thiscall*)(void*, void**, void*, std::uint32_t);
                if (reinterpret_cast<Bind>(table[0x3D])(renderer, const_cast<void**>(&scratch.output), image, 1)) {
                    auto value = reinterpret_cast<std::uintptr_t>(scratch.output);
                    if (value) value -= 0x34u;
                    auto array = *output_word;
                    succeeded = 1;
                    ogl_frame_field<std::uint32_t>(array, index * 4u) = static_cast<std::uint32_t>(value);
                }
            }
            detail::close_effect_file(scratch.file);
        }
        const auto remaining = ogl_frame_field<std::uint32_t>(image, 4) - 1u;
        ogl_frame_field<std::uint32_t>(image, 4) = remaining;
        if (static_cast<std::int32_t>(remaining) <= 0) {
            auto table = ogl_frame_field<void**>(image, 0);
            using Delete = void* (__thiscall*)(void*, std::uint32_t);
            reinterpret_cast<Delete>(table[0])(image, 1);
        }
        if (!succeeded) break;
        index = scratch.next;
        if (static_cast<std::int32_t>(index) >= count) return 1;
    } while (true);
    // Native cleanup starts two entries back, not at the preceding entry.
    index = index - 2u;
    while (static_cast<std::int32_t>(index) >= 0) {
        auto array = *output_word;
        auto texture = ogl_frame_field<void*>(array, index * 4u);
        if (texture) {
            auto table = ogl_frame_field<void**>(texture, 8);
            using Release = std::uint32_t (__thiscall*)(void*);
            reinterpret_cast<Release>(table[1])(static_cast<std::uint8_t*>(texture) + 8);
            ogl_frame_field<std::uint32_t>(array, index * 4u) = 0;
        }
        index = index - 1u;
    }
    return 0;
}
}
