#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {
using ExitCallback = void (__cdecl*)();

#ifdef _WIN32
// These are the render server's RTS imports, not calls into another renderer.
extern "C" {
__declspec(dllimport) void* __fastcall rendserv_rts_profile_construct(
    void*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
__declspec(dllimport) void __fastcall rendserv_rts_profile_initialize(
    void*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
__declspec(dllimport) void __fastcall rendserv_rts_profile_uninitialize(void*);
__declspec(dllimport) void __fastcall rendserv_rts_profile_destroy(void*);
}

#pragma comment(linker, "/alternatename:__imp_@rendserv_rts_profile_construct@32=__imp_??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
#pragma comment(linker, "/alternatename:__imp_@rendserv_rts_profile_initialize@32=__imp_?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(linker, "/alternatename:__imp_@rendserv_rts_profile_uninitialize@4=__imp_?Uninitialize@ProfileValue@@UAEXXZ")
#pragma comment(linker, "/alternatename:__imp_@rendserv_rts_profile_destroy@4=__imp_??1ProfileValue@@UAE@XZ")
#else
extern "C" {
void* __fastcall rendserv_rts_profile_construct(
    void* self, void* unused, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t value_option, std::int32_t default_option);
void __fastcall rendserv_rts_profile_initialize(
    void* self, void* unused, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t value_option, std::int32_t default_option);
void __fastcall rendserv_rts_profile_uninitialize(void* self);
void __fastcall rendserv_rts_profile_destroy(void* self);
}
#endif

extern "C" {
// The archive and profile tables share one render-server pure-call entry.
void __cdecl rendserv_pure_call_10029160();
ExitCallback __cdecl rendserv_append_exit_10029169(ExitCallback);

extern const void* const rendserv_profile_base_table_10034478[11];
extern const void* const rendserv_profile_int_table_100351ec[13];
std::int32_t rendserv_sun_samples_per_side_1003e910 = 8;
}

namespace {
#pragma pack(push, 1)
struct ProfileRecord {
    const void* const* volatile table;
    std::int32_t file_id;
    const char* volatile section;
    const char* volatile key;
    const char* volatile comment;
    std::int32_t value_option;
    std::int32_t default_option;
    volatile std::uint8_t found_in_file;
    volatile std::uint8_t found_on_command_line;
    ProfileRecord* volatile next;
};

template<class Value>
struct SingleValue {
    ProfileRecord base;
    volatile Value* volatile destination;
    volatile Value default_value;
    volatile Value parsed_value;
};

struct ProgramProfileRecord {
    const void* table;
    char filename[0x100];
};
#pragma pack(pop)

using Integer = SingleValue<std::int32_t>;
using Boolean = SingleValue<std::uint8_t>;
NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ProfileRecord) == 0x22 && offsetof(ProfileRecord, file_id) == 4 &&
              offsetof(ProfileRecord, section) == 8 && offsetof(ProfileRecord, key) == 0xc &&
              offsetof(ProfileRecord, comment) == 0x10 && offsetof(ProfileRecord, value_option) == 0x14 &&
              offsetof(ProfileRecord, default_option) == 0x18 &&
              offsetof(ProfileRecord, found_in_file) == 0x1c &&
              offsetof(ProfileRecord, found_on_command_line) == 0x1d && offsetof(ProfileRecord, next) == 0x1e), "");
NR_ASSERT_LAYOUT_32((sizeof(Integer) == 0x2e && offsetof(Integer, destination) == 0x22 &&
              offsetof(Integer, default_value) == 0x26 && offsetof(Integer, parsed_value) == 0x2a), "");
NR_ASSERT_LAYOUT_32((sizeof(Boolean) == 0x28 && offsetof(Boolean, destination) == 0x22 &&
              offsetof(Boolean, default_value) == 0x26 && offsetof(Boolean, parsed_value) == 0x27), "");
NR_ASSERT_LAYOUT_32((offsetof(ProgramProfileRecord, filename) == 4), "");

