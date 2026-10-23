#include "track_model_self_lighting.h"

namespace nr::physics {
void* const self_lighting_descriptor_table_006f86d4[6] = {
    reinterpret_cast<void*>(archive_model_self_lighting_005e0a70),
    reinterpret_cast<void*>(model_self_lighting_class_005e3d30),
    reinterpret_cast<void*>(delete_model_self_lighting_005e3d40),
    reinterpret_cast<void*>(describe_model_self_lighting_005d9e90),
    reinterpret_cast<void*>(query_model_self_lighting_005d9f80),
    reinterpret_cast<void*>(clone_model_self_lighting_005d9fb0),
};
char self_lighting_descriptor_class_00754f70[23] = "SelfLightingDescriptor";
char self_lighting_registration_name_00754708[23] = "SelfLightingDescriptor";
char self_lighting_diffuse_true_00754a00[5] = "true";
char self_lighting_diffuse_false_00754a08[6] = "false";
char self_lighting_diffuse_format_00754a10[47] = "%sdiffuse light set, r, g, b = %s, %f, %f, %f\n";
char self_lighting_specular_true_00754a40[5] = "true";
char self_lighting_specular_false_00754a48[6] = "false";
char self_lighting_specular_format_00754a50[48] = "%sspecular light set, r, g, b = %s, %f, %f, %f\n";
char self_lighting_ambient_true_00754a80[5] = "true";
char self_lighting_ambient_false_00754a88[6] = "false";
char self_lighting_ambient_format_00754a90[47] = "%sambient light set, r, g, b = %s, %f, %f, %f\n";
ModelDescriptorRegistration self_lighting_registration_00f6e35c = {};
}
