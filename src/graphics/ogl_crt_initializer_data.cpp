#include "ogl_crt_error.h"
#include "ogl_crt_stream.h"
#include "ogl_crt_lowio.h"
#include "ogl_crt_output.h"
#include "ogl_crt_input.h"
#include "ogl_space_bridge_10059edb.h"
#include "ogl_integer_runtime.h"
#include "ogl_text_wrappers.h"
#include "ogl_fp_startup.h"
#include "ogl_float_conversion.h"
#include "../core/crt_scan.h"
#include "../core/crt_c_initializers.h"
#include <cstring>
#include <cstdarg>
#include "ogl_crt_format.h"
#include "ogl_crt_tls.h"
#include <initializer_list>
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
