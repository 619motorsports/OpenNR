#include "audio_root_registry.h"
#include "audio_buffer_layout.h"

#include <cstdio>
#include <cstring>

namespace nr2003::menus {

bool check_audio_root_registry() {
    bool okay = true;
    auto expect = [&](bool condition, const char* message) {
        if (!condition) { std::fputs(message, stderr); okay = false; }
    };
    alignas(16) std::uint32_t saved_x87[27];
    __asm { fnsave saved_x87 }
    std::uint8_t saved_roots[sizeof(audio_root_storage_00acc8b8)];
    std::uint8_t saved_nodes[sizeof(audio_root_node_pool_00fa5cc0)];
    std::uint8_t saved_lists[sizeof(audio_root_lists_00a6bf88)];
    float saved_channels[64];
    std::memcpy(saved_roots, &audio_root_storage_00acc8b8, sizeof(saved_roots));
    std::memcpy(saved_nodes, &audio_root_node_pool_00fa5cc0, sizeof(saved_nodes));
    std::memcpy(saved_lists, audio_root_lists_00a6bf88, sizeof(saved_lists));
    std::memcpy(saved_channels, audio_channel_gain_00a57330, sizeof(saved_channels));
    auto* saved_pool = audio_root_pool_00acc8b0;
    const auto saved_once = audio_root_nodes_once_00fa5cac;
    auto& pool = audio_root_node_pool_00fa5cc0;
    std::memset(&pool, 0xa5, sizeof(pool));
    pool.begin = pool.nodes;
    pool.bytes = 0x60;
    pool.stride = 12;
    for (std::uint32_t index = 0; index < 8; ++index) pool.nodes[index].next = index == 7 ? nullptr : &pool.nodes[index + 1];
    pool.head = pool.begin;
    // This native input case skips the already-complete pool and exit registration.
    audio_root_nodes_once_00fa5cac = 0xa5;
    initialize_audio_root_lists_004ee3b0();
    expect(audio_root_nodes_once_00fa5cac == 0xa5, "Audio root initialized-pool flag changed.\n");
    for (std::uint32_t index = 0; index < 3; ++index) {
        auto& list = audio_root_lists_00a6bf88[index];
        auto* sentinel = reinterpret_cast<AudioRootNode*>(&list);
        expect(list.next == sentinel && list.previous == sentinel && !list.count && list.pool == &pool,
            "Audio root list initialization differs.\n");
    }
    initialize_audio_root_pool_004f32d0();
    bind_audio_root_pool_004f3350();
    AudioRoot* handles[8]{};
    for (std::uint32_t index = 0; index < 8 && okay; ++index) {
        expect(create_audio_root_reference_006c4990(&handles[index], nullptr, nullptr, index % 3, index + 1, 1, 0) == &handles[index],
            "Audio root creation returned another handle.\n");
        expect(index == 7 ? handles[index] == nullptr : handles[index] != nullptr,
            "Audio root creation exhaustion differs.\n");
        if (handles[index]) {
            const bool owned = index < 7 && handles[index] == &audio_root_storage_00acc8b8.entries[index];
            expect(owned, "Audio root creation returned a different pool entry.\n");
            if (owned) expect(handles[index]->references == 2 && handles[index]->group == index + 1,
                "Audio root created fields or reference count differ.\n");
        }
    }
    expect(pool.head == &pool.nodes[7], "Audio root registry did not consume seven native nodes.\n");
    for (std::uint32_t index = 0; index < 3 && okay; ++index) {
        auto& list = audio_root_lists_00a6bf88[index];
        auto* sentinel = reinterpret_cast<AudioRootNode*>(&list);
        expect(list.count == (index == 0 ? 3u : 2u), "Audio root registry count differs.\n");
        auto* previous = sentinel;
        auto* node = list.next;
        std::uint32_t count = 0;
        while (node != sentinel && count < 8) {
            bool owned = false;
            for (auto& entry : pool.nodes) if (node == &entry) owned = true;
            expect(owned, "Audio root registry points outside its native node pool.\n");
            if (!owned) break;
            const auto expected = index + count * 3;
            expect(expected < 7 && node->previous == previous && node->root == handles[expected],
                "Audio root registry order or backward link differs.\n");
            previous = node;
            node = node->next;
            ++count;
        }
        expect(node == sentinel && previous == list.previous && count == list.count,
            "Audio root registry tail differs.\n");
    }
    if (okay) {
        dispose_audio_root_lists_004ee460();
        for (auto* root : handles) {
            if (root) {
                expect(root->references == 1, "Audio root cleanup did not release the registry reference.\n");
                if (root->references == 1) release_audio_reference_004c0e30(root);
            }
        }
        for (auto& list : audio_root_lists_00a6bf88) {
            auto* sentinel = reinterpret_cast<AudioRootNode*>(&list);
            expect(!list.count && list.next == sentinel && list.previous == sentinel,
                "Audio root cleanup did not empty a list.\n");
        }
        std::uint32_t count = 0;
        for (auto* node = pool.head; node && count < 9; node = node->next) {
            bool owned = false;
            for (auto& entry : pool.nodes) if (node == &entry) owned = true;
            expect(owned, "Audio root free list points outside its native node pool.\n");
            if (!owned) break;
            ++count;
        }
        expect(count == 8, "Audio root cleanup did not return all eight nodes.\n");
    }
    std::memcpy(&audio_root_storage_00acc8b8, saved_roots, sizeof(saved_roots));
    std::memcpy(&audio_root_node_pool_00fa5cc0, saved_nodes, sizeof(saved_nodes));
    std::memcpy(audio_root_lists_00a6bf88, saved_lists, sizeof(saved_lists));
    std::memcpy(audio_channel_gain_00a57330, saved_channels, sizeof(saved_channels));
    audio_root_pool_00acc8b0 = saved_pool;
    audio_root_nodes_once_00fa5cac = saved_once;
    __asm { frstor saved_x87 }
    return okay;
}

}
