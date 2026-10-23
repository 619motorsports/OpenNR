#include "ogl_material_lifetime.h"
namespace nr::graphics {
#pragma section(".rdata", read)
// rend_ogl.dll 10066730..1006673B; the next installed interface starts at 1006673C.
__declspec(allocate(".rdata")) void* ogl_material_aux_table_10066730[3] = {
    reinterpret_cast<void*>(retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(delete_ogl_material_aux_1002dd60)
};
}
