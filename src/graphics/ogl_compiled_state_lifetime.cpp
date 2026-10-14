#include "ogl_compiled_state.h"

namespace nr::graphics {

// rend_ogl.dll 10023000..1002303B.
void* __fastcall delete_compiled_state_10023000(void* object, void*, std::uint8_t flags) {
    ogl_module_store(object, 8, ogl_pool_table_10066558);
    ogl_module_store(object, 0x2C, ogl_pool_table_10066554);
    ogl_module_store(object, 0x34, ogl_pool_table_1006654c);
    ogl_module_store(object, 0x2C, ogl_pool_table_10065ef4);
    ogl_module_store(object, 0, ogl_pool_table_100658bc);
    if (flags & 1) ogl_mem_free_10057d08(object);
    return object;
}

// rend_ogl.dll 10023520..10023527.
void* __fastcall delete_compiled_state_subobject_10023520(void* subobject, void*, std::uint8_t flags) {
    return delete_compiled_state_10023000(static_cast<std::uint8_t*>(subobject) - 0x2C, nullptr, flags);
}

// rend_ogl.dll 10015900..1001591F.
void* __fastcall delete_ogl_pool_base_10015900(void* object, void*, std::uint8_t flags) {
    ogl_module_store(object, 0, ogl_pool_table_10065ef4);
    if (flags & 1) ogl_mem_free_10057d08(object);
    return object;
}

}
