#include "../platform/msvc_alias.h"
#include "locale_native.h"

namespace nr2003::core {

const char locale_empty_006fffd0[4]{};
const wchar_t locale_empty_wide_006fffd4[2]{};
NR_ASSERT_LAYOUT_32((sizeof(locale_empty_wide_006fffd4) == 4), "");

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

