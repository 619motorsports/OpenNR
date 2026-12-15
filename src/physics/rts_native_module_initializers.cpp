#include "rts_ptr32_compat.h"
#include "../platform/msvc_alias.h"
#if defined(NR2003_RTS_STRING_PROFILES_ONLY)
#include "rts_profile_construction.h"
#include "rts_profile_native_error.h"
#include <intrin.h>
#include <cstdint>
#pragma intrinsic(_ReadWriteBarrier)

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");

namespace nr::physics {
#pragma pack(push, 1)
struct RtsString64Destination {
    nr2003::core::ProfileFieldPtr<const char*> value;
};
template<class T> struct RtsStringField { T value; };
#pragma pack(pop)

extern "C" const void* const rts_module_string192_table_100253b4[13];

// RTS 1000FD60..1000FDC0. Read the destination home after the base call.
__declspec(noinline) void* __attribute__((thiscall)) rts_module_string192_construct_1000fd60(
    void* self, std::int32_t file_arg, const char* section_arg, const char* key_arg, const char* description_arg, char* destination_arg,
    std::int32_t first_arg, std::int32_t last_arg) {
#ifndef _WIN32
    rts_ProfileValue_construct(static_cast<nr2003::core::SeriesProfileValue*>(self), nullptr,
        file_arg, section_arg, key_arg, description_arg, first_arg, last_arg);
    const auto address = reinterpret_cast<std::uintptr_t>(self);
    auto* default_value = reinterpret_cast<char*>(address + 0x26u);
    reinterpret_cast<volatile RtsStringField<std::uint32_t>*>(address + 0x22u)->value =
        nr::physics::rts_ptr_to_u32(destination_arg);
    reinterpret_cast<volatile RtsStringField<std::uint32_t>*>(self)->value =
        nr::physics::rts_ptr_to_u32(rts_module_string192_table_100253b4);
    rts_strncpy(default_value, destination_arg, 192);
    rts_strncpy(reinterpret_cast<char*>(address + 0xe6u), default_value, 192);
    return self;
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg; (void)destination_arg; (void)first_arg; (void)last_arg;
    using Word = std::uint32_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto last = homes[6];
    _ReadWriteBarrier();
    const auto description = homes[3];
    _ReadWriteBarrier();
    const auto first = homes[5];
    const auto key = homes[2];
    const auto section = homes[1];
    const auto file = homes[0];
    rts_ProfileValue_construct(static_cast<nr2003::core::SeriesProfileValue*>(self), nullptr,
        static_cast<std::int32_t>(file), reinterpret_cast<const char*>(section),
        reinterpret_cast<const char*>(key), reinterpret_cast<const char*>(description),
        static_cast<std::int32_t>(first), static_cast<std::int32_t>(last));
    auto* destination = reinterpret_cast<char*>(homes[4]);
    const auto address = reinterpret_cast<std::uintptr_t>(self);
    auto* default_value = reinterpret_cast<char*>(address + 0x26u);
    reinterpret_cast<volatile RtsStringField<char*>*>(address + 0x22u)->value = destination;
    reinterpret_cast<volatile RtsStringField<const void* const*>*>(self)->value =
        rts_module_string192_table_100253b4;
    rts_strncpy(default_value, destination, 192);
    rts_strncpy(reinterpret_cast<char*>(address + 0xe6u), default_value, 192);
    return self;
#endif
}

// RTS string getters keep both unused caller words.
const char* __attribute__((thiscall)) rts_module_string64_value_10010100(
    void* self, char*, std::uint32_t) {
    const auto field = reinterpret_cast<std::uintptr_t>(self) + 0x22u;
    return reinterpret_cast<volatile RtsString64Destination*>(field)->value;
}

const char* __attribute__((thiscall)) rts_module_string64_default_10010110(
    void* self, char*, std::uint32_t) {
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(self) + 0x26u);
}

const char* __attribute__((thiscall)) rts_module_string64_parsed_10010120(
    void* self, char*, std::uint32_t) {
    return reinterpret_cast<const char*>(reinterpret_cast<std::uintptr_t>(self) + 0x66u);
}
}
#else
#include "rts_profile_construction.h"
#include "rts_profile_native_error.h"
#include "network/rts_product_startup.h"
#ifdef _WIN32
#include <intrin.h>

