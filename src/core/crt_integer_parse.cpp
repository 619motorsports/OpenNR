#include "crt_integer_parse.h"
#include "network/crt_thread.h"

namespace nr2003::core {

namespace {
bool has_type(unsigned byte, unsigned mask) {
    if (multibyte_width_0075d45c > 1) return classify_character_006cbb7b(byte, mask) != 0;
    return (ctype_table_0075d250[byte] & mask) != 0;
}
}

// NR2003.exe 006C7042. Keep scanning digits after overflow for the end pointer.
std::uint32_t __cdecl crt_parse_integer_006c7042(const char* input, char** end, std::int32_t base,
    std::uint32_t flags) {
    return legacy_crt::parse_integer(input, end, base, flags, has_type, upper_char_006c6c02,
                                     [] { *thread_errno_006d0586() = 34; });
}

}
