#include "ogl_gamma_control.h"

namespace nr::graphics {
// rend_ogl.dll 100653D4, four bytes; bounded by two independently used DWORD floats.
const std::uint32_t ogl_gamma_divisor_100653d4 = 0x437f0000;
// rend_ogl.dll 10065F3C, four bytes; follows the final independently referenced table cell.
const std::uint32_t ogl_gamma_maximum_10065f3c = 0x477fff00;
// rend_ogl.dll 10065F40, eight bytes; followed by an independently used DWORD float.
alignas(8) const std::uint32_t ogl_gamma_multiplier_10065f40[2] = {0, 0x40efffe0};
}
