#include "track_model_lod_morph.h"

namespace nr::physics {
void* const lod_morph_table_006f87b0[9] = {
    reinterpret_cast<void*>(archive_lod_morph_005e2170),
    reinterpret_cast<void*>(lod_morph_class_005e4110),
    reinterpret_cast<void*>(delete_lod_morph_005e4120),
    reinterpret_cast<void*>(describe_model_morph_vertices_005dc790),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_lod_morph_005dd520),
    reinterpret_cast<void*>(build_model_morph_vertices_005dba00),
    reinterpret_cast<void*>(morph_vertices_coordinates_005dbae0),
    reinterpret_cast<void*>(morph_vertices_count_005dbad0)
};
char lod_morph_registration_name_00754790[29] = "LodMorphVertexListDescriptor";
char lod_morph_class_name_00755064[29] = "LodMorphVertexListDescriptor";
ModelDescriptorRegistration lod_morph_registration_00f5e898{};
}