Integer sun_sample_profile_10042c04;

void __cdecl destroy_sun_sample_profile_10019a60() {
    rendserv_rts_profile_destroy(&sun_sample_profile_10042c04);
}

// 10029540: copy at most count bytes and fill the rest with zero. On the
// aligned part of the source, stock reads each word before it writes that word.
void copy_profile_text(char* destination, const char* source, std::uint32_t count) {
    while (count != 0 && (reinterpret_cast<std::uintptr_t>(source) & 3u) != 0) {
        --count;
        if ((*destination++ = *source++) == '\0') {
            std::memset(destination, 0, count);
            return;
        }
    }
    while (count >= 4) {
        char word[4];
        for (unsigned i = 0; i != 4; ++i) {
            word[i] = source[i];
            if (word[i] == '\0') {
                std::memcpy(destination, word, i);
                std::memset(destination + i, 0, count - i);
                return;
            }
        }
        std::memcpy(destination, word, sizeof(word));
        destination += 4;
        source += 4;
        count -= 4;
    }
    while (count != 0) {
        --count;
        if ((*destination++ = *source++) == '\0') {
            std::memset(destination, 0, count);
            return;
        }
    }
}

// The only format used here is the literal "%d" at 10038308. The stock
// formatter writes a signed decimal string and its terminator without padding.
const char* decimal_string(char* buffer, std::int32_t value) {
    *std::to_chars(buffer, buffer + 11, value).ptr = '\0';
    return buffer;
}

// The 1002963e -> 1002b071 path for the literal "%d". The render server's
// unsigned-byte ctype range marks only ASCII space and 9..13 as white space
// and only '0'..'9' as digits. The old scanner accumulates modulo 2^32.
bool scan_decimal(const char* text, std::int32_t& value) {
    unsigned char byte = *text;
    while (byte == ' ' || (byte >= '\t' && byte <= '\r'))
        byte = *++text;
    const bool negative = byte == '-';
    if (negative || byte == '+')
        byte = *++text;
    if (byte < '0' || byte > '9')
        return false;
    std::uint32_t magnitude = 0;
    do {
        magnitude = magnitude * 10u + (byte - '0');
        byte = *++text;
    } while (byte >= '0' && byte <= '9');
    value = static_cast<std::int32_t>(negative ? 0u - magnitude : magnitude);
    return true;
}

template<class Value>
void bind_value(SingleValue<Value>* profile, volatile Value* destination) {
    profile->destination = destination;
    const auto initial = *destination;
    profile->default_value = initial;
    profile->parsed_value = initial;
}

void __fastcall initialize_base_10027e50(
    void* self, void*, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t value_option, std::int32_t default_option) {
    rendserv_rts_profile_initialize(self, nullptr, file_id, section, key, comment,
                                    value_option, default_option);
}

void __fastcall uninitialize_base_10027e4a(void* self) {
    rendserv_rts_profile_uninitialize(self);
}

void* __fastcall delete_base_10006b80(void* self, void*, std::uint8_t flags) {
    rendserv_rts_profile_destroy(self);
    if ((flags & 1u) != 0 && self != nullptr)
        ::_memFree(self);
    return self;
}

__declspec(noinline) void __cdecl delete_nonnull_10001000(void* self) {
    if (self != nullptr)
        ::_memFree(self);
}

void* __fastcall delete_integer_10019f50(void* self, void*, std::uint8_t flags) {
    rendserv_rts_profile_destroy(self);
    if ((flags & 1u) != 0)
        delete_nonnull_10001000(self);
    return self;
}
} // namespace

// An unused EDX slot leaves the remaining arguments in the stock thiscall
// stack layout. Volatile fields preserve the order of the native byte writes.
extern "C" void* __fastcall rendserv_construct_int_profile_10019db0(
    void* self, void*, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t* destination, std::int32_t value_option,
    std::int32_t default_option) {
    rendserv_rts_profile_construct(self, nullptr, file_id, section, key, comment,
                                   value_option, default_option);
    auto* const profile = static_cast<Integer*>(self);
    profile->base.table = rendserv_profile_int_table_100351ec;
    bind_value(profile, destination);
    return self;
}

