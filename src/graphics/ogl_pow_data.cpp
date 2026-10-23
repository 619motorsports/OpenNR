#include "ogl_pow.h"

namespace nr::graphics {
// rend_ogl.dll 100724C8, complete 4-byte writable payload.
alignas(4) char ogl_pow_name_100724c8[4] = "pow";
// rend_ogl.dll 10072810, complete 10-byte writable payload.
alignas(4) std::uint8_t ogl_pow_pole_10072810[10] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xff, 0x7f};
// rend_ogl.dll 10072870, complete 10-byte writable payload.
alignas(4) std::uint8_t ogl_pow_nan_10072870[10] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0xff, 0xff};
// rend_ogl.dll 100724C0, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_half_100724c0[2] = {0x00000000, 0x3fe00000};
// rend_ogl.dll 100674CC, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_upshift_100674cc[2] = {0x00000000, 0x40980000};
// rend_ogl.dll 100674BC, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_minimum_100674bc[2] = {0x00000000, 0x00100000};
// rend_ogl.dll 100674DC, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_underflow_100674dc[2] = {0x00000000, 0x00000000};
// rend_ogl.dll 100674C4, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_downshift_100674c4[2] = {0x00000000, 0xc0980000};
// rend_ogl.dll 100674B4, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_maximum_100674b4[2] = {0xffffffff, 0x7fefffff};
// rend_ogl.dll 100674D4, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_overflow_100674d4[2] = {0x00000000, 0x7ff00000};
// rend_ogl.dll 10072C98, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_special_nan_10072c98[2] = {0x00000000, 0xfff80000};
// rend_ogl.dll 10072C90, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_infinity_10072c90[2] = {0x00000000, 0x7ff00000};
// rend_ogl.dll 10072CB0, complete 8-byte writable payload.
alignas(4) std::uint32_t ogl_pow_negative_zero_10072cb0[2] = {0x00000000, 0x80000000};
// rend_ogl.dll 100674E8, complete 8-byte read-only payload.
alignas(4) const std::uint32_t ogl_pow_two_100674e8[2] = {0x00000000, 0x40000000};
}
