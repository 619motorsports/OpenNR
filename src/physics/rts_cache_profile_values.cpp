#include "rts_cache_profile.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"
#include <intrin.h>

namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 10003E70: 54 bytes.
__declspec(noinline) void __fastcall rts_integer_set_10003e70(SeriesIntegerProfile* value, void*, char* input_arg, bool parsed_arg) {
#ifndef _WIN32
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    if (rts_sscanf_10016938(input_arg, rts_integer_format_1002b1e8, destination) != 1) {
        const std::uint32_t fallback = view->default_value;
        *static_cast<volatile std::uint32_t*>(destination) = fallback;
    }
    if (parsed_arg) {
        const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
        view->current_value = current;
    }
#else
    (void)input_arg; (void)parsed_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto input = homes[0];
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    if (rts_sscanf_10016938(reinterpret_cast<const char*>(input), rts_integer_format_1002b1e8, destination) != 1) {
        const std::uint32_t fallback = view->default_value;
        *static_cast<volatile std::uint32_t*>(destination) = fallback;
    }
    const auto parsed = *reinterpret_cast<const volatile std::uint8_t*>(homes + 1);
    if (parsed != 0) {
        const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
        view->current_value = current;
    }
#endif
}

// RTS 10003EB0: 9 bytes.
__declspec(noinline) void* __fastcall rts_integer_restore_10003eb0(SeriesIntegerProfile* value, void*) {
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t current = view->default_value;
    *static_cast<volatile std::uint32_t*>(destination) = current;
    return destination;
}

// RTS 10003EC0: 18 bytes.
__declspec(noinline) std::uint32_t __fastcall rts_integer_equals_default_10003ec0(SeriesIntegerProfile* value, void*) {
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t expected = view->default_value;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    return current == expected;
}

// RTS 10003EE0: 43 bytes.
__declspec(noinline) const char* __fastcall rts_integer_value_string_10003ee0(SeriesIntegerProfile* value, void*, char* output_arg, std::uint32_t capacity_arg) {
#ifndef _WIN32
    if (capacity_arg < 20u) return nullptr;
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    rts_format_buffer_100166e0(output_arg, rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return output_arg;
#else
    (void)output_arg; (void)capacity_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    const auto output = homes[0];
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 10003F10: 41 bytes.
__declspec(noinline) const char* __fastcall rts_integer_default_string_10003f10(SeriesIntegerProfile* value, void*, char* output_arg, std::uint32_t capacity_arg) {
#ifndef _WIN32
    if (capacity_arg < 20u) return nullptr;
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    const std::uint32_t current = view->default_value;
    rts_format_buffer_100166e0(output_arg, rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return output_arg;
#else
    (void)output_arg; (void)capacity_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    const std::uint32_t current = view->default_value;
    const auto output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 10003F40: 41 bytes.
__declspec(noinline) const char* __fastcall rts_integer_parsed_string_10003f40(SeriesIntegerProfile* value, void*, char* output_arg, std::uint32_t capacity_arg) {
#ifndef _WIN32
    if (capacity_arg < 20u) return nullptr;
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    const std::uint32_t current = view->current_value;
    rts_format_buffer_100166e0(output_arg, rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return output_arg;
#else
    (void)output_arg; (void)capacity_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    const std::uint32_t current = view->current_value;
    const auto output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_integer_format_1002b1e8, static_cast<std::int32_t>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 10004190. Read the deletion flag after base destruction.
SeriesIntegerProfile* __fastcall rts_integer_delete_10004190(
    SeriesIntegerProfile* value, void*, volatile std::uint8_t flags) {
    reinterpret_cast<SeriesProfileValue*>(value)->destroy_rts_10012810();
    if ((flags & 1u) && value) rts_memory_free_1000c5b0(value);
    return value;
}

// RTS 10003E20: 59 bytes.
__declspec(noinline) void __fastcall rts_integer_initialize_10003e20(SeriesIntegerProfile* value, void*, std::int32_t file_arg,
    const char* section_arg, const char* key_arg, const char* description_arg, std::uint32_t* destination_arg, std::int32_t first_arg, std::int32_t last_arg) {
#ifndef _WIN32
    reinterpret_cast<SeriesProfileValue*>(value)->initialize_rts_100127b0(file_arg, section_arg, key_arg, description_arg, first_arg, last_arg);
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    view->destination = destination_arg;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination_arg);
    view->default_value = current;
    view->current_value = current;
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg; (void)destination_arg; (void)first_arg; (void)last_arg;
    using U = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U last = homes[6];
    const U description = homes[3];
    const U first = homes[5];
    const U key = homes[2];
    const U section = homes[1];
    const U file = homes[0];
    reinterpret_cast<SeriesProfileValue*>(value)->initialize_rts_100127b0(static_cast<std::int32_t>(file),
        reinterpret_cast<const char*>(section), reinterpret_cast<const char*>(key), reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(last));
    const U destination = homes[4];
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    view->destination = reinterpret_cast<U*>(destination);
    const U current = *reinterpret_cast<const volatile U*>(destination);
    view->default_value = current;
    view->current_value = current;
#endif
}

// RTS 10003E60: 9 bytes.
__declspec(noinline) void* __fastcall rts_integer_reset_default_10003e60(SeriesIntegerProfile* value, void*) {
    auto* view = static_cast<volatile SeriesIntegerProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    view->default_value = current;
    return destination;
}
}
