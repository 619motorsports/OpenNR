#include "../platform/msvc_alias.h"
#include "ogl_named_cache.h"
#include "ogl_named_resource.h"
#include "ogl_named_resource_runtime.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_compiled_state.h"
#include "ogl_named_region_construct_draw.h"
#include "ogl_named_resource_draw.h"
#include "ogl_named_resource_split.h"
#include "ogl_named_resource_pixels.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_named_resource_regions.h"
#include "ogl_named_resource_empty.h"
#include "ogl_named_region_texture.h"
#include "ogl_named_cache_lifecycle.h"
#include <cstring>

// === src/graphics/ogl_named_cache_insert.cpp ===
namespace nr::graphics {
namespace {

void* end_node(void* cache) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cache) + 4u);
}

void rotate_left(void* node) {
    auto* child = ogl_frame_field<void*>(node, 12);
    ogl_frame_field<void*>(node, 12) = ogl_frame_field<void*>(child, 8);
    auto* link = ogl_frame_field<void*>(child, 8);
    if (link) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 8) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

void rotate_right(void* node) {
    auto* child = ogl_frame_field<void*>(node, 8);
    ogl_frame_field<void*>(node, 8) = ogl_frame_field<void*>(child, 12);
    auto* link = ogl_frame_field<void*>(child, 12);
    if (link) ogl_frame_field<void*>(link, 4) = node;
    ogl_frame_field<void*>(child, 4) = ogl_frame_field<void*>(node, 4);
    auto* parent = ogl_frame_field<void*>(node, 4);
    if (node == ogl_frame_field<void*>(parent, 8)) ogl_frame_field<void*>(parent, 8) = child;
    else ogl_frame_field<void*>(parent, 12) = child;
    ogl_frame_field<void*>(child, 12) = node;
    ogl_frame_field<void*>(node, 4) = child;
}

}

// rend_ogl.dll 10031450, 574 bytes. Pointer identity and equal text retain distinct native child choices.
void** __fastcall insert_ogl_named_cache_10031450(void* cache, void*, void** output, const void* key) {
    const auto allocator = reinterpret_cast<std::uintptr_t>(get_ogl_named_cache_allocator_10031750()) + 0x114u;
    auto* node = allocate_ogl_texture_node_100063e0(reinterpret_cast<void*>(allocator), nullptr, 0x114, 1, ogl_node_label_1006a434);
    if (!node) {
        auto** result = *reinterpret_cast<void** volatile*>(&output);
        *reinterpret_cast<void* volatile*>(result) = end_node(cache);
        return result;
    }
    initialize_ogl_texture_node_10006410(node);
    auto* input = *reinterpret_cast<const void* volatile*>(&key);
    copy_ogl_named_cache_key_10031720(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(node) + 16u), nullptr, input);
    auto* cursor = ogl_frame_field<void*>(cache, 12);
    auto* parent = end_node(cache);
    bool left = true;
    while (cursor) {
        parent = cursor;
        input = *reinterpret_cast<const void* volatile*>(&key);
        left = static_cast<std::uint8_t>(less_ogl_named_cache_key_10031780(input, nullptr,
            reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(cursor) + 16u))) != 0;
        cursor = ogl_frame_field<void*>(cursor, left ? 8u : 12u);
    }
    ogl_frame_field<void*>(node, 4) = parent;
    if (left) ogl_frame_field<void*>(parent, 8) = node;
    else ogl_frame_field<void*>(parent, 12) = node;
    ogl_frame_field<std::uint32_t>(node, 0) = 1;
    auto* current = node;
    parent = ogl_frame_field<void*>(current, 4);
    const auto end = end_node(cache);
    while (parent != end) {
        parent = ogl_frame_field<void*>(current, 4);
        if (ogl_frame_field<std::uint32_t>(parent, 0) != 1) break;
        auto* grand = ogl_frame_field<void*>(parent, 4);
        const auto parent_left = parent == ogl_frame_field<void*>(grand, 8);
        auto* uncle = ogl_frame_field<void*>(grand, parent_left ? 12u : 8u);
        if (uncle && ogl_frame_field<std::uint32_t>(uncle, 0) == 1) {
            ogl_frame_field<std::uint32_t>(parent, 0) = 0;
            ogl_frame_field<std::uint32_t>(uncle, 0) = 0;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            ogl_frame_field<std::uint32_t>(grand, 0) = 1;
            parent = ogl_frame_field<void*>(current, 4);
            current = ogl_frame_field<void*>(parent, 4);
        } else if (parent_left) {
            if (current == ogl_frame_field<void*>(parent, 12)) {
                current = parent;
                rotate_left(current);
            }
            parent = ogl_frame_field<void*>(current, 4);
            ogl_frame_field<std::uint32_t>(parent, 0) = 0;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            ogl_frame_field<std::uint32_t>(grand, 0) = 1;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            rotate_right(grand);
        } else {
            if (current == ogl_frame_field<void*>(parent, 8)) {
                current = parent;
                rotate_right(current);
            }
            parent = ogl_frame_field<void*>(current, 4);
            ogl_frame_field<std::uint32_t>(parent, 0) = 0;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            ogl_frame_field<std::uint32_t>(grand, 0) = 1;
            parent = ogl_frame_field<void*>(current, 4);
            grand = ogl_frame_field<void*>(parent, 4);
            rotate_left(grand);
        }
        parent = ogl_frame_field<void*>(current, 4);
    }
    const auto root = ogl_frame_field<void*>(cache, 12);
    ogl_frame_field<std::uint32_t>(root, 0) = 0;
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    ogl_frame_field<std::uint32_t>(cache, 0) = count + 1u;
    auto** result = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(result) = node;
    return result;
}

}

// === src/graphics/ogl_named_cache_keys.cpp ===
namespace nr::graphics {

alignas(4) std::uint8_t ogl_named_cache_allocator_1018ee60[0x116]{};

// rend_ogl.dll 10031720, 42 bytes. Read the payload only after the actual bounded text copy.
void* __fastcall copy_ogl_named_cache_key_10031720(void* target, void*, const void* source) {
    ogl_strncpy_10059c00(static_cast<char*>(target), static_cast<const char*>(source), 256);
    const auto payload = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(source) + 256u);
    ogl_frame_field<std::uint32_t>(target, 256) = payload;
    return target;
}

// rend_ogl.dll 10031780, 42 bytes. The predicate occupies AL without discarding the other native EAX bytes.
std::uint32_t __fastcall less_ogl_named_cache_key_10031780(const void* first, void*, const void* second) {
    if (first == second) return (reinterpret_cast<std::uintptr_t>(second) & 0xffffff00u) | 1u;
    const auto compared = compare_ogl_image_bytes_10059db0(static_cast<const char*>(first), static_cast<const char*>(second), 256);
    const auto bits = static_cast<std::uint32_t>(compared) & 0xffffff00u;
    return compared < 0 ? bits | 1u : bits;
}

// rend_ogl.dll 10031750, 41 bytes. Set the guard before registering the callback.
void* __cdecl get_ogl_named_cache_allocator_10031750() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
    return ogl_named_cache_allocator_1018ee60;
}

}

// === src/graphics/ogl_named_resource_acquire.cpp ===
namespace nr::graphics {
namespace {

struct NamedKey {
    char text[256];
    void* payload;
};
NR_ASSERT_LAYOUT_32((sizeof(NamedKey) == 260), "");
NR_ASSERT_LAYOUT_32((offsetof(NamedKey, payload) == 256), "");

void* method(void* object, std::uint32_t offset) {
    return ogl_frame_field<void*>(ogl_frame_field<void*>(object, 0), offset);
}

}

// rend_ogl.dll 1002EB90, 839 bytes.
void* __cdecl acquire_ogl_named_resource_1002eb90(void* incoming, std::uint8_t option) {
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
            auto* entry = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(incoming, 8)) + offset);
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
            ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066e04;
            ogl_frame_field<std::uint8_t>(object, 0x119) = option;
            ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066df8;
        }
    }
    ogl_frame_field<std::uint32_t>(object, 0x111) = 0;
    ogl_frame_field<std::uint32_t>(object, 0x115) = 0;
    if (object != nullptr) {
        using Populate = std::uint32_t (__thiscall*)(void*, void*);
        if (reinterpret_cast<Populate>(method(object, 0x1c))(object, incoming) == 1) {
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

// === src/graphics/ogl_named_resource_shape.cpp ===
namespace nr::graphics {

char ogl_named_resource_probe_path_10071f90[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";
char ogl_named_resource_probe_path_10071fd8[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";

namespace {
constexpr auto texture_exponents_1006ed18 = [] {
    struct Table { std::int8_t values[4097]; } table{};
    unsigned limit = 1;
    std::int8_t exponent = 0;
    for (unsigned dimension = 2; dimension <= 4096; ++dimension) {
        if (dimension > limit) {
            limit *= 2;
            ++exponent;
        }
        table.values[dimension] = exponent;
    }
    return table;
}();
}

// rend_ogl.dll 10010410 indexes the ceil-log2 table.
std::int32_t __cdecl lookup_ogl_named_resource_exponent_10010410(std::int32_t dimension) {
    return texture_exponents_1006ed18.values[dimension];
}

// rend_ogl.dll 1002EFE0, 91 bytes. Output aliases retain the native store and flag-load order.
std::uint32_t __cdecl map_ogl_named_resource_format_1002efe0(std::int32_t kind, std::uint8_t alpha, std::uint32_t* internal, std::uint32_t* external) {
    auto* first = *reinterpret_cast<std::uint32_t* volatile*>(&internal);
    auto* second = *reinterpret_cast<std::uint32_t* volatile*>(&external);
    const auto type = *reinterpret_cast<volatile std::int32_t*>(&kind);
    *reinterpret_cast<volatile std::uint32_t*>(first) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(second) = 0;
    if (type < 3) return 0;
    if (type <= 7) {
        const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&alpha);
        *reinterpret_cast<volatile std::uint32_t*>(second) = 0x1908;
        *reinterpret_cast<volatile std::uint32_t*>(first) = flag != 0 ? 0x1908u : 0x1907u;
        return 1;
    }
    if (type != 9) return 0;
    *reinterpret_cast<volatile std::uint32_t*>(first) = 0x1906;
    *reinterpret_cast<volatile std::uint32_t*>(second) = 0x1906;
    return 1;
}

// rend_ogl.dll 1002EF00, 209 bytes. Keep the real proxy calls and signed aspect repair loop.
std::uint32_t __cdecl probe_ogl_named_resource_shape_1002ef00(std::int32_t width, std::int32_t height, GLint internal, GLenum external, std::uint32_t* output_width, std::uint32_t* output_height) {
    GLint format = 0;
    const auto first = *reinterpret_cast<volatile std::int32_t*>(&width);
    auto columns = 1u << (static_cast<std::uint32_t>(lookup_ogl_named_resource_exponent_10010410(first)) & 31u);
    const auto second = *reinterpret_cast<volatile std::int32_t*>(&height);
    const auto exponent = lookup_ogl_named_resource_exponent_10010410(second);
    const auto type = *reinterpret_cast<volatile GLenum*>(&external);
    auto rows = 1u << (static_cast<std::uint32_t>(exponent) & 31u);
    for (;;) {
        const auto target = *reinterpret_cast<volatile GLint*>(&internal);
        glTexImage2D(0x8064, 0, target, static_cast<GLsizei>(columns), static_cast<GLsizei>(rows), 0, type, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, GL_TEXTURE_INTERNAL_FORMAT, &format);
        if (!consume_ogl_error_100143b3(ogl_named_resource_probe_path_10071f90, 0x1a3, 0) &&
            *reinterpret_cast<volatile GLint*>(&format) != 0) {
            auto* first_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_width);
            auto* second_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_height);
            *reinterpret_cast<volatile std::uint32_t*>(first_output) = columns;
            *reinterpret_cast<volatile std::uint32_t*>(second_output) = rows;
            return 1;
        }
        if (consume_ogl_error_100143b3(ogl_named_resource_probe_path_10071fd8, 0x1b4, 1) || columns == rows) return 0;
        if (static_cast<std::int32_t>(columns) < static_cast<std::int32_t>(rows)) columns += columns;
        else rows += rows;
    }
}

// rend_ogl.dll 10031290, 84 bytes. Capture the name first, then reload the flag after copy.
void* __fastcall construct_ogl_named_resource_10031290(void* object, void*, std::uint8_t alpha, const char* text) {
    const auto* name = *reinterpret_cast<const char* volatile*>(&text);
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066db0;
    ogl_frame_field<std::uint32_t>(object, 8) = 1;
    ogl_frame_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    ogl_strncpy_10059c00(reinterpret_cast<char*>(object) + 12, name, 256);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&alpha);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x110) = flag;
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066e30;
    ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066e24;
    return object;
}

}

