#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "renderer_appearance.h"

#include <cstring>

// === src/graphics/renderer_appearance_lifetime.cpp ===
namespace nr2003::menus {

// Main 005DED30..005DEDC0, 145 bytes. Keep integer bit stores and the interleaved clear order.
void* __fastcall initialize_appearance_005ded30(void* object) {
    initialize_renderer_object_005d8c00(object);
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    for (std::uint32_t index = 0; index != 3; ++index)
        words[0x90 / 4 + index] = 0x3f800000u;
    for (std::uint32_t index = 0x0c / 4; index != 0x28 / 4; ++index)
        words[index] = 0;
    for (std::uint32_t index = 0x70 / 4; index != 0x84 / 4; ++index)
        words[index] = 0;
    words[0x84 / 4] = 0x3ff00000u;
    words[0x88 / 4] = 0;
    words[0x8c / 4] = 0xffffffffu;
    static_cast<volatile std::uint8_t*>(object)[0x9c] = 0;
    words[0] = nr::platform::ptr_to_u32(appearance_table_006f88e8);
    for (std::uint32_t index = 0x40 / 4; index != 0x58 / 4; index += 2) {
        words[index - 6] = 0;
        words[index - 5] = 0;
        words[index] = 0;
        words[index + 1] = 0;
        words[index + 6] = 0;
        words[index + 7] = 0;
    }
    return object;
}

// Main 005DF040..005DF0A9, 106 bytes. Capture the first reference before publishing the table.
// Keep the release import live across callbacks.
#pragma optimize("", off)
void __fastcall dispose_appearance_005df040(void* object) {
    auto* const words = static_cast<volatile std::uint32_t*>(object);
    auto* const first = reinterpret_cast<PersistentObject*>(words[0x0c / 4]);
    words[0] = nr::platform::ptr_to_u32(appearance_table_006f88e8);
    PersistentObject::release(first);
    for (std::uint32_t index = 0x10 / 4; index != 0x28 / 4; ++index)
        PersistentObject::release(reinterpret_cast<PersistentObject*>(words[index]));
    for (std::uint32_t index = 0x0c / 4; index != 0x28 / 4; ++index)
        words[index] = 0;
    dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)

// NR2003.exe 0x005e43b0. See docs/graphics.md.
void* __fastcall destroy_appearance_005e43b0(void* object, void*, std::uint32_t flags) {
    dispose_appearance_005df040(object);
    if ((flags & 1u) != 0 && object != nullptr) {
        _memFree(object);
    }
    return object;
}

// NR2003.exe 0x005d8770. See docs/graphics.md.
void* __cdecl create_appearance_005d8770() {
    void* allocation = nullptr;
    if (static_cast<int>(_memAlloc(&allocation, 0x9du)) != 0 && allocation != nullptr) {
        auto* const appearance = initialize_appearance_005ded30(allocation);
        if (appearance != nullptr) {
            ++*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(appearance) + 4);
        }
        return appearance;
    }
    return nullptr;
}

}
#pragma optimize("", on)

// === src/graphics/renderer_appearance_access.cpp ===
namespace nr2003::menus {

static const char appearance_text_0075515c[] = "AppearanceDescriptor";

// NR2003.exe 0x005e43a0. See docs/graphics.md.
const char* __fastcall appearance_name_005e43a0(void*) {
    return appearance_text_0075515c;
}

}

