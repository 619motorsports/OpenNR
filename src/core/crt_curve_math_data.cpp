#include "../platform/msvc_alias.h"
#include "crt_curve_math.h"

#include <limits>

namespace nr2003::core {

// Main 0075CBB4. The floor control remains in the generated data views.
std::uint32_t crt_ceil_control_0075cbb4[1] = {0x1B3F};

std::uint32_t crt_modf_control_0075cc30 = 0x1F3F;
double crt_modf_nan_0075d568 = -std::numeric_limits<double>::quiet_NaN();

const char crt_math_name_006fff34[4] = "exp";
const char crt_math_name_006fff30[4] = "pow";
const char crt_math_name_006fff2c[4] = "log";
const char crt_math_name_006fff24[6] = "log10";
const char crt_math_name_006fff1c[5] = "sinh";
const char crt_math_name_006fff14[5] = "cosh";
const char crt_math_name_006fff0c[5] = "tanh";
const char crt_math_name_006fff04[5] = "asin";
const char crt_math_name_006ffefc[5] = "acos";
const char crt_math_name_006ffef4[5] = "atan";
const char crt_math_name_006ffeec[6] = "atan2";
const char crt_math_name_006ffee4[5] = "sqrt";
const char crt_math_name_006ffee0[4] = "sin";
const char crt_math_name_006ffedc[4] = "cos";
const char crt_math_name_006ffed8[4] = "tan";
const char crt_math_name_006ffed0[5] = "ceil";
const char crt_math_name_006ffec8[6] = "floor";
const char crt_math_name_006ffec0[5] = "fabs";
const char crt_math_name_006ffeb8[5] = "modf";
const char crt_math_name_006ffeb0[6] = "ldexp";
const char crt_math_name_006ffea8[6] = "_cabs";
const char crt_math_name_006ffea0[7] = "_hypot";
const char crt_math_name_006ffe98[5] = "fmod";
const char crt_math_name_006ffe90[6] = "frexp";
const char crt_math_name_006ffe8c[4] = "_y0";
const char crt_math_name_006ffe88[4] = "_y1";
const char crt_math_name_006ffe84[4] = "_yn";

CrtMathName crt_math_names_0075d488[27] = {
    {20, crt_math_name_006fff34}, {29, crt_math_name_006fff30},
    {26, crt_math_name_006fff2c}, {27, crt_math_name_006fff24},
    {31, crt_math_name_006fff1c}, {19, crt_math_name_006fff14},
    {33, crt_math_name_006fff0c}, {14, crt_math_name_006fff04},
    {13, crt_math_name_006ffefc}, {15, crt_math_name_006ffef4},
    {16, crt_math_name_006ffeec}, {5, crt_math_name_006ffee4},
    {30, crt_math_name_006ffee0}, {18, crt_math_name_006ffedc},
    {32, crt_math_name_006ffed8}, {12, crt_math_name_006ffed0},
    {11, crt_math_name_006ffec8}, {21, crt_math_name_006ffec0},
    {28, crt_math_name_006ffeb8}, {25, crt_math_name_006ffeb0},
    {17, crt_math_name_006ffea8}, {24, crt_math_name_006ffea0},
    {22, crt_math_name_006ffe98}, {23, crt_math_name_006ffe90},
    {34, crt_math_name_006ffe8c}, {35, crt_math_name_006ffe88},
    {36, crt_math_name_006ffe84}};

NR_ASSERT_LAYOUT_32((sizeof(CrtMathName) == 8), "");

} // namespace nr2003::core
