#include "crt_math_startup.h"

#include <cfloat>

namespace nr2003::core {

// NR2003.exe 006D692F (_control87).
std::uint32_t __cdecl crt_control_x87_006d692f(std::uint32_t value,
                                               std::uint32_t mask) {
  return _control87(value, mask);
}

} // namespace nr2003::core