extern "C" void __cdecl rendserv_sun_sample_profile_init_100199f0() {
    auto& profile = sun_sample_profile_10042c04;
    rendserv_rts_profile_construct(&profile, nullptr, 0, "SunFX", "num_samples_per_side",
                                   "# of sample points per side for glare/flare effect", 2, 2);
    bind_value(&profile, &rendserv_sun_samples_per_side_1003e910);
    profile.base.table = rendserv_profile_int_table_100351ec;
    rendserv_append_exit_10029169(destroy_sun_sample_profile_10019a60);
}

extern "C" void* __fastcall rendserv_construct_profile_10006af0(void* self) {
    auto* const profile = static_cast<ProfileRecord*>(self);
    profile->section = nullptr;
    profile->key = nullptr;
    profile->comment = nullptr;
    profile->found_in_file = 0;
    profile->found_on_command_line = 0;
    profile->next = nullptr;
    profile->table = rendserv_profile_base_table_10034478;
    return self;
}

extern "C" const char* __fastcall rendserv_profile_comment_10006b30(const void* self) {
    return static_cast<const ProfileRecord*>(self)->comment;
}

extern "C" std::int32_t __fastcall rendserv_profile_default_option_10006b50(const void* self) {
    return static_cast<const ProfileRecord*>(self)->default_option;
}

extern "C" const char* __fastcall rendserv_int_profile_default_string_10019ef0(
    void* self, void*, char* buffer, std::uint32_t capacity) {
    if (capacity < 20)
        return nullptr;
    return decimal_string(buffer, static_cast<Integer*>(self)->default_value);
}

extern "C" const char* __fastcall rendserv_bool_profile_default_string_10006e20(
    void* self, void*, char* buffer, std::uint32_t capacity) {
    if (capacity < 20)
        return nullptr;
    return decimal_string(buffer, static_cast<Boolean*>(self)->default_value);
}

extern "C" std::uint8_t __fastcall rendserv_profile_found_in_file_10004d70(const void* self) {
    return static_cast<const ProfileRecord*>(self)->found_in_file;
}

extern "C" std::uint8_t __fastcall rendserv_profile_found_on_command_line_10006b60(const void* self) {
    return static_cast<const ProfileRecord*>(self)->found_on_command_line;
}

extern "C" const char* __fastcall rendserv_profile_get_file_name_10006ac0(void* self) {
    return static_cast<ProgramProfileRecord*>(self)->filename;
}

extern "C" void __fastcall rendserv_int_profile_initialize_10019e00(
    void* self, void*, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::int32_t* destination, std::int32_t value_option,
    std::int32_t default_option) {
    rendserv_rts_profile_initialize(self, nullptr, file_id, section, key, comment,
                                    value_option, default_option);
    bind_value(static_cast<Integer*>(self), destination);
}

extern "C" void __fastcall rendserv_bool_profile_initialize_10006d70(
    void* self, void*, std::int32_t file_id, const char* section, const char* key,
    const char* comment, std::uint8_t* destination, std::int32_t value_option,
    std::int32_t default_option) {
    rendserv_rts_profile_initialize(self, nullptr, file_id, section, key, comment,
                                    value_option, default_option);
    bind_value(static_cast<Boolean*>(self), destination);
}

extern "C" const char* __fastcall rendserv_profile_key_name_10005c20(const void* self) {
    const char* key;
    std::memcpy(&key, static_cast<const std::byte*>(self) + offsetof(ProfileRecord, key), sizeof(key));
    return key;
}

extern "C" void* __fastcall rendserv_profile_next_value_10006b70(const void* self) {
    return static_cast<const ProfileRecord*>(self)->next;
}

