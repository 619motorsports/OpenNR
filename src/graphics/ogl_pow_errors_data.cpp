#include "ogl_pow_errors.h"

namespace nr::graphics {
// rend_ogl.dll 10072CA0, the largest finite binary64 value.
alignas(4) std::uint32_t ogl_pow_exception_maximum_10072ca0[2] = {0xffffffff, 0x7fefffff};
// rend_ogl.dll 10072CB8, complete writable 10-byte payload.
alignas(4) std::uint8_t ogl_pow_exception_large_10072cb8[10] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x10, 0x44};
// rend_ogl.dll 10072CC4, complete writable 10-byte payload.
alignas(4) std::uint8_t ogl_pow_exception_tiny_10072cc4[10] = {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x30};
// rend_ogl.dll 100750A8, complete writable 4-byte payload.
alignas(4) volatile std::uint32_t ogl_pow_matherr_selector_100750a8 = 0x00002694;
}
