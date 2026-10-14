#include "locale_native.h"

namespace nr2003::core {

std::int32_t locale_map_api_00f9f3c0{};
std::int32_t locale_type_api_00f9f558{};
std::uint32_t locale_codepage_00f9f3b8{};
const char locale_empty_006fffd0[4]{};
const wchar_t locale_empty_wide_006fffd4[2]{};
static_assert(sizeof(locale_empty_wide_006fffd4) == 4);

// Original scope records point into the complete contiguous locale bodies.
const CrtSehScope locale_map_scopes_006fffd8[2] = {
    {-1, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&locale_map_006d02c4) + 0x110U),
        reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&locale_map_006d02c4) + 0x114U)},
    {-1, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&locale_map_006d02c4) + 0x1C4U),
        reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&locale_map_006d02c4) + 0x1C8U)}
};
const CrtSehScope locale_type_scopes_00700a58[1] = {
    {-1, reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&locale_character_type_006d67bf) + 0xF9U),
        reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(&locale_character_type_006d67bf) + 0xFDU)}
};

}

