#include "rts_typed_profile_constructors.h"
#include <intrin.h>

namespace nr::physics {

// RTS 1000CB20: 67 bytes.
__declspec(noinline) RtsBooleanProfile* __fastcall rts_boolean_construct_1000cb20(
    RtsBooleanProfile* value, void*, std::int32_t file, const char* section, const char* key,
    const char* description, std::uint8_t* destination, std::int32_t first, std::int32_t last) {
#ifndef _WIN32
    rts_ProfileValue_construct(reinterpret_cast<nr2003::core::SeriesProfileValue*>(value), nullptr,
        file, section, key, description, first, last);
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    view->value.table = rts_profile_table_address(rts_boolean_profile_table_10025354);
    view->destination = destination;
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
    view->default_value = current;
    view->current_value = current;
    return value;
#else
    (void)file; (void)section; (void)key; (void)description;
    (void)destination; (void)first; (void)last;
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word last = homes[6];
    const Word description = homes[3];
    const Word first = homes[5];
    const Word key = homes[2];
    const Word section = homes[1];
    const Word file = homes[0];
    rts_ProfileValue_construct(reinterpret_cast<nr2003::core::SeriesProfileValue*>(value), nullptr,
        static_cast<std::int32_t>(file), reinterpret_cast<const char*>(section),
        reinterpret_cast<const char*>(key), reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(last));
    const Word destination = homes[4];
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    view->value.table = rts_profile_table_address(rts_boolean_profile_table_10025354);
    view->destination = reinterpret_cast<std::uint8_t*>(destination);
    const std::uint8_t current = *reinterpret_cast<const volatile std::uint8_t*>(destination);
    view->default_value = current;
    view->current_value = current;
    return value;
#endif
}

// RTS 1000CB70: 67 bytes.
__declspec(noinline) RtsUnsignedProfile* __fastcall rts_unsigned_construct_1000cb70(
    RtsUnsignedProfile* value, void*, std::int32_t file, const char* section, const char* key,
    const char* description, std::uint32_t* destination, std::int32_t first, std::int32_t last) {
#ifndef _WIN32
    rts_ProfileValue_construct(reinterpret_cast<nr2003::core::SeriesProfileValue*>(value), nullptr,
        file, section, key, description, first, last);
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    view->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
    view->destination = destination;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    view->default_value = current;
    view->current_value = current;
    return value;
#else
    (void)file; (void)section; (void)key; (void)description;
    (void)destination; (void)first; (void)last;
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word last = homes[6];
    const Word description = homes[3];
    const Word first = homes[5];
    const Word key = homes[2];
    const Word section = homes[1];
    const Word file = homes[0];
    rts_ProfileValue_construct(reinterpret_cast<nr2003::core::SeriesProfileValue*>(value), nullptr,
        static_cast<std::int32_t>(file), reinterpret_cast<const char*>(section),
        reinterpret_cast<const char*>(key), reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(last));
    const Word destination = homes[4];
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    view->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
    view->destination = reinterpret_cast<std::uint32_t*>(destination);
    const std::uint32_t current = *reinterpret_cast<const volatile std::uint32_t*>(destination);
    view->default_value = current;
    view->current_value = current;
    return value;
#endif
}
}
