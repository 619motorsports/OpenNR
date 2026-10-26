#include "rts_typed_profile_constructors.h"
#include <intrin.h>

namespace nr::physics {

// RTS 1000CB20: 67 bytes.
__declspec(noinline) RtsBooleanProfile* __fastcall rts_boolean_construct_1000cb20(
    RtsBooleanProfile* value, void*, std::int32_t, const char*, const char*, const char*,
    std::uint8_t*, std::int32_t, std::int32_t) {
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
    *reinterpret_cast<void* const* volatile*>(value) = rts_boolean_profile_table_10025354;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    view->destination = reinterpret_cast<std::uint8_t*>(destination);
    const std::uint8_t current = *reinterpret_cast<const volatile std::uint8_t*>(destination);
    view->default_value = current;
    view->current_value = current;
    return value;
}

// RTS 1000CB70: 67 bytes.
__declspec(noinline) RtsUnsignedProfile* __fastcall rts_unsigned_construct_1000cb70(
    RtsUnsignedProfile* value, void*, std::int32_t, const char*, const char*, const char*,
    std::uint32_t*, std::int32_t, std::int32_t) {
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
    *reinterpret_cast<void* const* volatile*>(value) = rts_unsigned_profile_table_10025320;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    view->destination = reinterpret_cast<std::uint32_t*>(destination);
    const std::uint32_t current = *reinterpret_cast<const volatile std::uint32_t*>(destination);
    view->default_value = current;
    view->current_value = current;
    return value;
}
}