// === src/graphics/renderer_appearance_graph.cpp ===
namespace nr2003::menus {

static const char appearance_text_00754b80[] = "%sBase Texture:\n";
static const char appearance_text_00754b94[] = "%sDetail Texture:\n";
static const char appearance_text_00754ba8[] = "%sLight Map:\n";
static const char appearance_text_00754bb8[] = "%sBump Map:\n";
static const char appearance_text_00754bc8[] = "%sEnvironment Map:\n";
static const char appearance_text_00754bdc[] = "%sSpecular Map:\n";
static const char appearance_text_00754bf0[] = "%sMorph Texture:\n";
static const char appearance_text_00754c04[] = "%sambient = %f, %f, %f\n";
static const char appearance_text_00754c1c[] = "%sdiffuse = %f, %f, %f\n";
static const char appearance_text_00754c34[] = "%sspecular = %f, %f, %f\n";
static const char appearance_text_00754c50[] = "%sshinyness = %f\n";
static const char appearance_text_00754c64[] = "%sreflectivity = %f\n";
static const char appearance_text_00754c7c[] = "%sopacity = %f\n";
static const char appearance_text_00754c8c[] = "%senvmap_index = %f\n";
static const char appearance_text_00754ca4[] = "%sforced_bumpmap = %d\n";
static const char appearance_text_00754cbc[] = "%sEMBM_TexCoordScale = %f\n";
static const char appearance_text_00754cd8[] = "%sEMBM_NormalScale = %f\n";
static const char appearance_text_00754cf4[] = "%sEMBM_LuminosityScale = %f\n";

// NR2003.exe 0x005df260. See docs/graphics.md.
void __fastcall describe_appearance_005df260(void* object, void* edx, void* context) {
    void* scope = nullptr;
    begin_renderer_description_005d8b90(&scope, edx, context, object);

    const auto* const appearance = static_cast<const RendererAppearance*>(object);
    const auto* const indent = static_cast<const char*>(context) + 4;
    void* const textures[7] = {
        appearance->base_texture,
        appearance->detail_texture,
        appearance->light_map,
        appearance->bump_map,
        appearance->environment_map,
        appearance->specular_map,
        appearance->morph_texture,
    };
    const char* const texture_formats[7] = {
        appearance_text_00754b80,
        appearance_text_00754b94,
        appearance_text_00754ba8,
        appearance_text_00754bb8,
        appearance_text_00754bc8,
        appearance_text_00754bdc,
        appearance_text_00754bf0,
    };

    using DescribeChild = void(__thiscall*)(void*, void*);
    for (std::uint32_t i = 0; i != 7; ++i) {
        if (textures[i] == nullptr) {
            continue;
        }
        renderer_diagnostic_006c75a5(texture_formats[i], indent);
        const auto table = *static_cast<void***>(textures[i]);
        reinterpret_cast<DescribeChild>(table[3])(textures[i], context);
    }

    renderer_diagnostic_006c75a5(appearance_text_00754c04, indent,
        appearance->ambient[0], appearance->ambient[1], appearance->ambient[2]);
    renderer_diagnostic_006c75a5(appearance_text_00754c1c, indent,
        appearance->diffuse[0], appearance->diffuse[1], appearance->diffuse[2]);
    renderer_diagnostic_006c75a5(appearance_text_00754c34, indent,
        appearance->specular[0], appearance->specular[1], appearance->specular[2]);
    renderer_diagnostic_006c75a5(appearance_text_00754c50, indent, appearance->shininess);
    renderer_diagnostic_006c75a5(appearance_text_00754c64, indent, appearance->reflectivity);
    renderer_diagnostic_006c75a5(appearance_text_00754c7c, indent, appearance->opacity);
    // Stock pushes only the 32-bit environment_index word for %f.
    renderer_diagnostic_006c75a5(appearance_text_00754c8c, indent, appearance->environment_index);
    renderer_diagnostic_006c75a5(appearance_text_00754ca4, indent,
        static_cast<std::uint32_t>(appearance->forced_bumpmap));
    renderer_diagnostic_006c75a5(appearance_text_00754cbc, indent,
        static_cast<double>(appearance->embm_texcoord_scale));
    renderer_diagnostic_006c75a5(appearance_text_00754cd8, indent,
        static_cast<double>(appearance->embm_normal_scale));
    renderer_diagnostic_006c75a5(appearance_text_00754cf4, indent,
        static_cast<double>(appearance->embm_luminosity_scale));

    end_renderer_description_005d8be0(&scope);
}

// Main 005DF4A0..005DF52B, 140 bytes. Keep both callback result words and the outgoing EDX chain.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall query_appearance_005df4a0(
    void* object, void* inherited_edx, void* context) {
    using Query = std::uint64_t (__fastcall*)(void*, void*, void*);
    union QueryPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    };
    auto* const graph = context;
    auto* const input = static_cast<volatile std::uint32_t*>(object);
    const auto graph_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto query_graph = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(graph_table)[2]);
    QueryPacket packet;
    packet.registers = query_graph(graph, inherited_edx, object);
    auto result = packet.words.eax;
    auto live_edx = packet.words.edx;
    for (std::uint32_t index = 0; result == 0 && index != 7; ++index) {
        const auto child = input[0x0c / 4 + index];
        if (child != 0) {
            const auto table = *reinterpret_cast<volatile std::uint32_t*>(child);
            const auto query = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(table)[4]);
            const auto argument_edx = (index & 1) == 0 ? table : live_edx;
            packet.registers = query(reinterpret_cast<void*>(child), reinterpret_cast<void*>(argument_edx), graph);
            result = packet.words.eax;
            live_edx = packet.words.edx;
        }
    }
    // shortcut: EDX depends on this compiler tail.
    // Recheck the maps after compiler or flag changes.
    packet.words.eax = result;
    packet.words.edx = live_edx;
    return static_cast<std::uint32_t>(*static_cast<volatile std::uint64_t*>(&packet.registers));
}
#pragma optimize("", on)

