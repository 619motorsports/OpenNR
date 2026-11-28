#include "ogl_named_resource_virtuals.h"
#include "ogl_compiled_state.h"
#include "ogl_named_region_construct_draw.h"
#include "ogl_named_resource_draw.h"
#include "ogl_named_resource_split.h"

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

const void* const ogl_named_resource_table_10066d84[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_compact_reference_10031250),
};

const void* const ogl_named_resource_table_10066d90[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(draw_ogl_region_resource_100300d0),
    reinterpret_cast<const void*>(width_ogl_compact_region_100302b0),
    reinterpret_cast<const void*>(height_ogl_compact_region_100302d0),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(update_ogl_compact_pixels_1002ff80),
    reinterpret_cast<const void*>(populate_ogl_compact_resource_1002fce0),
};

const void* const ogl_named_resource_table_10066db0[7]{
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

const void* const ogl_named_resource_table_10066dcc[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_split_reference_10031350),
};

const void* const ogl_named_resource_table_10066dd8[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(draw_ogl_split_resource_10030fc0),
    reinterpret_cast<const void*>(width_ogl_split_region_10031100),
    reinterpret_cast<const void*>(height_ogl_split_region_10031120),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(reject_ogl_named_update_10031280),
    reinterpret_cast<const void*>(populate_ogl_split_resource_10030760),
};

const void* const ogl_named_resource_table_10066df8[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_tiled_reference_10031320),
};

const void* const ogl_named_resource_table_10066e04[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(draw_ogl_compact_resource_10030570),
    reinterpret_cast<const void*>(width_ogl_tiled_region_10030680),
    reinterpret_cast<const void*>(height_ogl_tiled_region_100306a0),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(reject_ogl_named_update_10031280),
    reinterpret_cast<const void*>(populate_ogl_region_resource_10030350),
};

const void* const ogl_named_resource_table_10066e24[3]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_named_reference_100312f0),
};

const void* const ogl_named_resource_table_10066e30[8]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(count_ogl_named_regions_1002eef0),
    reinterpret_cast<const void*>(reject_ogl_named_update_10031280),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

namespace {
// 10031380 restores the worklist table and frees only on flag bit 0.
void* __fastcall delete_ogl_split_base_10031380(void* object, void*, std::uint8_t flags) {
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066e50;
    if (flags & 1u) ogl_mem_free_10057d08(object);
    return object;
}
}

const void* const ogl_named_resource_table_10066e50[1]{
    reinterpret_cast<const void*>(delete_ogl_split_base_10031380),
};

}
