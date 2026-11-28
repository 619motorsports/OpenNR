#include "ogl_named_resource.h"

namespace nr::graphics {
namespace {

struct NamedKey {
    char text[256];
    void* payload;
};
static_assert(sizeof(NamedKey) == 260);
static_assert(offsetof(NamedKey, payload) == 256);

void* method(void* object, std::uint32_t offset) {
    return ogl_frame_field<void*>(ogl_frame_field<void*>(object, 0), offset);
}

}

// rend_ogl.dll 1002EB90, 839 bytes. The three allocation requests do not define object layouts.
void* __cdecl acquire_ogl_named_resource_1002eb90(void*, std::uint8_t) {
    void* incoming;
    __asm {
        mov eax, dword ptr [ebp + 0x08]
        mov incoming, eax
    }
    char name[256];
    ogl_strncpy_10059c00(name, ogl_frame_field<const char*>(incoming, 16), 256);
    void* found;
    void* result;
    NamedKey key;
    if (ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) != 0) {
        auto* root = ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 12);
        ogl_strncpy_10059c00(key.text, name, 256);
        key.payload = ogl_frame_field<void*>(root, 0x110);
        found = *find_ogl_image_cache_100313d0(ogl_named_resource_cache_1016d990, nullptr, &result, key.text);
    } else {
        end_ogl_texture_cache_10006140(ogl_named_resource_cache_1016d990, nullptr, &found);
    }
    auto* sentinel = ogl_named_resource_cache_1016d990 + 4;
    if (found != sentinel) {
        auto* object = ogl_frame_field<void*>(found, 0x110);
        using Retain = void (__thiscall*)(void*);
        reinterpret_cast<Retain>(method(object, 0))(object);
        return object;
    }
    auto* description = ogl_frame_field<void*>(incoming, 12);
    const auto count = ogl_frame_field<std::int32_t>(incoming, 20);
    const auto kind = ogl_frame_field<std::int32_t>(description, 0);
    std::uint8_t alpha = 1;
    switch (kind) {
    case 3: case 6: case 12: case 13: case 14: case 15: case 16: case 17:
        alpha = 0;
    }
    std::uint32_t internal;
    std::uint32_t external;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &internal, &external) != 1) return nullptr;
    std::uint8_t option;
    // /GS must not replace the native late reads with entry-time parameter copies.
    __asm {
        mov al, byte ptr [ebp + 0x0c]
        mov option, al
    }
    volatile std::uint32_t height = 0;
    volatile std::uint32_t width = 0;
    bool compact = false;
    if (option == 0) {
        const auto format = *reinterpret_cast<volatile std::uint32_t*>(&external);
        const auto target = *reinterpret_cast<volatile std::uint32_t*>(&internal);
        const auto source_height = ogl_frame_field<std::int32_t>(description, 8);
        const auto source_width = ogl_frame_field<std::int32_t>(description, 4);
        if (probe_ogl_named_resource_shape_1002ef00(source_width, source_height, static_cast<GLint>(target), format,
                const_cast<std::uint32_t*>(&width), const_cast<std::uint32_t*>(&height)) == 1) {
            const auto rows = height;
            const auto area = rows * width;
            const auto original_width = ogl_frame_field<std::uint32_t>(description, 4);
            const auto original_area = original_width * ogl_frame_field<std::uint32_t>(description, 8);
            compact = (static_cast<std::int32_t>(area) >> 1) < static_cast<std::int32_t>(original_area) ||
                static_cast<std::int32_t>(area) <= 256;
        }
    }
    void* object;
    void* memory;
    if (compact) {
        if (ogl_mem_allocate_10057d0e(&memory, 0x11e) == 0 || ogl_frame_field<void*>(&memory, 0) == nullptr) return nullptr;
        object = ogl_frame_field<void*>(&memory, 0);
        construct_ogl_named_resource_10031290(object, nullptr, alpha, name);
        ogl_frame_field<std::uint8_t>(object, 0x119) = 0;
        ogl_frame_field<std::uint32_t>(object, 0x11a) = 0;
        ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066d90;
        ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066d84;
    } else {
        bool fallback = false;
        std::uint32_t offset = 0;
        for (std::int32_t index = 0; index < count; ++index, offset += 12u) {
            void* current;
            __asm {
                mov eax, dword ptr [ebp + 0x08]
                mov current, eax
            }
            auto* entry = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(current, 8)) + offset);
            const auto format = *reinterpret_cast<volatile std::uint32_t*>(&external);
            const auto target = *reinterpret_cast<volatile std::uint32_t*>(&internal);
            const auto source_height = ogl_frame_field<std::int16_t>(entry, 6);
            const auto source_width = ogl_frame_field<std::int16_t>(entry, 4);
            if (probe_ogl_named_resource_shape_1002ef00(source_width, source_height, static_cast<GLint>(target), format,
                    const_cast<std::uint32_t*>(&width), const_cast<std::uint32_t*>(&height)) != 1) {
                fallback = true;
                break;
            }
        }
        if (fallback) {
            if (ogl_mem_allocate_10057d0e(&memory, 0x11d) == 0 || ogl_frame_field<void*>(&memory, 0) == nullptr) return nullptr;
            object = ogl_frame_field<void*>(&memory, 0);
            ogl_frame_field<void*>(object, 0) = ogl_named_resource_table_10065550;
            ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066db0;
            ogl_frame_field<std::uint32_t>(object, 8) = 1;
            ogl_frame_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
            ogl_strncpy_10059c00(reinterpret_cast<char*>(object) + 12, name, 256);
            ogl_frame_field<std::uint32_t>(object, 0x10c) = 0;
            ogl_frame_field<std::uint8_t>(object, 0x110) = alpha;
            ogl_frame_field<std::uint32_t>(object, 0x119) = 0;
            ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066dd8;
            ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066dcc;
        } else {
            if (ogl_mem_allocate_10057d0e(&memory, 0x11a) == 0 || ogl_frame_field<void*>(&memory, 0) == nullptr) return nullptr;
            object = ogl_frame_field<void*>(&memory, 0);
            construct_ogl_named_resource_10031290(object, nullptr, alpha, name);
            __asm {
                mov al, byte ptr [ebp + 0x0c]
                mov option, al
            }
            ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066e04;
            ogl_frame_field<std::uint8_t>(object, 0x119) = option;
            ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066df8;
        }
    }
    ogl_frame_field<std::uint32_t>(object, 0x111) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x115) = 0;
    if (object != nullptr) {
        void* current;
        __asm {
            mov eax, dword ptr [ebp + 0x08]
            mov current, eax
        }
        using Populate = std::uint32_t (__thiscall*)(void*, void*);
        if (reinterpret_cast<Populate>(method(object, 0x1c))(object, current) == 1) {
            ogl_strncpy_10059c00(key.text, name, 256);
            key.payload = object;
            if (*insert_ogl_named_cache_10031450(ogl_named_resource_cache_1016d990, nullptr, &result, &key) != sentinel) return object;
        }
        using Release = void (__thiscall*)(void*);
        reinterpret_cast<Release>(method(object, 4))(object);
    }
    return nullptr;
}

}
