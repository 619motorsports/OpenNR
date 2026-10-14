#include "ogl_renderer_module.h"

namespace nr::graphics {

namespace {
OglPoolStorage* allocate_pool() {
    void* allocation;
    if (!ogl_mem_allocate_10057d0e(&allocation, 0x40) || !allocation) return nullptr;
    auto* pool = static_cast<OglPoolStorage*>(allocation);
    ogl_module_store(pool, 4, std::uint32_t(1));
    ogl_module_store(pool, 0, ogl_pool_table_100658bc);
    ogl_module_store(pool, 8, ogl_pool_table_1006597c);
    ogl_module_store(pool, 12, std::uint32_t(0));
    initialize_ogl_pool_state_10015920(reinterpret_cast<OglPoolInitialState*>(pool->bytes + 0x10));
    ogl_module_store(pool, 0x30, std::uint32_t(1));
    ogl_module_store(pool, 0x2C, ogl_pool_table_10065ef4);
    ogl_module_store(pool, 0x34, ogl_pool_table_100665a4);
    ogl_module_store(pool, 0x38, std::uint32_t(0));
    ogl_module_store(pool, 0x3C, std::uint32_t(0));
    ogl_module_store(pool, 0, ogl_pool_table_10066560);
    ogl_module_store(pool, 8, ogl_pool_table_10066558);
    ogl_module_store(pool, 0x2C, ogl_pool_table_10066554);
    ogl_module_store(pool, 0x34, ogl_pool_table_1006654c);
    return pool;
}
}

// rend_ogl.dll 10021C60..10021DF4.
std::int32_t __cdecl begin_ogl_pools_10021c60() {
    ogl_pool_1007a664 = allocate_pool();
    ogl_pool_1007a668 = allocate_pool();
    auto* third = allocate_pool();
    ogl_pool_1007a66c = third;
    if (!ogl_pool_1007a664 || !ogl_pool_1007a668 || !third) return 0;
    set_ogl_pool_parameter_10021e40(0.0f);
    return 1;
}

// rend_ogl.dll 10021E00..10021E37.
void __cdecl end_ogl_pools_10021e00() {
    release_ogl_object_100060a0(ogl_pool_1007a664);
    release_ogl_object_100060a0(ogl_pool_1007a668);
    release_ogl_object_100060a0(ogl_pool_1007a66c);
    ogl_pool_1007a664 = nullptr;
    ogl_pool_1007a668 = nullptr;
    ogl_pool_1007a66c = nullptr;
}

// rend_ogl.dll 10021E40..10021E88.
void __cdecl set_ogl_pool_parameter_10021e40(float value) {
    using Set = void (__thiscall*)(void*, float);
    auto* field = ogl_pool_1007a664->bytes + 0x34;
    auto* table = ogl_module_field<void**>(field, 0);
    reinterpret_cast<Set>(table[0])(field, value * ogl_pool_scale_100665b0);
    field = ogl_pool_1007a668->bytes + 0x34;
    table = ogl_module_field<void**>(field, 0);
    reinterpret_cast<Set>(table[0])(field, value * ogl_pool_scale_100665ac);
    field = ogl_pool_1007a66c->bytes + 0x34;
    table = ogl_module_field<void**>(field, 0);
    reinterpret_cast<Set>(table[0])(field, value);
}

}
