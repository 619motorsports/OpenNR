#include "game_server_lobby.h"
#include "../physics/model_damage_totals.h"
#include <intrin.h>

#pragma runtime_checks("", off)
namespace nr2003::core {

// Main 004F5E70..004F5EEF. Capture the profile before building; read its owner only after activation.
__declspec(noinline) void __cdecl install_server_model_004f5e70(
    void* volatile profile_input, std::uint8_t* volatile owner) {
    using Word = std::uint32_t;
    const Word profile = reinterpret_cast<Word>(profile_input);
    const Word index = *reinterpret_cast<const volatile Word*>(profile + 0xa8u);
    const Word record = reinterpret_cast<Word>(nr::physics::model_records_00acca30) + index * 0x2214u;
    unsigned long scratch[58];
    build_server_model_profile_00411a50(scratch, reinterpret_cast<void*>(profile));
    __movsd(reinterpret_cast<unsigned long*>(record + 0x1235u), scratch, 57);
    *reinterpret_cast<volatile std::uint16_t*>(record + 0x1319u) =
        *reinterpret_cast<const volatile std::uint16_t*>(reinterpret_cast<Word>(scratch) + 228u);
    __movsd(reinterpret_cast<unsigned long*>(record + 0x1186u),
        reinterpret_cast<const unsigned long*>(profile), 43);
    *reinterpret_cast<volatile std::uint16_t*>(record + 0x1232u) =
        *reinterpret_cast<const volatile std::uint16_t*>(profile + 172u);
    *reinterpret_cast<volatile std::uint8_t*>(record + 0x1234u) =
        *reinterpret_cast<const volatile std::uint8_t*>(profile + 174u);
    activate_server_model_004f5ab0(reinterpret_cast<void*>(record), 1);
    *reinterpret_cast<volatile Word*>(record + 0x138fu) = reinterpret_cast<Word>(owner);
}

}
#pragma runtime_checks("", restore)
