#include "interface_startup.h"

namespace nr2003::core {
void __cdecl begin_0041c0e0() {
    startup_word(model_reset_interface_00bdb9d8) = startup_address(startup_flag_object_00871358);
    reinterpret_cast<StartupFlagFields*>(startup_flag_object_00871358)->bind_00534950(startup_address(startup_flag_table_00721b40));
}

void __cdecl end_0041c100() {
    auto* object = reinterpret_cast<StartupFlagFields*>(startup_word(model_reset_interface_00bdb9d8));
    object->clear_005349c0();
    startup_word(model_reset_interface_00bdb9d8) = 0;
}

std::uint32_t __thiscall StartupFlagFields::bind_00534950(std::uint32_t table) {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    if (!table) {
        startup_word(object + 4) = 0;
        startup_word(object + 8) = 0;
        return 0;
    }
    startup_word(object + 4) = table;
    for (std::uint32_t block = 0; block < 4; ++block)
        for (std::uint32_t i = 0; i < 12; ++i)
            startup_word(object + 0xC + block * 0x30 + i * 4) = 0;
    startup_word(object + 8) = 0;
    const auto reloaded = startup_word(object + 4);
    auto* entries = reinterpret_cast<volatile std::uint32_t*>(reloaded);
    if (entries[0]) {
        do {
            const auto count = startup_word(object + 8) + 1;
            startup_word(object + 8) = count;
            if (!entries[count]) break;
        } while (true);
    }
    return reloaded;
}

std::uint32_t __thiscall StartupFlagFields::clear_005349c0() {
    auto* object = reinterpret_cast<std::uint8_t*>(this);
    startup_word(object + 8) = 0;
    startup_word(object + 4) = 0;
    return 0;
}
}
