#include "ogl_material_lifetime.h"
namespace nr::graphics {

alignas(4) std::uint8_t ogl_material_cache_100dc384[0x14]{};
alignas(4) std::uint8_t ogl_material_allocator_1018ef80[0x1a]{};

namespace {

volatile std::uint8_t material_cache_exit_guard_100dc2e8;

template<class T>
volatile T& field(void* object, unsigned offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}

bool registerMaterialAllocatorExit() {
    auto& guard = field<std::uint8_t>(ogl_material_allocator_1018ef80, 0x19);
    const auto captured = guard;
    if (captured & 1u) {
        return false;
    }
    guard = captured | 1u;
    register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    return true;
}

void clearMaterialChildren(void* tree, void* node);

// 1002E710 frees children before their parent and decrements the tree count.
void clearMaterialBranch(void* tree, void* node) {
    if (!node) {
        return;
    }
    clearMaterialChildren(tree, node);
    if (registerMaterialAllocatorExit()) {
        registerMaterialAllocatorExit();
    }
    ogl_mem_free_10057d08(node);
    auto& count = field<std::uint32_t>(tree, 0);
    count = count - 1u;
}

void clearMaterialChildren(void* tree, void* node) {
    clearMaterialBranch(tree, field<void*>(node, 8));
    auto* const right = field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    clearMaterialBranch(tree, right);
    field<void*>(node, 12) = nullptr;
}

// 100262F0 is a one-shot cache teardown.
void __cdecl destroyMaterialCache_100262f0() {
    const auto guard = material_cache_exit_guard_100dc2e8;
    if (guard & 1u) {
        return;
    }
    auto* const tree = ogl_material_cache_100dc384;
    auto& root = field<void*>(tree, 12);
    auto* const node = root;
    material_cache_exit_guard_100dc2e8 = guard | 1u;
    if (node) {
        clearMaterialChildren(tree, node);
        get_ogl_material_allocator_1002e7a0();
        registerMaterialAllocatorExit();
        ogl_mem_free_10057d08(node);
    }
    root = nullptr;
    field<std::uint32_t>(tree, 0) = 0;
}

constexpr unsigned materialTextureViewOffset = 0x34;
constexpr unsigned materialLinkOffset = 0x08;
constexpr unsigned primaryTextureOffset = 0x0c;
constexpr unsigned secondaryTextureOffset = 0x14;
constexpr unsigned filteredTextureOffset = 0x1c;
constexpr unsigned auxiliaryOffset = 0x5c;

using ReferenceMethod = void (__thiscall*)(void*);
using TextureFilter = std::uint8_t (__cdecl*)(std::uint32_t);

template<class Method>
Method materialMethod(void* view, unsigned slot) {
    return field<Method>(field<void*>(view, 0), slot * sizeof(void*));
}

void* rootFromTextureView(void* view) {
    return static_cast<std::uint8_t*>(view) - materialTextureViewOffset;
}

void storeRetainedTexture(void* volatile& slot, void* replacement) {
    if (auto* const old = slot) {
        auto* const link = static_cast<std::uint8_t*>(old) + materialLinkOffset;
        materialMethod<ReferenceMethod>(link, 1)(link);
    }
    slot = replacement;
}

std::uint32_t replaceMaterialTexture(void* volatile& slot, void* texture) {
    if (!texture || !slot) {
        return 0;
    }
    auto* const replacement = rootFromTextureView(texture);
    auto* const link = static_cast<std::uint8_t*>(replacement) + materialLinkOffset;
    materialMethod<ReferenceMethod>(link, 0)(link);
    storeRetainedTexture(slot, replacement);
    return 1;
}

std::uint32_t getMaterialTexture(void* root, void** output) {
    if (!root) {
        *output = nullptr;
        return 0;
    }
    auto* const texture = static_cast<std::uint8_t*>(root) + materialTextureViewOffset;
    const auto retain = materialMethod<ReferenceMethod>(texture, 0);
    *output = texture;
    retain(texture);
    return 1;
}

template<unsigned Slot>
void notifyMaterialTextures(void* material) {
    for (unsigned i = 0; i != 9; ++i) {
        if (auto* const texture = field<void*>(material, 0x38 + i * sizeof(void*))) {
            materialMethod<ReferenceMethod>(texture, Slot)(texture);
        }
    }
}

} // namespace

// 100262A0 initializes the sentinel at 100DC388 and registers teardown.
void __cdecl initialize_ogl_static_100262a0() {
    auto* const tree = ogl_material_cache_100dc384;
    field<void*>(tree, 8) = tree + 4;
    field<std::uint32_t>(tree, 0) = 0;
    field<std::uint32_t>(tree, 4) = 0;
    field<void*>(tree, 12) = nullptr;
    field<void*>(tree, 16) = nullptr;
    register_ogl_exit_callback_100595d3(destroyMaterialCache_100262f0);
}

// rend_ogl.dll 1002DCA0, 111 bytes; keep the native store order.
void* __fastcall construct_ogl_material_1002dca0(void* object, void*) {
    auto* words = static_cast<volatile std::uint32_t*>(object);
    words[1] = 1;
    words[2] = reinterpret_cast<std::uint32_t>(ogl_pool_table_1006597c);
    for (unsigned i = 3; i != 10; ++i) words[i] = 0;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x28) = 0;
    words[12] = 3;
    words[11] = reinterpret_cast<std::uint32_t>(ogl_pool_table_10065ef4);
    words[13] = reinterpret_cast<std::uint32_t>(ogl_material_property_base_table_100667a4);
    words[23] = 0;
    *reinterpret_cast<volatile std::uint8_t*>(static_cast<std::uint8_t*>(object) + 0x60) = 0;
    words[0] = reinterpret_cast<std::uint32_t>(ogl_material_table_10066760);
    words[2] = reinterpret_cast<std::uint32_t>(ogl_material_link_table_10066758);
    words[11] = reinterpret_cast<std::uint32_t>(ogl_material_shader_table_10066754);
    words[13] = reinterpret_cast<std::uint32_t>(ogl_material_property_table_1006673c);
    for (unsigned i = 14; i != 23; ++i) words[i] = 0;
    return object;
}
// 1002E7A0 returns the allocator with its guard at +0x19.
void* __cdecl get_ogl_material_allocator_1002e7a0() {
    registerMaterialAllocatorExit();
    return ogl_material_allocator_1018ef80;
}

