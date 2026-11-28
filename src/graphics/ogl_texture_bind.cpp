#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr::graphics {

static const char ogl_cup_texture_tag_100720fc[] = ".cup.car";

namespace {
template<class T>
volatile T& textureField(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile T*>(static_cast<std::uint8_t*>(object) + offset);
}

void* textureFromLink(void* link) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(link) - 0x34u);
}
}

// 10036C50 forwards to 10034540.
void* __cdecl create_ogl_texture_descriptor_10036c50(void* descriptor, std::uint32_t flags, std::uint32_t) {
    auto* renderer = ogl_renderer_interface_10079e64;
    auto table = textureField<void**>(renderer, 0);
    using WindowFlag = std::uint8_t (__thiscall*)(const void*);
    if (!reinterpret_cast<WindowFlag>(table[0x104 / 4])(renderer)) {
        flags = (flags & ~0xffu) | 1u;
    }
    auto* image = textureField<void*>(descriptor, 0xc);
    auto* link = textureField<void*>(image, 0x18);
    auto* texture = link ? textureFromLink(link) : nullptr;
    if (!texture) {
        renderer = ogl_renderer_interface_10079e64;
        table = textureField<void**>(renderer, 0);
        auto* result = reinterpret_cast<void*>(static_cast<std::uintptr_t>(flags));
        using Bind = std::uint32_t (__thiscall*)(void*, void**, void*, std::uint32_t);
        if (reinterpret_cast<Bind>(table[0xf4 / 4])(renderer, &result, image, flags) != 1) {
            return nullptr;
        }
        return result ? textureFromLink(result) : nullptr;
    }

    auto* reference = static_cast<std::uint8_t*>(texture) + 8;
    auto references = textureField<void**>(reference, 0);
    using Retain = void (__thiscall*)(void*);
    reinterpret_cast<Retain>(references[0])(reference);
    if (static_cast<std::uint8_t>(flags) && !textureField<std::uint8_t>(texture, 0x87)) {
        const auto variant = textureField<std::uint8_t>(descriptor, 0x15);
        textureField<std::uint8_t>(texture, 0x87) = 1;
        textureField<std::uint8_t>(texture, 0x88) = variant;
        const auto count = textureField<std::int32_t>(texture, 0x78);
        textureField<std::uint8_t>(texture, 0x86) = 1;
        if (count <= 0 && update_ogl_texture_100347e0(texture, nullptr, image, 1) == 1) {
            renderer = ogl_renderer_interface_10079e64;
            if (!textureField<std::uint8_t>(renderer, 0x4f)) {
                process_ogl_textures_10035f80();
            }
        }
    }
    return texture;
}

// rend_ogl.dll 100341E0..10034426, 583 bytes. Keep each public result home.
__declspec(noinline) std::uint32_t __fastcall bind_ogl_texture_100341e0(
    void* renderer, void*, void** volatile output_home, void* volatile image_home,
    std::uint32_t volatile flags_home) {
    OglTextureKey key;
    initialize_ogl_texture_key_100369d0(&key);
    auto* image = image_home;
    if (set_ogl_texture_image_key_100369e0(&key, nullptr, image) != 1) {
        dispose_ogl_texture_key_10036aa0(&key);
        return 0;
    }

    OglTextureNode* volatile found;
    OglTextureRecord record;
    if (ogl_texture_cache_1016f9f4.count != 0) {
        auto* root = static_cast<volatile OglTextureNode*>(ogl_texture_cache_1016f9f4.end.left);
        auto* payload = const_cast<void**>(&root->record.texture);
        auto* search_record = copy_ogl_texture_record_10037100(&record, nullptr, &key, payload);
        auto* cell = find_ogl_texture_cache_10036d90(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<void**>(&image_home), search_record);
        found = *static_cast<OglTextureNode* volatile*>(cell);
        dispose_ogl_texture_key_10036aa0(&record.key);
    } else {
        end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<OglTextureNode**>(&found));
    }
    auto* end_cell = end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
        const_cast<void**>(&image_home));
    auto* end = *static_cast<OglTextureNode* volatile*>(end_cell);
    if (found != end) {
        auto* texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        void* object = texture ? static_cast<std::uint8_t*>(texture) + 0x34 : nullptr;
        auto* output = output_home;
        auto* table = *reinterpret_cast<void** volatile*>(object);
        *reinterpret_cast<void* volatile*>(output) = object;
        auto callback = *reinterpret_cast<void (__fastcall* volatile*)(void*, void*)>(table);
        callback(object, output);
        const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
        if (flags != 0) {
            texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
            const auto pinned = *(static_cast<volatile std::uint8_t*>(texture) + 0x87);
            if (pinned == 0) {
                *(static_cast<volatile std::uint8_t*>(texture) + 0x87) = 1;
                texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
                *(static_cast<volatile std::uint8_t*>(texture) + 0x86) = 1;
                texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
                const auto count = *reinterpret_cast<volatile std::int32_t*>(static_cast<std::uint8_t*>(texture) + 0x78);
                if (count <= 0 && update_ogl_texture_100347e0(texture, nullptr, image, 1) == 1) {
                    auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
                    if (*(static_cast<volatile std::uint8_t*>(current) + 0x4F) == 0) process_ogl_textures_10035f80();
                }
            }
        }
    } else {
        if (ogl_mem_allocate_10057d0e(const_cast<void**>(&image_home), 0xBD) == 0) goto failure;
        auto* allocation = image_home;
        if (!allocation) goto failure;
        auto* texture = initialize_ogl_texture_object_10036cd0(allocation);
        if (!texture) goto failure;
        if (populate_ogl_texture_10034610(texture, nullptr, image, flags_home) != 1) goto failure;
        copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
        record.texture = texture;
        auto* cell = insert_ogl_texture_cache_10036df0(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<std::uint32_t*>(&flags_home), &record);
        auto* inserted = *static_cast<OglTextureNode* volatile*>(cell);
        dispose_ogl_texture_key_10036aa0(&record.key);
        if (static_cast<void*>(inserted) == &ogl_texture_cache_1016f9f4.end) {
            release_ogl_object_100060a0(texture);
            goto failure;
        }
        const auto name = *reinterpret_cast<const char* const volatile*>(static_cast<std::uint8_t*>(image) + 8);
        if (find_ogl_substring_10059d00(name, ogl_cup_texture_tag_100720fc)) {
            copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
            record.texture = texture;
            insert_ogl_texture_cache_10036df0(&ogl_cup_texture_cache_1016fa08, nullptr,
                const_cast<std::uint32_t*>(&flags_home), &record);
            dispose_ogl_texture_key_10036aa0(&record.key);
        }
        auto* current = *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
        auto* output = output_home;
        auto* object = static_cast<std::uint8_t*>(texture) + 0x34;
        const auto deferred = *(static_cast<volatile std::uint8_t*>(current) + 0x4F);
        *reinterpret_cast<void* volatile*>(output) = object;
        if (deferred == 0) process_ogl_textures_10035f80();
    }
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer));
    dispose_ogl_texture_key_10036aa0(&key);
    return 1;

failure:
    *reinterpret_cast<void* volatile*>(output_home) = nullptr;
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer));
    dispose_ogl_texture_key_10036aa0(&key);
    return 0;
}

}
