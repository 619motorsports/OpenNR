#pragma once
#include "../platform/msvc_alias.h"
#include "background_state_release.h"
#include "../runtime/rts.h"
#include "../menus/wave_voice.h"
#include "../menus/resource_balance.h"
#include "task_thread.h"
#include <cstddef>
#include <cstdint>
#include <new>

namespace nr2003::core {
extern volatile std::uint8_t background_tree_guard_00fa9bd5;
extern volatile std::uint8_t background_tree_guard_00fa9bd6;
// Native addresses only; the pool extents remain unresolved.
extern std::uint8_t background_tree_pool_00fa9ba0[];
extern std::uint8_t background_tree_pool_00fa9bc0[];
void* __cdecl background_tree_pool_0059d450();
void* __cdecl background_tree_pool_0059d480();
void __cdecl background_tree_exit_0059d4b0();
void __cdecl background_tree_exit_0059d4c0();
struct BackgroundTreeLifecycle {
    void __thiscall destroy_0059d4d0(void*);
    void __thiscall destroy_0059d560(void*);
};
}

namespace nr2003::core::background_detail {

struct TrackSceneSound;
struct TrackSceneSoundMethods {
    TrackSceneSound* (__fastcall* destroy)(TrackSceneSound*, void*, std::uint32_t);
};
struct TrackSceneSound {
    const TrackSceneSoundMethods* methods;
    char filename[32];
    menus::WaveVoice* sample;
};
NR_ASSERT_LAYOUT_32((sizeof(TrackSceneSound) == 0x28 && offsetof(TrackSceneSound, filename) == 4 &&
              offsetof(TrackSceneSound, sample) == 0x24 && offsetof(menus::WaveVoice, argument_04) == 4), "");

struct SceneEffectNode {
    menus::ResourceNodeBase links;
    TrackSceneSound* volatile effect;
};
struct SceneEffectTree {
    menus::ResourceTree nodes;
    TrackSceneSound* head_effect;

