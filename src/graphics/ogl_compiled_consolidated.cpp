#include "ogl_compiled_state.h"

// === src/graphics/ogl_compiled_state_lifetime.cpp ===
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

// === src/graphics/ogl_compiled_state_error.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005954C..10059554; actual module error path, not a host abort.
void __cdecl ogl_purecall_1005954c() { ogl_amsg_exit_1005a5ba(25); }

}

// === src/graphics/ogl_compiled_state_data.cpp ===
namespace nr::graphics {

char compiled_state_name_1007196c[22] = "CompiledStateVariable";

}
