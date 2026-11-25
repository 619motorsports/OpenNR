#include "crt_float_entries.h"

#include <cstring>

namespace nr2003::core {

// 006CBD29 scans to a local value before writing the caller's output.
void __cdecl crt_float_assign_006cbd29(std::int32_t wide, void* output, const char* text) {
    if (wide) {
        double value;
        crt_scan_double_006d6f01(&value, text);
        std::memcpy(output, &value, sizeof value);
    } else {
        float value;
        crt_scan_float_006d6f5c(&value, text);
        std::memcpy(output, &value, sizeof value);
    }
}

}

