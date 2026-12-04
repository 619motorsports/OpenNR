#include "crt_integer_parse.h"

namespace nr2003::core {

// NR2003.exe 006C702B.
std::int32_t __cdecl crt_strtol_006c702b(const char* input, char** end, std::int32_t base) {
    return static_cast<std::int32_t>(crt_parse_integer_006c7042(input, end, base, 0));
}

}