// === src/graphics/ogl_named_resource_reference.cpp ===
namespace nr::graphics {

alignas(4) std::uint8_t ogl_named_resource_cache_1016d990[0x14]{};

// rend_ogl.dll 1002E8E0, 33 bytes. Initialize only the actual five native cache words.
std::uint32_t __cdecl initialize_ogl_named_resource_cache_1002e8e0() {
    ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 8) = ogl_named_resource_cache_1016d990 + 4;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 16) = 0;
    return 0;
}

// rend_ogl.dll 10005F40, 26 bytes. Only AL changes after the actual delete callback.
std::uint32_t __fastcall release_ogl_named_reference_10005f40(void* object) {
    const auto count = ogl_frame_field<std::uint32_t>(object, 4) - 1u;
    ogl_frame_field<std::uint32_t>(object, 4) = count;
    if (static_cast<std::int32_t>(count) > 0) return count & 0xffffff00u;
    auto* table = ogl_frame_field<void*>(object, 0);
    using Delete = std::uint32_t (__thiscall*)(void*, std::uint32_t);
    const auto target = reinterpret_cast<Delete>(ogl_frame_field<void*>(table, 8));
    const auto result = target(object, 1);
    return (result & 0xffffff00u) | 1u;
}

// rend_ogl.dll 10055410/8 bytes and 10055420/8 bytes. The native subobject adjustment is four.
void __fastcall retain_ogl_named_resource_10055410(void* object) {
    retain_ogl_named_reference_10005f30(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 4u));
}

std::uint32_t __fastcall release_ogl_named_resource_10055420(void* object) {
    return release_ogl_named_reference_10005f40(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + 4u));
}

}

// === src/graphics/ogl_named_base_tables.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10065550..10065557, the complete two-entry primary base table.
void* ogl_named_resource_table_10065550[2] = {
    reinterpret_cast<void*>(ogl_purecall_1005954c),
    reinterpret_cast<void*>(ogl_purecall_1005954c)
};

// rend_ogl.dll 100656D8..100656E3, the complete three-entry secondary base table.
void* ogl_named_resource_table_100656d8[3] = {
    reinterpret_cast<void*>(retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(delete_ogl_named_base_10006110)
};

const void* const ogl_named_resource_table_10066d84[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_compact_reference_10031250),
};

const void* const ogl_named_resource_table_10066d90[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(draw_ogl_region_resource_100300d0),
    reinterpret_cast<const void*>(width_ogl_compact_region_100302b0),
    reinterpret_cast<const void*>(height_ogl_compact_region_100302d0),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(update_ogl_compact_pixels_1002ff80),
    reinterpret_cast<const void*>(populate_ogl_compact_resource_1002fce0),
};

const void* const ogl_named_resource_table_10066db0[7]{
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

const void* const ogl_named_resource_table_10066dcc[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_split_reference_10031350),
};

const void* const ogl_named_resource_table_10066dd8[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(draw_ogl_split_resource_10030fc0),
    reinterpret_cast<const void*>(width_ogl_split_region_10031100),
    reinterpret_cast<const void*>(height_ogl_split_region_10031120),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(reject_ogl_named_update_10031280),
    reinterpret_cast<const void*>(populate_ogl_split_resource_10030760),
};

const void* const ogl_named_resource_table_10066df8[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_tiled_reference_10031320),
};

const void* const ogl_named_resource_table_10066e04[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(draw_ogl_compact_resource_10030570),
    reinterpret_cast<const void*>(width_ogl_tiled_region_10030680),
    reinterpret_cast<const void*>(height_ogl_tiled_region_100306a0),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(reject_ogl_named_update_10031280),
    reinterpret_cast<const void*>(populate_ogl_region_resource_10030350),
};

const void* const ogl_named_resource_table_10066e24[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_named_reference_100312f0),
};

const void* const ogl_named_resource_table_10066e30[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(reject_ogl_named_update_10031280),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

namespace {
// 10031380 restores the worklist table and frees only on flag bit 0.
void* __fastcall delete_ogl_split_base_10031380(void* object, void*, std::uint8_t flags) {
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066e50;
    if (flags & 1u) ogl_mem_free_10057d08(object);
    return object;
}
}

const void* const ogl_named_resource_table_10066e50[1]{
    reinterpret_cast<const void*>(delete_ogl_split_base_10031380),
};

}

// === src/graphics/ogl_named_resource_populate.cpp ===
namespace nr::graphics {

char ogl_named_resource_texture_path_10072020[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";

namespace {

void write_points(void* output, const void* entries, std::int32_t count, float scale_x, float scale_y) {
    auto* out = static_cast<float*>(output);
    const auto* in = static_cast<const std::int16_t*>(entries);
    for (std::int32_t i = 0; i < count; ++i, out += 8, in += 6) {
        const std::int32_t x = in[0];
        const std::int32_t y = in[1];
        const std::int32_t w = in[2];
        const std::int32_t h = in[3];
        const std::int32_t ox = in[4];
        const std::int32_t oy = in[5];
        out[0] = static_cast<float>(static_cast<double>(x) * scale_x);
        out[1] = static_cast<float>(static_cast<double>(x + w) * scale_x);
        out[2] = static_cast<float>(static_cast<double>(y) * scale_y);
        out[3] = static_cast<float>(static_cast<double>(y + h) * scale_y);
        out[4] = static_cast<float>(ox);
        out[5] = static_cast<float>(oy);
        out[6] = static_cast<float>(w);
        out[7] = static_cast<float>(h);
    }
}

}

// rend_ogl.dll 1002FCE0, 406 bytes.
std::uint32_t __fastcall populate_ogl_compact_resource_1002fce0(void* object, void*, void* input) {
    auto* current = input;
    const auto count = ogl_frame_field<std::uint32_t>(current, 20);
    auto* description = ogl_frame_field<void*>(current, 12);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = count;
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    const auto kind = ogl_frame_field<std::int32_t>(description, 0);
    std::uint32_t internal;
    std::uint32_t external;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &internal, &external) != 1) return 0;
    const auto source_height = ogl_frame_field<std::int32_t>(description, 8);
    const auto source_width = ogl_frame_field<std::int32_t>(description, 4);
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    const auto texture = build_ogl_named_texture_1002f040(object, nullptr, description, 0, 0, source_width, source_height,
        static_cast<GLint>(internal), external, &width, &height, 0);
    ogl_frame_field<std::uint32_t>(object, 0x115) = texture;
    ogl_frame_field<std::uint32_t>(object, 0x11a) = height;
    if (texture == 0) return 0;
    const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x10c) << 5;
    void* raw_points = nullptr;
    const auto allocated = ogl_mem_allocate_10057d0e(&raw_points, bytes);
    auto* points = allocated != 0 ? raw_points : nullptr;
    ogl_frame_field<void*>(object, 0x111) = points;
    if (points == nullptr) return 0;
    const auto records = ogl_frame_field<std::int32_t>(object, 0x10c);
    const float scale_x = static_cast<float>(static_cast<double>(ogl_upload_one_100653d0) / static_cast<std::int32_t>(width));
    const float scale_y = static_cast<float>(static_cast<double>(ogl_upload_one_100653d0) / static_cast<std::int32_t>(height));
    if (records > 0) {
        auto* entries = ogl_frame_field<void*>(current, 8);
        write_points(points, entries, records, scale_x, scale_y);
    }
    return 1;
}