#if !defined(__clang__) || !defined(_M_IX86)
#error Use Clang i386 for the exact existing code-symbol address annotations.
#endif
#endif

// These are the actual image-owner tags. No native class extent is inferred.
struct RtsImagePrefix;
struct RtsImageZero;
extern "C" RtsImagePrefix rts_image_prefix;
extern "C" RtsImageZero rts_image_zero;

// Address declarations only, bound to actual retained strong member symbols.
extern "C" const unsigned char rts_module_base_initialize_entry[]
    NR_MSVC_ALIAS("?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z");
extern "C" const unsigned char rts_module_base_uninitialize_entry[]
    NR_MSVC_ALIAS("?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ");
extern "C" const unsigned char rts_module_base_found_file_entry[]
    NR_MSVC_ALIAS("?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z");
extern "C" const unsigned char rts_module_base_found_command_entry[]
    NR_MSVC_ALIAS("?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z");

namespace nr::physics {
namespace {
using Word = std::uint32_t;
using Profile = nr2003::core::SeriesProfileValue;

// Access only proven fields in the whole image owners, not guessed objects.
unsigned char* prefix_at(Word offset) {
    return reinterpret_cast<unsigned char*>(&rts_image_prefix) + offset;
}
unsigned char* zero_at(Word offset) {
    return reinterpret_cast<unsigned char*>(&rts_image_zero) + offset;
}
#pragma pack(push, 1)
template<class T> struct Unaligned { nr2003::core::ProfileFieldPtr<T> value; };
#pragma pack(pop)
template<class T>
auto field(void* owner, Word offset = 0) -> volatile nr2003::core::ProfileFieldPtr<T>& {
    return reinterpret_cast<volatile Unaligned<T>*>(static_cast<unsigned char*>(owner) + offset)->value;
}
Profile* base_profile(void* owner) { return static_cast<Profile*>(owner); }
Word address(const void* owner) { return nr::physics::rts_ptr_to_u32(owner); }
char* text_at(unsigned char* owner) { return reinterpret_cast<char*>(owner); }
}

// ECX is the receiver. Unused EDX preserves the native thiscall stack layout.
void* __fastcall rts_module_string192_delete_10010130(void*, void*, std::uint8_t);
void __fastcall rts_module_string192_initialize_1000fdd0(void*, void*, std::int32_t,
    const char*, const char*, const char*, char*, std::int32_t, std::int32_t);
void __fastcall rts_module_string192_reset_1000fe30(void*, void*);
void __fastcall rts_module_string192_set_1000fe50(void*, void*, char*, bool);
void __fastcall rts_module_string192_restore_1000fef0(void*, void*);
Word __fastcall rts_module_string192_equals_1000ff10(void*, void*);
const char* __fastcall rts_module_string192_value_1000ff30(void*, void*, char*, Word);
const char* __fastcall rts_module_string192_default_1000ff40(void*, void*, char*, Word);
const char* __fastcall rts_module_string192_parsed_1000ff50(void*, void*, char*, Word);

// RTS 100253B4..100253E7: eleven base virtual slots and two string overload slots.
extern "C" const void* const rts_module_string192_table_100253b4[13] = {
    reinterpret_cast<const void*>(&rts_module_string192_delete_10010130),
    rts_module_base_initialize_entry,
    rts_module_base_uninitialize_entry,
    reinterpret_cast<const void*>(&rts_module_string192_set_1000fe50),
    reinterpret_cast<const void*>(&rts_module_string192_restore_1000fef0),
    reinterpret_cast<const void*>(&rts_module_string192_equals_1000ff10),
    reinterpret_cast<const void*>(&rts_module_string192_value_1000ff30),
    reinterpret_cast<const void*>(&rts_module_string192_default_1000ff40),
    reinterpret_cast<const void*>(&rts_module_string192_parsed_1000ff50),
    rts_module_base_found_file_entry,
    rts_module_base_found_command_entry,
    reinterpret_cast<const void*>(&rts_module_string192_initialize_1000fdd0),
    reinterpret_cast<const void*>(&rts_module_string192_reset_1000fe30)
};
NR_ASSERT_LAYOUT_32((sizeof(rts_module_string192_table_100253b4) == 52), "");

// RTS 10010130..10010151. Read the public flag after the destructor call.
__declspec(noinline) void* __fastcall rts_module_string192_delete_10010130(
    void* self, void*, std::uint8_t flags_arg) {
#ifndef _WIN32
    base_profile(self)->destroy_rts_10012810();
    if ((flags_arg & 1) != 0 && self != nullptr) rts_memory_free_1000c5b0(self);
    return self;
#else
    (void)flags_arg;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    base_profile(self)->destroy_rts_10012810();
    const auto flags = static_cast<std::uint8_t>(homes[0]);
    if ((flags & 1) != 0 && self != nullptr) rts_memory_free_1000c5b0(self);
    return self;
#endif
}

// RTS 1000FDD0..1000FE28. The destination is reloaded after base initialization.
__declspec(noinline) void __fastcall rts_module_string192_initialize_1000fdd0(
    void* self, void*, std::int32_t file_arg, const char* section_arg, const char* key_arg, const char* description_arg, char* destination_arg,
    std::int32_t first_arg, std::int32_t second_arg) {
#ifndef _WIN32
    base_profile(self)->initialize_rts_100127b0(file_arg, section_arg, key_arg, description_arg, first_arg, second_arg);
    auto* bytes = static_cast<unsigned char*>(self);
    field<char*>(self, 0x22) = destination_arg;
    rts_strncpy(text_at(bytes + 0x26), destination_arg, 192);
    rts_strncpy(text_at(bytes + 0xe6), text_at(bytes + 0x26), 192);
#else
    (void)file_arg; (void)section_arg; (void)key_arg; (void)description_arg; (void)destination_arg; (void)first_arg; (void)second_arg;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto second = homes[6];
    const auto description = homes[3];
    const auto first = homes[5];
    const auto key = homes[2];
    const auto section = homes[1];
    const auto file = homes[0];
    base_profile(self)->initialize_rts_100127b0(static_cast<std::int32_t>(file),
        reinterpret_cast<const char*>(section), reinterpret_cast<const char*>(key),
        reinterpret_cast<const char*>(description), static_cast<std::int32_t>(first),
        static_cast<std::int32_t>(second));
    auto* destination = reinterpret_cast<char*>(homes[4]);
    auto* bytes = static_cast<unsigned char*>(self);
    field<char*>(self, 0x22) = destination;
    rts_strncpy(text_at(bytes + 0x26), destination, 192);
    rts_strncpy(text_at(bytes + 0xe6), text_at(bytes + 0x26), 192);
#endif
}

// RTS 1000FE30..1000FE45.
void __fastcall rts_module_string192_reset_1000fe30(void* self, void*) {
    char* destination = field<char*>(self, 0x22);
    rts_strncpy(text_at(static_cast<unsigned char*>(self) + 0x26), destination, 192);
}

// RTS 1000FE50..1000FEE5. Keep the native null-input and parsed-copy behavior.
__declspec(noinline) void __fastcall rts_module_string192_set_1000fe50(
    void* self, void*, char* input_arg, bool parsed_arg) {
#ifndef _WIN32
    auto* input = input_arg;
    char* destination = field<char*>(self, 0x22);
    if (input != nullptr && destination != nullptr) {
        auto byte = *reinterpret_cast<volatile signed char*>(input);
        if (byte != 0) {
            do {
                if (rts_profile_isspace_10016a3f(byte) == 0) break;
                byte = *reinterpret_cast<volatile signed char*>(input + 1);
                ++input;
            } while (byte != 0);
        }
        rts_strncpy(destination, input, 192);
        *reinterpret_cast<volatile char*>(destination + 191) = 0;
        std::int32_t length = 0;
        while (*reinterpret_cast<volatile char*>(destination + length) != 0) ++length;
        for (auto index = length - 1; index >= 0; --index) {
            const auto last = *reinterpret_cast<volatile signed char*>(destination + index);
            if (rts_profile_isspace_10016a3f(last) == 0) break;
            *reinterpret_cast<volatile char*>(destination + index) = 0;
        }
    }
    if (parsed_arg)
        rts_strncpy(text_at(static_cast<unsigned char*>(self) + 0xe6), destination, 192);
#else
    (void)input_arg; (void)parsed_arg;
    auto* homes = static_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* input = reinterpret_cast<char*>(homes[0]);
    char* destination = field<char*>(self, 0x22);
    if (input != nullptr && destination != nullptr) {
        auto byte = *reinterpret_cast<volatile signed char*>(input);
        if (byte != 0) {
            do {
                if (rts_profile_isspace_10016a3f(byte) == 0) break;
                byte = *reinterpret_cast<volatile signed char*>(input + 1);
                ++input;
            } while (byte != 0);
        }
        rts_strncpy(destination, input, 192);
        *reinterpret_cast<volatile char*>(destination + 191) = 0;
        std::int32_t length = 0;
        while (*reinterpret_cast<volatile char*>(destination + length) != 0) ++length;
        for (auto index = length - 1; index >= 0; --index) {
            const auto last = *reinterpret_cast<volatile signed char*>(destination + index);
            if (rts_profile_isspace_10016a3f(last) == 0) break;
            *reinterpret_cast<volatile char*>(destination + index) = 0;
        }
    }
    if (static_cast<std::uint8_t>(homes[1]) != 0)
        rts_strncpy(text_at(static_cast<unsigned char*>(self) + 0xe6), destination, 192);
#endif
}

// RTS 1000FEF0..1000FF05.
void __fastcall rts_module_string192_restore_1000fef0(void* self, void*) {
    auto* source = text_at(static_cast<unsigned char*>(self) + 0x26);
    char* destination = field<char*>(self, 0x22);
    rts_strncpy(destination, source, 192);
}

// RTS 1000FF10..1000FF2A. The native body returns the complete DWORD 0 or 1.
Word __fastcall rts_module_string192_equals_1000ff10(void* self, void*) {
    auto* source = text_at(static_cast<unsigned char*>(self) + 0x26);
    char* destination = field<char*>(self, 0x22);
    return rts_strncmp(destination, source, 192) == 0 ? 1u : 0u;
}

// RTS 1000FF30..1000FF35, 1000FF40..1000FF45, 1000FF50..1000FF58.
const char* __fastcall rts_module_string192_value_1000ff30(void* self, void*, char*, Word) {
    return field<char*>(self, 0x22);
}
const char* __fastcall rts_module_string192_default_1000ff40(void* self, void*, char*, Word) {
    return text_at(static_cast<unsigned char*>(self) + 0x26);
}
const char* __fastcall rts_module_string192_parsed_1000ff50(void* self, void*, char*, Word) {
    return text_at(static_cast<unsigned char*>(self) + 0xe6);
}

// RTS 1000AC20, 1000EF30, 100133D0: genuine return-only exit callbacks.
__declspec(noinline) void __cdecl rts_module_empty_exit_1000ac20() {}
__declspec(noinline) void __cdecl rts_module_option_pool_exit_1000ef30() {}
__declspec(noinline) void __cdecl rts_module_name_pool_exit_100133d0() {}

// RTS 1000A4B0..1000A4C8 and 1000A4D0..1000A4DB.
void __cdecl rts_initializer_1000a4b0() {
    auto& guard = field<std::uint8_t>(zero_at(0x28f38));
    const auto flags = guard;
    if ((flags & 1) == 0) guard = static_cast<std::uint8_t>(flags | 1);
    rts_register_exit_100167b9(rts_module_empty_exit_1000ac20);
}

// RTS 1000EED0..1000EF14. Sixteen links use the observed 490-byte stride.
void __cdecl rts_initializer_1000eec0() {
    auto* header = zero_at(0x15130);
    auto* cursor = zero_at(0x15140);
    field<Word>(header, 4) = address(cursor);
    field<Word>(header, 8) = 0x1ea0;
    field<Word>(header, 12) = 0x1ea;
    Word stride = 0x1ea;
    do {
        field<Word>(cursor) = address(cursor) + stride;
        stride = field<Word>(header, 12);
        cursor += stride;
    } while (address(cursor) < address(zero_at(0x16fe0)));
    cursor -= stride;
    field<Word>(cursor) = 0;
    const auto first = field<Word>(header, 4);
    field<Word>(header) = first;
    rts_register_exit_100167b9(rts_module_option_pool_exit_1000ef30);
}

// RTS 1000EF60..1000EF71. The second public word is unused in the native body.
void __cdecl rts_module_option_pool_return_1000ef60(void* node, Word) {
    const auto previous = field<Word>(zero_at(0x15130));
    field<Word>(zero_at(0x15130)) = address(node);
    field<Word>(node) = previous;
}

// RTS 1000EF90..1000EFD7 and 1000F150..1000F159.
void __cdecl rts_module_option_collection_exit_1000f150() {
    auto* collection = zero_at(0x1a510);
    Word index = 0;
    auto count = static_cast<std::int32_t>(field<Word>(collection, 0x40));
    if (count > 0) {
        do {
            auto* node = reinterpret_cast<unsigned char*>(field<Word>(collection, index * 4));
            if (node != nullptr) {
                base_profile(node + 0x144)->destroy_rts_10012810();
                rts_module_option_pool_return_1000ef60(node, 0x1ea);
            }
            field<Word>(collection, index * 4) = 0;
            count = static_cast<std::int32_t>(field<Word>(collection, 0x40));
            ++index;
        } while (static_cast<std::int32_t>(index) < count);
    }
    field<Word>(collection, 0x40) = 0;
}

// RTS 1000F120..1000F139 and 1000F140..1000F14B.
void __cdecl rts_initializer_1000f120() {
    field<Word>(zero_at(0x1a510), 0x40) = 0;
    rts_register_exit_100167b9(rts_module_option_collection_exit_1000f150);
}

// RTS 10013370..100133B4. Sixteen links use the observed 51-byte stride.
void __cdecl rts_initializer_10013360() {
    auto* header = zero_at(0x287e8);
    auto* cursor = zero_at(0x287f8);
    auto* end = zero_at(0x28b28);
    field<Word>(header, 4) = address(cursor);
    field<Word>(header, 8) = 0x330;
    field<Word>(header, 12) = 0x33;
    Word stride = 0x33;
    do {
        auto* next = cursor + stride;
        field<Word>(cursor) = (next < end) ? address(next) : 0;
        stride = field<Word>(header, 12);
        cursor += stride;
    } while (cursor < end);
    const auto first = field<Word>(header, 4);
    field<Word>(header) = first;
    rts_register_exit_100167b9(rts_module_name_pool_exit_100133d0);
}

// RTS 100133E0..100133FA. Publish the actual name-pool header address.
void __cdecl rts_initializer_100133e0() {
    field<Word>(zero_at(0x28b28)) = address(zero_at(0x287e8));
}

// RTS 10014860..10014879. The CRT slot ignores this provider's EAX result.
void __cdecl rts_initializer_10014860() {
    nr2003::network::start_product_version_10014870();
}

// RTS 1000E5A0..1000E5A9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e5a0() {
    base_profile(zero_at(0x1abf8))->destroy_rts_10012810();
}