// Main 005DF530..005DF57F, 80 bytes. Reuse a graph entry or register a successful appearance copy.
#pragma optimize("", off)
__declspec(noinline) void* __fastcall copy_appearance_graph_005df530(void* object, void* inherited_edx, void* context) {
    using Lookup = void* (__fastcall*)(void*, void*, void*);
    using Insert = void (__fastcall*)(void*, void*, void*, void*);
    auto* const graph = context;
    const auto lookup_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto lookup = reinterpret_cast<Lookup>(reinterpret_cast<volatile std::uint32_t*>(lookup_table)[3]);
    if (auto* const existing = lookup(graph, inherited_edx, object)) return existing;
    auto* const copy = create_appearance_005d8770();
    if (copy == nullptr) return nullptr;
    if (!copy_appearance_data_005df0b0(object, nullptr, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    const auto insert_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto insert = reinterpret_cast<Insert>(reinterpret_cast<volatile std::uint32_t*>(insert_table)[2]);
    insert(graph, reinterpret_cast<void*>(insert_table), object, copy);
    return copy;
}
#pragma optimize("", on)

// NR2003.exe 0x005df0b0. See docs/graphics.md.
bool __fastcall copy_appearance_data_005df0b0(void* source, void* edx, void* destination, void* graph) {
    bool ok = copy_renderer_object_data_005d8cf0(source, edx, destination, graph);
    if (!ok) {
        return false;
    }

    const auto* const input = static_cast<const RendererAppearance*>(source);
    auto* const output = static_cast<RendererAppearance*>(destination);
    std::memcpy(output->ambient, input->ambient, sizeof(output->ambient));
    std::memcpy(output->diffuse, input->diffuse, sizeof(output->diffuse));
    std::memcpy(output->specular, input->specular, sizeof(output->specular));
    output->shininess = input->shininess;
    output->reflectivity = input->reflectivity;
    output->opacity = input->opacity;
    output->unknown_88 = input->unknown_88;

    using CloneChild = void*(__thiscall*)(void*, void*);
    auto* const input_textures = reinterpret_cast<void* const*>(static_cast<const std::uint8_t*>(source) + 0x0c);
    auto* const output_textures = reinterpret_cast<void**>(static_cast<std::uint8_t*>(destination) + 0x0c);
    for (std::uint32_t i = 0; i != 7; ++i) {
        void* const child = input_textures[i];
        if (child == nullptr || (i != 0 && !ok)) {
            continue;
        }
        const auto table = *static_cast<void***>(child);
        void* const cloned = reinterpret_cast<CloneChild>(table[5])(child, graph);
        output_textures[i] = cloned;
        if (cloned == nullptr) {
            ok = false;
        }
    }

    output->environment_index = input->environment_index;
    output->embm_texcoord_scale = input->embm_texcoord_scale;
    output->embm_normal_scale = input->embm_normal_scale;
    output->embm_luminosity_scale = input->embm_luminosity_scale;
    output->forced_bumpmap = input->forced_bumpmap;
    return ok;
}

}
#pragma optimize("", on)

// === src/graphics/renderer_appearance_tables.cpp ===
namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* appearance_table_006f88e8[6] = {
    reinterpret_cast<void*>(archive_appearance_005e2df0),
    reinterpret_cast<void*>(appearance_name_005e43a0),
    reinterpret_cast<void*>(destroy_appearance_005e43b0),
    reinterpret_cast<void*>(describe_appearance_005df260),
    reinterpret_cast<void*>(query_appearance_005df4a0),
    reinterpret_cast<void*>(copy_appearance_graph_005df530)
};

NR_ASSERT_LAYOUT_32((sizeof(appearance_table_006f88e8) == 24), "");

}
