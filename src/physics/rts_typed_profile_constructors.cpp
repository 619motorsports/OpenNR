#include "rts_typed_profile_constructors.h"
#include <intrin.h>

namespace nr::physics {

// RTS 1000CB20: 67 bytes.
__declspec(noinline) RtsBooleanProfile* __fastcall rts_boolean_construct_1000cb20(
    RtsBooleanProfile* value, void*, std::int32_t file_arg, const char* section_arg, const char* key_arg,
    const char* description_arg, std::uint8_t* destination_arg, std::int32_t first_arg, std::int32_t last_arg) {
#ifndef _WIN32
    rts_ProfileValue_construct(reinterpret_cast<nr2003::core::SeriesProfileValue*>(value), nullptr,
        file_arg, section_arg, key_arg, description_arg, first_arg, last_arg);
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    view->value.table = rts_profile_table_address(rts_boolean_profile_table_10025354);
    view->destination = destination_arg;
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination_arg);
    view->default_value = current;
    view->current_value = current;
    return value;
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg;
    (void)destination_arg; (void)first_arg; (void)last_arg;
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
    RtsUnsignedProfile* value, void*, std::int32_t file_arg, const char* section_arg, const char* key_arg,
    const char* description_arg, std::uint32_t* destination_arg, std::int32_t first_arg, std::int32_t last_arg) {
#ifndef _WIN32
    rts_ProfileValue_construct(reinterpret_cast<nr2003::core::SeriesProfileValue*>(value), nullptr,
        file_arg, section_arg, key_arg, description_arg, first_arg, last_arg);
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    view->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
    view->destination = destination_arg;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination_arg);
    view->default_value = current;
    view->current_value = current;
    return value;
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg;
    (void)destination_arg; (void)first_arg; (void)last_arg;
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