// RTS 1000E520: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e520() {
    auto* profile = zero_at(0x1abf8);
    auto* destination = text_at(zero_at(0x1b630));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x624)), text_at(prefix_at(0x61c)),
        text_at(zero_at(0x1ce32)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e5a0);
}

// RTS 1000E630..1000E639: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e630() {
    base_profile(zero_at(0x1aa50))->destroy_rts_10012810();
}

// RTS 1000E5B0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e5b0() {
    auto* profile = zero_at(0x1aa50);
    auto* destination = text_at(zero_at(0x1b6f0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x640)), text_at(prefix_at(0x638)),
        text_at(zero_at(0x1ce33)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e630);
}

// RTS 1000E6C0..1000E6C9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e6c0() {
    base_profile(zero_at(0x1a8a8))->destroy_rts_10012810();
}

// RTS 1000E640: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e640() {
    auto* profile = zero_at(0x1a8a8);
    auto* destination = text_at(zero_at(0x1b7b0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x65c)), text_at(prefix_at(0x654)),
        text_at(zero_at(0x1ce34)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e6c0);
}

// RTS 1000E750..1000E759: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e750() {
    base_profile(zero_at(0x1a700))->destroy_rts_10012810();
}

// RTS 1000E6D0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e6d0() {
    auto* profile = zero_at(0x1a700);
    auto* destination = text_at(zero_at(0x1b870));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x678)), text_at(prefix_at(0x670)),
        text_at(zero_at(0x1ce35)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e750);
}

