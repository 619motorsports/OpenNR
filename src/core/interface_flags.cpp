#include "interface_startup.h"

namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];

#pragma section(".data$startup_flags", read, write)
__declspec(allocate(".data$startup_flags")) extern const void* const startup_flag_table_00721b40[22]{
    main_zero_state_00761000 + (0x0086D188 - 0x00761000),
    main_zero_state_00761000 + (0x0086CFC8 - 0x00761000),
    main_zero_state_00761000 + (0x0086BFA8 - 0x00761000),
    main_zero_state_00761000 + (0x0086F490 - 0x00761000),
    main_zero_state_00761000 + (0x0086E390 - 0x00761000),
    main_zero_state_00761000 + (0x0086C160 - 0x00761000),
    main_zero_state_00761000 + (0x00870100 - 0x00761000),
    main_zero_state_00761000 + (0x00870BC8 - 0x00761000),
    main_zero_state_00761000 + (0x0086DA68 - 0x00761000),
    main_zero_state_00761000 + (0x0086F9C8 - 0x00761000),
    main_zero_state_00761000 + (0x0086D7B8 - 0x00761000),
    main_zero_state_00761000 + (0x0086F688 - 0x00761000),
    main_zero_state_00761000 + (0x0086E190 - 0x00761000),
    main_zero_state_00761000 + (0x0086C898 - 0x00761000),
    main_zero_state_00761000 + (0x00870890 - 0x00761000),
    main_zero_state_00761000 + (0x0086EE28 - 0x00761000),
    main_zero_state_00761000 + (0x0086D370 - 0x00761000),
    main_zero_state_00761000 + (0x0086EAC8 - 0x00761000),
    main_zero_state_00761000 + (0x00871858 - 0x00761000),
    main_zero_state_00761000 + (0x0086CBD0 - 0x00761000),
    main_zero_state_00761000 + (0x0086E298 - 0x00761000),
    nullptr,
};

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
