#include "track_model_state_morph.h"

namespace nr::physics {
void* const state_morph_table_006f87d4[9] = {
    reinterpret_cast<void*>(archive_state_morph_005e21e0),
    reinterpret_cast<void*>(state_morph_class_005e4150),
    reinterpret_cast<void*>(delete_state_morph_005e4160),
    reinterpret_cast<void*>(describe_model_morph_vertices_005dc790),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_state_morph_005dd640),
    reinterpret_cast<void*>(build_model_morph_vertices_005dba00),
    reinterpret_cast<void*>(morph_vertices_coordinates_005dbae0),
    reinterpret_cast<void*>(morph_vertices_count_005dbad0)
};
char state_morph_registration_name_007547b0[31] = "StateMorphVertexListDescriptor";
char state_morph_class_name_00755084[31] = "StateMorphVertexListDescriptor";
ModelDescriptorRegistration state_morph_registration_00f6e398{};
}
