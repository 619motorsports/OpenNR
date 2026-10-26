#include "ogl_texture_interface.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86.
#endif

namespace nr::graphics {

// rend_ogl.dll 10034430..1003453A, 267 bytes. Keep the public name home as the search output cell.
__declspec(noinline) std::uint32_t __stdcall lookup_ogl_texture_10034430(
    void** volatile output_home, const char* volatile name_home, std::uint32_t volatile flags_home) {
    OglTextureKey key;
    initialize_ogl_texture_key_100369d0(&key);
    if (set_ogl_texture_key_10036a00(&key, nullptr, name_home) != 1) {
        dispose_ogl_texture_key_10036aa0(&key);
        return 0;
    }

    OglTextureNode* volatile found;
    if (*reinterpret_cast<volatile std::uint32_t*>(&ogl_texture_cache_1016f9f4) != 0) {
        auto* root = *reinterpret_cast<OglTextureNode* volatile*>(&ogl_texture_cache_root_1016fa00);
        OglTextureRecord record;
        copy_ogl_texture_key_10036c70(&record.key, nullptr, &key);
        record.texture = static_cast<volatile OglTextureNode*>(root)->record.texture;
        auto* cell = find_ogl_texture_cache_10036d90(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<const char**>(&name_home), &record);
        found = *static_cast<OglTextureNode* volatile*>(cell);
        dispose_ogl_texture_key_10036aa0(&record.key);
    } else {
        end_ogl_texture_cache_10006140(&ogl_texture_cache_1016f9f4, nullptr,
            const_cast<OglTextureNode**>(&found));
    }

    if (found == reinterpret_cast<OglTextureNode*>(&ogl_texture_cache_sentinel_1016f9f8)) {
        *reinterpret_cast<void* volatile*>(output_home) = nullptr;
        dispose_ogl_texture_key_10036aa0(&key);
        return 0;
    }

    auto* texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
    void* object = texture ? static_cast<std::uint8_t*>(texture) + 0x34 : nullptr;
    auto* output = output_home;
    auto* table = *reinterpret_cast<void** volatile*>(object);
    *reinterpret_cast<void* volatile*>(output) = object;
    auto callback = *reinterpret_cast<void (__fastcall* volatile*)(void*, void*)>(table);
    callback(object, output);

    const auto flags = *reinterpret_cast<const volatile std::uint8_t*>(&flags_home);
    std::uint32_t result = 1;
    if (flags != 0) {
        texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        *(static_cast<volatile std::uint8_t*>(texture) + 0x87) = 1;
        texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        *(static_cast<volatile std::uint8_t*>(texture) + 0x86) = 1;
        texture = static_cast<volatile OglTextureNode*>(found)->record.texture;
        if (*reinterpret_cast<volatile std::int32_t*>(static_cast<std::uint8_t*>(texture) + 0x78) <= 0) {
            result = refresh_ogl_texture_10034b90(texture);
        }
    }
    dispose_ogl_texture_key_10036aa0(&key);
    return result;
}

}