// 10029672. The DLL never changes its single-byte table or maximum character width.
extern "C" std::int32_t __cdecl rendserv_isspace_10029672(std::int32_t character) {
    if ((character >= '\t' && character <= '\r') || character == ' ') return 8;
    // The profile parser passes signed bytes; negative indices read before the table.
    switch (character) {
    case -124: case -105: case -81: case -76: case -75: case -71: case -67:
    case -66: case -63: case -61: case -55: case -46: case -33: case -31:
    case -29: case -28: case -23: case -22: case -21: case -20: case -18:
    case -16: case -12: case -11: case -9: case -5: case -3:
        return 8;
    default:
        return 0;
    }
}

void __cdecl rendserv_parse_string_10006c00(
    char* source, char* destination, std::uint32_t capacity) {
    if (source == nullptr || destination == nullptr)
        return;
    while (*source != '\0' && rendserv_isspace_10029672(static_cast<signed char>(*source)) != 0)
        ++source;
    copy_profile_text(destination, source, capacity);
    // Stock assumes positive capacity and does not guard this write.
    destination[static_cast<std::ptrdiff_t>(capacity - 1)] = '\0';
    auto index = static_cast<std::int32_t>(std::strlen(destination) - 1);
    while (index >= 0 && rendserv_isspace_10029672(static_cast<signed char>(destination[index])) != 0) {
        destination[index] = '\0';
        --index;
    }
}

extern "C" const char* __fastcall rendserv_int_profile_parsed_string_10019f20(
    void* self, void*, char* buffer, std::uint32_t capacity) {
    if (capacity < 20)
        return nullptr;
    return decimal_string(buffer, static_cast<Integer*>(self)->parsed_value);
}

extern "C" const char* __fastcall rendserv_bool_profile_parsed_string_10006e50(
    void* self, void*, char* buffer, std::uint32_t capacity) {
    if (capacity < 20)
        return nullptr;
    return decimal_string(buffer, static_cast<Boolean*>(self)->parsed_value);
}

extern "C" void __fastcall rendserv_int_profile_reset_default_10019e40(void* self) {
    auto* const profile = static_cast<Integer*>(self);
    profile->default_value = *profile->destination;
}

extern "C" void __fastcall rendserv_bool_profile_reset_default_10006db0(void* self) {
    auto* const profile = static_cast<Boolean*>(self);
    profile->default_value = *profile->destination;
}

extern "C" void __fastcall rendserv_int_profile_restore_default_10019e90(void* self) {
    auto* const profile = static_cast<Integer*>(self);
    auto* const destination = profile->destination;
    *destination = profile->default_value;
}

extern "C" void __fastcall rendserv_bool_profile_restore_default_10006dc0(void* self) {
    auto* const profile = static_cast<Boolean*>(self);
    auto* const destination = profile->destination;
    *destination = profile->default_value;
}

extern "C" void __fastcall rendserv_profile_set_file_name_10006ad0(void* self, void*, const char* name) {
    copy_profile_text(static_cast<ProgramProfileRecord*>(self)->filename, name, 0x100);
}

extern "C" std::uint8_t __fastcall rendserv_profile_set_found_in_file_10006b10(
    void* self, void*, volatile std::uint8_t value) {
    const auto byte = value;
    static_cast<ProfileRecord*>(self)->found_in_file = byte;
    return byte;
}

extern "C" std::uint8_t __fastcall rendserv_profile_set_found_on_command_line_10006b20(
    void* self, void*, volatile std::uint8_t value) {
    const auto byte = value;
    static_cast<ProfileRecord*>(self)->found_on_command_line = byte;
    return byte;
}

extern "C" void __fastcall rendserv_int_profile_set_value_10019e50(
    void* self, void*, char* text, std::uint8_t record_parsed) {
    auto* const profile = static_cast<Integer*>(self);
    auto* const scan_destination = profile->destination;
    std::int32_t parsed;
    if (scan_decimal(text, parsed)) {
        *scan_destination = parsed;
    } else {
        auto* const destination = profile->destination;
        *destination = profile->default_value;
    }
    if (record_parsed != 0)
        profile->parsed_value = *profile->destination;
}

