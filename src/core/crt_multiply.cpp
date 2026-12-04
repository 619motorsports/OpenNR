#include "crt_c_initializers.h"

#include <intrin.h>

namespace nr2003::core {

// Main 006C69F0..006C6A23. Keep the low 64 bits of the product.
std::uint64_t __stdcall crt_multiply_006c69f0(std::uint64_t left, std::uint64_t right) {
    const auto low_left = static_cast<std::uint32_t>(left);
    const auto low_right = static_cast<std::uint32_t>(right);
    const auto high_left = static_cast<std::uint32_t>(left >> 32);
    const auto high_right = static_cast<std::uint32_t>(right >> 32);
    const auto low_product = __emulu(low_left, low_right);
    if ((high_left | high_right) == 0) return low_product;
    const auto high_product = high_left * low_right + low_left * high_right;
    return low_product + (static_cast<std::uint64_t>(high_product) << 32);
}

}
