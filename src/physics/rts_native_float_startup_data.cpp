#include "rts_native_float_startup.h"

namespace nr::physics {

// rts.dll 0x100255b0/0x100255b8/0x100255c0, exact original double values.
const double rts_fdiv_threshold = 1.0;
const double rts_fdiv_numerator = 4195835.0;
const double rts_fdiv_denominator = 3145727.0;
// rts.dll 0x100255c8/0x100255e4, exact original native API query names.
const char rts_processor_feature_name[26] = "IsProcessorFeaturePresent";
const char rts_processor_library[9] = "KERNEL32";

}