// rend_ogl.dll 1002F040, 385 bytes. Preserve the real thiscall receiver and all ten stack words.
std::uint32_t __fastcall build_ogl_named_texture_1002f040(void* object, void*, void* description, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, GLint internal, GLenum external, std::uint32_t* output_width,
    std::uint32_t* output_height, std::uint32_t flags) {
    auto* first_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_width);
    const auto border = *reinterpret_cast<volatile std::uint32_t*>(&flags);
    *reinterpret_cast<volatile std::uint32_t*>(first_output) = 0;
    auto* second_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_height);
    GLuint texture = 0;
    std::uint32_t columns = 0;
    std::uint32_t rows = 0;
    *reinterpret_cast<volatile std::uint32_t*>(second_output) = 0;
    const auto format = *reinterpret_cast<volatile GLenum*>(&external);
    const auto target = *reinterpret_cast<volatile GLint*>(&internal);
    const auto source_height = *reinterpret_cast<volatile std::int32_t*>(&height);
    const auto source_width = *reinterpret_cast<volatile std::int32_t*>(&width);
    const auto padding = static_cast<std::uint8_t>(border) != 0 ? 2u : 0u;
    if (probe_ogl_named_resource_shape_1002ef00(static_cast<std::int32_t>(static_cast<std::uint32_t>(source_width) + padding),
            static_cast<std::int32_t>(static_cast<std::uint32_t>(source_height) + padding), target, format, &columns, &rows) != 1)
        return *reinterpret_cast<volatile GLuint*>(&texture);
    glGenTextures(1, &texture);
    const auto error = consume_ogl_error_100143b3(ogl_named_resource_texture_path_10072020, 0x224, 1);
    const auto generated = *reinterpret_cast<volatile GLuint*>(&texture);
    if (error || generated == 0) return generated;
    glBindTexture(GL_TEXTURE_2D, generated);
    const auto wrap_s = static_cast<std::uint8_t>(border) != 0
        ? 0x2901u : ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x15);
    const auto parameter = &glTexParameteri;
    parameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(wrap_s));
    const auto wrap_t = static_cast<std::uint8_t>(border) != 0
        ? 0x2901u : ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x15);
    parameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(wrap_t));
    parameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    parameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, 0x8066, 1.0f);
    const auto upload_internal = *reinterpret_cast<volatile GLint*>(&internal);
    const auto saved_rows = *reinterpret_cast<volatile std::uint32_t*>(&rows);
    const auto upload_height = *reinterpret_cast<volatile std::int32_t*>(&height);
    const auto upload_width = *reinterpret_cast<volatile std::int32_t*>(&width);
    const auto upload_y = *reinterpret_cast<volatile std::int32_t*>(&y);
    const auto saved_columns = *reinterpret_cast<volatile std::uint32_t*>(&columns);
    const auto upload_x = *reinterpret_cast<volatile std::int32_t*>(&x);
    auto* source = *reinterpret_cast<void* volatile*>(&description);
    if (upload_ogl_named_pixels_1002f1d0(object, nullptr, source, upload_x, upload_y, upload_width, upload_height,
            saved_columns, saved_rows, format, upload_internal, border) != 1) {
        glDeleteTextures(1, &texture);
        return 0;
    }
    first_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_width);
    second_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_height);
    *reinterpret_cast<volatile std::uint32_t*>(first_output) = saved_columns;
    *reinterpret_cast<volatile std::uint32_t*>(second_output) = saved_rows;
    return *reinterpret_cast<volatile GLuint*>(&texture);
}

}

// === src/graphics/ogl_named_resource_pixels.cpp ===
namespace nr::graphics {

char ogl_named_resource_upload_path_10072068[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";


// rend_ogl.dll 1002F1D0, 418 bytes. The allocation output reuses the incoming width word.
std::uint32_t __fastcall upload_ogl_named_pixels_1002f1d0(void*, void*, void* description,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::uint32_t rows, GLenum, GLint internal, std::uint32_t border) {
    const auto format = *reinterpret_cast<volatile GLint*>(&internal);
    std::uint32_t components;
    GLenum external;
    if (format == GL_ALPHA) { components = 1; external = GL_ALPHA; }
    else if (format == GL_RGB) { components = 3; external = GL_RGB; }
    else if (format == GL_RGBA) { components = 4; external = GL_RGBA; }
    else return 0;
    const auto saved_columns = *reinterpret_cast<volatile std::uint32_t*>(&columns);
    const auto saved_rows = *reinterpret_cast<volatile std::uint32_t*>(&rows);
    const auto bytes = components * saved_columns * saved_rows;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&columns), bytes);
    if (allocated == 0) return 0;
    auto* pixels = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&columns));
    rows = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pixels));
    if (pixels == nullptr) return 0;
    auto* source = static_cast<PixelSurface*>(*reinterpret_cast<void* volatile*>(&description));
    if (source != nullptr) {
        const auto padded = *reinterpret_cast<volatile std::uint32_t*>(&border);
        const auto crop_height = *reinterpret_cast<volatile std::int32_t*>(&height);
        const auto crop_width = *reinterpret_cast<volatile std::int32_t*>(&width);
        const auto source_y = *reinterpret_cast<volatile std::int32_t*>(&y);
        const auto source_x = *reinterpret_cast<volatile std::int32_t*>(&x);
        if (external == GL_ALPHA) convert_ogl_named_alpha_1002fae0(source, pixels, source_x, source_y, crop_width, crop_height, saved_columns, static_cast<std::int32_t>(saved_rows), padded);
        else if (external == GL_RGB) convert_ogl_named_rgb_1002f720(source, pixels, source_x, source_y, crop_width, crop_height, saved_columns, static_cast<std::int32_t>(saved_rows), padded);
        else if (external == GL_RGBA) convert_ogl_named_rgba_1002f380(source, pixels, source_x, source_y, crop_width, crop_height, saved_columns, static_cast<std::int32_t>(saved_rows), padded);
        else return 0;
    } else fill_ogl_named_pixels(reinterpret_cast<std::uintptr_t>(pixels), bytes, 0x7f7f7f7fu);
    const auto store = &glPixelStorei;
    store(GL_UNPACK_ALIGNMENT, 1);
    store(GL_PACK_ALIGNMENT, 1);
    auto* uploaded = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&rows));
    const auto upload_internal = *reinterpret_cast<volatile GLint*>(&internal);
    glTexImage2D(GL_TEXTURE_2D, 0, upload_internal, static_cast<GLsizei>(saved_columns), static_cast<GLsizei>(saved_rows), 0, external, GL_UNSIGNED_BYTE, uploaded);
    ogl_mem_free_10057d08(uploaded);
    return consume_ogl_error_100143b3(ogl_named_resource_upload_path_10072068, 0x311, 1) ? 0u : 1u;
}

}

// === src/graphics/ogl_named_resource_convert.cpp ===
namespace nr::graphics {
namespace {

void read_color(PixelSurface* image, std::uint32_t format, std::uint8_t* color,
    std::uint32_t x, std::uint32_t y, std::uint32_t rgb_offset) {
    if (format == 5) {
        read_ogl_upload_argb4444_10003b00(image, nullptr, color, static_cast<std::int32_t>(x), static_cast<std::int32_t>(y));
        return;
    }
    std::uint8_t red = 0, green = 0, blue = 0, alpha = 255;
    if (format >= 3 && format <= 9) {
        const auto stride = ogl_frame_field<std::uint32_t>(image, 12);
        const auto pixels = ogl_frame_field<std::uintptr_t>(image, 16);
        const auto row = pixels + stride * y;
        if (format == 3 || format == 4) {
            const auto value = *reinterpret_cast<const volatile std::uint16_t*>(row + x * 2u);
            const auto b = static_cast<std::uint8_t>(value << 3);
            blue = b | (b >> 5);
            if (format == 3) {
                const auto r = static_cast<std::uint8_t>((value >> 8) & 0xf8u);
                const auto g = static_cast<std::uint8_t>((value >> 3) & 0xfcu);
                red = r | (r >> 5);
                green = g | (g >> 6);
            } else {
                const auto r = static_cast<std::uint8_t>((value >> 7) & 0xf8u);
                const auto g = static_cast<std::uint8_t>((value >> 2) & 0xf8u);
                red = r | (r >> 5);
                green = g | (g >> 5);
                alpha = (value & 0x8000u) != 0 ? 255 : 0;
            }
        } else if (format == 6) {
            red = *reinterpret_cast<const volatile std::uint8_t*>(row + rgb_offset);
            green = *reinterpret_cast<const volatile std::uint8_t*>(row + rgb_offset + 1u);
            blue = *reinterpret_cast<const volatile std::uint8_t*>(row + rgb_offset + 2u);
            auto* output = reinterpret_cast<volatile std::uint8_t*>(color);
            output[1] = green;
            output[0] = blue;
            output[2] = red;
            output[3] = 255;
            return;
        } else if (format == 7) {
            green = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u + 1u);
            blue = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u);
            red = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u + 2u);
            alpha = *reinterpret_cast<const volatile std::uint8_t*>(row + x * 4u + 3u);
        } else if (format == 8) {
            red = green = blue = *reinterpret_cast<const volatile std::uint8_t*>(row + x);
        } else {
            alpha = *reinterpret_cast<const volatile std::uint8_t*>(row + x);
            red = green = blue = 255;
        }
    }
    construct_ogl_upload_color_100039d0(color, nullptr, red, green, blue, alpha);
}

}

