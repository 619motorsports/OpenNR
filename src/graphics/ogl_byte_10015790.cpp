#include "ogl_byte_10015790.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr::graphics {
// rend_ogl.dll 10015790..10015796.
std::uint8_t __fastcall ogl_read_byte_10015790(const void* object) {
    return *(static_cast<const volatile std::uint8_t*>(object) + 0x6bf);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
