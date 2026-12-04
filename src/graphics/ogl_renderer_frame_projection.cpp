#include "ogl_renderer_frame_slots.h"
#include "ogl_framebuffer.h"
#include "ogl_pow.h"
#include "ogl_resource_constructor.h"
#include "renderer_track_projection.h"

#include <cfloat>
#include <cmath>

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);
#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using Bytes = std::uint8_t;
using nr2003::core::binding_sin;
using nr2003::core::binding_cos;
using nr2003::core::binding_store_float;

constexpr std::uint16_t math_control = 0x027f;

// rend_ogl.dll 10059F40, 10059FF0, 1005A0A0: unary CRT math entries.
struct MathOperation {
    Word id;
    char name[5];
};
MathOperation sine{30, "sin"}, cosine{18, "cos"}, square_root{5, "sqrt"};
MathOperation remainder_operation{22, "fmod"};
struct MathError {
    Word code;
    const char* name;
    double argument;
    double second_argument;
    double result;
};
static_assert(offsetof(MathError, result) == 0x18 && sizeof(MathError) == 0x20);

std::uint16_t read_control() {
    const unsigned cw = _control87(0u, 0u);
    std::uint16_t word = 0;
    if (cw & _EM_INVALID) word |= 0x0001u;
    if (cw & _EM_DENORMAL) word |= 0x0002u;
    if (cw & _EM_ZERODIVIDE) word |= 0x0004u;
    if (cw & _EM_OVERFLOW) word |= 0x0008u;
    if (cw & _EM_UNDERFLOW) word |= 0x0010u;
    if (cw & _EM_INEXACT) word |= 0x0020u;
    switch (cw & _MCW_PC) {
    case _PC_24: break;
    case _PC_53: word |= 0x0200u; break;
    default: word |= 0x0300u; break;
    }
    switch (cw & _MCW_RC) {
    case _RC_DOWN: word |= 0x0400u; break;
    case _RC_UP: word |= 0x0800u; break;
    case _RC_CHOP: word |= 0x0c00u; break;
    default: break;
    }
    return word;
}

void load_control(std::uint16_t word) {
    unsigned cw = 0;
    if (word & 0x0001u) cw |= _EM_INVALID;
    if (word & 0x0002u) cw |= _EM_DENORMAL;
    if (word & 0x0004u) cw |= _EM_ZERODIVIDE;
    if (word & 0x0008u) cw |= _EM_OVERFLOW;
    if (word & 0x0010u) cw |= _EM_UNDERFLOW;
    if (word & 0x0020u) cw |= _EM_INEXACT;
    switch (word & 0x0300u) {
    case 0x0000u: cw |= _PC_24; break;
    case 0x0200u: cw |= _PC_53; break;
    default: cw |= _PC_64; break;
    }
    switch (word & 0x0c00u) {
    case 0x0400u: cw |= _RC_DOWN; break;
    case 0x0800u: cw |= _RC_UP; break;
    case 0x0c00u: cw |= _RC_CHOP; break;
    default: cw |= _RC_NEAR; break;
    }
    _control87(cw, _MCW_EM | _MCW_PC | _MCW_RC);
}

std::uint16_t status_word() {
    const unsigned sw = _status87();
    std::uint16_t word = 0;
    if (sw & _SW_INVALID) word |= 0x0001u;
    if (sw & _SW_DENORMAL) word |= 0x0002u;
    if (sw & _SW_ZERODIVIDE) word |= 0x0004u;
    if (sw & _SW_OVERFLOW) word |= 0x0008u;
    if (sw & _SW_UNDERFLOW) word |= 0x0010u;
    if (sw & _SW_INEXACT) word |= 0x0020u;
    return word;
}

long double extended_sqrt(long double value) {
    return __builtin_sqrtl(value);
}

long double reduce_angle(long double angle) {
    constexpr double reduction = 0x1.921fb54442d18p+63;
    return static_cast<long double>(std::remainder(static_cast<double>(angle), reduction));
}

std::uint16_t extended_word(const long double& value, unsigned offset) {
    std::uint16_t word;
    std::memcpy(&word, reinterpret_cast<const Bytes*>(&value) + offset, sizeof(word));
    return word;
}