// rend_ogl.dll 1002F380, 882 bytes. The format reload occurs for every pixel.
void __stdcall convert_ogl_named_rgba_1002f380(PixelSurface* image, void* destination,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::int32_t rows, std::uint32_t border) {
    const auto padded = static_cast<std::uint32_t>(static_cast<std::uint8_t>(border) != 0);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(rows) - padded - static_cast<std::uint32_t>(height));
    const auto left = padded * 4u;
    const auto right = (columns - padded - static_cast<std::uint32_t>(width)) * 4u;
    const auto stride = columns * 4u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    if (padded != 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
    }
    auto row = static_cast<std::uint32_t>(y);
    const auto end_y = row + static_cast<std::uint32_t>(height);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y)) {
        const auto end_x = static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width);
        auto* source_image = *reinterpret_cast<PixelSurface* volatile*>(&image);
        do {
            if (left != 0) {
                fill_ogl_named_pixels(output, left, 0);
                output += left;
            }
            auto column = static_cast<std::uint32_t>(x);
            if (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x)) {
                auto rgb_offset = column * 3u;
                do {
                    std::uint8_t color[4];
                    const auto format = ogl_frame_field<std::uint32_t>(source_image, 0);
                    read_color(source_image, format, color, column, row, rgb_offset);
                    const auto red = *reinterpret_cast<volatile std::uint8_t*>(color + 2);
                    const auto green = *reinterpret_cast<volatile std::uint8_t*>(color + 1);
                    const auto blue = *reinterpret_cast<volatile std::uint8_t*>(color);
                    *reinterpret_cast<volatile std::uint8_t*>(output) = red;
                    const auto alpha = *reinterpret_cast<volatile std::uint8_t*>(color + 3);
                    *reinterpret_cast<volatile std::uint8_t*>(output + 1u) = green;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 2u) = blue;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 3u) = alpha;
                    output += 4u;
                    ++column;
                    rgb_offset += 3u;
                } while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x));
            }
            if (right != 0) {
                fill_ogl_named_pixels(output, right, 0);
                output += right;
            }
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y));
    }
    auto remaining = bottom;
    while (remaining > 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
        --remaining;
    }
}

// rend_ogl.dll 1002F720, 912 bytes. The format remains captured for one row.
void __stdcall convert_ogl_named_rgb_1002f720(PixelSurface* image, void* destination,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::int32_t rows, std::uint32_t border) {
    const auto padded = static_cast<std::uint32_t>(static_cast<std::uint8_t>(border) != 0);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(rows) - padded - static_cast<std::uint32_t>(height));
    const auto left = padded * 3u;
    const auto right = (columns - padded - static_cast<std::uint32_t>(width)) * 3u;
    const auto stride = columns * 3u;
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    if (padded != 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
    }
    auto row = static_cast<std::uint32_t>(y);
    const auto end_y = row + static_cast<std::uint32_t>(height);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y)) {
        const auto end_x = static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width);
        auto* source_image = *reinterpret_cast<PixelSurface* volatile*>(&image);
        do {
            if (left != 0) {
                fill_ogl_named_pixels(output, left, 0);
                output += left;
            }
            auto column = static_cast<std::uint32_t>(x);
            if (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x)) {
                const auto format = ogl_frame_field<std::uint32_t>(source_image, 0);
                auto rgb_offset = column * 3u;
                do {
                    std::uint8_t color[4];
                    read_color(source_image, format, color, column, row, rgb_offset);
                    const auto red = *reinterpret_cast<volatile std::uint8_t*>(color + 2);
                    const auto green = *reinterpret_cast<volatile std::uint8_t*>(color + 1);
                    const auto blue = *reinterpret_cast<volatile std::uint8_t*>(color);
                    *reinterpret_cast<volatile std::uint8_t*>(output) = red;
                    rgb_offset += 3u;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 1u) = green;
                    *reinterpret_cast<volatile std::uint8_t*>(output + 2u) = blue;
                    output += 3u;
                    ++column;
                } while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x));
            }
            if (right != 0) {
                fill_ogl_named_pixels(output, right, 0);
                output += right;
            }
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y));
    }
    auto remaining = bottom;
    while (remaining > 0) {
        fill_ogl_named_pixels(output, stride, 0);
        output += stride;
        --remaining;
    }
}

// rend_ogl.dll 1002FAE0, 290 bytes. Capture the source row only after the left padding.
void __stdcall convert_ogl_named_alpha_1002fae0(PixelSurface* image, void* destination,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::int32_t rows, std::uint32_t border) {
    const auto padded = static_cast<std::uint32_t>(static_cast<std::uint8_t>(border) != 0);
    const auto bottom = static_cast<std::int32_t>(static_cast<std::uint32_t>(rows) - padded - static_cast<std::uint32_t>(height));
    const auto right = columns - padded - static_cast<std::uint32_t>(width);
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    if (padded != 0) {
        fill_ogl_named_pixels(output, columns, 0);
        output += columns;
    }
    auto row = static_cast<std::uint32_t>(y);
    const auto end_y = row + static_cast<std::uint32_t>(height);
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y)) {
        const auto end_x = static_cast<std::uint32_t>(x) + static_cast<std::uint32_t>(width);
        do {
            if (padded != 0) {
                fill_ogl_named_pixels(output, padded, 0);
                output += padded;
            }
            auto column = static_cast<std::uint32_t>(x);
            if (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x)) {
                auto* source_image = *reinterpret_cast<PixelSurface* volatile*>(&image);
                const auto stride = ogl_frame_field<std::uint32_t>(source_image, 12);
                const auto pixels = ogl_frame_field<std::uintptr_t>(source_image, 16);
                const auto source = pixels + stride * row;
                do {
                    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source + column);
                    *reinterpret_cast<volatile std::uint8_t*>(output) = value;
                    ++output;
                    ++column;
                } while (static_cast<std::int32_t>(column) < static_cast<std::int32_t>(end_x));
            }
            if (right != 0) {
                fill_ogl_named_pixels(output, right, 0);
                output += right;
            }
            ++row;
        } while (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(end_y));
    }
    auto remaining = bottom;
    while (remaining > 0) {
        fill_ogl_named_pixels(output, columns, 0);
        output += columns;
        --remaining;
    }
}

}

// === src/graphics/ogl_named_resource_destroy.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10005F60, 7 bytes. The receiver is the secondary reference at object + 4.
void __fastcall destroy_ogl_named_base_10005f60(void* reference) {
    ogl_frame_field<void*>(reference, 0) = ogl_named_resource_table_100656d8;
}

// rend_ogl.dll 1002DDC0, 43 bytes.
void* __fastcall next_ogl_named_node_1002ddc0(void* node) {
    auto* next = ogl_frame_field<void*>(node, 12);
    if (next != nullptr) {
        auto* child = ogl_frame_field<void*>(next, 8);
        if (child != nullptr) {
            do {
                next = child;
                child = ogl_frame_field<void*>(next, 8);
            } while (child != nullptr);
        }
    } else {
        next = ogl_frame_field<void*>(node, 4);
        if (node == ogl_frame_field<void*>(next, 12)) {
            do {
                node = next;
                next = ogl_frame_field<void*>(next, 4);
            } while (node == ogl_frame_field<void*>(next, 12));
        }
    }
    return next;
}

// rend_ogl.dll 1002FC10, 205 bytes. Keep the secondary receiver and the native cache capture order.
void __fastcall destroy_ogl_named_reference_1002fc10(void* reference) {
    const auto count = ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066e30;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066e24;
    if (count != 0) {
        auto* root = ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 12);
        struct Key { char text[256]; void* payload; } key;
        NR_ASSERT_LAYOUT_32((sizeof(Key) == 260), "");
        ogl_strncpy_10059c00(key.text, reinterpret_cast<const char*>(reference) + 8, 256);
        key.payload = ogl_frame_field<void*>(root, 0x110);
        void* output;
        auto* node = *find_ogl_image_cache_100313d0(ogl_named_resource_cache_1016d990, nullptr, &output, key.text);
        if (node != ogl_named_resource_cache_1016d990 + 4 &&
            ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) != 0) {
            next_ogl_named_node_1002ddc0(node);
            const auto live_count = ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0);
            ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) = live_count - 1u;
            remove_ogl_node_10057dce(ogl_named_resource_cache_1016d990 + 4, nullptr, node);
            ogl_frame_field<std::uint32_t>(node, 8) = 0;
            ogl_frame_field<std::uint32_t>(node, 12) = 0;
            ogl_frame_field<std::uint32_t>(node, 4) = 0;
            get_ogl_named_cache_allocator_10031750();
            get_ogl_named_cache_allocator_10031750();
            ogl_mem_free_10057d08(node);
        }
    }
    ogl_frame_field<std::uint32_t>(reference, 0x108) = 0;
    destroy_ogl_named_base_10005f60(reinterpret_cast<std::uintptr_t>(reference) != 4u ? reference : nullptr);
}

}

// === src/graphics/ogl_named_resource_destroy_textures.cpp ===
namespace nr::graphics {

// rend_ogl.dll 100302F0, 86 bytes. The texture test precedes the table stores.
void __fastcall destroy_ogl_compact_reference_100302f0(void* reference) {
    const auto texture = ogl_frame_field<std::uint32_t>(reference, 0x111);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066d90;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066d84;
    if (texture != 0) glDeleteTextures(1, reinterpret_cast<const GLuint*>(reinterpret_cast<std::uintptr_t>(reference) + 0x111u));
    auto* memory = ogl_frame_field<void*>(reference, 0x10d);
    ogl_frame_field<std::uint32_t>(reference, 0x111) = 0;
    if (memory != nullptr) ogl_mem_free_10057d08(memory);
    ogl_frame_field<std::uint32_t>(reference, 0x10d) = 0;
    destroy_ogl_named_reference_1002fc10(reference);
}

// rend_ogl.dll 100306C0, 146 bytes. The loop retains one captured OpenGL import pointer.
void __fastcall destroy_ogl_tiled_reference_100306c0(void* reference) {
    auto* textures = ogl_frame_field<void*>(reference, 0x111);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066e04;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066df8;
    if (textures != nullptr) {
        const auto count = ogl_frame_field<std::int32_t>(reference, 0x108);
        if (count > 0) {
            const auto remove = &glDeleteTextures;
            std::uint32_t index = 0;
            std::int32_t live_count;
            do {
                auto* entry = reinterpret_cast<const GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(reference, 0x111)) + index * 4u);
                if (*reinterpret_cast<const volatile GLuint*>(entry) != 0) remove(1, entry);
                live_count = ogl_frame_field<std::int32_t>(reference, 0x108);
                ++index;
            } while (static_cast<std::int32_t>(index) < live_count);
        }
        textures = ogl_frame_field<void*>(reference, 0x111);
        if (textures != nullptr) ogl_mem_free_10057d08(textures);
        ogl_frame_field<std::uint32_t>(reference, 0x111) = 0;
    }
    auto* memory = ogl_frame_field<void*>(reference, 0x10d);
    if (memory != nullptr) ogl_mem_free_10057d08(memory);
    ogl_frame_field<std::uint32_t>(reference, 0x10d) = 0;
    destroy_ogl_named_reference_1002fc10(reference);
}

