#include "../platform/msvc_alias.h"
#include "rts_memory_profiles.h"
#include "rts_profile_native_error.h"
#include "rts_native_scan.h"
#include "network/rts_message_format.h"
#include <intrin.h>
#include "rts_custom_memory.h"
#include "runtime/rts_timestamp.h"

// === src/physics/rts_memory_profile_startup.cpp ===
namespace nr::physics {
using namespace nr2003::core;

// RTS 10025320. The thirteen slots are read-only pointers.
NR_ASSERT_LAYOUT_32((sizeof(RtsUnsignedProfileTable) == 13 * sizeof(void*)), "");
extern "C" const RtsUnsignedProfileTable rts_unsigned_profile_table_10025320{
    &rts_unsigned_delete_1000cd40,
#ifndef _WIN32
    rts_mfn_to_void_ptr(&SeriesProfileValue::initialize_rts_100127b0),
    rts_mfn_to_void_ptr(&SeriesProfileValue::uninitialize_rts_10012800),
#else
    &SeriesProfileValue::initialize_rts_100127b0,
    &SeriesProfileValue::uninitialize_rts_10012800,
#endif
    &rts_unsigned_set_1000cc10,
    &rts_unsigned_restore_1000cc50,
    &rts_unsigned_equals_default_1000cc60,
    &rts_unsigned_value_string_1000cc80,
    &rts_unsigned_default_string_1000ccb0,
    &rts_unsigned_parsed_string_1000cce0,
#ifndef _WIN32
    rts_mfn_to_void_ptr(&SeriesProfileValue::set_found_in_file_rts_10002ea0),
    rts_mfn_to_void_ptr(&SeriesProfileValue::set_found_on_command_line_rts_10002eb0),
#else
    &SeriesProfileValue::set_found_in_file_rts_10002ea0,
    &SeriesProfileValue::set_found_on_command_line_rts_10002eb0,
#endif
    &rts_unsigned_initialize_1000cbc0,
    &rts_unsigned_reset_default_1000cc00,
};

// RTS 1000AF70: 10 bytes.
void __cdecl rts_initializer_1000af70() {
    rts_construct_pool_size_profile_1000af80();
    rts_register_pool_size_exit_1000afd0();
}

// RTS 1000AF80: 67 bytes.
void __cdecl rts_construct_pool_size_profile_1000af80() {
    rts_ProfileValue_construct(&rts_pool_size_profile_1003efe0.value, nullptr, 0,
        rts_pool_size_section_1002b4c8, rts_pool_size_key_1002b4bc,
        rts_pool_size_description_1002b4a8, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_region_bytes_1002b49c);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_pool_size_profile_1003efe0);
    profile->destination = &rts_custom_region_bytes_1002b49c;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000AFD0: 12 bytes.
void __cdecl rts_register_pool_size_exit_1000afd0() {
    rts_register_exit_100167b9(rts_pool_size_exit_1000afe0);
}

// RTS 1000AFE0: 10 bytes.
void __cdecl rts_pool_size_exit_1000afe0() {
    rts_pool_size_profile_1003efe0.value.destroy_rts_10012810();
}

// RTS 1000AFF0: 10 bytes.
void __cdecl rts_initializer_1000aff0() {
    rts_construct_empty_pools_profile_1000b000();
    rts_register_empty_pools_exit_1000b050();
}

// RTS 1000B000: 67 bytes.
void __cdecl rts_construct_empty_pools_profile_1000b000() {
    rts_ProfileValue_construct(&rts_empty_pools_profile_1003ef80.value, nullptr, 0,
        rts_empty_pools_section_1002b500, rts_empty_pools_key_1002b4f0,
        rts_empty_pools_description_1002b4d0, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_empty_region_limit_1002b4a0);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_empty_pools_profile_1003ef80);
    profile->destination = &rts_custom_empty_region_limit_1002b4a0;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000B050: 12 bytes.
void __cdecl rts_register_empty_pools_exit_1000b050() {
    rts_register_exit_100167b9(rts_empty_pools_exit_1000b060);
}

// RTS 1000B060: 10 bytes.
void __cdecl rts_empty_pools_exit_1000b060() {
    rts_empty_pools_profile_1003ef80.value.destroy_rts_10012810();
}

// RTS 1000B070: 10 bytes.
void __cdecl rts_initializer_1000b070() {
    rts_construct_block_size_profile_1000b080();
    rts_register_block_size_exit_1000b0d0();
}

// RTS 1000B080: 67 bytes.
void __cdecl rts_construct_block_size_profile_1000b080() {
    rts_ProfileValue_construct(&rts_block_size_profile_1003efb0.value, nullptr, 0,
        rts_block_size_section_1002b544, rts_block_size_key_1002b534,
        rts_block_size_description_1002b508, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_large_threshold_1002b4a4);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_block_size_profile_1003efb0);
    profile->destination = &rts_custom_large_threshold_1002b4a4;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000B0D0: 12 bytes.
void __cdecl rts_register_block_size_exit_1000b0d0() {
    rts_register_exit_100167b9(rts_block_size_exit_1000b0e0);
}

// RTS 1000B0E0: 10 bytes.
void __cdecl rts_block_size_exit_1000b0e0() {
    rts_block_size_profile_1003efb0.value.destroy_rts_10012810();
}

// RTS 1000B170: 10 bytes.
void __cdecl rts_initializer_1000b170() {
    rts_construct_reserved_memory_profile_1000b180();
    rts_register_reserved_memory_exit_1000b1d0();
}

// RTS 1000B180: 67 bytes.
void __cdecl rts_construct_reserved_memory_profile_1000b180() {
    rts_ProfileValue_construct(&rts_reserved_memory_profile_1003df00.value, nullptr, 0,
        rts_reserved_memory_section_1002b5cc, rts_reserved_memory_key_1002b5b8,
        rts_reserved_memory_description_1002b584, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_reserved_bytes_10045114);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_reserved_memory_profile_1003df00);
    profile->destination = &rts_custom_reserved_bytes_10045114;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000B1D0: 12 bytes.
void __cdecl rts_register_reserved_memory_exit_1000b1d0() {
    rts_register_exit_100167b9(rts_reserved_memory_exit_1000b1e0);
}

// RTS 1000B1E0: 10 bytes.
void __cdecl rts_reserved_memory_exit_1000b1e0() {
    rts_reserved_memory_profile_1003df00.value.destroy_rts_10012810();
}
}

