#include "interface_startup.h"

namespace nr2003::core {
std::uint32_t __thiscall StartupModelFields::initialize_0053a460() {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    for (std::uint32_t i = 0; i < 48; ++i)
        startup_word(object + 0x28E76 + i * 4) = 0x7FFFFFFE;
    for (std::uint32_t i = 0; i < 100; ++i)
        startup_word(object + 0x28F36 + i * 4) = 0x7F;
    return 0x7F;
}

// 00538AA0 is a bare return.
void __cdecl end_00538aa0() {}
}