// rend_ogl.dll 10031140, 216 bytes. The region array destroys its entries in reverse order.
void __fastcall destroy_ogl_split_reference_10031140(void* reference) {
    const auto count = ogl_frame_field<std::int32_t>(reference, 0x111);
    ogl_frame_field<const void*>(reference, static_cast<std::size_t>(-4)) = ogl_named_resource_table_10066dd8;
    ogl_frame_field<const void*>(reference, 0) = ogl_named_resource_table_10066dcc;
    if (count > 0) {
        const auto remove = &glDeleteTextures;
        std::uint32_t index = 0;
        std::int32_t live_count;
        do {
            auto* entry = reinterpret_cast<const GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(reference, 0x115)) + index * 4u);
            remove(1, entry);
            live_count = ogl_frame_field<std::int32_t>(reference, 0x111);
            ++index;
        } while (static_cast<std::int32_t>(index) < live_count);
    }
    auto* textures = ogl_frame_field<void*>(reference, 0x115);
    if (textures != nullptr) ogl_mem_free_10057d08(textures);
    auto* regions = ogl_frame_field<void*>(reference, 0x10d);
    ogl_frame_field<std::uint32_t>(reference, 0x115) = 0;
    if (regions != nullptr) {
        auto remaining = ogl_frame_field<std::uint32_t>(regions, static_cast<std::size_t>(-4));
        const auto allocation = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) - 4u);
        auto cursor = reinterpret_cast<std::uintptr_t>(regions) + remaining * 28u;
        if (static_cast<std::int32_t>(remaining - 1u) >= 0) {
            cursor += 24u;
            do {
                auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), static_cast<std::size_t>(-28));
                cursor -= 28u;
                if (region != nullptr) {
                    auto* next = ogl_frame_field<void*>(region, 0x24);
                    if (next != nullptr) delete_ogl_split_region_100313a0(next, nullptr, 1);
                    ogl_mem_free_10057d08(region);
                }
                --remaining;
            } while (remaining != 0);
        }
        if (allocation != nullptr) ogl_mem_free_10057d08(allocation);
    }
    ogl_frame_field<std::uint32_t>(reference, 0x10d) = 0;
    ogl_frame_field<std::uint32_t>(reference, 0x111) = 0;
    destroy_ogl_named_reference_1002fc10(reference);
}

}

// === src/graphics/ogl_named_resource_delete.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10031250, 38 bytes.
void* __fastcall delete_ogl_compact_reference_10031250(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_compact_reference_100302f0(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 100312F0, 38 bytes.
void* __fastcall delete_ogl_named_reference_100312f0(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_named_reference_1002fc10(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10031320, 38 bytes.
void* __fastcall delete_ogl_tiled_reference_10031320(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_tiled_reference_100306c0(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10031350, 38 bytes.
void* __fastcall delete_ogl_split_reference_10031350(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_split_reference_10031140(reference);
    const auto release = *reinterpret_cast<volatile std::uint8_t*>(&flags);
    auto* object = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
    if ((release & 1u) != 0 && object != nullptr) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 100313A0, 39 bytes. The release flag reload follows recursive destruction.
void* __fastcall delete_ogl_split_region_100313a0(void* region, void*, std::uint8_t flags) {
    auto* next = ogl_frame_field<void*>(region, 0x24);
    if (next != nullptr) delete_ogl_split_region_100313a0(next, nullptr, 1);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1u) != 0) ogl_mem_free_10057d08(region);
    return region;
}

}

// === src/graphics/ogl_named_resource_regions.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10030D60, 64 bytes. The count and region-array pointer remain captured throughout the scan.
std::uint32_t __fastcall ready_ogl_named_regions_10030d60(void* object) {
    const auto count = ogl_frame_field<std::int32_t>(object, 0x10c);
    if (count <= 0) return 1;
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + 24u;
    std::uint32_t index = 0;
    do {
        auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), 0);
        while (region != nullptr) {
            if (ogl_frame_field<std::uint32_t>(region, 0x20) == 0) return 0;
            region = ogl_frame_field<void*>(region, 0x24);
        }
        ++index;
        cursor += 28u;
    } while (static_cast<std::int32_t>(index) < count);
    return 1;
}

// rend_ogl.dll 10030DA0, 263 bytes. The allocation output reuses the incoming split-coordinate word.
std::uint32_t __fastcall split_ogl_named_regions_x_10030da0(void* object, void*, std::int32_t cut) {
    if (ogl_frame_field<std::int32_t>(object, 0x10c) <= 0) return 1;
    const auto boundary = *reinterpret_cast<volatile std::int32_t*>(&cut);
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    std::int32_t live_count;
    do {
        auto* regions = ogl_frame_field<void*>(object, 0x111);
        auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) + offset + 24u), 0);
        while (region != nullptr) {
            if (ogl_frame_field<std::uint32_t>(region, 0x20) == 0) {
                const auto x = ogl_frame_field<std::uint32_t>(region, 0);
                if (static_cast<std::int32_t>(x) < boundary) {
                    const auto width = ogl_frame_field<std::uint32_t>(region, 8);
                    if (static_cast<std::int32_t>(x + width) > boundary) {
                        if (ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&cut), 40) == 0) return 0;
                        auto* created = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&cut));
                        if (created == nullptr) return 0;
                        const auto y = ogl_frame_field<std::uint32_t>(region, 4);
                        const auto old_x = ogl_frame_field<std::uint32_t>(region, 0);
                        for (std::uint32_t field = 0; field != 40; field += 4)
                            ogl_frame_field<std::uint32_t>(created, field) = 0;
                        ogl_frame_field<std::uint32_t>(created, 4) = y;
                        const auto old_width = ogl_frame_field<std::uint32_t>(region, 8);
                        const auto right_width = old_x - static_cast<std::uint32_t>(boundary) + old_width;
                        const auto height = ogl_frame_field<std::uint32_t>(region, 12);
                        ogl_frame_field<std::uint32_t>(created, 0) = static_cast<std::uint32_t>(boundary);
                        ogl_frame_field<std::uint32_t>(created, 8) = right_width;
                        ogl_frame_field<std::uint32_t>(region, 8) = old_width - right_width;
                        auto* next = ogl_frame_field<void*>(region, 0x24);
                        ogl_frame_field<void*>(created, 0x24) = next;
                        ogl_frame_field<void*>(region, 0x24) = created;
                        ogl_frame_field<std::uint32_t>(created, 12) = height;
                        region = created;
                    }
                }
            }
            region = ogl_frame_field<void*>(region, 0x24);
        }
        live_count = ogl_frame_field<std::int32_t>(object, 0x10c);
        ++index;
        offset += 28u;
    } while (static_cast<std::int32_t>(index) < live_count);
    return 1;
}

// rend_ogl.dll 10030EB0, 258 bytes. The native y split links the old node before the new node.
std::uint32_t __fastcall split_ogl_named_regions_y_10030eb0(void* object, void*, std::int32_t cut) {
    if (ogl_frame_field<std::int32_t>(object, 0x10c) <= 0) return 1;
    const auto boundary = *reinterpret_cast<volatile std::int32_t*>(&cut);
    std::uint32_t index = 0;
    std::uint32_t offset = 0;
    std::int32_t live_count;
    do {
        auto* regions = ogl_frame_field<void*>(object, 0x111);
        auto* region = ogl_frame_field<void*>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) + offset + 24u), 0);
        while (region != nullptr) {
            if (ogl_frame_field<std::uint32_t>(region, 0x20) == 0) {
                const auto y = ogl_frame_field<std::uint32_t>(region, 4);
                if (static_cast<std::int32_t>(y) < boundary) {
                    const auto height = ogl_frame_field<std::uint32_t>(region, 12);
                    if (static_cast<std::int32_t>(y + height) > boundary) {
                        if (ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&cut), 40) == 0) return 0;
                        auto* created = reinterpret_cast<void*>(*reinterpret_cast<volatile std::uint32_t*>(&cut));
                        if (created == nullptr) return 0;
                        const auto width = ogl_frame_field<std::uint32_t>(region, 8);
                        const auto x = ogl_frame_field<std::uint32_t>(region, 0);
                        for (std::uint32_t field = 0; field != 40; field += 4)
                            ogl_frame_field<std::uint32_t>(created, field) = 0;
                        ogl_frame_field<std::uint32_t>(created, 8) = width;
                        const auto old_y = ogl_frame_field<std::uint32_t>(region, 4);
                        ogl_frame_field<std::uint32_t>(created, 0) = x;
                        const auto old_height = ogl_frame_field<std::uint32_t>(region, 12);
                        ogl_frame_field<std::uint32_t>(created, 4) = static_cast<std::uint32_t>(boundary);
                        const auto bottom_height = old_y - static_cast<std::uint32_t>(boundary) + old_height;
                        ogl_frame_field<std::uint32_t>(created, 12) = bottom_height;
                        ogl_frame_field<std::uint32_t>(region, 12) = old_height - bottom_height;
                        auto* next = ogl_frame_field<void*>(region, 0x24);
                        ogl_frame_field<void*>(region, 0x24) = created;
                        ogl_frame_field<void*>(created, 0x24) = next;
                        region = created;
                    }
                }
            }
            region = ogl_frame_field<void*>(region, 0x24);
        }
        live_count = ogl_frame_field<std::int32_t>(object, 0x10c);
        ++index;
        offset += 28u;
    } while (static_cast<std::int32_t>(index) < live_count);
    return 1;
}

}

