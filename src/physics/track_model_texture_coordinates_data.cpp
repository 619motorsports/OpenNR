#include "track_model_texture_coordinates.h"

namespace nr::physics {
void* const texture_coordinates_table_006f8740[6] = {
    reinterpret_cast<void*>(archive_model_texture_coordinates_005e0ed0),
    reinterpret_cast<void*>(model_texture_coordinates_class_005e3e50),
    reinterpret_cast<void*>(delete_model_texture_coordinates_005e3e60),
    reinterpret_cast<void*>(nr2003::menus::describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(nr2003::menus::query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(clone_model_texture_coordinates_005db0d0)
};
void* const texture_coordinate_channels_table_006f8758[1] = {
    reinterpret_cast<void*>(delete_texture_coordinate_channels_005e4a40)
};
char texture_coordinates_class_00754fbc[24] = "TextureCoordsDescriptor";
char texture_coordinates_registration_name_00754720[24] = "TextureCoordsDescriptor";
ModelDescriptorRegistration texture_coordinates_registration_00f6e374{};
}
