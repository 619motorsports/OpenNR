#include "ogl_convex_region.h"
#include "ogl_named_resource_virtuals.h"

namespace nr::graphics {
// rend_ogl.dll 10065F18..10065F23; the primary table follows immediately.
void* const ogl_convex_reference_table_10065f18[3] = {
    reinterpret_cast<void*>(&retain_ogl_named_secondary_100317b0),
    reinterpret_cast<void*>(&release_ogl_named_secondary_10057d00),
    reinterpret_cast<void*>(&delete_ogl_convex_region_10015ab0)
};
// rend_ogl.dll 10065F24..10065F3B; an independent FLOAT starts at 10065F3C.
void* const ogl_convex_table_10065f24[6] = {
    reinterpret_cast<void*>(&retain_ogl_named_resource_10055410),
    reinterpret_cast<void*>(&release_ogl_named_resource_10055420),
    reinterpret_cast<void*>(&set_ogl_convex_flags_10015a30),
    reinterpret_cast<void*>(&set_ogl_convex_color_10015a40),
    reinterpret_cast<void*>(&set_ogl_convex_bounds_10015a50),
    reinterpret_cast<void*>(&set_ogl_convex_descriptor_10015a80)
};
// Distinct native writable strings. Alignment bytes are not part of either owner.
char ogl_convex_source_10070ea8[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\oglrend.cpp";
char ogl_convex_name_10070eec[13] = "ConvexRegion";
}