// === src/graphics/ogl_named_resource_virtuals.cpp ===
namespace nr::graphics {
namespace {
void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}

std::int64_t dimension(void* object, std::uint32_t index, std::uint32_t offset) {
    auto* region = add(ogl_frame_field<void*>(object, 0x111), (index << 5) + offset);
    return static_cast<std::int64_t>(static_cast<std::int32_t>(ogl_frame_field<float>(region, 0)));
}

void swap_channels(void* pixels, std::int32_t count) {
    auto* cursor = static_cast<std::uint8_t*>(pixels);
    while (count > 0) {
        const auto third = ogl_frame_field<std::uint8_t>(cursor, 2);
        const auto first = ogl_frame_field<std::uint8_t>(cursor, 0);
        ogl_frame_field<std::uint8_t>(cursor, 2) = first;
        ogl_frame_field<std::uint8_t>(cursor, 0) = third;
        cursor = static_cast<std::uint8_t*>(add(cursor, 4));
        --count;
    }
}
}

// 100317B0 and 10057D00 reach the same reference after both adjustments.
void __fastcall retain_ogl_named_secondary_100317b0(void* reference) {
    retain_ogl_named_reference_10005f30(reference);
}
std::uint32_t __fastcall release_ogl_named_secondary_10057d00(void* reference) {
    return release_ogl_named_reference_10005f40(reference);
}

// rend_ogl.dll 10006110, 34 bytes. The flag read follows the actual base destructor callback.
void* __fastcall delete_ogl_named_base_10006110(void* reference, void*, std::uint8_t flags) {
    destroy_ogl_named_base_10005f60(reference);
    if ((*reinterpret_cast<volatile std::uint8_t*>(&flags) & 1u) != 0 && reference != nullptr) ogl_mem_free_10057d08(reference);
    return reference;
}

// rend_ogl.dll 100302B0/25 bytes, 100302D0/25 bytes, 10030680/25 bytes, and 100306A0/25 bytes.
std::int64_t __fastcall width_ogl_compact_region_100302b0(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 24);
    static_cast<void>(index);
    return result;
}
std::int64_t __fastcall height_ogl_compact_region_100302d0(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 28);
    static_cast<void>(index);
    return result;
}
std::int64_t __fastcall width_ogl_tiled_region_10030680(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 24);
    static_cast<void>(index);
    return result;
}
std::int64_t __fastcall height_ogl_tiled_region_100306a0(void* object, void*, std::uint32_t volatile index) {
    const auto result = dimension(object, index, 28);
    static_cast<void>(index);
    return result;
}

// rend_ogl.dll 10031100/26 bytes and 10031120/26 bytes. Split descriptors have a native 28-byte stride.
std::uint32_t __fastcall width_ogl_split_region_10031100(void* object, void*, std::uint32_t index) {
    return ogl_frame_field<std::uint32_t>(add(ogl_frame_field<void*>(object, 0x111), index * 28u), 16);
}
std::uint32_t __fastcall height_ogl_split_region_10031120(void* object, void*, std::uint32_t index) {
    return ogl_frame_field<std::uint32_t>(add(ogl_frame_field<void*>(object, 0x111), index * 28u), 20);
}

// rend_ogl.dll 1002EEF0, seven bytes.
std::uint32_t __fastcall count_ogl_named_regions_1002eef0(void* object) { return ogl_frame_field<std::uint32_t>(object, 0x10c); }

// rend_ogl.dll 10031280, the complete five-byte zero-result body with RET 24.
std::uint32_t __fastcall reject_ogl_named_update_10031280(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t) { return 0; }

// rend_ogl.dll 1002FF80, 328 bytes.
std::uint32_t __fastcall update_ogl_compact_pixels_1002ff80(void* object, void*, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::int32_t pitch, void* pixels) {
    if (ogl_frame_field<std::uint8_t>(object, 0x119) == 0) return 0;
    const auto bgra = ogl_frame_field<std::uint8_t>(ogl_capabilities_10075d60, ogl_capability_bgra);
    const auto stride = pitch >> 2;
    const bool needs_swap = bgra == 0;
    const auto format = bgra != 0 ? 0x80e1u : 0x1908u;
    const auto row_bytes = static_cast<std::uint32_t>(stride) << 2;
    if (needs_swap && height > 0) {
        auto* row = pixels;
        for (std::int32_t remaining = height; remaining > 0; --remaining) {
            swap_channels(row, width);
            row = add(row, row_bytes);
        }
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glPixelStorei(GL_UNPACK_ROW_LENGTH, stride);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<std::uint32_t>(object, 0x115));
    glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, width, height, format, GL_UNSIGNED_BYTE, pixels);
    if (needs_swap && height > 0) {
        auto* row = pixels;
        for (std::int32_t remaining = height; remaining > 0; --remaining) {
            if (width > 0) swap_channels(row, width);
            row = add(row, row_bytes);
        }
    }
    glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    return 1;
}

// rend_ogl.dll 10030FC0, 319 bytes.
void __fastcall draw_ogl_split_resource_10030fc0(void* object, void*, std::uint32_t index, float x, float y,
    std::uint32_t color, float scale_x, float scale_y, std::uint32_t, std::uint32_t, std::uint32_t,
    std::int32_t, std::int32_t) {
    auto* description = add(ogl_frame_field<void*>(object, 0x111), index * 28u);
    x = static_cast<float>(x - (static_cast<double>(scale_x) * ogl_frame_field<float>(description, 0) +
        ogl_frame_field<float>(description, 8)));
    y = static_cast<float>(y - (static_cast<double>(scale_y) * ogl_frame_field<float>(description, 4) +
        ogl_frame_field<float>(description, 12)));
    const auto* color_bytes = reinterpret_cast<const std::uint8_t*>(&color);
    glColor4ub(color_bytes[2], color_bytes[1], color_bytes[0], color_bytes[3]);
    auto* region = ogl_frame_field<void*>(description, 24);
    if (region == nullptr) return;
    do {
        const auto texture = ogl_frame_field<std::uint32_t>(region, 32);
        const float rect_width = static_cast<float>(static_cast<double>(ogl_frame_field<std::int32_t>(region, 8)) * scale_x);
        const float rect_height = static_cast<float>(static_cast<double>(ogl_frame_field<std::int32_t>(region, 12)) * scale_y);
        const float rect_x = static_cast<float>(static_cast<double>(ogl_frame_field<std::int32_t>(region, 0)) * scale_x + x);
        const float rect_y = static_cast<float>(static_cast<double>(ogl_frame_field<std::int32_t>(region, 4)) * scale_y + y);
        const float bottom = rect_y + rect_height;
        const float right = rect_x + rect_width;
        const float u0 = ogl_frame_field<float>(region, 16);
        const float u1 = ogl_frame_field<float>(region, 20);
        const float v0 = ogl_frame_field<float>(region, 24);
        const float v1 = ogl_frame_field<float>(region, 28);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBegin(GL_POLYGON);
        glTexCoord2f(u0, v1);
        glVertex2f(rect_x, bottom);
        glTexCoord2f(u1, v1);
        glVertex2f(right, bottom);
        glTexCoord2f(u1, v0);
        glVertex2f(right, rect_y);
        glTexCoord2f(u0, v0);
        glVertex2f(rect_x, rect_y);
        glEnd();
        region = ogl_frame_field<void*>(region, 36);
    } while (region != nullptr);
}

}

// === src/graphics/ogl_named_resource_empty.cpp ===
namespace nr::graphics {
namespace {

void write_empty_region(void* object, void* region, std::int32_t width, std::int32_t height,
    std::uint32_t columns, std::uint32_t rows) {
    ogl_frame_field<std::uint8_t>(object, 0x119) = 1;
    ogl_frame_field<float>(region, 0) = 0.0f;
    ogl_frame_field<float>(region, 4) = static_cast<float>((static_cast<double>(ogl_upload_one_100653d0) / static_cast<std::int32_t>(columns)) * width);
    ogl_frame_field<float>(region, 8) = 0.0f;
    ogl_frame_field<float>(region, 12) = static_cast<float>((static_cast<double>(ogl_upload_one_100653d0) / static_cast<std::int32_t>(rows)) * height);
    ogl_frame_field<float>(region, 16) = 0.0f;
    ogl_frame_field<float>(region, 20) = 0.0f;
    ogl_frame_field<float>(region, 24) = static_cast<float>(width);
    ogl_frame_field<float>(region, 28) = static_cast<float>(height);
}

}

// rend_ogl.dll 1002FE80, 251 bytes.
std::uint32_t __fastcall create_ogl_empty_resource_1002fe80(void* object, void*, std::int32_t width, std::int32_t height) {
    void* allocation;
    std::uint32_t internal;
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    if (map_ogl_named_resource_format_1002efe0((alpha != 0) + 6, alpha,
            reinterpret_cast<std::uint32_t*>(&allocation), &internal) != 1) return 0;
    ogl_frame_field<std::uint32_t>(object, 0x10c) = 1;
    std::uint32_t columns = 0;
    std::uint32_t rows = 0;
    const auto textures = build_ogl_named_texture_1002f040(object, nullptr, nullptr, 0, 0,
        width, height, static_cast<GLint>(reinterpret_cast<std::uintptr_t>(allocation)), internal, &columns, &rows, 0);
    ogl_frame_field<std::uint32_t>(object, 0x115) = textures;
    ogl_frame_field<std::uint32_t>(object, 0x11a) = rows;
    if (textures == 0) return 0;
    const auto allocated = ogl_mem_allocate_10057d0e(&allocation, 32);
    auto* region = allocated != 0 ? allocation : nullptr;
    ogl_frame_field<void*>(object, 0x111) = region;
    if (region == nullptr) return 0;
    write_empty_region(object, region, width, height, columns, rows);
    return 1;
}

}

