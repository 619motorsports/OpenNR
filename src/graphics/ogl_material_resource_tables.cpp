#include "ogl_material_resource.h"
namespace nr::graphics {
void* const ogl_material_reference_table_100667c0[5] = {
    reinterpret_cast<void*>(&retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(&release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(&delete_ogl_material_reference_1002de60),
    reinterpret_cast<void*>(&apply_ogl_material_lighting_1002a8e0),
    reinterpret_cast<void*>(&end_ogl_material_1002ac40),
};
void* const ogl_material_nv_reference_table_100667d4[5] = {
    reinterpret_cast<void*>(&retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(&release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(&delete_ogl_material_reference_1002de60),
    reinterpret_cast<void*>(&apply_ogl_nv_material_1002a9c0),
    reinterpret_cast<void*>(&end_ogl_effect_material_1002ac30),
};
void* const ogl_material_combiner_reference_table_100667e8[5] = {
    reinterpret_cast<void*>(&retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(&release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(&delete_ogl_material_reference_1002de60),
    reinterpret_cast<void*>(&apply_ogl_combiner_material_1002aaf0),
    reinterpret_cast<void*>(&end_ogl_effect_material_1002ac30),
};
}
