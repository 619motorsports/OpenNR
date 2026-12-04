#include "rts_native_float_conversion.h"

namespace nr::physics {

// rts.dll 0x1002609c/7, 0x100260a4/6, 0x100260ac/6, 0x100260b4/7 bytes.
const char rts_quiet_nan_1002609c[7] = "1#QNAN";
const char rts_infinity_100260a4[6] = "1#INF";
const char rts_indefinite_100260ac[6] = "1#IND";
const char rts_signaling_nan_100260b4[7] = "1#SNAN";

}