// === src/graphics/ogl_named_resource_draw.cpp ===
namespace nr::graphics {

// rend_ogl.dll 10030570, 257 bytes. Five interface words are unused, but the native method pops all eleven words.
void __fastcall draw_ogl_compact_resource_10030570(void* object, void*, std::uint32_t index,
    float x, float y, std::uint32_t color, float scale_x, float scale_y,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    auto* regions = ogl_frame_field<void*>(object, 0x111);
    auto* region = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(regions) + (index << 5));
    x -= scale_x * ogl_frame_field<float>(region, 16);
    y -= scale_y * ogl_frame_field<float>(region, 20);
    const float draw_width = scale_x * ogl_frame_field<float>(region, 24);
    const float draw_height = scale_y * ogl_frame_field<float>(region, 28);
    glColor4ub(static_cast<GLubyte>(color >> 16), static_cast<GLubyte>(color >> 8),
        static_cast<GLubyte>(color), static_cast<GLubyte>(color >> 24));
    auto* textures = ogl_frame_field<void*>(object, 0x115);
    const auto texture = ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(textures) + index * 4u), 0);
    glBindTexture(GL_TEXTURE_2D, texture);
    const float u0 = ogl_frame_field<float>(region, 0);
    const float u1 = ogl_frame_field<float>(region, 4);
    const float v0 = ogl_frame_field<float>(region, 8);
    const float v1 = ogl_frame_field<float>(region, 12);
    const float bottom = draw_height + y;
    const float right = draw_width + x;
    glBegin(GL_POLYGON);
    glTexCoord2f(u0, v1);
    glVertex2f(x, bottom);
    glTexCoord2f(u1, v1);
    glVertex2f(right, bottom);
    glTexCoord2f(u1, v0);
    glVertex2f(right, y);
    glTexCoord2f(u0, v0);
    glVertex2f(x, y);
    glEnd();
}

}

// === src/graphics/ogl_named_region_texture.cpp ===
namespace nr::graphics {
namespace {

void write_region_coordinates(void* node, std::uint32_t texture, std::uint32_t columns, std::uint32_t rows,
    std::uint32_t left, std::uint32_t top, std::uint32_t y, std::uint32_t width, std::uint32_t height) {
    ogl_frame_field<std::uint32_t>(node, 32) = texture;
    const auto x = ogl_frame_field<std::uint32_t>(node, 0);
    const double inv_cols = static_cast<double>(ogl_upload_one_100653d0) / static_cast<std::int32_t>(columns);
    const double inv_rows = static_cast<double>(ogl_upload_one_100653d0) / static_cast<std::int32_t>(rows);
    ogl_frame_field<float>(node, 16) = static_cast<float>(static_cast<std::int32_t>(x - left) * inv_cols);
    ogl_frame_field<float>(node, 24) = static_cast<float>(static_cast<std::int32_t>(y - top) * inv_rows);
    ogl_frame_field<float>(node, 20) = static_cast<float>(static_cast<std::int32_t>(width - left + x) * inv_cols);
    ogl_frame_field<float>(node, 28) = static_cast<float>(static_cast<std::int32_t>(height - top + y) * inv_rows);
}

}

// rend_ogl.dll 10030B90, 461 bytes. Retain the native texture slot and captured region count.
std::uint32_t __fastcall build_ogl_region_texture_10030b90(void* object, void*, void* description,
    void* rectangle, GLint internal, GLenum external) {
    auto* area = *reinterpret_cast<void* volatile*>(&rectangle);
    const auto captured_internal = *reinterpret_cast<volatile GLint*>(&internal);
    const auto height = ogl_frame_field<std::int32_t>(area, 12);
    std::uint32_t columns = 0;
    std::uint32_t rows = 0;
    const auto captured_external = *reinterpret_cast<volatile GLenum*>(&external);
    const auto width = ogl_frame_field<std::int32_t>(area, 8);
    if (probe_ogl_named_resource_shape_1002ef00(width, height, captured_internal, captured_external, &columns, &rows) != 1) return 0;
    const auto build_height = ogl_frame_field<std::int32_t>(area, 12);
    const auto build_width = ogl_frame_field<std::int32_t>(area, 8);
    const auto build_y = ogl_frame_field<std::int32_t>(area, 4);
    const auto build_x = ogl_frame_field<std::int32_t>(area, 0);
    auto* source = *reinterpret_cast<void* volatile*>(&description);
    const auto texture = build_ogl_named_texture_1002f040(object, nullptr, source, build_x, build_y,
        build_width, build_height, captured_internal, captured_external, &columns, &rows, 0);
    if (texture == 0) return 0;
    const auto slot = ogl_frame_field<std::uint32_t>(object, 0x115);
    if (static_cast<std::int32_t>(slot) >= 64) return 0;
    auto* table = ogl_frame_field<void*>(object, 0x119);
    ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(table) + slot * 4u), 0) = texture;
    const auto next_slot = ogl_frame_field<std::uint32_t>(object, 0x115) + 1u;
    auto count = ogl_frame_field<std::uint32_t>(object, 0x10c);
    ogl_frame_field<std::uint32_t>(object, 0x115) = next_slot;
    if (static_cast<std::int32_t>(count) <= 0) return 1;
    auto cursor = reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + 24u;
    *reinterpret_cast<volatile std::uintptr_t*>(&description) = cursor;
    do {
        auto* node = ogl_frame_field<void*>(reinterpret_cast<void*>(cursor), 0);
        if (node != nullptr) {
            auto left = ogl_frame_field<std::uint32_t>(area, 0);
            *reinterpret_cast<volatile std::uint32_t*>(&external) = left;
            do {
                const auto x = ogl_frame_field<std::uint32_t>(node, 0);
                if (static_cast<std::int32_t>(x) >= static_cast<std::int32_t>(left)) {
                    const auto y = ogl_frame_field<std::uint32_t>(node, 4);
                    const auto top = ogl_frame_field<std::uint32_t>(area, 4);
                    *reinterpret_cast<volatile std::uint32_t*>(&internal) = top;
                    if (static_cast<std::int32_t>(y) >= static_cast<std::int32_t>(top)) {
                        const auto node_width = ogl_frame_field<std::uint32_t>(node, 8);
                        const auto area_width = ogl_frame_field<std::uint32_t>(area, 8);
                        if (static_cast<std::int32_t>(x + node_width) <= static_cast<std::int32_t>(area_width + left)) {
                            const auto node_height = ogl_frame_field<std::uint32_t>(node, 12);
                            const auto area_height = ogl_frame_field<std::uint32_t>(area, 12);
                            const auto saved_top = *reinterpret_cast<volatile std::uint32_t*>(&internal);
                            const auto saved_left = *reinterpret_cast<volatile std::uint32_t*>(&external);
                            left = saved_left;
                            if (static_cast<std::int32_t>(node_height + y) <= static_cast<std::int32_t>(area_height + saved_top))
                                write_region_coordinates(node, texture, columns, rows, saved_left, saved_top, y,
                                    node_width, node_height);
                            area = *reinterpret_cast<void* volatile*>(&rectangle);
                        }
                    }
                }
                node = ogl_frame_field<void*>(node, 0x24);
            } while (node != nullptr);
            cursor = *reinterpret_cast<volatile std::uintptr_t*>(&description);
        }
        cursor += 28u;
        --count;
        *reinterpret_cast<volatile std::uintptr_t*>(&description) = cursor;
    } while (count != 0);
    return 1;
}

}