enum class RemainderClass { normal, zero, infinity, quiet_nan, signaling_nan };

RemainderClass classify_remainder(const long double& value) {
    const auto exponent = extended_word(value, 8) & 0x7fffu;
    if (!exponent) return RemainderClass::zero;
    if (exponent != 0x7fffu) return RemainderClass::normal;
    std::uint64_t significand;
    std::memcpy(&significand, &value, sizeof(significand));
    if (significand == 0x8000000000000000ull) return RemainderClass::infinity;
    return (significand & 0x4000000000000000ull) ? RemainderClass::quiet_nan : RemainderClass::signaling_nan;
}

long double change_exponent(long double value, unsigned exponent) {
    const auto word = static_cast<std::uint16_t>((extended_word(value, 8) & 0x8000u) | exponent);
    std::memcpy(reinterpret_cast<Bytes*>(&value) + 8, &word, sizeof(word));
    return value;
}

long double fprem_step(long double value, long double divisor, std::uint16_t& status) {
    status = 0;
    return static_cast<long double>(std::fmod(static_cast<double>(value), static_cast<double>(divisor)));
}

// 1005E6E6 handles the two normal extended operands from the class table.
long double guarded_remainder_step(long double value, long double divisor, std::uint16_t& status) {
    const auto significand = extended_word(divisor, 6);
    const auto index = (significand >> 11) & 15u;
    const auto divisor_exponent = extended_word(divisor, 8) & 0x7fffu;
    if ((significand & 0x700u) != 0x700u || !(0x2492u & (1u << index)) ||
        !(extended_word(value, 6) & 0x8000u) || !(significand & 0x8000u))
        return fprem_step(value, divisor, status);

    for (;;) {
        const auto value_word = extended_word(value, 8);
        const auto value_exponent = value_word & 0x7fffu;
        const auto distance = static_cast<int>(value_exponent) - static_cast<int>(divisor_exponent);
        if (distance < 10) return fprem_step(value, divisor, status);
        if (distance <= 63) {
            const auto scaled = change_exponent(divisor, value_exponent - ((distance & 7u) | 4u));
            value = fprem_step(value, scaled, status);
            continue;
        }
        const std::uint16_t saved = read_control();
        load_control(static_cast<std::uint16_t>(saved | 0x033fu));
        auto positive_divisor = __builtin_fabsl(change_exponent(divisor, value_exponent));
        auto positive_value = __builtin_fabsl(value);
        for (auto steps = ((distance & 63u) | 32u) + 1u; steps; --steps) {
            if (positive_value >= positive_divisor) positive_value -= positive_divisor;
            positive_divisor *= 0.5L;
        }
        const auto result = (value_word & 0x8000u) ? -positive_value : positive_value;
        fprem_step(0x1.fffep+16383L, divisor, status); // 10072D24 sets the partial-step status.
        load_control(saved);
        return result;
    }
}

long double periodic_remainder(long double value, long double divisor) {
    std::uint16_t status;
    do {
        value = ogl_processor_fp_feature_1017a97c == 1
            ? guarded_remainder_step(value, divisor, status) : fprem_step(value, divisor, status);
    } while (status & 0x0400u);
    return value;
}

