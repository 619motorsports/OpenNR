#include "rts_native_float_conversion.h"

namespace nr::physics {

// rts.dll: complete original owners, 66 bytes.
std::uint32_t rts_decimal_point_1002c840 = 0x2e;
const double rts_float_zero_100255f0 = 0.0;
const char rts_exponent_template_100255f8[6] = "e+000";
RtsFloatDescriptor rts_double_descriptor_1002ef60 = {{1024, -1023, 53, 11, 64, 1023}};
RtsFloatDescriptor rts_single_descriptor_1002ef78 = {{128, -127, 24, 8, 32, 127}};

}