    menus::ResourceNodeBase** __thiscall insert_track_scene_sound_005ae800(menus::ResourceNodeBase**, TrackSceneSound* const*);
    menus::ResourceNodeBase** __thiscall insert_track_scene_sound_005ae310(menus::ResourceNodeBase**, TrackSceneSound* const*);
};
NR_ASSERT_LAYOUT_32((sizeof(SceneEffectTree) == 0x18 && offsetof(SceneEffectNode, effect) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(SceneEffectTree, nodes) == 0 && offsetof(SceneEffectTree, head_effect) == 0x14 &&
              offsetof(menus::ResourceTree, count) == 0 && offsetof(menus::ResourceTree, sentinel) == 4 &&
              offsetof(menus::ResourceNodeBase, color) == 0 && offsetof(menus::ResourceNodeBase, parent) == 4 &&
              offsetof(menus::ResourceNodeBase, left) == 8 && offsetof(menus::ResourceNodeBase, right) == 0xc), "");

inline void initialize_scene_effect_tree(SceneEffectTree& tree) {
    // Preserve the native order and width of the five stores.
    volatile menus::ResourceTree& nodes = tree.nodes;
    nodes.sentinel.parent = &tree.nodes.sentinel;
    nodes.count = 0;
    nodes.sentinel.color = 0;
    nodes.sentinel.left = nullptr;
    nodes.sentinel.right = nullptr;
}

inline void clear_scene_effect_tree_at_exit(SceneEffectTree& tree) {
    volatile menus::ResourceTree& nodes = tree.nodes;
    nodes.sentinel.left = nullptr;
    nodes.count = 0;
}

// Main 005AE800 / Server 005AE310 insert by name, then rebalance the shared node layout.
template<auto Compare, auto Register>
menus::ResourceNodeBase** insert_scene_effect(SceneEffectTree& tree, menus::ResourceNodeBase** volatile& output,
                                     TrackSceneSound* const* volatile& input, volatile std::uint8_t& guard,
                                     void (__cdecl* finish)()) {
    const auto flags = guard;
    if (!(flags & 1u)) {
        guard = flags | 1u;
        Register(finish);
    }
    void* allocation = nullptr;
    if (!::_memAlloc(&allocation, sizeof(SceneEffectNode)) || !allocation) {
        auto** const result = output;
        *result = &tree.nodes.sentinel;
        return result;
    }
    auto* const node = ::new (allocation) SceneEffectNode;
    menus::initialize_node_base_0045b1f0(&node->links);
    const auto* const key = static_cast<TrackSceneSound* const volatile*>(input);
    node->effect = *key;
    auto* parent = &tree.nodes.sentinel;
    bool insert_left = true;
    for (auto* current = parent->left; current;) {
        parent = current;
        const auto* const sound = reinterpret_cast<SceneEffectNode*>(current)->effect;
        insert_left = Compare((*key)->filename, sound->filename) < 0;
        current = insert_left ? current->left : current->right;
    }
    node->links.parent = parent;
    (insert_left ? parent->left : parent->right) = &node->links;
    node->links.color = 1;
    menus::rebalance_resource_node(tree.nodes, &node->links);
    auto** const result = output;
    *result = &node->links;
    return result;
}

using TrackSceneSoundCallback = void (__cdecl*)(void*, void*, const char*);

inline void enumerate_track_scene_sounds(void* scene, TrackSceneSoundCallback callback) {
    if (!scene) return;

    ::filePushDir();
    if (::fileChDir(::fileGetHomeDir()) && ::fileChDir("SOUND")) {
        using Enumerate = void (__thiscall*)(void*, TrackSceneSoundCallback);
        const auto* table = *static_cast<const void* const* const*>(scene);
        reinterpret_cast<Enumerate>(const_cast<void*>(table[0xc8 / sizeof(void*)]))(scene, callback);
    }
    ::filePopDir();
}

template<auto Compare, auto Insert, auto Load>
void register_track_scene_sound(SceneEffectTree& tree, const TrackSceneSoundMethods& methods,
                                const char* filename) {
    if (!filename) return;

    char key[sizeof(TrackSceneSound::filename)];
    copy_n_006c4b00(key, filename, sizeof(key));
    key[sizeof(key) - 1] = '\0';

    menus::ResourceNodeBase* lower_bound = nullptr;
    for (auto* node = tree.nodes.sentinel.left; node;) {
        const auto* sound = reinterpret_cast<SceneEffectNode*>(node)->effect;
        if (Compare(sound->filename, key) < 0) {
            node = node->right;
        } else {
            lower_bound = node;
            node = node->left;
        }
    }
    if (lower_bound && Compare(key, reinterpret_cast<SceneEffectNode*>(lower_bound)->effect->filename) >= 0 &&
        lower_bound != &tree.nodes.sentinel) return;

    void* allocation;
    if (!::_memAlloc(&allocation, sizeof(TrackSceneSound)) || !allocation) return;
    auto* sound = ::new (allocation) TrackSceneSound;
    sound->methods = &methods;
    copy_n_006c4b00(sound->filename, filename, sizeof(sound->filename));
    sound->filename[sizeof(sound->filename) - 1] = '\0';
    sound->sample = nullptr;
    menus::ResourceNodeBase* inserted;
    (tree.*Insert)(&inserted, &sound);

    // Even if node allocation failed, the native callback still loads the sample.
    auto* sample = static_cast<menus::WaveVoice*>(Load(filename, 1.0f, 1));
    sound->sample = sample;
    if (sample) sample->argument_04 = 0;
}

template<auto Free>
TrackSceneSound* destroy_track_scene_sound(TrackSceneSound* sound, const TrackSceneSoundMethods& methods,
                                          std::uint32_t flags) {
    auto* sample = sound->sample;
    sound->methods = &methods;
    if (sample) {
        using DestroySample = menus::WaveVoice* (__fastcall*)(menus::WaveVoice*, void*, std::uint8_t);
        reinterpret_cast<DestroySample>(sample->table[0])(sample, nullptr, 1);
        sound->sample = nullptr;
    }
    if (flags & 1u) Free(sound);
    return sound;
}

inline menus::ResourceNodeBase* first_effect_node(menus::ResourceNodeBase* node) {
    while (auto* const child = node->left) node = child;
    return node;
}

inline menus::ResourceNodeBase* next_effect_node(menus::ResourceNodeBase* node) {
    if (auto* const right = node->right) return first_effect_node(right);
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

// Main 005AEA60 / Server 005AE570 free children before their parent.
template<class ReleaseNode>
void free_effect_nodes(SceneEffectTree& tree, menus::ResourceNodeBase* node, ReleaseNode& release_node) {
    if (auto* const left = node->left) free_effect_nodes(tree, left, release_node);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) free_effect_nodes(tree, right, release_node);
    node->right = nullptr;
    release_node(node);
    --tree.nodes.count;
}

// Main 005AE210 / Server 005ADD20 release effects in key order.
template<class ReleaseNode>
void release_scene_effect_tree(SceneEffectTree& tree, ReleaseNode release_node) {
    auto* const head = &tree.nodes.sentinel;
    auto* root = head->left;
    if (root) {
        for (auto* node = first_effect_node(root); node != head; node = next_effect_node(node)) {
            if (auto* const effect = reinterpret_cast<SceneEffectNode*>(node)->effect) {
                effect->methods->destroy(effect, nullptr, 1);
                root = head->left;
            }
        }
        if (root) free_effect_nodes(tree, root, release_node);
    }
    head->left = nullptr;
}

template<class Register>
void guard_scene_effect_exit(volatile std::uint8_t& guard, Register register_exit, void (__cdecl* finish)()) {
    for (unsigned check = 0; check != 2; ++check) {
        const auto flags = guard;
        if (flags & 1u) break;
        guard = flags | 1u;
        register_exit(finish);
    }
}

} // namespace nr2003::core::background_detail
