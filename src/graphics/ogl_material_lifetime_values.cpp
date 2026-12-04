#include "ogl_material_lifetime.h"
namespace nr::graphics {
// rend_ogl.dll 10025ED0, 40 bytes; publish the new head before its next link.
void* __cdecl register_ogl_material_reader_10025ed0() {
    ogl_frame_field<const char*>(ogl_material_reader_entry_100dc318, 4) = ogl_material_reader_label_10071aa4;
    ogl_frame_field<void*>(ogl_material_reader_entry_100dc318, 8) = reinterpret_cast<void*>(create_ogl_material_reader_1002da00);
    auto* registry = get_ogl_resource_reader_registry_10006090();
    auto* previous = ogl_frame_field<void*>(registry, 0);
    ogl_frame_field<void*>(registry, 0) = ogl_material_reader_entry_100dc318;
    ogl_frame_field<void*>(ogl_material_reader_entry_100dc318, 0) = previous;
    return registry;
}
}
