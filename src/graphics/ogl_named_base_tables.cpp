#include "ogl_named_resource_virtuals.h"
#include "ogl_compiled_state.h"

namespace nr::graphics {

// rend_ogl.dll 10065550..10065557, the complete two-entry primary base table.
void* ogl_named_resource_table_10065550[2] = {
    reinterpret_cast<void*>(ogl_purecall_1005954c),
    reinterpret_cast<void*>(ogl_purecall_1005954c)
};

// rend_ogl.dll 100656D8..100656E3, the complete three-entry secondary base table.
void* ogl_named_resource_table_100656d8[3] = {
    reinterpret_cast<void*>(retain_ogl_named_reference_10005f30),
    reinterpret_cast<void*>(release_ogl_named_reference_10005f40),
    reinterpret_cast<void*>(delete_ogl_named_base_10006110)
};

}
