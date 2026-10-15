#include "ogl_fp_startup.h"

namespace nr::graphics {
OglExitCallback ogl_fp_initializer_100724a8 = initialize_ogl_fp_100594fc;
OglFloatFormat volatile ogl_float_format_100727f4 = reinterpret_cast<OglFloatFormat>(ogl_fp_trap_10060355);
OglFloatText volatile ogl_float_trim_100727f8 = reinterpret_cast<OglFloatText>(ogl_fp_trap_10060355);
OglFloatAssign volatile ogl_float_assign_100727fc = reinterpret_cast<OglFloatAssign>(ogl_fp_trap_10060355);
OglFloatText volatile ogl_float_decimal_10072800 = reinterpret_cast<OglFloatText>(ogl_fp_trap_10060355);
OglFloatSign volatile ogl_float_sign_10072804 = reinterpret_cast<OglFloatSign>(ogl_fp_trap_10060355);
OglFloatFormat volatile ogl_float_format_10072808 = reinterpret_cast<OglFloatFormat>(ogl_fp_trap_10060355);
volatile std::uint32_t ogl_processor_fp_feature_1017a97c{};
const double ogl_divide_threshold_10067400 = 1.0;
const double ogl_divide_numerator_10067408 = 4195835.0;
const double ogl_divide_denominator_10067410 = 3145727.0;
const char ogl_feature_proc_name_10067418[26] = "IsProcessorFeaturePresent";
const char ogl_feature_module_name_10067434[9] = "KERNEL32";
}
