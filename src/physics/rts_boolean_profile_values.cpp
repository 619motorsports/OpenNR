#include "rts_boolean_memory_profile.h"
#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"
#include <intrin.h>

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10002F80: 69 bytes.
__declspec(noinline) void __fastcall rts_boolean_set_10002f80(RtsBooleanProfile* value, void*, char* input_arg, bool parsed_arg) {
#ifndef _WIN32
    std::uint32_t scanned_value = 0;
    const auto scanned = rts_sscanf_10016938(input_arg, rts_integer_format_1002b1e8, &scanned_value);
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    if (scanned != 1) {
        const std::uint8_t fallback = view->default_value;
        *static_cast<volatile std::uint8_t*>(destination) = fallback;
    } else {
        *static_cast<volatile std::uint8_t*>(destination) = scanned_value != 0;
    }
    if (parsed_arg) {
        const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
        view->current_value = current;
    }
#else
    (void)input_arg; (void)parsed_arg;
    auto* homes = reinterpret_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto input = homes[0];
    const auto scanned = rts_sscanf_10016938(
        reinterpret_cast<const char*>(input), rts_integer_format_1002b1e8,
        const_cast<std::uint32_t*>(homes));
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    if (scanned != 1) {
        const std::uint8_t fallback = view->default_value;
        *static_cast<volatile std::uint8_t*>(destination) = fallback;
    } else {
        const std::uint32_t current = homes[0];
        *static_cast<volatile std::uint8_t*>(destination) = current != 0;
    }
    const auto parsed = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    if (parsed != 0) {
        const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
        view->current_value = current;
    }
#endif
}

// RTS 10003CC0: 59 bytes.
__declspec(noinline) void __fastcall rts_boolean_initialize_10003cc0(
    RtsBooleanProfile* value, void*, std::int32_t file_arg, const char* section_arg, const char* key_arg, const char* description_arg,
    std::uint8_t* destination_arg, std::int32_t first_arg, std::int32_t last_arg) {
#ifndef _WIN32
    reinterpret_cast<SeriesProfileValue*>(value)->initialize_rts_100127b0(
        file_arg, section_arg, key_arg, description_arg, first_arg, last_arg);
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    view->destination = destination_arg;
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination_arg);
    view->default_value = current;
    view->current_value = current;
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg; (void)destination_arg; (void)first_arg; (void)last_arg;
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word last = homes[6];
    const Word description = homes[3];
    const Word first = homes[5];
    const Word key = homes[2];
    const Word section = homes[1];
    const Word file = homes[0];
    reinterpret_cast<SeriesProfileValue*>(value)->initialize_rts_100127b0(
        static_cast<std::int32_t>(file), reinterpret_cast<const char*>(section),
        reinterpret_cast<const char*>(key), reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(last));
    const Word destination = homes[4];
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    view->destination = reinterpret_cast<std::uint8_t*>(destination);
    const std::uint8_t current = *reinterpret_cast<const volatile std::uint8_t*>(destination);
    view->default_value = current;
    view->current_value = current;
#endif
}

// RTS 10003D00: 9 bytes.
__declspec(noinline) void* __fastcall rts_boolean_reset_default_10003d00(RtsBooleanProfile* value, void*) {
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
    view->default_value = current;
    return destination;
}

// RTS 10003D10: 9 bytes.
__declspec(noinline) void* __fastcall rts_boolean_restore_10003d10(RtsBooleanProfile* value, void*) {
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    const std::uint8_t current = view->default_value;
    *static_cast<volatile std::uint8_t*>(destination) = current;
    return destination;
}

// RTS 10003D20: 18 bytes.
__declspec(noinline) std::uint32_t __fastcall rts_boolean_equals_default_10003d20(RtsBooleanProfile* value, void*) {
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    const std::uint8_t expected = view->default_value;
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
    return current == expected;
}

// RTS 10003D40: 45 bytes.
__declspec(noinline) const char* __fastcall rts_boolean_value_string_10003d40(RtsBooleanProfile* value, void*, char* output_arg, std::uint32_t size_arg) {
#ifndef _WIN32
    if (size_arg < 20u) return nullptr;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
    rts_format_buffer_100166e0(output_arg, rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return output_arg;
#else
    (void)output_arg; (void)size_arg;
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    std::uint8_t* destination = view->destination;
    const Word output = homes[0];
    const std::uint8_t current = *static_cast<const volatile std::uint8_t*>(destination);
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 10003D70: 43 bytes.
__declspec(noinline) const char* __fastcall rts_boolean_default_string_10003d70(RtsBooleanProfile* value, void*, char* output_arg, std::uint32_t size_arg) {
#ifndef _WIN32
    if (size_arg < 20u) return nullptr;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    const std::uint8_t current = view->default_value;
    rts_format_buffer_100166e0(output_arg, rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return output_arg;
#else
    (void)output_arg; (void)size_arg;
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    const std::uint8_t current = view->default_value;
    const Word output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 10003DA0: 43 bytes.
__declspec(noinline) const char* __fastcall rts_boolean_parsed_string_10003da0(RtsBooleanProfile* value, void*, char* output_arg, std::uint32_t size_arg) {
#ifndef _WIN32
    if (size_arg < 20u) return nullptr;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    const std::uint8_t current = view->current_value;
    rts_format_buffer_100166e0(output_arg, rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return output_arg;
#else
    (void)output_arg; (void)size_arg;
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsBooleanProfile*>(value);
    const std::uint8_t current = view->current_value;
    const Word output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 1000CD10. Read the deletion flag after base destruction.
RtsBooleanProfile* __fastcall rts_boolean_delete_1000cd10(
    RtsBooleanProfile* value, void*, volatile std::uint8_t flags) {
    reinterpret_cast<SeriesProfileValue*>(value)->destroy_rts_10012810();
    if ((flags & 1u) && value) rts_memory_free_1000c5b0(value);
    return value;
}
}
