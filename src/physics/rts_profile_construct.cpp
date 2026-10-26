#include "rts_profile_construction.h"
#include <intrin.h>

namespace nr::physics {

// RTS 10012760, 77 bytes. Retain public-word reads among receiver stores.

#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue* self, void*, std::int32_t, const char*, const char*,
    const char*, std::int32_t, std::int32_t) {
    using U = std::uint32_t;
    auto* home = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U address = reinterpret_cast<U>(self);
    const U file = home[0];
    const U key = home[2];
    const U section = home[1];
    *reinterpret_cast<volatile U*>(address + 4u) = file;
    const U description = home[3];
    *reinterpret_cast<volatile U*>(address + 8u) = section;
    const U first = home[4];
    *reinterpret_cast<volatile U*>(address + 12u) = key;
    const U second = home[5];
    *reinterpret_cast<volatile U*>(address + 16u) = description;
    *reinterpret_cast<volatile U*>(address + 20u) = first;
    *reinterpret_cast<volatile U*>(address + 24u) = second;
    *reinterpret_cast<volatile std::uint8_t*>(address + 28u) = 0;
    *reinterpret_cast<volatile std::uint8_t*>(address + 29u) = 0;
    *reinterpret_cast<volatile U*>(address + 30u) = 0;
    *reinterpret_cast<volatile U*>(address) = reinterpret_cast<U>(rts_profile_value_table_100251e8);
    rts_register_profile_10010500(self);
    return self;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