// === src/physics/rts_memory_profile_values.cpp ===
namespace nr::physics {
using namespace nr2003::core;
using nr2003::network::rts_format_buffer_100166e0;

// RTS 1000CC10: 54 bytes.
__declspec(noinline) void __fastcall rts_unsigned_set_1000cc10(RtsUnsignedProfile* value, void*, char* input_arg, bool parsed_arg) {
#ifndef _WIN32
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    if (rts_sscanf_10016938(input_arg, rts_unsigned_format_1002b60c, destination) != 1) {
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
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    if (rts_sscanf_10016938(reinterpret_cast<const char*>(input), rts_unsigned_format_1002b60c, destination) != 1) {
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

// RTS 1000CC50: 9 bytes.
__declspec(noinline) void* __fastcall rts_unsigned_restore_1000cc50(RtsUnsignedProfile* value, void*) {
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t current = view->default_value;
    *static_cast<volatile std::uint32_t*>(destination) = current;
    return destination;
}

// RTS 1000CC60: 18 bytes.
__declspec(noinline) std::uint32_t __fastcall rts_unsigned_equals_default_1000cc60(RtsUnsignedProfile* value, void*) {
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t expected = view->default_value;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    return current == expected;
}

// RTS 1000CC80: 43 bytes.
__declspec(noinline) const char* __fastcall rts_unsigned_value_string_1000cc80(RtsUnsignedProfile* value, void*, char* output_arg, std::uint32_t size_arg) {
#ifndef _WIN32
    if (size_arg < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    rts_format_buffer_100166e0(output_arg, rts_unsigned_format_1002b60c, static_cast<long>(current));
    return output_arg;
#else
    (void)output_arg; (void)size_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    const auto output = homes[0];
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_unsigned_format_1002b60c, static_cast<long>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 1000CCB0: 41 bytes.
__declspec(noinline) const char* __fastcall rts_unsigned_default_string_1000ccb0(RtsUnsignedProfile* value, void*, char* output_arg, std::uint32_t size_arg) {
#ifndef _WIN32
    if (size_arg < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    const std::uint32_t current = view->default_value;
    rts_format_buffer_100166e0(output_arg, rts_unsigned_format_1002b60c, static_cast<long>(current));
    return output_arg;
#else
    (void)output_arg; (void)size_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    const std::uint32_t current = view->default_value;
    const auto output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_unsigned_format_1002b60c, static_cast<long>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 1000CCE0: 41 bytes.
__declspec(noinline) const char* __fastcall rts_unsigned_parsed_string_1000cce0(RtsUnsignedProfile* value, void*, char* output_arg, std::uint32_t size_arg) {
#ifndef _WIN32
    if (size_arg < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    const std::uint32_t current = view->current_value;
    rts_format_buffer_100166e0(output_arg, rts_unsigned_format_1002b60c, static_cast<long>(current));
    return output_arg;
#else
    (void)output_arg; (void)size_arg;
    auto* homes = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (homes[1] < 20u) return nullptr;
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    const std::uint32_t current = view->current_value;
    const auto output = homes[0];
    rts_format_buffer_100166e0(reinterpret_cast<char*>(output), rts_unsigned_format_1002b60c, static_cast<long>(current));
    return reinterpret_cast<const char*>(output);
#endif
}

// RTS 1000CD40. Read the deletion flag after base destruction.
RtsUnsignedProfile* __fastcall rts_unsigned_delete_1000cd40(
    RtsUnsignedProfile* value, void*, volatile std::uint8_t flags) {
    reinterpret_cast<SeriesProfileValue*>(value)->destroy_rts_10012810();
    if ((flags & 1u) && value) rts_memory_free_1000c5b0(value);
    return value;
}

// RTS 1000CBC0: 59 bytes.
__declspec(noinline) void __fastcall rts_unsigned_initialize_1000cbc0(RtsUnsignedProfile* value, void*, std::int32_t file_arg,
    const char* section_arg, const char* key_arg, const char* description_arg, std::uint32_t* destination_arg, std::int32_t first_arg, std::int32_t last_arg) {
#ifndef _WIN32
    reinterpret_cast<SeriesProfileValue*>(value)->initialize_rts_100127b0(file_arg,
        section_arg, key_arg, description_arg, first_arg, last_arg);
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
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
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    view->destination = reinterpret_cast<U*>(destination);
    const U current = *reinterpret_cast<const volatile U*>(destination);
    view->default_value = current;
    view->current_value = current;
#endif
}

// RTS 1000CC00: 9 bytes.
__declspec(noinline) void* __fastcall rts_unsigned_reset_default_1000cc00(RtsUnsignedProfile* value, void*) {
    auto* view = static_cast<volatile RtsUnsignedProfile*>(value);
    std::uint32_t* destination = view->destination;
    const std::uint32_t current = *static_cast<const volatile std::uint32_t*>(destination);
    view->default_value = current;
    return destination;
}
}

// === src/physics/rts_memory_touch.cpp ===
namespace nr::physics {


// rts.dll 1000C8F0, 51 bytes.
void __cdecl rts_memory_initialize_touch_1000c8f0() {
    *reinterpret_cast<volatile std::uint32_t*>(&rts_memory_touch_enabled_1003df58) = 1;
    rts_memory_initial_touch_stats_1003ef64.pages = 0;
    rts_memory_initial_touch_stats_1003ef64.tick_low = 0;
    rts_memory_initial_touch_stats_1003ef64.tick_high = 0;
    rts_memory_incremental_touch_stats_1003ef70.pages = 0;
    rts_memory_incremental_touch_stats_1003ef70.tick_low = 0;
    rts_memory_incremental_touch_stats_1003ef70.tick_high = 0;
    rts_memory_touch_1000c940(true);
}

// rts.dll 1000C930, 11 bytes.
void __cdecl rts_memory_stop_touch_1000c930() {
    *reinterpret_cast<volatile std::uint32_t*>(&rts_memory_touch_enabled_1003df58) = 0;
}

// rts.dll 1000C940, 444 bytes. Every discarded byte read is an actual page touch.
void __cdecl rts_memory_touch_1000c940(bool initial) {
    const auto start = rts_timestamp_10012f00();
    const auto first = *reinterpret_cast<volatile std::uint8_t*>(&initial);
    std::uint32_t begin = 0x400000;
    std::uint32_t limit = 0;
    if (first == 0) {
        const auto count = *reinterpret_cast<volatile std::int32_t*>(&rts_memory_region_count_1003df5c);
        if (count != 0) {
            const auto index = static_cast<std::uint32_t>(count) - 1u;
            const auto bytes = rts_memory_regions_1003df60[index].bytes;
            const auto address = rts_memory_regions_1003df60[index].base;
            begin = bytes + address;
        }
        limit = 0x100000;
    }
    rts_memory_query_regions_1000c830(nullptr, rts_memory_regions_1003df60,
        &rts_memory_region_count_1003df5c, limit, 512,
        reinterpret_cast<void*>(begin), reinterpret_cast<void*>(0x80000000));
    rts_timestamp_10012f00();
    const auto count = *reinterpret_cast<volatile std::int32_t*>(&rts_memory_region_count_1003df5c);
    std::uint32_t pages = 0;
    if (count > 0) {
        const auto first_address = rts_memory_regions_1003df60[0].base;
        volatile std::uint32_t cache[16];
        for (auto& slot : cache) slot = first_address;
        std::uint32_t leading = 0;
        std::uint32_t trailing = 15;
        for (std::int32_t index = 0; index < count; ++index) {
            const auto bytes = rts_memory_regions_1003df60[index].bytes;
            pages += static_cast<std::uint32_t>(static_cast<std::int32_t>(bytes) / 4096);
            auto address = rts_memory_regions_1003df60[index].base;
            const auto end = address + bytes;
            while (address < end) {
                const auto older = cache[trailing];
                ++trailing;
                const auto old_byte = *reinterpret_cast<const volatile std::uint8_t*>(older);
                const auto newer = cache[leading];
                const auto new_byte = *reinterpret_cast<const volatile std::uint8_t*>(newer);
                (void)old_byte;
                (void)new_byte;
                if (trailing >= 16) trailing = 0;
                if (++leading >= 16) leading = 0;
                cache[leading] = address;
                address += 0x1000;
            }
        }
        for (std::uint32_t left = 16; left != 0; --left) {
            const auto older = cache[trailing];
            ++trailing;
            const auto old_byte = *reinterpret_cast<const volatile std::uint8_t*>(older);
            const auto newer = cache[leading];
            const auto new_byte = *reinterpret_cast<const volatile std::uint8_t*>(newer);
            (void)old_byte;
            (void)new_byte;
            if (trailing >= 16) trailing = 0;
            if (++leading >= 16) leading = 0;
        }
    }
    const auto stop = rts_timestamp_10012f00();
    const auto current = *reinterpret_cast<volatile std::uint8_t*>(&initial);
    auto* stats = &rts_memory_incremental_touch_stats_1003ef70;
    if (current != 0) {
        *reinterpret_cast<volatile std::int32_t*>(&rts_memory_region_count_1003df5c) = 0;
        stats = &rts_memory_initial_touch_stats_1003ef64;
    }
    const auto previous_pages = stats->pages;
    if (static_cast<std::int32_t>(pages) > previous_pages) stats->pages = static_cast<std::int32_t>(pages);
    const auto previous_high = stats->tick_high;
    const auto elapsed = stop - start;
    const auto high = static_cast<std::uint32_t>(elapsed >> 32);
    const auto low = static_cast<std::uint32_t>(elapsed);
    if (high > previous_high || (high == previous_high && low > stats->tick_low)) {
        stats->tick_low = low;
        stats->tick_high = high;
    }
}

}

// === src/physics/rts_memory_capacity.cpp ===
namespace nr::physics {


// rts.dll 1000BF70, 188 bytes. The type-two case returns through the public query.
std::int32_t __cdecl rts_memory_trim_direct_1000bf70(std::uint32_t kind) {
    switch (kind) {
    case 1: case 4: case 8: case 15: {
        std::uint32_t ignored;
        if (rts_memory_windows_version_10014b60() == 3) {
            rts_memory_query_regions_1000c830(&kind, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x10000), reinterpret_cast<void*>(0x7fff0000));
            rts_memory_query_regions_1000c830(&ignored, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x80000000), reinterpret_cast<void*>(0xffffffff));
        } else {
            rts_memory_query_regions_1000c830(&kind, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x400000), reinterpret_cast<void*>(0x80000000));
            rts_memory_query_regions_1000c830(&ignored, nullptr, nullptr, 0, 0,
                reinterpret_cast<void*>(0x80000000), reinterpret_cast<void*>(0xc0000000));
        }
        const auto physical = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_physical_bytes_10045118);
        const auto reserved = *reinterpret_cast<volatile std::uint32_t*>(&rts_custom_reserved_bytes_10045114);
        const auto available = (physical >> 1) - reserved;
        const auto occupied = *reinterpret_cast<volatile std::uint32_t*>(&kind);
        return occupied < available ? static_cast<std::int32_t>(available - occupied) : 0;
    }
    case 2:
        return static_cast<std::int32_t>(rts_memory_query_total_1000c100());
    default:
        return 0;
    }
}

// rts.dll 1000C100, 13 bytes.
std::uint32_t __cdecl rts_memory_query_total_1000c100() {
    return rts_memory_available_1000c410(15, nullptr);
}

// rts.dll 1000C410, 202 bytes in three code ranges. The callback can rewrite both caller arguments.
std::uint32_t __cdecl rts_memory_available_1000c410(std::uint32_t kind, std::uint32_t* output) {
    const auto direct = (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))();
    if (direct != 0) {
        auto* target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
        if (target == nullptr)
            return static_cast<std::uint32_t>(rts_memory_trim_direct_1000bf70(
                *reinterpret_cast<volatile std::uint32_t*>(&kind)));
        *reinterpret_cast<std::uint32_t* volatile*>(&output) = target;
        const auto type = *reinterpret_cast<volatile std::uint32_t*>(&kind);
        std::uint32_t result;
        switch (type) {
        case 1: case 4: case 8: case 15:
            result = static_cast<std::uint32_t>(rts_memory_trim_direct_1000bf70(type));
            break;
        case 2:
            result = rts_memory_query_total_1000c100();
            break;
        default:
            return 0;
        }
        target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
        *reinterpret_cast<volatile std::uint32_t*>(target) = result;
        return result;
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) return 0;
    const auto type = *reinterpret_cast<volatile std::uint32_t*>(&kind);
    volatile std::uint32_t operation[7];
    operation[0] = 3;
    operation[1] = type;
    operation[2] = 0;
    operation[3] = 0;
    operation[4] = 0;
    operation[5] = 0;
    operation[6] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110, reinterpret_cast<void**>(&kind), const_cast<std::uint32_t*>(operation));
    auto* target = *reinterpret_cast<std::uint32_t* volatile*>(&output);
    const auto result = *reinterpret_cast<volatile std::uint32_t*>(&kind);
    if (target != nullptr) *reinterpret_cast<volatile std::uint32_t*>(target) = result;
    return result;
}

}
