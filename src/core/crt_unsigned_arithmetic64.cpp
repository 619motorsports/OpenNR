#include "crt_formatted_output.h"

namespace nr2003::core {

// Main 006C6980 and 006C82D0. Keep the x86 callee-cleanup ABI.
std::uint64_t __stdcall crt_unsigned_divide64_006c6980(std::uint64_t dividend, std::uint64_t divisor) {
    return dividend / divisor;
}

std::uint64_t __stdcall crt_unsigned_remainder64_006c82d0(std::uint64_t dividend, std::uint64_t divisor) {
    return dividend % divisor;
}

}
