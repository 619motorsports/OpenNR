#include "ogl_crt_dispatcher.h"

namespace nr::graphics {
// rend_ogl.dll 1006A2FC..1006A30B, the four-slot C initializer range.
OglExitCallback ogl_c_initializers_1006a2fc[4] = {
    nullptr,
    initialize_ogl_exit_list_100595e5,
    initialize_ogl_streams_10059a96,
    initialize_ogl_multibyte_10062f73
};

volatile std::uint32_t ogl_os_build_1017a984{};
volatile std::uint32_t ogl_os_version_1017a988{};
volatile std::uint32_t ogl_os_major_1017a98c{};
volatile std::uint32_t ogl_os_minor_1017a990{};
volatile std::int32_t ogl_runtime_attaches_1017a9c8{};
}
