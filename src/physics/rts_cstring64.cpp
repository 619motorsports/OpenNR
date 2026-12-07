#include "../platform/msvc_alias.h"
#include "rts_profile_construction.h"
#include "rts_profile_native_error.h"
#include <cstdint>
#ifdef _WIN32
#include <intrin.h>

#if !defined(__clang__) || !defined(_M_IX86)
#error Use Clang i386 for the native thiscall entries and COFF symbol bindings.
#endif
#pragma intrinsic(_ReadWriteBarrier)
#endif

namespace nr::physics {

extern "C" const void* const rts_module_string64_table_100253e8[13];

// Bind the table slots to the existing base methods and the three existing getters.
extern "C" const unsigned char rts_module_base_initialize_entry[]
    NR_MSVC_ALIAS("?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z");
extern "C" const unsigned char rts_module_base_uninitialize_entry[]
    NR_MSVC_ALIAS("?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ");
extern "C" const unsigned char rts_module_base_found_file_entry[]
    NR_MSVC_ALIAS("?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z");
extern "C" const unsigned char rts_module_base_found_command_entry[]
    NR_MSVC_ALIAS("?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z");

const char* __attribute__((thiscall)) rts_module_string64_value_10010100(void*, char*, std::uint32_t);
const char* __attribute__((thiscall)) rts_module_string64_default_10010110(void*, char*, std::uint32_t);
const char* __attribute__((thiscall)) rts_module_string64_parsed_10010120(void*, char*, std::uint32_t);

namespace {
using Word = std::uint32_t;
using Profile = nr2003::core::SeriesProfileValue;

constexpr Word kCapacity = 64;
constexpr Word kDestinationOffset = 0x22;
constexpr Word kDefaultOffset = 0x26;
constexpr Word kParsedOffset = 0x66;

#pragma pack(push, 1)
template<class T> struct Unaligned { T value; };
#pragma pack(pop)

template<class T> __forceinline volatile T& field(void* self, Word offset) {
    return reinterpret_cast<volatile Unaligned<T>*>(static_cast<char*>(self) + offset)->value;
}

template<bool Construct> __forceinline void initialize(void* self, const volatile Word* homes) {
    // Keep the native reads of the original caller words in order.
    const auto last = homes[6];
    _ReadWriteBarrier();
    const auto description = homes[3];
    _ReadWriteBarrier();
    const auto first = homes[5];
    const auto key = homes[2];
    const auto section = homes[1];
    const auto file = homes[0];

    auto* profile = static_cast<Profile*>(self);
    if constexpr (Construct) {
        rts_ProfileValue_construct(profile, nullptr, static_cast<std::int32_t>(file),
            reinterpret_cast<const char*>(section), reinterpret_cast<const char*>(key),
            reinterpret_cast<const char*>(description), static_cast<std::int32_t>(first),
            static_cast<std::int32_t>(last));
    } else {
        profile->initialize_rts_100127b0(static_cast<std::int32_t>(file),
            reinterpret_cast<const char*>(section), reinterpret_cast<const char*>(key),
            reinterpret_cast<const char*>(description), static_cast<std::int32_t>(first),
            static_cast<std::int32_t>(last));
    }

    auto* destination = reinterpret_cast<char*>(homes[4]);
    field<char*>(self, kDestinationOffset) = destination;
    if constexpr (Construct) {
        field<const void* const*>(self, 0) = rts_module_string64_table_100253e8;
    }
    auto* bytes = static_cast<char*>(self);
    rts_strncpy(bytes + kDefaultOffset, destination, kCapacity);
    rts_strncpy(bytes + kParsedOffset, bytes + kDefaultOffset, kCapacity);
}
}

// RTS 1000FF60..1000FFB7. Install the derived table after the base call.
__declspec(noinline) void* __attribute__((thiscall)) rts_module_string64_construct_1000ff60(
    void* self, std::int32_t, const char*, const char*, const char*, char*,
    std::int32_t, std::int32_t) {
    initialize<true>(self, static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    return self;
}

// RTS 1000FFC0..1001000F. Do not replace the receiver's table.
__declspec(noinline) void __attribute__((thiscall)) rts_module_string64_initialize_1000ffc0(
    void* self, std::int32_t, const char*, const char*, const char*, char*,
    std::int32_t, std::int32_t) {
    initialize<false>(self, static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
}

// RTS 10010010..10010022.
void __attribute__((thiscall)) rts_module_string64_reset_10010010(void* self) {
    auto* destination = field<char*>(self, kDestinationOffset);
    rts_strncpy(static_cast<char*>(self) + kDefaultOffset, destination, kCapacity);
}

// RTS 10010030..100100B9. Sample the parsed flag after trimming, even on a null-input path.
__declspec(noinline) void __attribute__((thiscall)) rts_module_string64_set_10010030(
    void* self, char*, bool) {
    const auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* input = reinterpret_cast<const char*>(homes[0]);
    auto* destination = field<char*>(self, kDestinationOffset);
    if (input != nullptr && destination != nullptr) {
        auto byte = *reinterpret_cast<const volatile signed char*>(input);
        while (byte != 0 && rts_profile_isspace_10016a3f(byte) != 0) {
            ++input;
            byte = *reinterpret_cast<const volatile signed char*>(input);
        }

        rts_strncpy(destination, input, kCapacity);
        auto* text = reinterpret_cast<volatile signed char*>(destination);
        text[kCapacity - 1] = 0;
        std::int32_t length = 0;
        while (text[length] != 0) ++length;
        while (length > 0) {
            --length;
            if (rts_profile_isspace_10016a3f(text[length]) == 0) break;
            text[length] = 0;
        }
    }
    if (*reinterpret_cast<const volatile std::uint8_t*>(homes + 1) != 0) {
        rts_strncpy(static_cast<char*>(self) + kParsedOffset, destination, kCapacity);
    }
}

// RTS 100100C0..100100D2.
void __attribute__((thiscall)) rts_module_string64_restore_100100c0(void* self) {
    auto* destination = field<char*>(self, kDestinationOffset);
    rts_strncpy(destination, static_cast<char*>(self) + kDefaultOffset, kCapacity);
}

// RTS 100100E0..100100F7. Return 0 or 1 in the entire EAX register.
Word __attribute__((thiscall)) rts_module_string64_equals_100100e0(void* self) {
    auto* destination = field<char*>(self, kDestinationOffset);
    return rts_strncmp(destination, static_cast<char*>(self) + kDefaultOffset, kCapacity) == 0 ? 1u : 0u;
}

// RTS 10010160..10010181. This is not the CString192 delete entry at 10010130.
__declspec(noinline) void* __attribute__((thiscall)) rts_module_string64_delete_10010160(
    void* self, Word) {
    const auto* flags = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + sizeof(Word);
    static_cast<Profile*>(self)->destroy_rts_10012810();
    if ((*flags & 1) != 0 && self != nullptr) rts_memory_free_1000c5b0(self);
    return self;
}

// RTS 100253E8..1002541B. Both native constructors store this one table address.
extern "C" const void* const rts_module_string64_table_100253e8[13] = {
    reinterpret_cast<const void*>(&rts_module_string64_delete_10010160),
    rts_module_base_initialize_entry,
    rts_module_base_uninitialize_entry,
    reinterpret_cast<const void*>(&rts_module_string64_set_10010030),
    reinterpret_cast<const void*>(&rts_module_string64_restore_100100c0),
    reinterpret_cast<const void*>(&rts_module_string64_equals_100100e0),
    reinterpret_cast<const void*>(&rts_module_string64_value_10010100),
    reinterpret_cast<const void*>(&rts_module_string64_default_10010110),
    reinterpret_cast<const void*>(&rts_module_string64_parsed_10010120),
    rts_module_base_found_file_entry,
    rts_module_base_found_command_entry,
    reinterpret_cast<const void*>(&rts_module_string64_initialize_1000ffc0),
    reinterpret_cast<const void*>(&rts_module_string64_reset_10010010)
};
NR_ASSERT_LAYOUT_32((sizeof(rts_module_string64_table_100253e8) == 52), "");

}
