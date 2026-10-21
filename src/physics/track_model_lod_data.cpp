#include "track_model_lod.h"
#include "track_model_pointer_archive.h"

namespace nr::physics {
char lod_descriptor_name_00754f00[20] = "LodSwitchDescriptor";
char lod_position_format_00754958[24] = "%sx, y, z = %f, %f, %f\n";
char lod_distance_format_00754970[13] = "%sdist = %f\n";
void* const lod_descriptor_table_006f8654[6] = {
    reinterpret_cast<void*>(archive_model_samples_005e04f0),
    reinterpret_cast<void*>(model_lod_class_005e3bf0),
    reinterpret_cast<void*>(delete_model_lod_005e3c00),
    reinterpret_cast<void*>(describe_model_lod_005d9190),
    reinterpret_cast<void*>(query_model_lod_005d9220),
    reinterpret_cast<void*>(clone_model_lod_005d9260)
};
static_assert(sizeof(lod_descriptor_table_006f8654) == 24);
}
