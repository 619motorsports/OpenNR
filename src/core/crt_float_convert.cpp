#include "crt_float_entries.h"

namespace nr2003::core {

// 006CC019 sends only e/E and lowercase f to the dedicated paths.
void __cdecl crt_float_convert_006cc019(const double* value, char* output, std::int32_t format,
                                       std::int32_t precision, std::int32_t uppercase) {
    if (format == 'e' || format == 'E')
        crt_float_exponential_006cbd67(value, output, precision, uppercase);
    else if (format == 'f')
        crt_float_fixed_006cbe8a(value, output, precision);
    else
        crt_float_general_006cbf86(value, output, precision, uppercase);
}

}

