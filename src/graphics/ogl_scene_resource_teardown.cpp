#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_effect_textures.h"
#include "ogl_material_draw.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_renderer_factories.h"
#include "ogl_renderer_module.h"
#include "ogl_resource_constructor.h"

namespace nr::graphics {

void clear_ogl_tso_auxiliary_cache_100508ae(void* primary);
void* __fastcall get_ogl_resource_list_end_10042b80(void*, void*, void**);

// The insert and draw paths must use the same pools as these branch releases.
void __fastcall clear_ogl_scene_record_branch_10057ad0(void*, void*, void*);
void __fastcall clear_ogl_scene_overlay_branch_1000cfd0(void*, void*, void*);

extern volatile std::int32_t ogl_frame_transient_count_101706c8;
extern void* volatile ogl_frame_transient_entries_101706d0[];

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Address = std::uintptr_t;

Byte* at(void* object, unsigned offset) { return static_cast<Byte*>(object) + offset; }

template<class T> volatile T& cell(void* object, unsigned offset) {
    return ogl_frame_field<T>(object, offset);
}

void clear_pointer(void* object, unsigned offset) { cell<void*>(object, offset) = nullptr; }

void release_reference(void* object) {
    using Release = void (__thiscall*)(void*);
    cell<Release>(cell<void*>(object, 0), 4)(object);
}

void delete_owned(void* object) {
    if (!object) return;
    using Delete = void* (__thiscall*)(void*, Word);
    cell<Delete>(cell<void*>(object, 0), 0)(object, 1);
}

void* capture_next(void* scene, unsigned previous, unsigned next) {
    auto* const member = cell<void*>(scene, next);
    clear_pointer(scene, previous);
    return member;
}

void free_chain(void* scene, unsigned offset, unsigned next_offset) {
    auto& head = cell<void*>(scene, offset);
    auto* node = head;
    if (!node) return;
    do {
        auto* const next = cell<void*>(node, next_offset);
        ogl_mem_free_10057d08(node);
        node = next;
    } while (node);
    head = nullptr;
}

void release_point_lights(void* array, Address first) {
    while (first != cell<Address>(array, 12) + sizeof(void*) * cell<Word>(array, 0)) {
        const auto count = cell<Word>(array, 0);
        auto* const light = cell<void*>(reinterpret_cast<void*>(first), 0);
        if (count) {
            const auto end = cell<Address>(array, 12) + sizeof(void*) * count;
            auto slot = first;
            for (auto next = slot + sizeof(void*); next != end; next += sizeof(void*)) {
                cell<void*>(reinterpret_cast<void*>(slot), 0) = cell<void*>(reinterpret_cast<void*>(next), 0);
                slot += sizeof(void*);
            }
            ogl_empty_two_words_10005c80(slot, 1);
            cell<Word>(array, 0) = cell<Word>(array, 0) - 1u;
        }
        first = cell<Address>(array, 12);
        release_reference(light);
    }
}

void release_transient_entries() {
    auto count = ogl_frame_transient_count_101706c8;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* const entry = ogl_frame_transient_entries_101706d0[index];
        auto* const allocation = cell<void*>(entry, 0);
        cell<Word>(entry, 4) = 0;
        if (allocation) ogl_mem_free_10057d08(allocation);
        count = ogl_frame_transient_count_101706c8;
        clear_pointer(entry, 0);
    }
    ogl_frame_transient_count_101706c8 = 0;
}

void release_list(void* list, void* node) {
    while (node != list) {
        auto* const object = cell<void*>(node, 8);
        if (cell<Word>(list, 8)) {
            auto* const previous = cell<void*>(node, 0);
            auto* const next = cell<void*>(node, 4);
            clear_pointer(node, 4);
            cell<void*>(previous, 4) = next;
            cell<void*>(next, 0) = previous;
            clear_pointer(node, 0);
            ogl_mem_free_10057d08(node);
            cell<Word>(list, 8) = cell<Word>(list, 8) - 1u;
        }
        node = cell<void*>(list, 4);
        release_ogl_object_100060a0(object);
    }
}

void free_light_array(void* array) {
    if (const auto storage = cell<Word>(array, 12)) {
        ogl_empty_two_words_10005c80(storage, cell<Word>(array, 0));
        ogl_mem_free_10057d08(cell<void*>(array, 12));
        clear_pointer(array, 12);
        cell<Word>(array, 0) = 0;
        cell<Word>(array, 4) = 0;
    }
}

