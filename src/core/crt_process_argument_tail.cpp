#include "crt_process_startup.h"

namespace nr2003::core {

// Main 006D0710..006D0767. Multibyte trail bytes can contain a quote.
__declspec(noinline) char* __cdecl crt_argument_tail_006d0710() {
    if (*static_cast<const volatile std::int32_t*>(&crt_multibyte_initialized_00fafca8) == 0) {
        crt_initialize_multibyte_006d63b9();
    }
    auto* cursor = reinterpret_cast<const volatile unsigned char*>(
        *static_cast<char* const volatile*>(&crt_command_line_00fafcb4));
    unsigned char value = *cursor;
    if (value == '"') {
        for (;;) {
            value = cursor[1];
            ++cursor;
            if (value == '"' || value == 0) break;
            if (crt_is_lead_byte_006d753e(value) != 0) ++cursor;
        }
        if (*cursor == '"') ++cursor;
    } else if (value > 0x20) {
        do {
            ++cursor;
        } while (*cursor > 0x20);
    }
    while ((value = *cursor) != 0 && value <= 0x20) ++cursor;
    return reinterpret_cast<char*>(const_cast<unsigned char*>(cursor));
}

}
