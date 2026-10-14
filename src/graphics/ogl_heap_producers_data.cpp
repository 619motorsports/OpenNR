#include "ogl_heap_producers.h"

namespace nr::graphics {
OglLegacyRegion ogl_legacy_region_10072f00 = {
    &ogl_legacy_region_10072f00, &ogl_legacy_region_10072f00,
    ogl_legacy_region_10072f00.pairs, ogl_legacy_region_10072f00.pairs,
    reinterpret_cast<std::uint8_t*>(0xffffffffu), reinterpret_cast<std::uint8_t*>(0xffffffffu),
    {{0xf0, 0xf1}}, {}
};
OglLegacyRegion* volatile ogl_legacy_current_10074f20 = &ogl_legacy_region_10072f00;
volatile std::uint32_t ogl_legacy_committed_1017ab54;
volatile std::uint32_t ogl_small_capacity_101943c8;
std::uint8_t* volatile ogl_small_current_101943d0;
volatile std::uint32_t ogl_small_field_101943d4;
volatile std::int32_t ogl_small_count_101943d8;
std::uint8_t* volatile ogl_small_headers_101943dc;
}
