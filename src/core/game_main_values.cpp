#include "game_main_values.h"

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace nr2003::core {
// NR2003.exe 005007D0..005007D9. The storage owner remains unresolved.
void __cdecl set_value_005007d0(std::int32_t value) {
    *static_cast<volatile std::int32_t*>(game_main_value_00b8f160) = value;
}

// NR2003.exe 005007F0..005007F5. This address differs from the setter's address.
std::int32_t __cdecl value_005007f0() {
    return *static_cast<const volatile std::int32_t*>(game_main_value_00b8f164);
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
