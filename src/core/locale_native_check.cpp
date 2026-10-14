#include "locale_native.h"

#include <cassert>

namespace nr2003::core {

void check_crt_locale_native() {
    const auto map_address = reinterpret_cast<std::uintptr_t>(&locale_map_006d02c4);
    const auto type_address = reinterpret_cast<std::uintptr_t>(&locale_character_type_006d67bf);
    assert(locale_map_scopes_006fffd8[0].previous == -1);
    assert(reinterpret_cast<std::uintptr_t>(locale_map_scopes_006fffd8[0].filter) == map_address + 0x110U);
    assert(reinterpret_cast<std::uintptr_t>(locale_map_scopes_006fffd8[0].handler) == map_address + 0x114U);
    assert(locale_map_scopes_006fffd8[1].previous == -1);
    assert(reinterpret_cast<std::uintptr_t>(locale_map_scopes_006fffd8[1].filter) == map_address + 0x1C4U);
    assert(reinterpret_cast<std::uintptr_t>(locale_map_scopes_006fffd8[1].handler) == map_address + 0x1C8U);
    assert(locale_type_scopes_00700a58[0].previous == -1);
    assert(reinterpret_cast<std::uintptr_t>(locale_type_scopes_00700a58[0].filter) == type_address + 0xF9U);
    assert(reinterpret_cast<std::uintptr_t>(locale_type_scopes_00700a58[0].handler) == type_address + 0xFDU);

    std::uint32_t frame_before{};
    std::uint32_t frame_after{};
    __asm {
        MOV EAX,dword ptr FS:[0]
        MOV frame_before,EAX
    }
    char output[16]{};
    assert(locale_map_006d02c4(0x0409, 0x0200, "aBc", -1, nullptr, 0, 1252, 1) == 4);
    assert(locale_map_006d02c4(0x0409, 0x0200, "aBc", -1, output, 16, 1252, 1) == 4);
    assert(output[0] == 'A' && output[1] == 'B' && output[2] == 'C' && output[3] == 0);
    assert(locale_map_006d02c4(0x0409, 0x0100, "AB", 5, output, 16, 1252, 1) == 2);
    assert(output[0] == 'a' && output[1] == 'b');
    assert(locale_map_006d02c4(0x0409, 0x0200, "aBc", -1, output, 1, 1252, 1) == 0);

    char sort_key[128]{};
    const auto key_length = locale_map_006d02c4(0x0409, 0x0400, "aBc", -1, nullptr, 0, 1252, 1);
    assert(key_length > 0 && key_length <= 128);
    assert(locale_map_006d02c4(0x0409, 0x0400, "aBc", -1, sort_key, 128, 1252, 1) == key_length);

    std::uint16_t types[3]{};
    assert(locale_character_type_006d67bf(1, "a 7", 3, types, 1252, 0x0409, 1) != 0);
    assert((types[0] & C1_ALPHA) != 0 && (types[0] & C1_LOWER) != 0);
    assert((types[1] & C1_SPACE) != 0);
    assert((types[2] & C1_DIGIT) != 0);
    __asm {
        MOV EAX,dword ptr FS:[0]
        MOV frame_after,EAX
    }
    assert(frame_after == frame_before);
}

}

