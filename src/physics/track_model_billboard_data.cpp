#include "track_model_billboard.h"

namespace nr::physics {
void* const billboard_descriptor_table_006f86bc[6] = {
    reinterpret_cast<void*>(archive_model_billboard_005e0980),
    reinterpret_cast<void*>(model_billboard_class_005e3cf0),
    reinterpret_cast<void*>(delete_model_billboard_005e3d00),
    reinterpret_cast<void*>(describe_model_billboard_005d9c10),
    reinterpret_cast<void*>(query_model_billboard_005d9ca0),
    reinterpret_cast<void*>(clone_model_billboard_005d9cd0),
};
char billboard_descriptor_class_00754f5c[20] = "BillboardDescriptor";
char billboard_registration_name_007546f4[20] = "BillboardDescriptor";
char billboard_translation_format_007549bc[34] = "%stranslate x, y, z = %f, %f, %f\n";
char billboard_axis_format_007549e0[29] = "%saxis x, y, z = %f, %f, %f\n";
ModelDescriptorRegistration billboard_registration_00f5e880 = {};
}
