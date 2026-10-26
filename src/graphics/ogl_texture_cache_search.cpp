#include "ogl_texture_interface.h"

namespace nr::graphics {

// rend_ogl.dll 10036C70..10036C94, 37 bytes. Capture source text before destination stores.
void* __fastcall copy_ogl_texture_key_10036c70(void* destination, void*, const void* source) {
    const auto text = static_cast<const volatile OglTextureKey*>(source)->text;
    auto* key = static_cast<volatile OglTextureKey*>(destination);
    key->text = nullptr;
    key->table = ogl_texture_key_table_10066ee4;
    set_ogl_texture_key_10036a00(destination, nullptr, text);
    return destination;
}

// rend_ogl.dll 10036A80..10036A9B, 28 bytes. Retain the comparison bytes above AL.
__declspec(noinline) std::uint32_t __fastcall less_ogl_texture_key_10036a80(void* left, void*, const void* right) {
    const auto right_text = static_cast<const volatile OglTextureKey*>(right)->text;
    const auto left_text = static_cast<volatile OglTextureKey*>(left)->text;
    const auto compared = compare_ogl_name_100641f0(left_text, right_text);
    return (static_cast<std::uint32_t>(compared) & 0xFFFFFF00u) |
        static_cast<std::uint32_t>(compared < 0);
}

// rend_ogl.dll 10036D90..10036DEC, 93 bytes. Reload public words after comparisons.
void* __fastcall find_ogl_texture_cache_10036d90(void* tree, void*,
    void* volatile output_home, const void* volatile key_home) {
    auto* base = static_cast<std::uint8_t*>(tree);
    auto* node = *reinterpret_cast<OglTextureNode* volatile*>(base + 0xC);
    OglTextureNode* candidate = nullptr;
    while (node) {
        if (static_cast<std::uint8_t>(less_ogl_texture_key_10036a80(&node->record.key, nullptr, key_home))) {
            node = static_cast<volatile OglTextureNode*>(node)->right;
        } else {
            candidate = node;
            node = static_cast<volatile OglTextureNode*>(node)->left;
        }
    }
    void* selected = base + 4;
    if (candidate && !static_cast<std::uint8_t>(less_ogl_texture_key_10036a80(
            const_cast<void*>(key_home), nullptr, &candidate->record.key))) selected = candidate;
    auto* output = output_home;
    *reinterpret_cast<void* volatile*>(output) = selected;
    return output;
}

// rend_ogl.dll 10006140..1000614B, 12 bytes. Return the captured output address after its store.
void* __fastcall end_ogl_texture_cache_10006140(void* tree, void*, void* output) {
    auto* captured = output;
    *reinterpret_cast<void* volatile*>(captured) = static_cast<std::uint8_t*>(tree) + 4;
    return captured;
}

}
