#include "ogl_resource_reader_cache.h"

namespace nr::graphics {

// rend_ogl.dll 10075C44..10075C57, 10075C58, and 10075C5C..10075C5F.
alignas(4) std::uint8_t ogl_resource_reader_cache_10075c44[20]{};
std::uint8_t ogl_resource_reader_cleanup_guard_10075c58[1]{};
alignas(4) std::uint8_t ogl_resource_reader_registry_10075c5c[4]{};
alignas(4) std::uint8_t ogl_resource_reader_allocator_10194120[0x1a]{};

}
