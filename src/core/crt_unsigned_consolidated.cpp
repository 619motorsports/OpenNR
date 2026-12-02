#include "crt_integer_math.h"
#include "crt_formatted_output.h"

// === src/core/crt_unsigned_multiply.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006C69F0 (__allmul).
std::uint64_t __stdcall multiply_unsigned64_006c69f0(std::uint64_t left,
                                                     std::uint64_t right) {
  return left * right;
}

} // namespace nr2003::core

// === src/core/crt_unsigned_divide.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006C6980 (__aulldiv).
std::uint64_t __stdcall divide_unsigned64_006c6980(std::uint64_t dividend,
                                                   std::uint64_t divisor) {
  return dividend / divisor;
}

} // namespace nr2003::core

// === src/core/crt_unsigned_remainder.cpp ===
namespace nr2003::core {

// NR2003.exe 0x006C82D0 (__aullrem).
std::uint64_t __stdcall remainder_unsigned64_006c82d0(std::uint64_t dividend,
                                                      std::uint64_t divisor) {
  return dividend % divisor;
}

} // namespace nr2003::core

// === src/core/crt_unsigned_arithmetic64.cpp ===
namespace nr2003::core {

// Main 006C6980 and 006C82D0. Keep the x86 callee-cleanup ABI.
std::uint64_t __stdcall crt_unsigned_divide64_006c6980(std::uint64_t dividend, std::uint64_t divisor) {
    return dividend / divisor;
}

std::uint64_t __stdcall crt_unsigned_remainder64_006c82d0(std::uint64_t dividend, std::uint64_t divisor) {
    return dividend % divisor;
}

}