// === src/graphics/ogl_named_resource_split.cpp ===
namespace nr::graphics {
namespace {

void initialize_region(void* output, const void* input) {
    const auto* in = static_cast<const std::int16_t*>(input);
    ogl_frame_field<float>(output, 0) = static_cast<float>(in[4]);
    ogl_frame_field<float>(output, 4) = static_cast<float>(in[5]);
    ogl_frame_field<float>(output, 8) = static_cast<float>(in[0]);
    ogl_frame_field<float>(output, 12) = static_cast<float>(in[1]);
    ogl_frame_field<std::int32_t>(output, 16) = in[2];
    ogl_frame_field<std::int32_t>(output, 20) = in[3];
}

void copy_texture_words(void* output, const void* input, std::uint32_t bytes) {
    std::memcpy(output, input, bytes);
}

}

// rend_ogl.dll 10030760, 1066 bytes. Keep native partial allocations and the bounded split worklist.
std::uint32_t __fastcall populate_ogl_split_resource_10030760(void* object, void*, void* input) {
    auto* initial = *reinterpret_cast<void* volatile*>(&input);
    const auto count = ogl_frame_field<std::uint32_t>(initial, 20);
    auto* surface = ogl_frame_field<void*>(initial, 12);
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    const auto kind = ogl_frame_field<std::int32_t>(surface, 0);
    void* final_memory = object;
    ogl_frame_field<std::uint32_t>(object, 0x10c) = count;
    std::uint32_t internal;
    std::uint32_t external;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &internal, &external) != 1) return 0;
    std::uint32_t allocation_word;
    void* regions = nullptr;
    if (ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&allocation_word), count * 28u + 4u) != 0) {
        const auto memory = *reinterpret_cast<volatile std::uint32_t*>(&allocation_word);
        if (memory != 0) {
            ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(memory), 0) = count;
            regions = reinterpret_cast<void*>(memory + 4u);
            if (static_cast<std::int32_t>(count - 1u) >= 0) {
                auto* current = static_cast<std::uint8_t*>(regions);
                for (std::uint32_t remaining = count; remaining != 0; --remaining, current += 28) {
                    ogl_frame_field<std::uint32_t>(current, 0) = 0;
                    ogl_frame_field<std::uint32_t>(current, 4) = 0;
                    ogl_frame_field<std::uint32_t>(current, 8) = 0;
                    ogl_frame_field<std::uint32_t>(current, 12) = 0;
                    ogl_frame_field<std::uint32_t>(current, 24) = 0;
                }
            }
        }
    }
    ogl_frame_field<void*>(object, 0x111) = regions;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&allocation_word), 256);
    const auto scratch = *reinterpret_cast<volatile std::uint32_t*>(&allocation_word);
    regions = ogl_frame_field<void*>(object, 0x111);
    const auto textures = (0u - static_cast<std::uint32_t>(allocated != 0)) & scratch;
    ogl_frame_field<std::uint32_t>(object, 0x119) = textures;
    if (regions == nullptr || textures == 0) return 0;
    const auto first_count = ogl_frame_field<std::int32_t>(object, 0x10c);
    *reinterpret_cast<volatile std::uint32_t*>(&allocation_word) = 0;
    if (first_count > 0) {
        std::uint32_t region_offset = 0;
        std::uint32_t record_offset = 0;
        for (;;) {
            auto* records = ogl_frame_field<std::uint8_t*>(input, 8);
            auto* record = records + record_offset;
            initialize_region(static_cast<std::uint8_t*>(regions) + region_offset, record);
            void* node_memory;
            void* node = nullptr;
            if (ogl_mem_allocate_10057d0e(&node_memory, 40) != 0) {
                node = *reinterpret_cast<void* volatile*>(&node_memory);
                if (node != nullptr) {
                    for (std::uint32_t offset = 0; offset != 40; offset += 4) ogl_frame_field<std::uint32_t>(node, offset) = 0;
                }
            }
            regions = ogl_frame_field<void*>(object, 0x111);
            ogl_frame_field<void*>(regions, region_offset + 24u) = node;
            if (node == nullptr) return 0;
            ogl_frame_field<std::int32_t>(node, 0) = ogl_frame_field<std::int16_t>(record, 0);
            region_offset += 28u;
            ogl_frame_field<std::int32_t>(node, 4) = ogl_frame_field<std::int16_t>(record, 2);
            ogl_frame_field<std::int32_t>(node, 8) = ogl_frame_field<std::int16_t>(record, 4);
            ogl_frame_field<std::int32_t>(node, 12) = ogl_frame_field<std::int16_t>(record, 6);
            ogl_frame_field<std::uint32_t>(node, 36) = 0;
            const auto next = *reinterpret_cast<volatile std::uint32_t*>(&allocation_word) + 1u;
            record_offset += 12u;
            const auto limit = ogl_frame_field<std::int32_t>(object, 0x10c);
            *reinterpret_cast<volatile std::uint32_t*>(&allocation_word) = next;
            if (static_cast<std::int32_t>(next) >= limit) break;
        }
    }
    struct Worklist { const void* volatile table; std::uint32_t rectangles[256]; volatile std::uint32_t pending; } work;
    NR_ASSERT_LAYOUT_32((sizeof(Worklist) == 1032), "");
    NR_ASSERT_LAYOUT_32((offsetof(Worklist, rectangles) == 4 && offsetof(Worklist, pending) == 1028), "");
    auto* rectangles = work.rectangles;
    ogl_frame_field<std::uint32_t>(rectangles, 0) = 0;
    work.table = ogl_named_resource_table_10066e50;
    const auto width = ogl_frame_field<std::uint32_t>(surface, 4);
    const auto height = ogl_frame_field<std::uint32_t>(surface, 8);
    ogl_frame_field<std::uint32_t>(rectangles, 4) = 0;
    ogl_frame_field<std::uint32_t>(rectangles, 8) = width;
    ogl_frame_field<std::uint32_t>(rectangles, 12) = height;
    work.pending = 1;
    do {
        const auto index = work.pending - 1u;
        const auto target = *reinterpret_cast<volatile std::uint32_t*>(&internal);
        work.pending = index;
        auto* rectangle = reinterpret_cast<std::uint8_t*>(rectangles) + (index << 4);
        const auto source = *reinterpret_cast<volatile std::uint32_t*>(&external);
        if (build_ogl_region_texture_10030b90(object, nullptr, surface, rectangle, static_cast<GLint>(target), source) != 1) {
            const auto columns = ogl_frame_field<std::int32_t>(rectangle, 8);
            if (columns < 2 && ogl_frame_field<std::int32_t>(rectangle, 12) < 2) return 0;
            const auto rows = ogl_frame_field<std::int32_t>(rectangle, 12);
            std::uint32_t x, y, first_width, first_height, second_x, second_y, second_width, second_height;
            if (rows > columns) {
                const auto exponent = lookup_ogl_named_resource_exponent_10010410(rows);
                const auto origin = ogl_frame_field<std::uint32_t>(rectangle, 4);
                const auto split = 1u << ((static_cast<std::uint32_t>(exponent) - 1u) & 31u);
                if (split_ogl_named_regions_y_10030eb0(object, nullptr, static_cast<std::int32_t>(origin + split)) != 1) return 0;
                y = ogl_frame_field<std::uint32_t>(rectangle, 4);
                x = ogl_frame_field<std::uint32_t>(rectangle, 0);
                first_width = ogl_frame_field<std::uint32_t>(rectangle, 8);
                const auto remainder = ogl_frame_field<std::uint32_t>(rectangle, 12);
                first_height = split;
                second_x = x; second_y = y + split; second_width = first_width; second_height = remainder - split;
            } else {
                const auto exponent = lookup_ogl_named_resource_exponent_10010410(columns);
                const auto origin = ogl_frame_field<std::uint32_t>(rectangle, 0);
                const auto split = 1u << ((static_cast<std::uint32_t>(exponent) - 1u) & 31u);
                if (split_ogl_named_regions_x_10030da0(object, nullptr, static_cast<std::int32_t>(origin + split)) != 1) return 0;
                x = ogl_frame_field<std::uint32_t>(rectangle, 0);
                y = ogl_frame_field<std::uint32_t>(rectangle, 4);
                first_height = ogl_frame_field<std::uint32_t>(rectangle, 12);
                const auto remainder = ogl_frame_field<std::uint32_t>(rectangle, 8);
                first_width = split;
                second_x = x + split; second_y = y; second_width = remainder - split; second_height = first_height;
            }
            auto position = work.pending;
            if (static_cast<std::int32_t>(position) >= 64) return 0;
            auto* first = reinterpret_cast<std::uint8_t*>(rectangles) + (position << 4);
            ogl_frame_field<std::uint32_t>(first, 0) = x;
            ogl_frame_field<std::uint32_t>(first, 4) = y;
            ogl_frame_field<std::uint32_t>(first, 8) = first_width;
            ogl_frame_field<std::uint32_t>(first, 12) = first_height;
            position = work.pending + 1u;
            work.pending = position;
            if (static_cast<std::int32_t>(position) >= 64) return 0;
            auto* second = reinterpret_cast<std::uint8_t*>(rectangles) + (position << 4);
            ogl_frame_field<std::uint32_t>(second, 0) = second_x;
            ogl_frame_field<std::uint32_t>(second, 4) = second_y;
            ogl_frame_field<std::uint32_t>(second, 8) = second_width;
            ogl_frame_field<std::uint32_t>(second, 12) = second_height;
            work.pending = work.pending + 1u;
        }
    } while (work.pending != 0);
    const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x115) << 2;
    if (ogl_mem_allocate_10057d0e(&final_memory, bytes) == 0) return 0;
    auto* replacement = *reinterpret_cast<void* volatile*>(&final_memory);
    if (replacement == nullptr) return 0;
    const auto copy_bytes = ogl_frame_field<std::uint32_t>(object, 0x115) << 2;
    auto* previous = ogl_frame_field<void*>(object, 0x119);
    copy_texture_words(replacement, previous, copy_bytes);
    if (previous != nullptr) ogl_mem_free_10057d08(previous);
    ogl_frame_field<void*>(object, 0x119) = replacement;
    return ready_ogl_named_regions_10030d60(object);
}

}

// === src/graphics/ogl_named_cache_lifecycle.cpp ===
namespace nr::graphics {

std::uint8_t ogl_named_cache_shutdown_guard_1016d978[1]{};

// rend_ogl.dll 1002E8D0, 10 bytes. Initialize the cache before registering cleanup.
void __cdecl initialize_ogl_named_cache_lifecycle_1002e8d0() {
    initialize_ogl_named_resource_cache_1002e8e0();
    register_ogl_named_cache_exit_1002e910();
}

// rend_ogl.dll 1002E910, 12 bytes. Register the real guarded finalizer with the canonical CRT.
std::int32_t __cdecl register_ogl_named_cache_exit_1002e910() {
    return register_ogl_exit_callback_100595d3(destroy_ogl_named_cache_1002e920);
}

// rend_ogl.dll 1002E920, 140 bytes. Capture the root before setting the actual shutdown guard.
void __cdecl destroy_ogl_named_cache_1002e920() {
    const auto guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_shutdown_guard_1016d978, 0);
    if ((guard & 1) != 0) return;
    auto* root = ogl_frame_field<void*>(ogl_named_resource_cache_1016d990, 12);
    ogl_frame_field<std::uint8_t>(ogl_named_cache_shutdown_guard_1016d978, 0) = guard | 1;
    if (root != nullptr) {
        auto* left = ogl_frame_field<void*>(root, 8);
        if (left != nullptr) clear_ogl_named_subtree_10031690(ogl_named_resource_cache_1016d990, nullptr, left);
        auto* right = ogl_frame_field<void*>(root, 12);
        ogl_frame_field<std::uint32_t>(root, 8) = 0;
        if (right != nullptr) clear_ogl_named_subtree_10031690(ogl_named_resource_cache_1016d990, nullptr, right);
        ogl_frame_field<std::uint32_t>(root, 12) = 0;
        get_ogl_named_cache_allocator_10031750();
        const auto allocator_guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
        if ((allocator_guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = allocator_guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
        ogl_mem_free_10057d08(root);
    }
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 12) = 0;
    ogl_frame_field<std::uint32_t>(ogl_named_resource_cache_1016d990, 0) = 0;
}

// rend_ogl.dll 10031690, 139 bytes. Retain recursive order and the guard reload after registration.
void __fastcall clear_ogl_named_subtree_10031690(void* cache, void*, void* node) {
    auto* current = *reinterpret_cast<void* volatile*>(&node);
    if (current == nullptr) return;
    auto* left = ogl_frame_field<void*>(current, 8);
    if (left != nullptr) clear_ogl_named_subtree_10031690(cache, nullptr, left);
    auto* right = ogl_frame_field<void*>(current, 12);
    ogl_frame_field<std::uint32_t>(current, 8) = 0;
    if (right != nullptr) clear_ogl_named_subtree_10031690(cache, nullptr, right);
    auto guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
    ogl_frame_field<std::uint32_t>(current, 12) = 0;
    if ((guard & 1) == 0) {
        ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = guard | 1;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        guard = ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset);
        if ((guard & 1) == 0) {
            ogl_frame_field<std::uint8_t>(ogl_named_cache_allocator_1018ee60, ogl_named_cache_guard_offset) = guard | 1;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(current);
    const auto count = ogl_frame_field<std::uint32_t>(cache, 0);
    ogl_frame_field<std::uint32_t>(cache, 0) = count - 1u;
}

}