extern "C" void __fastcall rendserv_bool_profile_set_value_10006bb0(
    void* self, void*, char* text, std::uint8_t record_parsed) {
    auto* const profile = static_cast<Boolean*>(self);
    std::int32_t parsed;
    const bool converted = scan_decimal(text, parsed);
    auto* const destination = profile->destination;
    // Stock passes the address of the input pointer as the int scan result.
    // Only the resulting 32-bit word is tested, never the input pointer itself.
    *destination = converted ? static_cast<std::uint8_t>(parsed != 0) : profile->default_value;
    if (record_parsed != 0)
        profile->parsed_value = *destination;
}

extern "C" std::uint32_t __fastcall rendserv_int_profile_equals_default_10019ea0(void* self) {
    const auto* const profile = static_cast<const Integer*>(self);
    const auto* const destination = profile->destination;
    const auto default_value = profile->default_value;
    return *destination == default_value;
}

extern "C" std::uint32_t __fastcall rendserv_bool_profile_equals_default_10006dd0(void* self) {
    const auto* const profile = static_cast<const Boolean*>(self);
    const auto* const destination = profile->destination;
    const auto default_value = profile->default_value;
    return *destination == default_value;
}

extern "C" std::int32_t __fastcall rendserv_profile_value_option_10006b40(const void* self) {
    return static_cast<const ProfileRecord*>(self)->value_option;
}

extern "C" const char* __fastcall rendserv_int_profile_value_string_10019ec0(
    void* self, void*, char* buffer, std::uint32_t capacity) {
    if (capacity < 20)
        return nullptr;
    return decimal_string(buffer, *static_cast<Integer*>(self)->destination);
}

extern "C" const char* __fastcall rendserv_bool_profile_value_string_10006df0(
    void* self, void*, char* buffer, std::uint32_t capacity) {
    if (capacity < 20)
        return nullptr;
    return decimal_string(buffer, *static_cast<Boolean*>(self)->destination);
}

extern "C" const void* const rendserv_profile_base_table_10034478[11] = {
    reinterpret_cast<const void*>(&delete_base_10006b80),
    reinterpret_cast<const void*>(&initialize_base_10027e50),
    reinterpret_cast<const void*>(&uninitialize_base_10027e4a),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_pure_call_10029160),
    reinterpret_cast<const void*>(&rendserv_profile_set_found_in_file_10006b10),
    reinterpret_cast<const void*>(&rendserv_profile_set_found_on_command_line_10006b20),
};

extern "C" const void* const rendserv_profile_int_table_100351ec[13] = {
    reinterpret_cast<const void*>(&delete_integer_10019f50),
    reinterpret_cast<const void*>(&initialize_base_10027e50),
    reinterpret_cast<const void*>(&uninitialize_base_10027e4a),
    reinterpret_cast<const void*>(&rendserv_int_profile_set_value_10019e50),
    reinterpret_cast<const void*>(&rendserv_int_profile_restore_default_10019e90),
    reinterpret_cast<const void*>(&rendserv_int_profile_equals_default_10019ea0),
    reinterpret_cast<const void*>(&rendserv_int_profile_value_string_10019ec0),
    reinterpret_cast<const void*>(&rendserv_int_profile_default_string_10019ef0),
    reinterpret_cast<const void*>(&rendserv_int_profile_parsed_string_10019f20),
    reinterpret_cast<const void*>(&rendserv_profile_set_found_in_file_10006b10),
    reinterpret_cast<const void*>(&rendserv_profile_set_found_on_command_line_10006b20),
    reinterpret_cast<const void*>(&rendserv_int_profile_initialize_10019e00),
    reinterpret_cast<const void*>(&rendserv_int_profile_reset_default_10019e40),
};

} // namespace nr::graphics
