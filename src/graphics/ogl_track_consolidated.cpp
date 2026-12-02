#include "ogl_renderer_frame_slots.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_hierarchy.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_track_mesh.h"
#include "ogl_track_overlay_builder.h"
#include "ogl_track_section_builder.h"
#include "ogl_framebuffer.h"

// === src/graphics/ogl_track_prepare.cpp ===
namespace nr::graphics {

namespace {

void clear_track_readers() {
    auto& root = ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 0xc);
    clear_ogl_resource_reader_subtree_10006420(ogl_resource_reader_cache_10075c44, nullptr, root);
    root = nullptr;
}

// rend_ogl.dll 10052790: load a track, compile its mesh, then insert it in the scene.
void* prepare_track(void* owner, void* archive, void* context, void* previous) {
    clear_track_readers();
    void* track = acquire_ogl_resource_reader_10005f70(archive, 1, 0);
    clear_track_readers();
    if (!track) {
        ogl_frame_field<void*>(ogl_resource_reader_cache_10075c44, 0xc) = nullptr;
        return nullptr;
    }
    ogl_frame_field<void*>(track, 0x10) = context;
    compile_ogl_track_mesh_1003c960(track, nullptr, archive);

    auto* const list = static_cast<std::uint8_t*>(owner) + 0x2bf56;
    void* position = list;
    if (previous) {
        const auto* const payload = static_cast<std::uint8_t*>(previous) - 0xc;
        position = ogl_frame_field<void*>(list, 4);
        while (position != list && ogl_frame_field<void*>(position, 8) != payload)
            position = ogl_frame_field<void*>(position, 4);
        if (position == list) {
            release_ogl_object_100060a0(track);
            clear_track_readers();
            return nullptr;
        }
        position = ogl_frame_field<void*>(position, 4);
    }
    void* inserted;
    insert_ogl_resource_list_10042fc0(list, nullptr, &inserted, &position, &track);
    if (inserted != list) {
        add_reference_ogl_object_100060d0(track);
        if (rebuild_ogl_resource_hierarchy_10053680(owner) == 1) {
            clear_track_readers();
            if (track) return static_cast<std::uint8_t*>(track) + 0xc;
            return nullptr;
        }
    }
    release_ogl_object_100060a0(track);
    clear_track_readers();
    return nullptr;
}

} // namespace

// rend_ogl.dll 10013B20: the scene and the other three words are stack arguments.
void* __stdcall create_ogl_compiled_track_10013b20(void* scene, void* archive, void* context, void* previous) {
    return prepare_track(scene, archive, context, previous);
}

} // namespace nr::graphics

// === src/graphics/ogl_track_mesh.cpp ===
namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

struct NodeSpan {
    void* first;
    void* end;
};

NodeSpan nodes(void* builder, unsigned head) {
    return {ogl_module_field<void*>(builder, head + 4), static_cast<Byte*>(builder) + head};
}

Word count(const void* builder, unsigned head) {
    return ogl_module_field<Word>(builder, head + 8);
}

bool allocate_bank(void* mesh, unsigned bank, Word elements) {
    void* storage;
    if (!ogl_mem_allocate_10057d0e(&storage, elements * sizeof(void*))) storage = nullptr;
    ogl_frame_field<void*>(mesh, bank + 4) = storage;
    return storage != nullptr;
}

void publish_bank(void* mesh, unsigned bank, NodeSpan list, bool assign_index) {
    for (auto* node = list.first; node != list.end; node = ogl_module_field<void*>(node, 4)) {
        auto& used = ogl_frame_field<Word>(mesh, bank);
        auto** const slots = ogl_frame_field<void**>(mesh, bank + 4);
        slots[used] = ogl_module_field<void*>(node, 8);
        if (assign_index) {
            const auto index = ogl_frame_field<Byte>(mesh, 0x24) + ogl_frame_field<Byte>(mesh, 0x2c) +
                               ogl_frame_field<Byte>(mesh, 0x1c);
            ogl_frame_field<std::uint16_t>(slots[used], 0xd) = static_cast<Byte>(index);
        }
        used = used + 1;
    }
}

