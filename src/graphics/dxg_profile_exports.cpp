#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>

namespace nr::graphics {

void __cdecl pure_call_10085c1c();
std::int32_t __cdecl dxg_crt_classify_character_10089e4b(std::int32_t, std::int32_t);
extern volatile std::int32_t dxg_crt_character_width_100b207c;
extern const volatile std::uint16_t* volatile dxg_crt_character_classes_100b1e70;

// 100860FE and 1008620B use the original DXG CRT scan and format engines.
int __cdecl dxg_crt_sscanf_100860fe(const char*, const char*, ...);
int __cdecl dxg_crt_sprintf_1008620b(char*, const char*, ...);

extern "C" {
__declspec(dllimport) void __fastcall dxg_rts_profile_destroy(void*);
__declspec(dllimport) void __fastcall dxg_rts_profile_initialize(
    void*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
__declspec(dllimport) void __fastcall dxg_rts_profile_uninitialize(void*);

void __fastcall dxg_profile_set_found_in_file_1000d800(void*, void*, std::uint8_t);
void __fastcall dxg_profile_set_found_on_command_line_1000d810(void*, void*, std::uint8_t);
}
#pragma comment(linker, "/alternatename:__imp_@dxg_rts_profile_destroy@4=__imp_??1ProfileValue@@UAE@XZ")
#pragma comment(linker, "/alternatename:__imp_@dxg_rts_profile_initialize@32=__imp_?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(linker, "/alternatename:__imp_@dxg_rts_profile_uninitialize@4=__imp_?Uninitialize@ProfileValue@@UAEXXZ")

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using InitProfile = void (__fastcall*)(void*, void*, std::int32_t, const char*, const char*,
    const char*, std::int32_t, std::int32_t);
using SetFound = void (__fastcall*)(void*, void*, Byte);

struct ProfileTable {
    void* (__fastcall* delete_profile)(void*, void*, Word);
    InitProfile initialize;
    void (__fastcall* uninitialize)(void*);
    void (__cdecl* abstract[6])();
    SetFound set_found_in_file;
    SetFound set_found_on_command_line;
};

#pragma pack(push, 1)
struct ProfileRecord {
    const ProfileTable* volatile table;
    std::int32_t file_id;
    const char* volatile section;
    const char* volatile key;
    const char* volatile comment;
    std::int32_t value_option;
    std::int32_t default_option;
    volatile Byte found_in_file;
    volatile Byte found_on_command_line;
    ProfileRecord* volatile next;
};

struct BoolProfileRecord {
    ProfileRecord base;
    volatile Byte* volatile destination;
    volatile Byte default_value;
    volatile Byte parsed_value;
};

struct UnalignedWord {
    Word value;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(int) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ProfileTable) == 0x2c && offsetof(ProfileTable, abstract) == 0xc &&
              offsetof(ProfileTable, set_found_in_file) == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof(ProfileRecord) == 0x22 && offsetof(ProfileRecord, file_id) == 4 &&
              offsetof(ProfileRecord, section) == 8 && offsetof(ProfileRecord, key) == 0xc &&
              offsetof(ProfileRecord, comment) == 0x10 && offsetof(ProfileRecord, value_option) == 0x14 &&
              offsetof(ProfileRecord, default_option) == 0x18 && offsetof(ProfileRecord, found_in_file) == 0x1c &&
              offsetof(ProfileRecord, found_on_command_line) == 0x1d && offsetof(ProfileRecord, next) == 0x1e), "");
NR_ASSERT_LAYOUT_32((sizeof(BoolProfileRecord) == 0x28 && offsetof(BoolProfileRecord, destination) == 0x22 &&
              offsetof(BoolProfileRecord, default_value) == 0x26 && offsetof(BoolProfileRecord, parsed_value) == 0x27), "");

// 1000D870.
void* __fastcall delete_profile_1000d870(void* self, void*, Word flags) {
    dxg_rts_profile_destroy(self);
    if ((flags & 1u) != 0 && self != nullptr)
        ::_memFree(self);
    return self;
}

// 1006046E and 10060468 are RTS import thunks.
void __fastcall initialize_profile_1006046e(void* self, void*, std::int32_t file_id,
    const char* section, const char* key, const char* comment,
    std::int32_t value_option, std::int32_t default_option) {
    dxg_rts_profile_initialize(self, nullptr, file_id, section, key, comment, value_option, default_option);
}

void __fastcall uninitialize_profile_10060468(void* self) {
    dxg_rts_profile_uninitialize(self);
}

