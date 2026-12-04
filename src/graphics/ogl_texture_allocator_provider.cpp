#include "ogl_texture_upload.h"
#include "ogl_texture_interface.h"
#include "ogl_texture_runtime.h"

namespace nr::graphics {

OglTextureCache ogl_texture_cache_1016f9f4;
OglTextureCache ogl_cup_texture_cache_1016fa08;
alignas(4) OglTextureCacheAllocator ogl_cache_allocator_1018ee40;

namespace {
volatile std::uint8_t cache_exit_flags_1016f9d0;
using Node = volatile OglTextureNode;

void register_allocator_exit(std::uint8_t flags) {
    if ((flags & 1u) == 0) {
        ogl_cache_allocator_1018ee40.exit_registered = static_cast<std::uint8_t>(flags | 1u);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
}

// rend_ogl.dll 10037130: free children before their node.
void clear_ogl_texture_subtree_10037130(OglTextureCache& cache, Node* node) {
    if (auto* const left = node->left) clear_ogl_texture_subtree_10037130(cache, left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) clear_ogl_texture_subtree_10037130(cache, right);
    const auto flags = ogl_cache_allocator_1018ee40.exit_registered;
    node->right = nullptr;
    register_allocator_exit(flags);
    dispose_ogl_texture_key_10036aa0(const_cast<OglTextureKey*>(&node->record.key));
    register_allocator_exit(ogl_cache_allocator_1018ee40.exit_registered);
    ogl_mem_free_10057d08(const_cast<OglTextureNode*>(node));
    cache.count = cache.count - 1u;
}

void destroy_cache(OglTextureCache& cache, std::uint8_t bit) {
    const auto flags = cache_exit_flags_1016f9d0;
    if (flags & bit) return;
    Node* const root = cache.end.left;
    cache_exit_flags_1016f9d0 = static_cast<std::uint8_t>(flags | bit);
    if (root) {
        if (auto* const left = root->left) clear_ogl_texture_subtree_10037130(cache, left);
        auto* const right = root->right;
        root->left = nullptr;
        if (right) clear_ogl_texture_subtree_10037130(cache, right);
        root->right = nullptr;
        get_ogl_cache_allocator_10037200();
        dispose_ogl_texture_key_10036aa0(const_cast<OglTextureKey*>(&root->record.key));
        register_allocator_exit(ogl_cache_allocator_1018ee40.exit_registered);
        ogl_mem_free_10057d08(const_cast<OglTextureNode*>(root));
    }
    cache.end.left = nullptr;
    cache.count = 0;
}

void __cdecl destroy_ogl_texture_cache_10034020() { destroy_cache(ogl_texture_cache_1016f9f4, 1); }
void __cdecl destroy_ogl_cup_texture_cache_10034110() { destroy_cache(ogl_cup_texture_cache_1016fa08, 2); }

void initialize_cache(OglTextureCache& cache, void (__cdecl* destroy)()) {
    cache.end.parent = &cache.end;
    cache.count = 0;
    cache.end.color = 0;
    cache.end.left = nullptr;
    cache.end.right = nullptr;
    register_ogl_exit_callback_100595d3(destroy);
}
}

// rend_ogl.dll 10033FD0 and 100340C0.
void __cdecl initialize_ogl_static_10033fd0() {
    initialize_cache(ogl_texture_cache_1016f9f4, destroy_ogl_texture_cache_10034020);
}

void __cdecl initialize_ogl_static_100340c0() {
    initialize_cache(ogl_cup_texture_cache_1016fa08, destroy_ogl_cup_texture_cache_10034110);
}

// rend_ogl.dll 10037200
void* __cdecl get_ogl_cache_allocator_10037200() {
    register_allocator_exit(ogl_cache_allocator_1018ee40.exit_registered);
    return &ogl_cache_allocator_1018ee40;
}

// rend_ogl.dll 100595D3..100595E4, 18 bytes. Preserve the complete zero/minus-one result.
__declspec(noinline) int __cdecl register_ogl_exit_callback_100595d3(void (__cdecl* callback)()) {
    return append_ogl_exit_callback_10059555(callback) != nullptr ? 0 : -1;
}

}

