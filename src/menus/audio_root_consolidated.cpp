#include "audio_root.h"
#include <cstring>
#include "audio_root_registry.h"
#include "audio_list_lifetime.h"
#include "../core/crt_startup.h"
#include "../physics/track_coordinates.h"

// === src/menus/audio_root_data.cpp ===
namespace nr2003::menus {

void* const audio_root_table_006f3c40[1] = {
    reinterpret_cast<void*>(destroy_audio_root_004f3810)
};

}

// === src/menus/audio_root_pool.cpp ===
namespace nr2003::menus {

AudioRoot* __cdecl allocate_audio_root_004f33b0(std::uint32_t) {
    auto* first = static_cast<AudioRoot*>(audio_root_pool_00acc8b0->first);
    if (first == audio_root_pool_00acc8b0->last) return nullptr;
    audio_root_pool_00acc8b0->first = first->table;
    return first;
}

void __cdecl free_audio_root_004f33d0(AudioRoot* root, std::uint32_t) {
    auto* last = audio_root_pool_00acc8b0->last;
    audio_root_pool_00acc8b0->last = root;
    std::memcpy(last, &root, sizeof(root));
}

void __cdecl initialize_audio_root_pool_004f32d0() {
    auto& storage = audio_root_storage_00acc8b8;
    auto* entry = reinterpret_cast<std::uint8_t*>(storage.entries);
    storage.begin = entry;
    storage.bytes = 0xC0;
    storage.stride = 0x18;
    do {
        auto* next = entry + storage.stride;
        std::memcpy(entry, &next, sizeof(next));
        entry += storage.stride;
    } while (entry < reinterpret_cast<std::uint8_t*>(storage.entries) + sizeof(storage.entries));
    entry -= storage.stride;
    const std::uint32_t zero = 0;
    std::memcpy(entry, &zero, sizeof(zero));
    storage.pool.first = storage.begin;
    storage.pool.last = entry;
}

void __cdecl bind_audio_root_pool_004f3350() {
    audio_root_pool_00acc8b0 = &audio_root_storage_00acc8b8.pool;
}

}

// === src/menus/audio_root_spatial_data.cpp ===
namespace nr2003::menus {

const std::uint64_t audio_pan_scale_006f3c48 = 0xbfe255ab8ddc607dULL;
const std::uint64_t audio_direction_floor_006f3c58 = 0x3f747ae140000000ULL;
const std::uint64_t audio_direction_scale_006f3c60 = 0x3fefd70a40000000ULL;
const std::uint32_t audio_percent_scale_006ea4a4 = 0x3c23d70a;
const std::uint32_t audio_direction_power_006f1624 = 0x41f00000;
const std::uint32_t audio_sound_speed_006f3c50 = 0x43ae0000;

}

// === src/menus/audio_root_reference.cpp ===
namespace nr2003::menus {

AudioRoot** __fastcall initialize_audio_root_reference_004f0060(
    AudioRoot** output, void*, AudioRoot* const* input) {
    auto* root = *static_cast<AudioRoot* const volatile*>(input);
    *static_cast<AudioRoot* volatile*>(output) = root;
    if (root) {
        auto* count = &static_cast<volatile AudioRoot*>(root)->references;
        *count = *count + 1;
    }
    return output;
}

void __fastcall release_audio_reference_004c0e30(void* storage) {
    auto* root = static_cast<volatile AudioRoot*>(storage);
    const auto remaining = root->references - 1;
    root->references = remaining;
    if (!remaining) {
        auto** table = root->table;
        using Destroy = void* (__fastcall*)(void*, void*, std::uint8_t);
        reinterpret_cast<Destroy>(table[0])(storage, nullptr, 1);
    }
}

AudioRoot** __fastcall create_audio_root_reference_006c4990(AudioRoot** output, void*,
    const float* listener, std::uint32_t list, std::uint32_t group, float gain, float offset) {
    *static_cast<AudioRoot* volatile*>(output) = nullptr;
    auto* root = allocate_audio_root_004f33b0(24);
    if (root) {
        root = initialize_audio_root_004f3360(root, nullptr, listener, group, gain, offset);
        if (root) {
            auto* state = static_cast<volatile AudioRoot*>(root);
            const auto count = state->references;
            *static_cast<AudioRoot* volatile*>(output) = root;
            const auto first = count + 1;
            state->references = first;
            const auto retained = first + 1;
            state->references = retained;
            const auto remaining = retained - 1;
            state->references = remaining;
            if (!remaining) {
                auto** table = state->table;
                using Destroy = AudioRoot* (__fastcall*)(AudioRoot*, void*, std::uint8_t);
                reinterpret_cast<Destroy>(table[0])(root, nullptr, 1);
            }
            register_audio_root_004eeac0(output, list);
        }
    }
    return output;
}

}

