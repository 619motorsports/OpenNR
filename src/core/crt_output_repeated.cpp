#include "crt_formatted_output.h"

namespace nr2003::core {

// Main 006CCD3A. Stop after the first failed write.
void __cdecl crt_output_repeated_006ccd3a(std::int32_t byte, std::int32_t length, CrtStream* stream, std::int32_t* count) {
    for (; length > 0; --length) {
        crt_output_character_006ccd05(byte, stream, count);
        if (*static_cast<volatile std::int32_t*>(count) == -1) break;
    }
}

}