void* __fastcall ogl_material_identity_10016c10(void* material) {
    return material;
}

std::uint32_t __fastcall set_ogl_material_texture_10028e70(void* view, void*, void* texture) {
    return replaceMaterialTexture(field<void*>(view, primaryTextureOffset), texture);
}

std::uint32_t __fastcall get_ogl_material_texture_10028ec0(void* view, void*, void** output) {
    return getMaterialTexture(field<void*>(view, primaryTextureOffset), output);
}

std::uint32_t __fastcall set_ogl_material_filtered_texture_10028ef0(
    void* view, void*, void* texture, std::uint32_t filterWord) {
    if (!texture) {
        return 0;
    }
    auto& slot = field<void*>(view, filteredTextureOffset);
    auto* const current = slot;
    if (!current && field<std::int32_t>(field<void*>(view, auxiliaryOffset - materialTextureViewOffset), 0xf0) < 0) {
        return 0;
    }
    auto& updated = field<std::uint8_t>(view, 0x2c);
    if (filterWord && !updated) {
        const auto filter = reinterpret_cast<TextureFilter>(filterWord);
        const auto* const key = reinterpret_cast<const volatile std::uint32_t*>(
            reinterpret_cast<std::uintptr_t>(current) + 0x54);
        if (!filter(*key)) {
            return 1;
        }
    }
    auto* const replacement = rootFromTextureView(texture);
    auto* const link = static_cast<std::uint8_t*>(replacement) + materialLinkOffset;
    const auto retain = materialMethod<ReferenceMethod>(link, 0);
    updated = 1;
    retain(link);
    storeRetainedTexture(slot, replacement);
    return 1;
}

std::uint32_t __fastcall get_ogl_material_filtered_texture_10028f60(void* view, void*, void** output) {
    return getMaterialTexture(field<void*>(view, filteredTextureOffset), output);
}

std::uint32_t __fastcall set_ogl_material_secondary_texture_10028f90(void* view, void*, void* texture) {
    return replaceMaterialTexture(field<void*>(view, secondaryTextureOffset), texture);
}

std::uint32_t __fastcall get_ogl_material_secondary_texture_10028fe0(void* view, void*, void** output) {
    return getMaterialTexture(field<void*>(view, secondaryTextureOffset), output);
}

void __fastcall update_ogl_material_texture_or_passes_1002b250(
    void* material, void*, void* texture, std::uint32_t argument, std::uint32_t) {
    if (texture) {
        auto* const view = static_cast<std::uint8_t*>(material) + materialTextureViewOffset;
        if (field<void*>(view, filteredTextureOffset)) {
            using SetTexture = std::uint32_t (__thiscall*)(void*, void*, std::uint32_t);
            materialMethod<SetTexture>(view, 2)(view, texture, argument);
        }
        return;
    }

    auto* auxiliary = field<void*>(material, auxiliaryOffset);
    if (field<std::int32_t>(auxiliary, 0x1c) <= 0) {
        return;
    }
    std::int32_t index = 0;
    do {
        if (auto* const pass = field<void*>(auxiliary, 0x08 + index * sizeof(void*))) {
            using PassMethod = void (__thiscall*)(void*, std::uint32_t);
            materialMethod<PassMethod>(pass, 4)(pass, argument);
        }
        auxiliary = field<void*>(material, auxiliaryOffset);
        ++index;
    } while (index < field<std::int32_t>(auxiliary, 0x1c));
}

void __fastcall notify_ogl_material_textures_1002dd20(void* material) {
    notifyMaterialTextures<13>(material);
}

void __fastcall notify_ogl_material_textures_1002dd40(void* material) {
    notifyMaterialTextures<14>(material);
}
}