// 10096FAC. All six abstract slots use the same DXG CRT entry.
const ProfileTable profile_table_10096fac{
    delete_profile_1000d870, initialize_profile_1006046e, uninitialize_profile_10060468,
    {pure_call_10085c1c, pure_call_10085c1c, pure_call_10085c1c,
     pure_call_10085c1c, pure_call_10085c1c, pure_call_10085c1c},
    dxg_profile_set_found_in_file_1000d800, dxg_profile_set_found_on_command_line_1000d810,
};

char bool_format_100a3808[4]{'%', 'd', '\0', '\0'};

// 1000E000 ignores the value but returns the shared writable format address.
const char* __cdecl bool_format_address_1000e000(int) {
    return bool_format_100a3808;
}

void write_copy_word(volatile char* destination, Word word) {
    reinterpret_cast<volatile UnalignedWord*>(destination)->value = word;
}

void pad_copy(volatile char* destination, Word count, bool align_destination) {
    if (align_destination) {
        while (count != 0 && (reinterpret_cast<std::uintptr_t>(destination) & 3u) != 0) {
            *destination++ = '\0';
            --count;
        }
    }
    while (count >= 4) {
        write_copy_word(destination, 0);
        destination += 4;
        count -= 4;
    }
    while (count != 0) {
        *destination++ = '\0';
        --count;
    }
}

} // namespace

// 10086000. Align reads, copy words, then pad through the full count.
char* __cdecl copy_bounded_10086000(char* destination, const volatile char* input, Word count) {
    volatile char* output = destination;
    while (count != 0 && (reinterpret_cast<std::uintptr_t>(input) & 3u) != 0) {
        const char byte = *input++;
        *output++ = byte;
        --count;
        if (byte == '\0') {
            pad_copy(output, count, true);
            return destination;
        }
    }
    while (count >= 4) {
        const auto* const words = reinterpret_cast<const volatile Word*>(input);
        const Word candidate = *words;
        const Word possible_zero = (~candidate ^ (candidate + 0x7efefeffu)) & 0x81010100u;
        const Word word = *words;
        input += 4;
        if (possible_zero != 0) {
            for (unsigned shift = 0; shift != 32; shift += 8) {
                if (static_cast<Byte>(word >> shift) == 0) {
                    const Word mask = (Word{1} << shift) - 1;
                    write_copy_word(output, word & mask);
                    pad_copy(output + 4, count - 4, false);
                    return destination;
                }
            }
        }
        write_copy_word(output, word);
        output += 4;
        count -= 4;
    }
    while (count != 0) {
        const char byte = *input++;
        *output++ = byte;
        --count;
        if (byte == '\0') {
            pad_copy(output, count, false);
            break;
        }
    }
    return destination;
}

namespace {

// 100861B5. Native callers sign-extend the input before classification.
int __cdecl is_space_100861b5(std::int32_t character) {
    constexpr int space_class = 8;
    if (dxg_crt_character_width_100b207c > 1)
        return dxg_crt_classify_character_10089e4b(character, space_class);
    const auto table = reinterpret_cast<std::uintptr_t>(dxg_crt_character_classes_100b1e70);
    const auto address = table + 2u * static_cast<Word>(character);
    return *reinterpret_cast<const volatile Byte*>(address) & space_class;
}

} // namespace

extern "C" {

// 1000D7E0 leaves file ID and both save options unchanged.
void* __fastcall dxg_construct_profile_1000d7e0(void* self) {
    auto* const profile = static_cast<ProfileRecord*>(self);
    profile->section = nullptr;
    profile->key = nullptr;
    profile->comment = nullptr;
    profile->found_in_file = 0;
    profile->found_on_command_line = 0;
    profile->next = nullptr;
    profile->table = &profile_table_10096fac;
    return self;
}

const char* __fastcall dxg_profile_comment_10008d00(const void* self) {
    return static_cast<const ProfileRecord*>(self)->comment;
}

std::int32_t __fastcall dxg_profile_default_option_1000d830(const void* self) {
    return static_cast<const ProfileRecord*>(self)->default_option;
}

Byte __fastcall dxg_profile_found_in_file_1000d840(const void* self) {
    return static_cast<const ProfileRecord*>(self)->found_in_file;
}

Byte __fastcall dxg_profile_found_on_command_line_1000d850(const void* self) {
    return static_cast<const ProfileRecord*>(self)->found_on_command_line;
}

const char* __fastcall dxg_program_profile_get_file_name_1000d7b0(const void* self) {
    return static_cast<const char*>(self) + 4;
}

void __fastcall dxg_program_profile_set_file_name_1000d7c0(void* self, void*, const char* name) {
    copy_bounded_10086000(static_cast<char*>(self) + 4, name, 0x100);
}

const char* __fastcall dxg_profile_key_name_10014b90(const void* self) {
    return static_cast<const ProfileRecord*>(self)->key;
}

void* __fastcall dxg_profile_next_value_1000d860(const void* self) {
    return static_cast<const ProfileRecord*>(self)->next;
}

void __fastcall dxg_profile_set_found_in_file_1000d800(void* self, void*, Byte found) {
    static_cast<ProfileRecord*>(self)->found_in_file = found;
}

void __fastcall dxg_profile_set_found_on_command_line_1000d810(void* self, void*, Byte found) {
    static_cast<ProfileRecord*>(self)->found_on_command_line = found;
}

std::int32_t __fastcall dxg_profile_value_option_1000d820(const void* self) {
    return static_cast<const ProfileRecord*>(self)->value_option;
}

} // extern "C"