// === src/menus/audio_root_registry.cpp ===
namespace nr2003::menus {

void __cdecl register_audio_root_004eeac0(AudioRoot* const* input, std::uint32_t index) {
    const std::uint32_t offset = index << 4;
    auto* list = reinterpret_cast<volatile AudioRootList*>(
        reinterpret_cast<std::uint8_t*>(audio_root_lists_00a6bf88) + offset);
    auto* pool = list->pool;
    auto* tail = list->previous;
    auto* node = allocate_audio_root_node_004effa0(&pool->head, nullptr, 12, 1, audio_root_node_label_00740780);
    if (node) {
        auto* state = static_cast<volatile AudioRootNode*>(node);
        state->next = nullptr;
        state->previous = nullptr;
        initialize_audio_root_reference_004f0060(&node->root, nullptr, input);
        auto* next = static_cast<volatile AudioRootNode*>(tail)->next;
        state->previous = tail;
        state->next = next;
        static_cast<volatile AudioRootNode*>(tail)->next = node;
        static_cast<volatile AudioRootNode*>(next)->previous = node;
        list->count = list->count + 1;
    }
}

void __cdecl dispose_audio_root_lists_004ee460() {
    dispose_audio_lists<AudioRootNodePool, &AudioRootNode::root, release_audio_reference_004c0e30>(audio_root_lists_00a6bf88);
}

}

// === src/menus/audio_root_registry_pool.cpp ===
namespace nr2003::menus {

AudioRootNode* __fastcall allocate_audio_root_node_004effa0(AudioRootNode** head, void*,
    std::uint32_t, std::uint32_t, const char*) {
    auto* result = *static_cast<AudioRootNode* volatile*>(head);
    if (result) *static_cast<AudioRootNode* volatile*>(head) = static_cast<volatile AudioRootNode*>(result)->next;
    return result;
}

void __cdecl initialize_audio_root_lists_004ee3b0() {
    initialize_audio_lists<core::register_exit_006c4f40, finalize_audio_root_nodes_004f00b0>(
        audio_root_lists_00a6bf88, audio_root_node_pool_00fa5cc0, audio_root_nodes_once_00fa5cac);
}

}

// === src/menus/audio_root_registry_startup.cpp ===
namespace nr2003::menus {

// NR2003.exe 004F00B0 contains only RET (one byte).
void __cdecl finalize_audio_root_nodes_004f00b0() {}

std::int32_t __cdecl register_audio_root_lists_exit_004ee450() {
    return nr2003::core::register_exit_006c4f40(dispose_audio_root_lists_004ee460);
}

std::int32_t __cdecl start_audio_root_lists_004ee3a0() {
    initialize_audio_root_lists_004ee3b0();
    return register_audio_root_lists_exit_004ee450();
}

}

// === src/menus/audio_root_registry_data.cpp ===
namespace nr2003::menus {

char audio_root_node_label_00740780[11] = "List node.";

}

// === src/menus/audio_root_startup.cpp ===
namespace nr2003::menus {

void __cdecl finalize_audio_root_pool_004f3330() {}

std::int32_t __cdecl register_audio_root_pool_exit_004f3320() {
    return nr2003::core::register_exit_006c4f40(finalize_audio_root_pool_004f3330);
}

std::int32_t __cdecl start_audio_root_pool_004f32c0() {
    initialize_audio_root_pool_004f32d0();
    return register_audio_root_pool_exit_004f3320();
}

void __cdecl start_audio_root_pool_binding_004f3340() {
    bind_audio_root_pool_004f3350();
}

}

// === src/menus/audio_root_lifetime.cpp ===
namespace nr2003::menus {

AudioRoot* __fastcall initialize_audio_root_004f3360(AudioRoot* root, void*,
    const float* listener, std::uint32_t group, float gain, float offset) {
    root->group = group;
    root->references = 0;
    root->listener = listener;
    root->table = const_cast<void**>(audio_root_table_006f3c40);
    set_audio_root_gain_004f33f0(root, nullptr, gain);
    set_audio_root_offset_004f3440(root, nullptr, offset);
    return root;
}

void __fastcall dispose_audio_root_004f33a0(AudioRoot* root) {
    root->table = const_cast<void**>(audio_root_table_006f3c40);
}

AudioRoot* __fastcall destroy_audio_root_004f3810(AudioRoot* root, void*, std::uint8_t flags) {
    dispose_audio_root_004f33a0(root);
    if (flags & 1) free_audio_root_004f33d0(root, 0x18);
    return root;
}

}

// === src/menus/audio_root_control.cpp ===
namespace nr2003::menus {

// Main 004F33F0: preserve raw NaN/bit pattern when within [0, 1].
void __fastcall set_audio_root_gain_004f33f0(AudioRoot* root, void*, float value) {
    if (value < nr::physics::track_zero_006ea454) {
        root->gain = 0.0f;
    } else if (value > nr::physics::track_one_006e97d8) {
        root->gain = 1.0f;
    } else {
        std::memcpy(&root->gain, &value, sizeof(value));
    }
}

// Main 004F3440: clamp values below zero; preserve raw bits otherwise.
void __fastcall set_audio_root_offset_004f3440(AudioRoot* root, void*, float value) {
    if (value < nr::physics::track_zero_006ea454) {
        root->offset = 0.0f;
    } else {
        std::memcpy(&root->offset, &value, sizeof(value));
    }
}

}
