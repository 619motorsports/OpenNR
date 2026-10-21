#include "track_model_transform.h"

namespace nr::physics {
void* const transform_descriptor_table_006f8684[7] = {
    reinterpret_cast<void*>(archive_transform_descriptor_005e07f0),
    reinterpret_cast<void*>(model_transform_class_005e3c70),
    reinterpret_cast<void*>(delete_model_transform_005e3c80),
    reinterpret_cast<void*>(describe_model_transform_005d9730),
    reinterpret_cast<void*>(query_model_transform_005d97c0),
    reinterpret_cast<void*>(clone_model_transform_005d97f0),
    reinterpret_cast<void*>(share_model_transform_005d9630),
};
char transform_descriptor_class_00754f2c[20] = "TransformDescriptor";
char transform_registration_name_007546e0[20] = "TransformDescriptor";
char transform_position_format_00754980[24] = "%sx, y, z = %f, %f, %f\n";
char transform_angles_format_00754998[33] = "%spitch, yaw, roll = %f, %f, %f\n";
ModelDescriptorRegistration transform_registration_00f6e3c8 = {};
}
