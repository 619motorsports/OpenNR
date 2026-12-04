#include "crt_integer_math.h"

namespace nr2003::core {

// NR2003.exe 0x006C6B50 (__alldiv).
std::int64_t __stdcall divide_signed64_006c6b50(std::int64_t dividend,
                                                std::int64_t divisor) {
  return dividend / divisor;
}

} // namespace nr2003::core
