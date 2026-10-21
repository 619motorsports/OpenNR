#include "profile_format_address.h"

static_assert(sizeof(void*) == 4);

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10015D60..10015D65. First private, unqualified hypothesis.
const void* __cdecl ogl_profile_format_address_10015d60(std::uint32_t) {
    return ogl_profile_format_address_10070d4c;
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
