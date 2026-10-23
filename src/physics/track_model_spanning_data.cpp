#include "track_model_spanning.h"

namespace nr::physics {
void* const spanning_embedded_table_006f87f8[1] = {
    reinterpret_cast<void*>(delete_spanning_embedded_005e4a30)
};
void* const spanning_table_006f87fc[9] = {
    reinterpret_cast<void*>(archive_spanning_005e2250),
    reinterpret_cast<void*>(spanning_class_005e4190),
    reinterpret_cast<void*>(delete_spanning_005e41a0),
    reinterpret_cast<void*>(describe_spanning_005de0e0),
    reinterpret_cast<void*>(query_spanning_005de130),
    reinterpret_cast<void*>(clone_spanning_005de170),
    reinterpret_cast<void*>(build_spanning_005ddaa0),
    reinterpret_cast<void*>(spanning_coordinates_005dda60),
    reinterpret_cast<void*>(spanning_count_005ddbd0)
};
void* const spanning_visitor_table_006f8820[1] = {
    reinterpret_cast<void*>(visit_spanning_005dd990)
};
char spanning_registration_name_007547d0[29] = "SpanningVertexListDescriptor";
char spanning_class_name_007550a4[29] = "SpanningVertexListDescriptor";
char spanning_vertex_format_00754b08[21] = "%snum_vertices = %f\n";
char spanning_frame_format_00754b20[23] = "%snum_ref_frames = %f\n";
ModelDescriptorRegistration spanning_registration_00f5e8f8{};
}