template<void (__fastcall* Clear)(void*, void*, void*)>
void clear_branch_tree(void* tree) {
    if (auto* const root = cell<void*>(tree, 12)) {
        Clear(tree, nullptr, root);
        clear_pointer(tree, 12);
    }
    clear_pointer(tree, 12);
    cell<Word>(tree, 0) = 0;
}

template<void (__fastcall* Clear)(void*)>
void clear_sorted_tree(void* tree) {
    if (cell<void*>(tree, 12)) Clear(tree);
    clear_pointer(tree, 12);
    cell<Word>(tree, 0) = 0;
}
} // namespace

// 10014C6C only forwards ECX to the renderer's child release.
void __fastcall release_ogl_scene_pbuffer_10014c6c(OglRendererStorage* renderer) {
    release_ogl_renderer_child_10014cab(renderer);
}

void __fastcall release_ogl_skidmark_texture_1000e0e0(void* pool) {
    if (auto* const texture = cell<void*>(pool, 0x1d000)) release_reference(at(texture, 8));
    clear_pointer(pool, 0x1d000);
}

void** __fastcall get_ogl_resource_list_begin_100571f0(void* list, void*, void** output) {
    cell<void*>(output, 0) = cell<void*>(list, 4);
    return output;
}

void** __fastcall erase_ogl_resource_list_node_10042c20(void* list, void*, void** output, void* node) {
    if (node != list && cell<Word>(list, 8)) {
        auto* const next = cell<void*>(node, 4);
        auto* const previous = cell<void*>(node, 0);
        cell<void*>(previous, 4) = next;
        clear_pointer(node, 4);
        cell<void*>(next, 0) = previous;
        clear_pointer(node, 0);
        ogl_mem_free_10057d08(node);
        cell<Word>(list, 8) = cell<Word>(list, 8) - 1u;
        node = next;
    }
    cell<void*>(output, 0) = node;
    return output;
}

void __fastcall clear_ogl_scene_heap_branch_10057460(void* tree, void*, void* node) {
    if (!node) return;
    if (auto* const left = cell<void*>(node, 8)) clear_ogl_scene_heap_branch_10057460(tree, nullptr, left);
    auto* const right = cell<void*>(node, 12);
    clear_pointer(node, 8);
    if (right) clear_ogl_scene_heap_branch_10057460(tree, nullptr, right);
    auto& guard = cell<Byte>(ogl_resource_shared_1017ad20, 0x0d);
    auto observed = guard;
    clear_pointer(node, 12);
    if (!(observed & 1u)) {
        guard = observed | 1u;
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        observed = guard;
        if (!(observed & 1u)) {
            guard = observed | 1u;
            register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
        }
    }
    ogl_mem_free_10057d08(node);
    cell<Word>(tree, 0) = cell<Word>(tree, 0) - 1u;
}

namespace {
template<bool ReadEnd = false>
void erase_list(void* list) {
    void* node;
    void* output;
    get_ogl_resource_list_begin_100571f0(list, nullptr, &node);
    const auto read_end = [&] {
        if constexpr (ReadEnd) {
            void* end;
            return *static_cast<void**>(get_ogl_resource_list_end_10042b80(list, nullptr, &end));
        } else {
            return list;
        }
    };
    while (node != read_end()) node = *erase_ogl_resource_list_node_10042c20(list, nullptr, &output, node);
}
} // namespace

