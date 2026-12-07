#include "../platform/msvc_alias.h"
#include "ogl_depth_atlas.h"
#include <cmath>
#include <cstring>

namespace nr::graphics {
namespace {
struct MathFunction {
    std::uint32_t code;
    const char* name;
};
NR_ASSERT_LAYOUT_32((sizeof(MathFunction) == 8), "");

MathFunction ogl_depth_atlas_view_10072bb8[] = {
    {20, "exp"},
    {29, "pow"},
    {26, "log"},
    {27, "log10"},
    {31, "sinh"},
    {19, "cosh"},
    {33, "tanh"},
    {14, "asin"},
    {13, "acos"},
    {15, "atan"},
    {16, "atan2"},
    {5, "sqrt"},
    {30, "sin"},
    {18, "cos"},
    {32, "tan"},
    {12, "ceil"},
    {11, "floor"},
    {21, "fabs"},
    {28, "modf"},
    {25, "ldexp"},
    {17, "_cabs"},
    {24, "_hypot"},
    {22, "fmod"},
    {23, "frexp"},
    {34, "_y0"},
    {35, "_y1"},
    {36, "_yn"},
};
NR_ASSERT_LAYOUT_32((sizeof(ogl_depth_atlas_view_10072bb8) == 27 * 8), "");

std::uint32_t ogl_depth_atlas_view_10072788 = 0x173f;
} // namespace

// rend_ogl.dll 1005DA26. Return the first matching name.
const char* __cdecl lookup_ogl_math_function_1005da26(std::uint32_t code) {
    for (const volatile MathFunction& function : ogl_depth_atlas_view_10072bb8)
        if (function.code == code) return function.name;
    return nullptr;
}

// rend_ogl.dll 1005DA4B, 45 bytes.
std::uint32_t __cdecl map_ogl_math_error_1005da4b(std::uint32_t flags) {
    if (flags & 0x20) return 5;
    if (flags & 8) return 1;
    if (flags & 4) return 2;
    if (flags & 1) return 3;
    return (flags & 2) << 1;
}

// rend_ogl.dll 1005A15A, 207 bytes.
double __cdecl floor_ogl_atlas_value_1005a15a(double input) {
    const auto requested = static_cast<const volatile std::uint32_t&>(ogl_depth_atlas_view_10072788);
    const auto saved = static_cast<std::uint32_t>(ogl_pow_control_1005dbeb(requested, 0xFFFF));
    std::uint64_t bits = 0;
    std::memcpy(&bits, &input, sizeof(bits));
    if (((bits >> 52) & 0x7FFu) == 0x7FFu) {
        const auto kind = ogl_pow_special_type_1005dab3(input);
        if (kind == 1 || kind == 2) {
            ogl_pow_control_1005dbeb(saved, 0xFFFF);
            return input;
        }
        if (kind == 3) return report_ogl_atlas_math_error_1005d3c0(11, input, saved);
        return dispatch_ogl_atlas_math_error_1005d414(8, 11, input, input + ogl_divide_threshold_10067400, saved);
    }
    const double rounded = std::floor(input);
    if (rounded == input || (saved & 0x20u) != 0) {
        ogl_pow_control_1005dbeb(saved, 0xFFFF);
        return rounded;
    }
    return dispatch_ogl_atlas_math_error_1005d414(16, 11, input, rounded, saved);
}

// rend_ogl.dll 1005D3C0, 84 bytes.
double __cdecl report_ogl_atlas_math_error_1005d3c0(std::uint32_t opcode, double input, std::uint32_t saved) {
    if (ogl_pow_matherr_selector_100750a8 == 0) {
        return build_ogl_atlas_math_error_1005d976(1, opcode, input, 0.0, input, saved);
    }
    *ogl_error_pointer_100626b5() = 33;
    ogl_pow_control_1005dbeb(saved, 0xFFFF);
    return input;
}

// rend_ogl.dll 1005D414, 152 bytes.
double __cdecl dispatch_ogl_atlas_math_error_1005d414(std::uint32_t flags, std::uint32_t opcode,
    double input, double result, std::uint32_t saved) {
    if (!ogl_pow_handle_masked_1005d75f(flags, &result, saved)) {
        std::uint32_t record[22]{};
        ogl_pow_raise_record_1005d4ac(record, &saved, flags, opcode, &input, &result);
    }
    const auto kind = map_ogl_math_error_1005da4b(flags);
    if (ogl_pow_matherr_selector_100750a8 == 0 && kind != 0) {
        return build_ogl_atlas_math_error_1005d976(kind, opcode, input, 0.0, result, saved);
    }
    ogl_pow_set_errno_1005d9fe(kind);
    ogl_pow_control_1005dbeb(saved, 0xFFFF);
    return result;
}

// rend_ogl.dll 1005D976, 136 bytes.
double __cdecl build_ogl_atlas_math_error_1005d976(std::uint32_t kind, std::uint32_t opcode,
    double arg1, double arg2, double retval, std::uint32_t saved) {
    struct MathErrorRecord {
        std::uint32_t type;
        const char* name;
        double arg1;
        double arg2;
        double retval;
    };
    NR_ASSERT_LAYOUT_32((sizeof(MathErrorRecord) == 32), "");
    if (const char* name = lookup_ogl_math_function_1005da26(opcode)) {
        MathErrorRecord record{kind, name, arg1, arg2, retval};
        ogl_pow_control_1005dbeb(saved, 0xFFFF);
        if (!ogl_pow_default_matherr_100626c7(&record)) ogl_pow_set_errno_1005d9fe(kind);
        return record.retval;
    }
    ogl_pow_control_1005dbeb(saved, 0xFFFF);
    ogl_pow_set_errno_1005d9fe(kind);
    return retval;
}
}