long double unary_math(MathOperation& operation, long double input) {
    volatile double saved_arg = static_cast<double>(input);
    const double argument = saved_arg;
    std::uint64_t bits;
    std::memcpy(&bits, &argument, sizeof(bits));
    const auto magnitude = bits & 0x7fffffffffffffffull;
    const bool negative = bits != magnitude;
    const bool sqrt = &operation == &square_root;
    constexpr std::uint64_t infinity = 0x7ff0000000000000ull;
    std::uint16_t control = read_control();
    if (magnitude < infinity && control != math_control)
        load_control(sqrt ? static_cast<std::uint16_t>((control & 0x0300u) | 0x7fu) : math_control);
    Word error = 0;
    auto result = input;
    if (magnitude > infinity) {
        if ((magnitude & 0x0008000000000000ull) == 0) {
            result += 0.0;
            error = 1;
        } else {
            error = 7;
        }
    } else if ((magnitude == infinity && !sqrt) || (sqrt && negative && magnitude != 0)) {
        std::memcpy(&result, ogl_pow_nan_10072870, 10);
        error = 1;
    } else if (magnitude != infinity) {
        // The hardware operation runs with the control word set above.
        if (sqrt) {
            if (!negative) result = extended_sqrt(input);
        } else {
            auto trig = [&operation](long double angle) {
                return &operation == &sine ? binding_sin(angle) : binding_cos(angle);
            };
            result = trig(input);
            if ((status_word() & 0x0400u) != 0) result = trig(reduce_angle(input));
        }
    }
    const bool fast = ogl_frame_field<Word>(ogl_pow_fast_mode_1017a978, 0) != 0;
    if (!fast && error == 0 && control != math_control && (control & 0x20u) == 0 &&
        (status_word() & 0x20u) != 0) error = 8;
    if (!fast && error != 0) {
        MathError record;
        record.code = error;
        record.name = operation.name;
        record.argument = argument;
        record.result = static_cast<double>(result);
        ogl_pow_error_dispatch_10061b80(operation.id, &record, &control);
        result = record.result;
    }
    if (control != math_control) load_control(control);
    return result;
}

float field(const void* record, unsigned offset) {
    return ogl_module_field<float>(record, offset);
}

void store(void* record, unsigned offset, long double value) {
    binding_store_float(static_cast<Bytes*>(record) + offset, value);
}

} // namespace

// 1005A23A accepts and returns extended values in the native CRT.
long double __cdecl ogl_remainder_1005a23a(long double value, long double divisor) {
    std::uint16_t control = read_control();
    load_control(0x133fu);

    const auto numerator = classify_remainder(value);
    const auto modulus = classify_remainder(divisor);
    const bool signaling = numerator == RemainderClass::signaling_nan || modulus == RemainderClass::signaling_nan;
    Word error = 0;
    long double result;
    if (signaling || numerator == RemainderClass::quiet_nan || modulus == RemainderClass::quiet_nan) {
        result = value + divisor;
        error = signaling ? 1 : 7;
    } else if (numerator == RemainderClass::infinity || modulus == RemainderClass::infinity ||
               modulus == RemainderClass::zero) {
        std::memcpy(&result, ogl_pow_nan_10072870, 10);
        error = 1;
    } else if (numerator == RemainderClass::zero) {
        result = 0.0L;
    } else {
        result = periodic_remainder(value, divisor);
    }

    if (!ogl_frame_field<Word>(ogl_pow_fast_mode_1017a978, 0)) {
        const volatile double rounded = static_cast<double>(result);
        if (error == 0 && !(control & 0x0020u) && (status_word() & 0x0020u)) error = 8;
        if (error) {
            MathError record{error, remainder_operation.name, static_cast<double>(value),
                             static_cast<double>(divisor), rounded};
            ogl_pow_error_dispatch_10061b80(remainder_operation.id, &record, &control);
            result = record.result;
        }
    }
    load_control(control);
    return result;
}

float __cdecl state_remainder_1005a23a(float value, float divisor) {
    return static_cast<float>(ogl_remainder_1005a23a(value, divisor));
}

// 10013B40: build the path projection and return the endpoint in ST(0).
long double __fastcall ogl_frame_10013b40(OglRendererStorage*, void*, const void* path, Word start_bits, void* result) {
    return track_projection::build(path, start_bits, result,
        [](long double value) { return unary_math(square_root, value); },
        [](long double value) { return unary_math(cosine, value); },
        [](long double value) { return unary_math(sine, value); });
}

// 10014B6A: store the angle, rotation terms, and the rotation matrix.
void __fastcall ogl_frame_10014b6a(OglRendererStorage* renderer, void*, Word angle_bits) {
    float angle;
    std::memcpy(&angle, &angle_bits, sizeof(angle));
    ogl_frame_field<Word>(renderer, 0x10) = angle_bits;
    store(renderer, 0x14, unary_math(cosine, angle));
    store(renderer, 0x1c, -unary_math(sine, angle));
    store(renderer, 0x18, unary_math(sine, angle));
    store(renderer, 0x20, unary_math(cosine, angle));
    set_ogl_resource_rotation_10058300(renderer->bytes + 0x24, field(renderer, 0x10), 0.0f, 0.0f);
}

} // namespace nr::graphics