// RTS 1000E7E0..1000E7E9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e7e0() {
    base_profile(zero_at(0x1a558))->destroy_rts_10012810();
}

// RTS 1000E760: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e760() {
    auto* profile = zero_at(0x1a558);
    auto* destination = text_at(zero_at(0x1b930));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x694)), text_at(prefix_at(0x68c)),
        text_at(zero_at(0x1ce36)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e7e0);
}

// RTS 1000E870..1000E879: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e870() {
    base_profile(zero_at(0x1b298))->destroy_rts_10012810();
}

// RTS 1000E7F0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e7f0() {
    auto* profile = zero_at(0x1b298);
    auto* destination = text_at(zero_at(0x1b9f0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x6b0)), text_at(prefix_at(0x6a8)),
        text_at(zero_at(0x1ce37)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e870);
}

// RTS 1000E900..1000E909: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e900() {
    base_profile(zero_at(0x1b0f0))->destroy_rts_10012810();
}

// RTS 1000E880: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e880() {
    auto* profile = zero_at(0x1b0f0);
    auto* destination = text_at(zero_at(0x1bab0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x6cc)), text_at(prefix_at(0x6c4)),
        text_at(zero_at(0x1ce38)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e900);
}

// RTS 1000E990..1000E999: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000e990() {
    base_profile(zero_at(0x1af48))->destroy_rts_10012810();
}

