#include "crt_math_startup.h"

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 006C4E7A..006C4EB1. The output entry is published before the convert entry.
__declspec(noinline) void __cdecl crt_install_float_entries_006c4e7a() {
    auto* const entries = static_cast<CrtFloatEntry volatile*>(crt_float_entries_0075d468);
    const auto convert = reinterpret_cast<CrtFloatEntry>(crt_float_convert_006cc019);
    entries[1] = reinterpret_cast<CrtFloatEntry>(crt_float_output_006cbcc3);
    entries[0] = convert;
    entries[2] = reinterpret_cast<CrtFloatEntry>(crt_float_assign_006cbd29);
    entries[3] = reinterpret_cast<CrtFloatEntry>(crt_float_decimal_006cbc69);
    entries[4] = reinterpret_cast<CrtFloatEntry>(crt_float_adjust_006cbd11);
    entries[5] = convert;
}

}
#pragma runtime_checks("", restore)
