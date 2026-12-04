#include "crt_integer_parse.h"

namespace nr2003::core {

// NR2003.exe 006C7247.
std::uint32_t __cdecl crt_strtoul_006c7247(const char* input, char** end, std::int32_t base) {
    return crt_parse_integer_006c7042(input, end, base, 1);
}

}