// RTS 1000E910: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e910() {
    auto* profile = zero_at(0x1af48);
    auto* destination = text_at(zero_at(0x1bb70));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x6e8)), text_at(prefix_at(0x6e0)),
        text_at(zero_at(0x1ce39)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000e990);
}

// RTS 1000EA20..1000EA29: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000ea20() {
    base_profile(zero_at(0x1b440))->destroy_rts_10012810();
}

// RTS 1000E9A0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000e9a0() {
    auto* profile = zero_at(0x1b440);
    auto* destination = text_at(zero_at(0x1bc30));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x704)), text_at(prefix_at(0x6fc)),
        text_at(zero_at(0x1ce3a)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000ea20);
}

// RTS 1000EAB0..1000EAB9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000eab0() {
    base_profile(zero_at(0x1ada0))->destroy_rts_10012810();
}

// RTS 1000EA30: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000ea30() {
    auto* profile = zero_at(0x1ada0);
    auto* destination = text_at(zero_at(0x1bcf0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x720)), text_at(prefix_at(0x718)),
        text_at(zero_at(0x1ce3b)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000eab0);
}

// RTS 1000EB40..1000EB49: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000eb40() {
    base_profile(zero_at(0x1a368))->destroy_rts_10012810();
}

// RTS 1000EAC0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000eac0() {
    auto* profile = zero_at(0x1a368);
    auto* destination = text_at(zero_at(0x1bdb0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x73c)), text_at(prefix_at(0x734)),
        text_at(zero_at(0x1ce3c)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000eb40);
}

