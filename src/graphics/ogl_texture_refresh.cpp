#include "ogl_texture_refresh.h"
#include "ogl_texture_residency.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_startup_fallback.h"
#include <intrin.h>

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

#pragma optimize("", off)
namespace nr::graphics {

// rend_ogl.dll 10042CD0..10042CFD, 46 bytes, RET4.
__declspec(noinline) void* __fastcall begin_ogl_texture_cache_10042cd0(
    void* cache, void*, void*) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* node = ogl_frame_field<void*>(cache, 0xC);
    if (node) {
        auto* left = ogl_frame_field<void*>(node, 8);
        while (left) {
            node = left;
            left = ogl_frame_field<void*>(node, 8);
        }
    } else {
        node = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
    }
    auto* output = homes[0];
    *reinterpret_cast<void* volatile*>(output) = node;
    return output;
}

// rend_ogl.dll 10034D20..10034D89, 106 bytes. The GL callback can change the index.
__declspec(noinline) void __fastcall discard_ogl_texture_storage_10034d20(void* texture) {
    const auto total = ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0);
    const auto bytes = ogl_frame_field<std::uint32_t>(texture, 0x80);
    auto index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
    ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) = total - bytes;
    if (index != 0xFFFFFFFFu) {
        GLuint name = *reinterpret_cast<volatile GLuint*>(
            reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
        glDeleteTextures(1, &name);
        index = ogl_frame_field<std::uint32_t>(texture, 0x8C);
        *reinterpret_cast<volatile GLuint*>(
            reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u) = 0;
    }
    ogl_frame_field<std::uint32_t>(texture, 0x8C) = 0xFFFFFFFFu;
    ogl_frame_field<std::uint32_t>(texture, 0x78) = 0;
    ogl_frame_field<std::uint32_t>(texture, 0x80) = 0;
}

// rend_ogl.dll 10036800..100368DE, 223 bytes.
__declspec(noinline) void __fastcall clear_ogl_resource_texture_marks_10036800(void* resource) {
    using Mark = void (__thiscall*)(void*);
    auto* wrapper = ogl_frame_field<void*>(resource, 0x28);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x34);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x2C);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x34);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x34);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x34);
        mark(receiver);
    }
    auto* node = ogl_frame_field<void*>(resource, 0x2BF6A);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 0x2BF66u);
    while (node != end) {
        auto* receiver = ogl_frame_field<void*>(node, 8);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x44);
        mark(receiver);
        node = ogl_frame_field<void*>(node, 4);
    }
    auto* root = ogl_cup_texture_cache_1016fa08.end.left;
    if (root) node = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(&ogl_cup_texture_cache_1016fa08, nullptr, &node);
    end = &ogl_cup_texture_cache_1016fa08.end;
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if (ogl_frame_field<std::uint8_t>(texture, 0x87) == 0)
            ogl_frame_field<std::uint8_t>(texture, 0x86) = 0;
        node = next_ogl_named_node_1002ddc0(node);
    }
}

// rend_ogl.dll 100368E0..100369C7, 232 bytes. Read the signed gate after callbacks.
__declspec(noinline) void __fastcall restore_ogl_resource_texture_marks_100368e0(void* resource) {
    using Mark = void (__thiscall*)(void*);
    auto* wrapper = ogl_frame_field<void*>(resource, 0x28);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x38);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x2C);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x38);
        mark(receiver);
    }
    wrapper = ogl_frame_field<void*>(resource, 0x34);
    if (wrapper) {
        auto* receiver = ogl_frame_field<void*>(wrapper, 0x474);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x38);
        mark(receiver);
    }
    auto* node = ogl_frame_field<void*>(resource, 0x2BF6A);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(resource) + 0x2BF66u);
    while (node != end) {
        auto* receiver = ogl_frame_field<void*>(node, 8);
        const auto table = ogl_frame_field<std::uintptr_t>(receiver, 0);
        const auto mark = *reinterpret_cast<Mark volatile*>(table + 0x48);
        mark(receiver);
        node = ogl_frame_field<void*>(node, 4);
    }
    if (ogl_frame_field<std::int32_t>(ogl_configuration_10079ed0, 0x38) <= 0) return;
    auto* root = ogl_cup_texture_cache_1016fa08.end.left;
    if (root) node = leftmost_ogl_node_10011cc0(root);
    else end_ogl_texture_cache_10006140(&ogl_cup_texture_cache_1016fa08, nullptr, &node);
    end = &ogl_cup_texture_cache_1016fa08.end;
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if (ogl_frame_field<std::uint8_t>(texture, 0x87) == 0)
            ogl_frame_field<std::uint8_t>(texture, 0x86) = 1;
        node = next_ogl_named_node_1002ddc0(node);
    }
}

// rend_ogl.dll 10036690..100367FA, 363 bytes; table100659F8 slotFC, RET8.
__declspec(noinline) std::uint32_t __fastcall reconcile_ogl_resource_textures_10036690(
    void* renderer, void*, void*, std::uint32_t) {
    auto* homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    auto* resource = homes[0];
    if (!resource) {
        if (ogl_frame_field<std::uint8_t>(renderer, 0x51) == 0)
            ogl_frame_field<std::uint8_t>(renderer, 0x51) = 1;
        return 1;
    }
    const auto force = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    if (force == 0 && ogl_frame_field<std::uint8_t>(renderer, 0x51) == 0) return 1;
    auto* first_home = const_cast<void**>(homes);
    auto* second_home = const_cast<void**>(homes + 1);
    auto* output = begin_ogl_texture_cache_10042cd0(&ogl_texture_cache_1016f9f4, nullptr, first_home);
    auto* node = *reinterpret_cast<void* volatile*>(output);
    output = end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    while (node != *reinterpret_cast<void* volatile*>(output)) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        ogl_frame_field<std::uint8_t>(texture, 0x86) = 1;
        node = next_ogl_named_node_1002ddc0(node);
        output = end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    }
    clear_ogl_resource_texture_marks_10036800(resource);
    restore_ogl_resource_texture_marks_100368e0(resource);
    output = begin_ogl_texture_cache_10042cd0(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    node = *reinterpret_cast<void* volatile*>(output);
    auto* end = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&ogl_texture_cache_1016f9f4) + 4u);
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if (ogl_frame_field<std::uint8_t>(texture, 0x87) == 0 &&
            ogl_frame_field<std::uint8_t>(texture, 0x86) == 0 &&
            ogl_frame_field<std::int32_t>(texture, 0x78) > 0)
            discard_ogl_texture_storage_10034d20(texture);
        node = next_ogl_named_node_1002ddc0(node);
    }
    output = begin_ogl_texture_cache_10042cd0(&ogl_texture_cache_1016f9f4, nullptr, second_home);
    node = *reinterpret_cast<void* volatile*>(output);
    std::uint32_t result = 1;
    while (node != end) {
        auto* texture = ogl_frame_field<void*>(node, 0x18);
        if ((ogl_frame_field<std::uint8_t>(texture, 0x87) != 0 ||
             ogl_frame_field<std::uint8_t>(texture, 0x86) != 0) &&
            ogl_frame_field<std::int32_t>(texture, 0x78) <= 0 &&
            refresh_ogl_texture_10034b90(texture) == 0)
            result = 0;
        node = next_ogl_named_node_1002ddc0(node);
    }
    ogl_frame_field<std::uint8_t>(renderer, 0x51) = 0;
    return result;
}

}
#pragma optimize("", on)
