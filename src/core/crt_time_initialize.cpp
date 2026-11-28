#include "crt_c_initializers.h"

namespace nr2003::core {

// Main 006CB016..006CB04A. Copy the two FILETIME words in order.
void __cdecl crt_initialize_start_time_006cb016() {
    FILETIME time;
    GetSystemTimeAsFileTime(&time);
    auto* const words = static_cast<volatile std::uint32_t*>(crt_start_time_00f9f278);
    words[0] = time.dwLowDateTime;
    words[1] = time.dwHighDateTime;
}

}