// 10050840 receives scene+4. Offsets below are relative to the primary scene.
void __fastcall destroy_ogl_scene_resource_secondary_10050840(void* secondary) {
    const auto address = reinterpret_cast<Address>(secondary);
    auto* const scene = reinterpret_cast<void*>(address - 4u);
    auto* const renderer_reference = cell<void*>(scene, 0x0c);
    cell<const OglScenePrimaryTable*>(scene, 0) = &ogl_resource_table_100671c0;
    cell<const OglSceneAlternateTable*>(secondary, 0) = &ogl_resource_table_100671b0;
    release_reference(renderer_reference);
    release_ogl_scene_pbuffer_10014c6c(cell<OglRendererStorage*>(&ogl_renderer_interface_10079e64, 0));

    free_chain(scene, 0x2c07b, 0x24);
    free_chain(scene, 0x2c06a, 8);
    clear_ogl_tso_auxiliary_cache_100508ae(scene);
    free_chain(scene, 0x2c04a, 4);
    free_chain(scene, 0x2c056, 4);

    delete_owned(cell<void*>(scene, 0x2bee1));
    delete_owned(capture_next(scene, 0x2bee1, 0x2bee5));
    if (auto* child = capture_next(scene, 0x2bee5, 0x28)) release_reference(child);
    if (auto* child = capture_next(scene, 0x28, 0x2c)) release_reference(child);
    if (auto* child = capture_next(scene, 0x2c, 0x30)) release_reference(child);
    if (auto* child = capture_next(scene, 0x30, 0x34)) release_reference(child);
    const auto first_light = reinterpret_cast<Address>(capture_next(scene, 0x34, 0x2bf35));
    release_point_lights(at(scene, 0x2bf29), first_light);

    if (cell<Byte>(scene, 0x2c080)) {
        cell<Byte>(scene, 0x2c080) = 0;
        release_ogl_scene_shared_10031ba0(ogl_scene_shared_object_1017a788);
    }
    release_transient_entries();
    release_ogl_skidmark_texture_1000e0e0(at(scene, 0x30cd));
    release_ogl_effect_textures_1000cc10(at(scene, 0x38));

    delete_owned(cell<void*>(scene, 0x2bfa6));
    delete_owned(capture_next(scene, 0x2bfa6, 0x2bfaa));
    delete_owned(capture_next(scene, 0x2bfaa, 0x2bfae));
    delete_owned(capture_next(scene, 0x2bfae, 0x2bfb2));
    delete_owned(capture_next(scene, 0x2bfb2, 0x2c042));

    auto* const first_node = capture_next(scene, 0x2c042, 0x2bf5a);
    release_list(at(scene, 0x2bf56), first_node);
    erase_list(at(scene, 0x2bf76));
    release_list(at(scene, 0x2bf66), cell<void*>(scene, 0x2bf6a));
    release_list(at(scene, 0x2bf86), cell<void*>(scene, 0x2bf8a));
    release_list(at(scene, 0x2bf96), cell<void*>(scene, 0x2bf9a));

    auto* const current = cell<void*>(scene, 0x10);
    clear_pointer(ogl_material_draw_view_1017a90c, 0);
    if (current) release_ogl_object_100060a0(current);
    clear_pointer(scene, 0x10);

    clear_branch_tree<clear_ogl_archive_subtree_10023400>(at(scene, 0x2c02e));
    clear_sorted_tree<clear_ogl_region_depth_tree_10055690>(at(scene, 0x2c01a));
    clear_sorted_tree<clear_ogl_region_depth_tree_10055690>(at(scene, 0x2c006));
    clear_sorted_tree<clear_ogl_object_depth_tree_100555e0>(at(scene, 0x2bff2));
    clear_sorted_tree<clear_ogl_object_depth_tree_100555e0>(at(scene, 0x2bfde));
    clear_branch_tree<clear_ogl_light_depth_branch_10057200>(at(scene, 0x2bfca));
    clear_branch_tree<clear_ogl_light_depth_branch_10057200>(at(scene, 0x2bfb6));

    erase_list<true>(at(scene, 0x2bf96));
    erase_list<true>(at(scene, 0x2bf86));
    erase_list<true>(at(scene, 0x2bf76));
    erase_list(at(scene, 0x2bf66));
    erase_list(at(scene, 0x2bf56));
    free_light_array(at(scene, 0x2bf39));
    free_light_array(at(scene, 0x2bf29));

    clear_branch_tree<clear_ogl_scene_record_branch_10057ad0>(at(scene, 0x2bf15));
    clear_branch_tree<clear_ogl_scene_record_branch_10057ad0>(at(scene, 0x2bf01));
    clear_branch_tree<clear_ogl_scene_heap_branch_10057460>(at(scene, 0x2beed));
    clear_branch_tree<clear_ogl_scene_overlay_branch_1000cfd0>(at(scene, 0x30b9));
    destroy_ogl_named_base_10005f60(address != 4u ? secondary : nullptr);
}

} // namespace nr::graphics