// 1003C9E6..1003CDD6: the first bank joins both lists. The five others stay separate.
bool publish_mesh_groups(void* mesh, OglTrackSectionBuilder& sections, OglTrackOverlayBuilder& overlay) {
    ogl_frame_field<Word>(mesh, 0x14) = 0;
    if (!allocate_bank(mesh, 0x14, count(&overlay, 4) + count(&sections, 4))) return false;
    publish_bank(mesh, 0x14, nodes(&sections, 4), false);
    publish_bank(mesh, 0x14, nodes(&overlay, 4), false);
    for (unsigned bank = 0x1c; bank <= 0x3c; bank += 8)
        ogl_frame_field<Word>(mesh, bank) = 0;
    if (!allocate_bank(mesh, 0x1c, count(&sections, 0x14))) return false;
    publish_bank(mesh, 0x1c, nodes(&sections, 0x14), true);
    for (unsigned i = 0; i < 4; ++i)
        allocate_bank(mesh, 0x24 + i * 8, count(&overlay, 0x14 + i * 0x10));
    for (unsigned bank = 0x28; bank <= 0x40; bank += 8)
        if (!ogl_frame_field<void*>(mesh, bank)) return false;
    for (unsigned i = 0; i < 4; ++i)
        publish_bank(mesh, 0x24 + i * 8, nodes(&overlay, 0x14 + i * 0x10), i < 2);
    return true;
}

void discard_payloads(NodeSpan list, bool constructed) {
    for (auto* node = list.first; node != list.end; node = ogl_module_field<void*>(node, 4)) {
        if (auto* const payload = ogl_module_field<void*>(node, 8)) {
            if (constructed) clear_ogl_track_component_1003e1d0(payload);
            ogl_mem_free_10057d08(payload);
        }
    }
}

} // namespace

// rend_ogl.dll 1003C960: compile the track builders, publish groups, and update bounds.
std::uint32_t __fastcall compile_ogl_track_mesh_1003c960(void* mesh, void*, const void* archive) {
    const auto extra_steps = ogl_frame_field<std::int32_t>(ogl_renderer_interface_10079e64, 0x4a);
    auto* const source = const_cast<void*>(archive);
    OglTrackSectionBuilder sections;
    construct_ogl_track_section_builder_1003e290(&sections, nullptr, ogl_module_field<void*>(mesh, 0x10), source,
        ogl_module_field<void**>(source, 0x4e), ogl_module_field<std::int32_t>(source, 0x42),
        ogl_module_field<void**>(source, 0x52), ogl_module_field<std::int32_t>(source, 0x46));
    if (build_ogl_track_section_1003e450(&sections) == 0) {
        seed_ogl_track_mesh_bounds(mesh, source);
        destroy_ogl_track_section_builder(&sections);
        return 0;
    }

    OglTrackOverlayBuilder overlay;
    construct_ogl_track_overlay_1003f0c0(&overlay, nullptr, ogl_module_field<void*>(mesh, 0x10), source,
        ogl_module_field<void**>(source, 0x4e), ogl_module_field<std::int32_t>(source, 0x42),
        ogl_module_field<void**>(source, 0x56), ogl_module_field<std::int32_t>(source, 0x4a));
    if (build_ogl_track_overlay_1003fab0(&overlay) != 0) {
        if (publish_mesh_groups(mesh, sections, overlay)) {
            finish_ogl_track_mesh_geometry(mesh, source, extra_steps);
            destroy_ogl_track_overlay_1003f370(&overlay);
            destroy_ogl_track_section_builder(&sections);
            return 1;
        }
        if (auto* const bank = ogl_frame_field<void*>(mesh, 0x18)) ogl_mem_free_10057d08(bank);
        ogl_frame_field<void*>(mesh, 0x18) = nullptr;
        ogl_frame_field<Word>(mesh, 0x14) = 0;
        discard_payloads(nodes(&overlay, 0x14), true);
        discard_payloads(nodes(&overlay, 0x24), true);
        discard_payloads(nodes(&overlay, 4), false);
    }
    discard_ogl_track_section_payloads(&sections);
    destroy_ogl_track_overlay_1003f370(&overlay);
    destroy_ogl_track_section_builder(&sections);
    return 0;
}

} // namespace nr::graphics
