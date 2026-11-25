#include "crt_float_entries.h"

namespace nr2003::core {

// Main 006CBCC3. Remove trailing fractional zeros before the exponent.
void __cdecl crt_float_output_006cbcc3(char* text) {
    const char decimal = crt_decimal_point_0075d460;
    while (*text && *text != decimal) ++text;
    if (!*text) return;

    auto* suffix = text + 1;
    while (*suffix && *suffix != 'e' && *suffix != 'E') ++suffix;
    auto* output = suffix;
    while (output[-1] == '0') --output;
    if (output[-1] == decimal) --output;
    while ((*output++ = *suffix++) != '\0') {}
}

}

