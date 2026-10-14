#include "renderer_texture_cache.h"
#include "renderer_texture_image_lifetime.h"
#include "renderer_texture_cache_startup.h"

#include <cassert>
#include <cstring>

namespace nr2003::menus {

void check_renderer_texture_cache() {
    ResourceNodeBase seed{};
    texture_cache_state_00f6e468.count = 3;
    texture_cache_state_00f6e468.sentinel = {1, &seed, &seed, &seed};
    texture_cache_dispose_guard_00f6e47c = 3;
    initialize_texture_cache_005e90d0();
    assert(texture_cache_state_00f6e468.count == 0);
    assert(texture_cache_state_00f6e468.sentinel.color == 0);
    assert(texture_cache_state_00f6e468.sentinel.parent == &texture_cache_state_00f6e468.sentinel);
    assert(texture_cache_state_00f6e468.sentinel.left == nullptr);
    assert(texture_cache_state_00f6e468.sentinel.right == nullptr);
    assert(texture_cache_dispose_guard_00f6e47c == 3);
    texture_cache_dispose_guard_00f6e47c = 0;

    int token = 0;
    void* image = &token;
    RendererTextureCacheKey key{};
    assert(texture_cache_key_005e4880(&key, nullptr, "middle", &image) == &key);
    assert(std::strcmp(key.filename, "middle") == 0);
    assert(key.image == image);
    for (std::size_t index = 7; index < sizeof(key.filename); ++index) {
        assert(key.filename[index] == 0);
    }

    RendererTextureCacheKey copied{};
    assert(copy_texture_cache_key_005e48b0(&copied, nullptr, &key) == &copied);
    assert(std::memcmp(&copied, &key, sizeof(key)) == 0);
    assert(texture_cache_less_005e49e0(&key, nullptr, &key));
    assert(!texture_cache_less_005e49e0(&key, nullptr, &copied));

    char long_name[0x101];
    std::memset(long_name, 'x', 0x100);
    long_name[0x100] = 0;
    texture_cache_key_005e4880(&copied, nullptr, long_name, &image);
    assert(std::memcmp(copied.filename, long_name, 0x100) == 0);
    assert(copied.image == image);
    key = copied;
    copied.filename[0xff] = 'y';
    assert(texture_cache_less_005e49e0(&key, nullptr, &copied));
    assert(!texture_cache_less_005e49e0(&copied, nullptr, &key));
    key.filename[0] = static_cast<char>(0x80);
    copied.filename[0] = static_cast<char>(0x7f);
    assert(!texture_cache_less_005e49e0(&key, nullptr, &copied));

    ResourceTree tree{};
    ResourceNodeBase* result = nullptr;
    assert(texture_cache_end_005e45a0(&tree, nullptr, &result) == &result);
    assert(result == &tree.sentinel);
    result = nullptr;
    assert(texture_image_cache_end_005ea8b0(&tree, nullptr, &result) == &result);
    assert(result == &tree.sentinel);
    assert(texture_cache_find_005e45b0(&tree, nullptr, &result, "middle") == &result);
    assert(result == &tree.sentinel);

    RendererTextureCacheNode low{}, middle{}, high{};
    texture_cache_key_005e4880(&low.key, nullptr, "alpha", &image);
    texture_cache_key_005e4880(&middle.key, nullptr, "middle", &image);
    texture_cache_key_005e4880(&high.key, nullptr, "zeta", &image);
    tree.count = 3;
    tree.sentinel.left = &middle.base;
    middle.base.parent = &tree.sentinel;
    middle.base.left = &low.base;
    middle.base.right = &high.base;
    low.base.parent = high.base.parent = &middle.base;
    texture_cache_find_005e45b0(&tree, nullptr, &result, "alpha");
    assert(result == &low.base);
    texture_cache_find_005e45b0(&tree, nullptr, &result, "middle");
    assert(result == &middle.base);
    texture_cache_find_005e45b0(&tree, nullptr, &result, "zeta");
    assert(result == &high.base);
    texture_cache_find_005e45b0(&tree, nullptr, &result, "missing");
    assert(result == &tree.sentinel);
    texture_cache_find_005e45b0(&tree, nullptr, &result, "zzzz");
    assert(result == &tree.sentinel);
    texture_cache_find_005e45b0(&tree, nullptr, &result, middle.key.filename);
    assert(result == &tree.sentinel);
}

}
