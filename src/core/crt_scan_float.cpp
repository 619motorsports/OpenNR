#include "crt_float_entries.h"

namespace nr2003::core {

void __cdecl crt_scan_float_006d6f5c(float* output, const char* source) {
    alignas(4) std::uint8_t extended[12];
    const char* cursor = source;
    crt_scan_extended_006d86e7(extended, &cursor, source, 0, 0, 0, 0);
    crt_extended_to_float_006d6e71(extended, output);
}

}