// RTS 1000EBD0..1000EBD9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000ebd0() {
    base_profile(zero_at(0x1a1c0))->destroy_rts_10012810();
}

// RTS 1000EB50: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000eb50() {
    auto* profile = zero_at(0x1a1c0);
    auto* destination = text_at(zero_at(0x1be70));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x758)), text_at(prefix_at(0x750)),
        text_at(zero_at(0x1ce3d)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000ebd0);
}

// RTS 1000EC60..1000EC69: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000ec60() {
    base_profile(zero_at(0x19cc8))->destroy_rts_10012810();
}

// RTS 1000EBE0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000ebe0() {
    auto* profile = zero_at(0x19cc8);
    auto* destination = text_at(zero_at(0x1bf30));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x774)), text_at(prefix_at(0x76c)),
        text_at(zero_at(0x1ce3e)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000ec60);
}

// RTS 1000ECF0..1000ECF9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000ecf0() {
    base_profile(zero_at(0x19b20))->destroy_rts_10012810();
}

// RTS 1000EC70: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000ec70() {
    auto* profile = zero_at(0x19b20);
    auto* destination = text_at(zero_at(0x1bff0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x790)), text_at(prefix_at(0x788)),
        text_at(zero_at(0x1ce3f)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000ecf0);
}

// RTS 1000ED80..1000ED89: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000ed80() {
    base_profile(zero_at(0x1a018))->destroy_rts_10012810();
}

