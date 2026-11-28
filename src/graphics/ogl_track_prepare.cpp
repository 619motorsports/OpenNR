#include "ogl_renderer_frame_slots.h"
#include "ogl_resource_factory_lists.h"
#include "ogl_resource_hierarchy.h"
#include "ogl_resource_reader_cache.h"
#include "ogl_track_mesh.h"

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