// 1000D8F0 writes output[count - 1] even when count is zero.
void __cdecl dxg_parse_string_1000d8f0(char* input, char* output, Word count) {
    if (input == nullptr || output == nullptr)
        return;
    const volatile char* start = input;
    while (*start != '\0' && is_space_100861b5(static_cast<std::int8_t>(*start)) != 0)
        ++start;
    copy_bounded_10086000(output, start, count);

    const auto address = reinterpret_cast<std::uintptr_t>(output);
    *reinterpret_cast<volatile char*>(address + count - 1u) = '\0';
    auto* const bytes = reinterpret_cast<volatile std::int8_t*>(output);
    Word remaining = 0xffffffffu;
    auto* end = bytes;
    do {
        --remaining;
    } while (*end++ != 0 && remaining != 0);
    for (Word index = ~remaining - 2u; (index & 0x80000000u) == 0; --index) {
        if (is_space_100861b5(bytes[index]) == 0)
            break;
        bytes[index] = 0;
    }
}

extern "C" {

// 1000DF00 calls the base directly before reading the destination byte.
void __fastcall dxg_bool_profile_initialize_1000df00(void* self, void*, std::int32_t file_id,
    const char* section, const char* key, const char* comment, volatile Byte* destination,
    std::int32_t value_option, std::int32_t default_option) {
    dxg_rts_profile_initialize(self, nullptr, file_id, section, key, comment, value_option, default_option);
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    profile->default_value = *destination;
    profile->destination = destination;
    profile->parsed_value = profile->default_value;
}

void __fastcall dxg_bool_profile_reset_default_1000df50(void* self) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    profile->default_value = *profile->destination;
}

void __fastcall dxg_bool_profile_restore_default_1000df70(void* self) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    auto* const destination = profile->destination;
    *destination = profile->default_value;
}

// 1000D8A0 uses a raw default byte when scanning fails.
void __fastcall dxg_bool_profile_set_value_1000d8a0(void* self, void*, char* input, Byte remember) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    int parsed;
    const int conversions = dxg_crt_sscanf_100860fe(input, bool_format_100a3808, &parsed);
    auto* const destination = profile->destination;
    *destination = conversions == 1 ? static_cast<Byte>(parsed != 0) : profile->default_value;
    if (remember != 0)
        profile->parsed_value = *destination;
}

Word __fastcall dxg_bool_profile_equals_default_1000df90(const void* self) {
    const auto* const profile = static_cast<const BoolProfileRecord*>(self);
    const Byte value = *profile->destination;
    return value == profile->default_value;
}

const char* __fastcall dxg_bool_profile_value_string_1000dfc0(const void* self, void*, char* output, Word size) {
    if (size < 20)
        return nullptr;
    const Byte value = *static_cast<const BoolProfileRecord*>(self)->destination;
    dxg_crt_sprintf_1008620b(output, bool_format_address_1000e000(value), static_cast<int>(value));
    return output;
}

const char* __fastcall dxg_bool_profile_default_string_1000e010(const void* self, void*, char* output, Word size) {
    if (size < 20)
        return nullptr;
    const Byte value = static_cast<const BoolProfileRecord*>(self)->default_value;
    dxg_crt_sprintf_1008620b(output, bool_format_address_1000e000(value), static_cast<int>(value));
    return output;
}

const char* __fastcall dxg_bool_profile_parsed_string_1000e050(const void* self, void*, char* output, Word size) {
    if (size < 20)
        return nullptr;
    const Byte value = static_cast<const BoolProfileRecord*>(self)->parsed_value;
    dxg_crt_sprintf_1008620b(output, bool_format_address_1000e000(value), static_cast<int>(value));
    return output;
}

} // extern "C"
} // namespace nr::graphics