// RTS 1000ED00: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000ed00() {
    auto* profile = zero_at(0x1a018);
    auto* destination = text_at(zero_at(0x1c0b0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x7ac)), text_at(prefix_at(0x7a4)),
        text_at(zero_at(0x1ce40)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000ed80);
}

// RTS 1000EE10..1000EE19: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000ee10() {
    base_profile(zero_at(0x19e70))->destroy_rts_10012810();
}

// RTS 1000ED90: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000ed90() {
    auto* profile = zero_at(0x19e70);
    auto* destination = text_at(zero_at(0x1c170));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x7c8)), text_at(prefix_at(0x7c0)),
        text_at(zero_at(0x1ce41)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000ee10);
}

// RTS 1000F1E0..1000F1E9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f1e0() {
    base_profile(zero_at(0x18180))->destroy_rts_10012810();
}

// RTS 1000F160: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f160() {
    auto* profile = zero_at(0x18180);
    auto* destination = text_at(zero_at(0x1c230));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x7e4)), text_at(prefix_at(0x7dc)),
        text_at(zero_at(0x1ce42)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f1e0);
}

// RTS 1000F270..1000F279: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f270() {
    base_profile(zero_at(0x18328))->destroy_rts_10012810();
}

// RTS 1000F1F0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f1f0() {
    auto* profile = zero_at(0x18328);
    auto* destination = text_at(zero_at(0x1c2f0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x804)), text_at(prefix_at(0x7fc)),
        text_at(zero_at(0x1ce43)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f270);
}

// RTS 1000F300..1000F309: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f300() {
    base_profile(zero_at(0x17e30))->destroy_rts_10012810();
}

// RTS 1000F280: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f280() {
    auto* profile = zero_at(0x17e30);
    auto* destination = text_at(zero_at(0x1c3b0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x824)), text_at(prefix_at(0x81c)),
        text_at(zero_at(0x1ce44)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f300);
}

// RTS 1000F390..1000F399: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f390() {
    base_profile(zero_at(0x17fd8))->destroy_rts_10012810();
}

// RTS 1000F310: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f310() {
    auto* profile = zero_at(0x17fd8);
    auto* destination = text_at(zero_at(0x1c470));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x844)), text_at(prefix_at(0x83c)),
        text_at(zero_at(0x1ce45)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f390);
}

// RTS 1000F420..1000F429: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f420() {
    base_profile(zero_at(0x17ae0))->destroy_rts_10012810();
}

// RTS 1000F3A0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f3a0() {
    auto* profile = zero_at(0x17ae0);
    auto* destination = text_at(zero_at(0x1c530));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x864)), text_at(prefix_at(0x85c)),
        text_at(zero_at(0x1ce46)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f420);
}

// RTS 1000F4B0..1000F4B9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f4b0() {
    base_profile(zero_at(0x17c88))->destroy_rts_10012810();
}

// RTS 1000F430: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f430() {
    auto* profile = zero_at(0x17c88);
    auto* destination = text_at(zero_at(0x1c5f0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x884)), text_at(prefix_at(0x87c)),
        text_at(zero_at(0x1ce47)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f4b0);
}

// RTS 1000F540..1000F549: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f540() {
    base_profile(zero_at(0x18678))->destroy_rts_10012810();
}

// RTS 1000F4C0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f4c0() {
    auto* profile = zero_at(0x18678);
    auto* destination = text_at(zero_at(0x1c6b0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x8a4)), text_at(prefix_at(0x89c)),
        text_at(zero_at(0x1ce48)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f540);
}

// RTS 1000F5D0..1000F5D9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f5d0() {
    base_profile(zero_at(0x18820))->destroy_rts_10012810();
}

// RTS 1000F550: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f550() {
    auto* profile = zero_at(0x18820);
    auto* destination = text_at(zero_at(0x1c770));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x8c4)), text_at(prefix_at(0x8bc)),
        text_at(zero_at(0x1ce49)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f5d0);
}

// RTS 1000F660..1000F669: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f660() {
    base_profile(zero_at(0x189c8))->destroy_rts_10012810();
}

// RTS 1000F5E0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f5e0() {
    auto* profile = zero_at(0x189c8);
    auto* destination = text_at(zero_at(0x1c830));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x8e4)), text_at(prefix_at(0x8dc)),
        text_at(zero_at(0x1ce4a)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f660);
}

// RTS 1000F6F0..1000F6F9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f6f0() {
    base_profile(zero_at(0x184d0))->destroy_rts_10012810();
}

// RTS 1000F670: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f670() {
    auto* profile = zero_at(0x184d0);
    auto* destination = text_at(zero_at(0x1c8f0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x904)), text_at(prefix_at(0x8fc)),
        text_at(zero_at(0x1ce4b)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f6f0);
}

// RTS 1000F780..1000F789: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f780() {
    base_profile(zero_at(0x17298))->destroy_rts_10012810();
}

// RTS 1000F700: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f700() {
    auto* profile = zero_at(0x17298);
    auto* destination = text_at(zero_at(0x1c9b0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x924)), text_at(prefix_at(0x91c)),
        text_at(zero_at(0x1ce4c)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f780);
}

// RTS 1000F810..1000F819: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f810() {
    base_profile(zero_at(0x170f0))->destroy_rts_10012810();
}

// RTS 1000F790: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f790() {
    auto* profile = zero_at(0x170f0);
    auto* destination = text_at(zero_at(0x1ca70));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x944)), text_at(prefix_at(0x93c)),
        text_at(zero_at(0x1ce4d)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f810);
}

// RTS 1000F8A0..1000F8A9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f8a0() {
    base_profile(zero_at(0x175e8))->destroy_rts_10012810();
}

// RTS 1000F820: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f820() {
    auto* profile = zero_at(0x175e8);
    auto* destination = text_at(zero_at(0x1cb30));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x964)), text_at(prefix_at(0x95c)),
        text_at(zero_at(0x1ce4e)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f8a0);
}

// RTS 1000F930..1000F939: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f930() {
    base_profile(zero_at(0x17440))->destroy_rts_10012810();
}

// RTS 1000F8B0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f8b0() {
    auto* profile = zero_at(0x17440);
    auto* destination = text_at(zero_at(0x1cbf0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x984)), text_at(prefix_at(0x97c)),
        text_at(zero_at(0x1ce4f)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f930);
}

// RTS 1000F9C0..1000F9C9: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000f9c0() {
    base_profile(zero_at(0x17938))->destroy_rts_10012810();
}

// RTS 1000F940: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f940() {
    auto* profile = zero_at(0x17938);
    auto* destination = text_at(zero_at(0x1ccb0));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x9a4)), text_at(prefix_at(0x99c)),
        text_at(zero_at(0x1ce50)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000f9c0);
}

// RTS 1000FA50..1000FA59: destroy the same canonical receiver.
void __cdecl rts_module_option_exit_1000fa50() {
    base_profile(zero_at(0x17790))->destroy_rts_10012810();
}

// RTS 1000F9D0: construct, publish the string table, copy defaults, then register exit.
void __cdecl rts_initializer_1000f9d0() {
    auto* profile = zero_at(0x17790);
    auto* destination = text_at(zero_at(0x1cd70));
    rts_ProfileValue_construct(base_profile(profile), nullptr, 0,
        text_at(prefix_at(0x9c4)), text_at(prefix_at(0x9bc)),
        text_at(zero_at(0x1ce51)), 2, 2);
    field<char*>(profile, 0x22) = destination;
    field<const void*>(profile) = rts_module_string192_table_100253b4;
    rts_strncpy(text_at(profile + 0x26), destination, 192);
    rts_strncpy(text_at(profile + 0xe6), text_at(profile + 0x26), 192);
    rts_register_exit_100167b9(rts_module_option_exit_1000fa50);
}

}
#endif
