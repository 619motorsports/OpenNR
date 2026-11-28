#include "server_season_startup.h"

#include "crt_error_text.h"
#include "crt_strings.h"
#include "season_profile_fields.h"
#include "task_thread.h"
#include "x87_trig.h"
#include "../runtime/rts_startup.h"
#include "../graphics/startup_graphics_options.h"
#include <intrin.h>

#pragma STDC FENV_ACCESS ON

// Server jumps to these RTS exports through its own IAT. Dummy EDX preserves thiscall's stack.
using ServerProfileBase = nr2003::core::SeriesProfileValue;
extern "C" {
void __fastcall server_construct_profile_005cf812(ServerProfileBase*, void*, std::int32_t,
    const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall server_season_initialize_005cf7d6(ServerProfileBase*, void*, std::int32_t,
    const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall server_season_uninitialize_005cf7d0(ServerProfileBase*, void*);
void __fastcall server_season_destroy_005cf7e2(ServerProfileBase*, void*);
}
#pragma comment(linker, "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
#pragma comment(linker, "/alternatename:@server_season_initialize_005cf7d6@32=?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(linker, "/alternatename:@server_season_uninitialize_005cf7d0@8=?Uninitialize@ProfileValue@@UAEXXZ")
#pragma comment(linker, "/alternatename:@server_season_destroy_005cf7e2@8=??1ProfileValue@@UAE@XZ")

namespace nr2003::server {

using core::SeriesIntegerProfile;

std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
int __cdecl crt_classify_006cb68b(int, int);
extern const std::uint16_t* volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
extern volatile std::uint32_t crt_decimal_point_0075c4d0;
using CrtFloatFunction = void (__cdecl*)();
extern CrtFloatFunction volatile crt_float_entries_0075c4d8[6];
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t employ_roof_flaps_0071e904 = 1;

namespace {

using Base = ServerProfileBase;
using BoolProfile = graphics::ProfileSingleValueBool;
// Server 006C4610, 006C4AF0 and 006CB610 are byte-identical to these stateless implementations.
using core::compare_n_006c4fe0;
using core::copy_n_006c4b00;
using core::crt_strlen_006cbb00;

constexpr std::int32_t season_file_id = 0x3c;
constexpr std::int32_t value_save_option = 2;
constexpr std::int32_t default_save_option = 0;
// The three registrations have distinct section addresses in Server.
constexpr char name_section_0074ef3c[] = "Season";
constexpr char year_section_0074ef60[] = "Season";
constexpr std::size_t short_string_size = 24;
constexpr char count_section_0074ef94[] = "Season";

// 006C47E1 (whitespace), also used by the string scanner's whitespace skipper.
int classify_profile_character(int character, int mask) {
    if (crt_character_width_0075c4cc > 1) return crt_classify_006cb68b(character, mask);
    const auto address = reinterpret_cast<std::uintptr_t>(crt_ctype_0075c2c0) +
        static_cast<std::uint32_t>(character) * 2u;
    return *reinterpret_cast<const volatile std::uint8_t*>(address) & mask;
}

// Server 006C45D9 uses 006CAB5B to scan "%d" into a wrapping word.
struct ProfileIntegerInput {
    const char* text;
    std::uint32_t remaining;
    int character = -1;

    void read() {
        if (remaining == 0) {
            character = -1;
        } else {
            --remaining;
            character = static_cast<unsigned char>(*text++);
        }
    }

    void skip_space() {
        while (classify_profile_character(character, 8)) read();
    }

    bool scan(std::uint32_t& output) {
        skip_space();
        const bool negative = character == '-';
        if (negative || character == '+') read();
        if (!classify_profile_character(character, 4)) return false;
        std::uint32_t number = 0;
        do {
            number = number * 10u + static_cast<std::uint32_t>(character - '0');
            read();
        } while (classify_profile_character(character, 4));
        output = negative ? 0u - number : number;
        return true;
    }
};

bool scan_profile_integer(const char* text, std::uint32_t& output) {
    ProfileIntegerInput input{text, crt_strlen_006cbb00(text)};
    input.read();
    return input.scan(output);
}

template<class Profile>
Profile* __fastcall delete_profile(Profile* profile, void*, std::uint8_t flags) {
    server_season_destroy_005cf7e2(&profile->value, nullptr);
    if ((flags & 1) != 0 && profile) ::_memFree(profile); // 005CF7DC
    return profile;
}

void __fastcall found_in_file_00401170(Base* profile, void*, std::uint8_t value) {
    profile->unknown_04[0x18] = value;
}

void __fastcall found_on_command_line_00401180(Base* profile, void*, std::uint8_t value) {
    profile->unknown_04[0x19] = value;
}

// Server string profile methods use the same algorithm with widths 256, 32 and 48.
template<std::size_t Length>
void __fastcall initialize_string(SeasonStringProfile<Length>* profile, void*, std::int32_t file,
    const char* section, const char* key, const char* description, char* destination,
    std::int32_t save_value, std::int32_t save_default) {
    server_season_initialize_005cf7d6(&profile->value, nullptr, file, section, key, description,
                                      save_value, save_default);
    profile->destination = destination;
    copy_n_006c4b00(profile->default_value, destination, Length);
    copy_n_006c4b00(profile->current_value, profile->default_value, Length);
}

template<std::size_t Length>
__declspec(noinline) void __fastcall initialize_late_string(
        SeasonStringProfile<Length>* profile, void*, std::int32_t file,
        const char* section, const char* key, const char* description, char*,
        std::int32_t save_value, std::int32_t save_default) {
    server_season_initialize_005cf7d6(&profile->value, nullptr, file, section, key, description,
                                      save_value, save_default);
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const destination = reinterpret_cast<char*>(home[4]);
    profile->destination = destination;
    copy_n_006c4b00(profile->default_value, destination, Length);
    copy_n_006c4b00(profile->current_value, profile->default_value, Length);
}

bool profile_is_space(int character) { return classify_profile_character(character, 8) != 0; }

template<std::size_t Length>
void __fastcall set_string(SeasonStringProfile<Length>* profile, void*, char* input, std::uint8_t parsed) {
    auto* destination = profile->destination;
    core::copy_profile_string(destination, input, Length, profile_is_space, copy_n_006c4b00);
    if (parsed) {
        // 00581A30 reloads the destination for the parsed copy; the other two keep it in EBX.
        if constexpr (Length == 48) destination = static_cast<volatile SeasonStringProfile<Length>*>(profile)->destination;
        copy_n_006c4b00(profile->current_value, destination, Length);
    }
}

template<std::size_t Length>
__declspec(noinline) void __fastcall set_late_string(
        SeasonStringProfile<Length>* profile, void*, char* input, std::uint8_t) {
    auto* const destination = profile->destination;
    core::copy_profile_string(destination, input, Length, profile_is_space, copy_n_006c4b00);
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    if (*reinterpret_cast<const volatile std::uint8_t*>(home + 1))
        copy_n_006c4b00(profile->current_value, destination, Length);
}

template<std::size_t Length>
void __fastcall restore_string_default(SeasonStringProfile<Length>* profile, void*) {
    copy_n_006c4b00(profile->destination, profile->default_value, Length);
}

template<std::size_t Length>
bool __fastcall string_equals_default(SeasonStringProfile<Length>* profile, void*) {
    return compare_n_006c4fe0(profile->destination, profile->default_value, Length) == 0;
}

template<std::size_t Length>
const char* __fastcall string_value(SeasonStringProfile<Length>* profile, void*, char*, std::uint32_t) {
    return profile->destination;
}

template<std::size_t Length>
const char* __fastcall string_default(SeasonStringProfile<Length>* profile, void*, char*, std::uint32_t) {
    return profile->default_value;
}

template<std::size_t Length>
const char* __fastcall string_current(SeasonStringProfile<Length>* profile, void*, char*, std::uint32_t) {
    return profile->current_value;
}

template<std::size_t Length>
void __fastcall reset_string_default(SeasonStringProfile<Length>* profile, void*) {
    copy_n_006c4b00(profile->default_value, profile->destination, Length);
}

void __fastcall initialize_integer_004026c0(SeriesIntegerProfile* profile, void*, std::int32_t file,
    const char* section, const char* key, const char* description, std::uint32_t* destination,
    std::int32_t save_value, std::int32_t save_default) {
    server_season_initialize_005cf7d6(&profile->value, nullptr, file, section, key, description,
                                      save_value, save_default);
    profile->destination = destination;
    const auto value = *destination;
    profile->default_value = value;
    profile->current_value = value;
}

void __fastcall reset_integer_default_00402700(SeriesIntegerProfile* profile, void*) {
    profile->default_value = *profile->destination;
}

void __fastcall set_integer_00402710(SeriesIntegerProfile* profile, void*, char* input, std::uint8_t parsed) {
    auto* const destination = profile->destination;
    if (!scan_profile_integer(input, *destination)) *destination = profile->default_value;
    if (parsed) profile->current_value = *destination;
}

void __fastcall restore_integer_default_00402750(SeriesIntegerProfile* profile, void*) {
    *profile->destination = profile->default_value;
}

bool __fastcall integer_equals_default_00402760(SeriesIntegerProfile* profile, void*) {
    return *profile->destination == profile->default_value;
}

const char* format_profile_integer(char* buffer, std::uint32_t value) {
    format_006c4a91(buffer, "%d", static_cast<std::int32_t>(value));
    return buffer;
}

const char* __fastcall integer_value(SeriesIntegerProfile* profile, void*, char* buffer, std::uint32_t size) {
    return size <= 0x13 ? nullptr : format_profile_integer(buffer, *profile->destination);
}

const char* __fastcall integer_default(SeriesIntegerProfile* profile, void*, char* buffer, std::uint32_t size) {
    return size <= 0x13 ? nullptr : format_profile_integer(buffer, profile->default_value);
}

const char* __fastcall integer_current(SeriesIntegerProfile* profile, void*, char* buffer, std::uint32_t size) {
    return size <= 0x13 ? nullptr : format_profile_integer(buffer, profile->current_value);
}

// Server 00401250 parses into the caller's first argument word.
__declspec(noinline) void __fastcall set_bool_00401250(BoolProfile* profile, void*, char*, std::uint8_t) {
    auto* const home = reinterpret_cast<std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto* input = reinterpret_cast<const char*>(*static_cast<volatile std::uint32_t*>(home));
    const bool parsed = scan_profile_integer(input, home[0]);
    auto* const fields = static_cast<volatile BoolProfile*>(profile);
    auto* const destination = static_cast<volatile std::uint8_t*>(fields->destination);
    *destination = parsed ? *static_cast<volatile std::uint32_t*>(home) != 0 : fields->default_value;
    if (*reinterpret_cast<volatile std::uint8_t*>(home + 1)) fields->parsed_value = *destination;
}

// Server 00401FF0 reloads the destination only after the RTS initializer.
__declspec(noinline) void __fastcall initialize_bool_00401ff0(BoolProfile* profile, void*, std::int32_t,
        const char*, const char*, const char*, std::uint8_t*, std::int32_t, std::int32_t) {
    auto* const home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto default_save = home[6];
    const auto* description = reinterpret_cast<const char*>(home[3]);
    const auto value_save = home[5];
    const auto* key = reinterpret_cast<const char*>(home[2]);
    const auto* section = reinterpret_cast<const char*>(home[1]);
    const auto file = home[0];
    server_season_initialize_005cf7d6(&profile->value, nullptr, file, section, key, description, value_save, default_save);
    auto* const destination = reinterpret_cast<std::uint8_t*>(home[4]);
    auto* const fields = static_cast<volatile BoolProfile*>(profile);
    fields->destination = destination;
    const auto value = *static_cast<volatile std::uint8_t*>(destination);
    fields->default_value = value;
    fields->parsed_value = value;
}

void __fastcall reset_bool_00402030(BoolProfile* profile, void*) { profile->default_value = *profile->destination; }
void __fastcall restore_bool_00402040(BoolProfile* profile, void*) { *profile->destination = profile->default_value; }
bool __fastcall equals_bool_00402050(BoolProfile* profile, void*) { return *profile->destination == profile->default_value; }
const char* __fastcall bool_value_00402070(BoolProfile* profile, void*, char* buffer, std::uint32_t size) {
    return size < 20 ? nullptr : format_profile_integer(buffer, *profile->destination);
}
const char* __fastcall bool_default_004020a0(BoolProfile* profile, void*, char* buffer, std::uint32_t size) {
    return size < 20 ? nullptr : format_profile_integer(buffer, profile->default_value);
}
const char* __fastcall bool_parsed_004020d0(BoolProfile* profile, void*, char* buffer, std::uint32_t size) {
    return size < 20 ? nullptr : format_profile_integer(buffer, profile->parsed_value);
}

// Every slot receives ECX=this. The FASTCALL signatures retain the native callee-pop ABI.
template<class Profile, class Destination>
struct ProfileTable {
    Profile* (__fastcall* destroy)(Profile*, void*, std::uint8_t);
    decltype(&server_season_initialize_005cf7d6) initialize_base;
    decltype(&server_season_uninitialize_005cf7d0) uninitialize;
    void (__fastcall* set)(Profile*, void*, char*, std::uint8_t);
    void (__fastcall* restore_default)(Profile*, void*);
    bool (__fastcall* equals_default)(Profile*, void*);
    using StringGetter = const char* (__fastcall*)(Profile*, void*, char*, std::uint32_t);
    StringGetter value;
    StringGetter default_value;
    StringGetter current_value;
    decltype(&found_in_file_00401170) found_in_file;
    decltype(&found_on_command_line_00401180) found_on_command_line;
    void (__fastcall* initialize)(Profile*, void*, std::int32_t, const char*, const char*, const char*,
                                  Destination*, std::int32_t, std::int32_t);
    void (__fastcall* reset_default)(Profile*, void*);
};

template<std::size_t Length>
constexpr ProfileTable<SeasonStringProfile<Length>, char> string_table() {
    constexpr bool late = Length == 128 || Length == short_string_size || Length == core::race_profile_string_size;
    constexpr bool late_destination = late || Length == 64;
    return {delete_profile<SeasonStringProfile<Length>>, server_season_initialize_005cf7d6,
            server_season_uninitialize_005cf7d0, late ? set_late_string<Length> : set_string<Length>,
            restore_string_default<Length>,
            string_equals_default<Length>, string_value<Length>, string_default<Length>,
            string_current<Length>, found_in_file_00401170, found_on_command_line_00401180,
            late_destination ? initialize_late_string<Length> : initialize_string<Length>, reset_string_default<Length>};
}

constexpr auto name_table_006eb8a4 = string_table<256>();
constexpr auto track_table_006ee59c = string_table<32>();
constexpr auto event_name_table_006f5804 = string_table<48>();
constexpr auto short_string_table_006ed430 = string_table<short_string_size>();
constexpr auto race_name_table_006f1418 = string_table<core::race_profile_string_size>();
// Server 006EEA4C, ProfileCString<64>. SetValue keeps its pre-call destination in EBX.
constexpr auto track_ini_table_006eea4c = string_table<64>();
constexpr auto inner_loop_table_006ec758 = string_table<128>();
constexpr ProfileTable<SeriesIntegerProfile, std::uint32_t> integer_table_006eb710{
    delete_profile<SeriesIntegerProfile>, server_season_initialize_005cf7d6,
    server_season_uninitialize_005cf7d0, set_integer_00402710, restore_integer_default_00402750,
    integer_equals_default_00402760, integer_value, integer_default, integer_current,
    found_in_file_00401170, found_on_command_line_00401180, initialize_integer_004026c0,
    reset_integer_default_00402700
};
constexpr ProfileTable<BoolProfile, std::uint8_t> bool_table_006ec680{
    delete_profile<BoolProfile>, server_season_initialize_005cf7d6, server_season_uninitialize_005cf7d0,
    set_bool_00401250, restore_bool_00402040, equals_bool_00402050,
    bool_value_00402070, bool_default_004020a0, bool_parsed_004020d0,
    found_in_file_00401170, found_on_command_line_00401180, initialize_bool_00401ff0, reset_bool_00402030
};

#pragma pack(push, 1)
struct FloatProfile {
    Base value;
    float* destination;
    float default_value, current_value;
};
#pragma pack(pop)
static_assert(sizeof(FloatProfile) == 0x2e && offsetof(FloatProfile, current_value) == 0x2a);

// The fixed floating conversions of 006C45D9 share token extraction.
int scan_profile_float(const char* text, void* destination, const char** remainder = nullptr,
                       int assignment_type = 0) {
    constexpr int eof = -1;
    auto read = [&]() -> int { return *text ? static_cast<unsigned char>(*text++) : eof; };
    auto decimal = [] { return *reinterpret_cast<const volatile unsigned char*>(&crt_decimal_point_0075c4d0); };
    int c;
    do { c = read(); } while (classify_profile_character(c, 8));

    char token[352];
    auto* tail = token;
    if (c == '-') *tail++ = '-';
    if (c == '-' || c == '+') c = read();
    std::uint32_t remaining = 349;
    bool matched = false;
    const auto read_digits = [&]() {
        while (classify_profile_character(c, 4) && remaining-- != 0) {
            *tail++ = static_cast<char>(c);
            matched = true;
            c = read();
        }
    };
    read_digits();
    if (static_cast<unsigned char>(c) == decimal() && remaining-- != 0) {
        c = read();
        *tail++ = static_cast<char>(decimal());
        read_digits();
    }
    if (matched && (c == 'e' || c == 'E') && remaining-- != 0) {
        *tail++ = 'e';
        c = read();
        if (c == '-') *tail++ = '-';
        if (c == '-' || c == '+') {
            if (remaining-- != 0) c = read();
            else remaining = 0;
        }
        read_digits();
    }
    if (!matched) return c == eof ? eof : 0;
    // 006CAF55 pushes back one non-EOF byte before calling the assignment slot.
    if (remainder) *remainder = c == eof ? text : text - 1;
    *tail = '\0';
    using Assign = void* (__cdecl*)(int, void*, const char*);
    reinterpret_cast<Assign>(crt_float_entries_0075c4d8[2])(assignment_type, destination, token);
    return 1;
}

__declspec(noinline) std::uint32_t __fastcall set_float_004029d0(FloatProfile* profile, void*, char* input, std::uint8_t) {
    auto* const destination = profile->destination;
    const auto scanned = static_cast<std::uint32_t>(scan_profile_float(input, destination));
    if (scanned != 1) std::memcpy(destination, &profile->default_value, 4);
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto parsed = *reinterpret_cast<const volatile std::uint8_t*>(home + 1);
    if (parsed) std::memcpy(&profile->current_value, destination, 4);
    return (scanned & 0xffffff00u) | parsed;
}
void __fastcall restore_float_default_00402a10(FloatProfile* profile, void*) {
    std::memcpy(profile->destination, &profile->default_value, 4);
}
bool __fastcall equals_float_default_00402a20(FloatProfile* profile, void*) {
    return core::binding_equal_float(*profile->destination, profile->default_value);
}

const char* format_profile_float(char* output, const float& value) {
    double word;
    __asm__ volatile("flds %1; fstpl %0" : "=m"(word) : "m"(value) : "st");
    format_006c4a91(output, "%f", word);
    return output;
}
const char* __fastcall float_value_00402a40(FloatProfile* profile, void*, char* output, std::uint32_t size) {
    return size < 20 ? nullptr : format_profile_float(output, *profile->destination);
}
const char* __fastcall float_default_00402a70(FloatProfile* profile, void*, char* output, std::uint32_t size) {
    return size < 20 ? nullptr : format_profile_float(output, profile->default_value);
}
const char* __fastcall float_current_00402aa0(FloatProfile* profile, void*, char* output, std::uint32_t size) {
    return size < 20 ? nullptr : format_profile_float(output, profile->current_value);
}

__declspec(noinline) std::uintptr_t __fastcall initialize_float_00402980(
        FloatProfile* profile, void*, std::int32_t file, const char* section, const char* key,
        const char* description, float*, std::int32_t save_value, std::int32_t save_default) {
    server_season_initialize_005cf7d6(&profile->value, nullptr, file, section, key, description,
                                      save_value, save_default);
    const auto* home = reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    const auto address = home[4];
    auto* const destination = reinterpret_cast<float*>(address);
    static_cast<volatile FloatProfile*>(profile)->destination = destination;
    __asm__ volatile("flds %2; fsts %0; fstps %1"
        : "=m"(profile->default_value), "=m"(profile->current_value) : "m"(*destination) : "st", "memory");
    return address;
}
void __fastcall reset_float_default_004029c0(FloatProfile* profile, void*) {
    std::memcpy(&profile->default_value, profile->destination, 4);
}

const void* const float_table_006ec6e8[] = {
    reinterpret_cast<const void*>(delete_profile<FloatProfile>),
    reinterpret_cast<const void*>(server_season_initialize_005cf7d6),
    reinterpret_cast<const void*>(server_season_uninitialize_005cf7d0),
    reinterpret_cast<const void*>(set_float_004029d0), reinterpret_cast<const void*>(restore_float_default_00402a10),
    reinterpret_cast<const void*>(equals_float_default_00402a20), reinterpret_cast<const void*>(float_value_00402a40),
    reinterpret_cast<const void*>(float_default_00402a70), reinterpret_cast<const void*>(float_current_00402aa0),
    reinterpret_cast<const void*>(found_in_file_00401170), reinterpret_cast<const void*>(found_on_command_line_00401180),
    reinterpret_cast<const void*>(initialize_float_00402980), reinterpret_cast<const void*>(reset_float_default_004029c0)
};
static_assert(sizeof(float_table_006ec6e8) == 0x34);
static_assert(sizeof(name_table_006eb8a4) == 0x34);
static_assert(sizeof(track_table_006ee59c) == 0x34);
static_assert(sizeof(event_name_table_006f5804) == 0x34);
static_assert(sizeof(short_string_table_006ed430) == 0x34);
static_assert(sizeof(race_name_table_006f1418) == 0x34);
static_assert(sizeof(integer_table_006eb710) == 0x34);
static_assert(sizeof(bool_table_006ec680) == 0x34);

void destroy_bank_profile(Base& profile) { server_season_destroy_005cf7e2(&profile, nullptr); }

template<class Profile, auto& Table, std::size_t Records, std::size_t Guard, std::size_t Count, std::uint8_t Bit>
void start_profile_bank() {
    core::GuardedProfileBank<Profile, server_zero_state_00760000, 0x00760000, Records, Guard, Count, Bit,
                             destroy_bank_profile, register_exit_006c4a50>::start(&Table);
}

template<std::size_t Records, std::size_t Guard, std::size_t Count, std::uint8_t Bit>
void start_integer_profiles() {
    start_profile_bank<SeriesIntegerProfile, integer_table_006eb710, Records, Guard, Count, Bit>();
}

template<std::size_t Records, std::size_t Guard, std::size_t Count, std::uint8_t Bit>
void start_bool_profiles() {
    start_profile_bank<BoolProfile, bool_table_006ec680, Records, Guard, Count, Bit>();
}

// Native constructors set only the vptr and selected ProfileValue fields; no payload is cleared.
template<class Profile>
void initialize_profiles(Profile& profile, void** table) {
    core::initialize_profile_fields(profile.value, table);
}

template<class Profile, std::size_t Count>
void initialize_profiles(Profile (&profiles)[Count], void** table) {
    for (auto& profile : profiles) initialize_profiles(profile, table);
}

template<class Profile>
void destroy_profiles(Profile& profile) {
    server_season_destroy_005cf7e2(&profile.value, nullptr);
}

template<class Profile, std::size_t Count>
void destroy_profiles(Profile (&profiles)[Count]) {
    for (std::size_t i = Count; i != 0; --i) destroy_profiles(profiles[i - 1]);
}

template<auto& Profiles>
void __cdecl destroy_at_exit() {
    destroy_profiles(Profiles);
}

template<auto& Profiles, class Table>
void startup_profiles(const Table& table) {
    initialize_profiles(Profiles, reinterpret_cast<void**>(const_cast<Table*>(&table)));
    register_exit_006c4a50(destroy_at_exit<Profiles>);
}

template<std::size_t Length>
void register_string(SeasonStringProfile<Length>& profile, char (&destination)[Length],
                     const char* section, const char* key, const char* description) {
    destination[0] = '\0';
    initialize_string(&profile, nullptr, season_file_id, section, key, description, destination,
                      value_save_option, default_save_option);
}

void register_integer(SeriesIntegerProfile& profile, std::uint32_t& destination,
                      const char* section, const char* key, const char* description) {
    destination = 0;
    initialize_integer_004026c0(&profile, nullptr, season_file_id, section, key, description, &destination,
                                value_save_option, default_save_option);
}

SeriesIntegerProfile& roof_flap_profile() {
    return *reinterpret_cast<SeriesIntegerProfile*>(server_zero_state_00760000 + (0x007626e8 - 0x00760000));
}

void __cdecl destroy_roof_flap_profile_004101b0() {
    server_season_destroy_005cf7e2(&roof_flap_profile().value, nullptr);
}

} // namespace

// Server 00410140/00410150 installs the integer table after the RTS constructor.
void __cdecl cpp_initializer_00410140() {
    auto& profile = roof_flap_profile();
    server_construct_profile_005cf812(&profile.value, nullptr, 0x14, "Aerodynamics",
        "employRoofFlaps", "are roof flaps effective?", 2, 2);
    const auto seed = static_cast<const volatile std::uint32_t&>(employ_roof_flaps_0071e904);
    auto& fields = static_cast<volatile SeriesIntegerProfile&>(profile);
    fields.destination = &employ_roof_flaps_0071e904;
    fields.default_value = seed;
    fields.current_value = seed;
    reinterpret_cast<volatile core::ProfileStartupWords&>(profile.value).table = &integer_table_006eb710;
    register_exit_006c4a50(destroy_roof_flap_profile_004101b0);
}

const void* track_ini_profile_methods_006eea4c() { return &track_ini_table_006eea4c; }

void scan_track_profile_integer(const char* text, std::int32_t& destination) {
    scan_profile_integer(text, reinterpret_cast<std::uint32_t&>(destination));
}

int scan_track_profile_float(const char* text, float& destination) {
    return scan_profile_float(text, &destination);
}

// 006CABC3..006CAD9F and 006CAFB2 use the same lookahead for %f %f and %f%c.
int scan_track_profile_distance(const char* text, float& destination, char& unit) {
    const char* remainder;
    const int count = scan_profile_float(text, &destination, &remainder);
    if (count != 1 || *remainder == '\0') return count;
    unit = *remainder;
    return 2;
}

void scan_track_profile_float_pair(const char* text, float& first, float& second) {
    const char* remainder;
    if (scan_profile_float(text, &first, &remainder) == 1 && *remainder)
        scan_profile_float(remainder, &second);
}

// 006C45D9 consumes three float conversions with the same lookahead.
bool scan_track_profile_position(const char* text, float (&position)[3]) {
    for (auto& coordinate : position) {
        if (scan_profile_float(text, &coordinate, &text) != 1) return false;
    }
    return true;
}

// 00450D57 uses "%lf %lf %s". Each conversion writes before the next starts.
int scan_named_track_section(const char* text, void* start, void* end, char* name) {
    const auto first = scan_profile_float(text, start, &text, 1);
    if (first != 1) return first;
    if (scan_profile_float(text, end, &text, 1) != 1) return 1;
    while (*text && classify_profile_character(static_cast<unsigned char>(*text), 8)) ++text;
    // The narrow %s conversion uses the fixed space set at 0075C2B0.
    auto* output = name;
    while (const auto byte = static_cast<unsigned char>(*text)) {
        if (byte == ' ' || (byte >= '\t' && byte <= '\r')) break;
        *output++ = *text++;
    }
    if (output == name) return 2;
    *output = '\0';
    return 3;
}

bool scan_track_profile_values(const char* text, float* values, unsigned count) {
    for (unsigned i = 0; i != count; ++i)
        if (scan_profile_float(text, values + i, &text) != 1) return false;
    return true;
}

void scan_track_profile_pit_position(const char* text, float* x, float* y, float* z) {
    if (scan_profile_float(text, x, &text) == 1 && scan_profile_float(text, y, &text) == 1)
        scan_profile_float(text, z);
}

// 00537EF9 scans "%f %f %f %f %d"; a failed conversion leaves the remaining fields alone.
void scan_track_profile_checkpoint(const char* text, float (&coordinates)[4], std::int32_t& flag) {
    for (auto& coordinate : coordinates) {
        if (scan_profile_float(text, &coordinate, &text) != 1) return;
    }
    scan_track_profile_integer(text, flag);
}

// Server 006C45D9 with "%d %d": the second conversion starts at the first lookahead.
bool scan_track_profile_integer_pair(const char* text, std::int32_t& first, std::int32_t& second) {
    ProfileIntegerInput input{text, crt_strlen_006cbb00(text)};
    input.read();
    std::uint32_t word;
    if (!input.scan(word) || input.character == -1) return false;
    first = static_cast<std::int32_t>(word);
    input.skip_space();
    if (!input.scan(word)) return false;
    second = static_cast<std::int32_t>(word);
    return true;
}

const void* startup_integer_methods() { return &integer_table_006eb710; }
const void* startup_bool_methods() { return &bool_table_006ec680; }
const void* startup_float_methods() { return &float_table_006ec6e8; }
const void* startup_name_methods() { return &track_table_006ee59c; }
const void* startup_long_name_methods() { return &name_table_006eb8a4; }
const void* startup_race_name_methods_006f1418() { return &race_name_table_006f1418; }

namespace {
auto& inner_loop_profiles() {
    return *reinterpret_cast<SeasonStringProfile<128>(*)[2]>(
        server_zero_state_00760000 + (0x86e2b0 - 0x760000));
}

// 00421930 destroys the two records in reverse.
void __cdecl destroy_inner_loop_profiles_00421930() {
    auto& profiles = inner_loop_profiles();
    server_season_destroy_005cf7e2(&profiles[1].value, nullptr);
    server_season_destroy_005cf7e2(&profiles[0].value, nullptr);
}
}

void start_inner_loop_track_profiles() {
    auto& guard = static_cast<volatile std::uint8_t&>(server_zero_state_00760000[0x86e6f0 - 0x760000]);
    const auto prior = guard;
    if (prior & 1) return;
    guard = prior | 1;
    for (auto& profile : inner_loop_profiles()) {
        auto& fields = reinterpret_cast<core::ProfileStartupWords&>(profile.value);
        fields.table = &inner_loop_table_006ec758;
        core::clear_profile_startup_fields(fields);
    }
    register_exit_006c4a50(destroy_inner_loop_profiles_00421930);
}

void __cdecl start_integer_profile_bank_004fdbe0() { start_integer_profiles<0x00b6e1d0, 0x00b6e4cb, 14, 1>(); }
void __cdecl start_integer_profile_bank_00589150() { start_integer_profiles<0x00d80a90, 0x00d7d451, 6, 1>(); }
void __cdecl start_integer_profile_bank_005892e0() { start_integer_profiles<0x00d7e950, 0x00d7d455, 2, 2>(); }
void __cdecl start_integer_profile_bank_00589460() { start_integer_profiles<0x00d7fcb0, 0x00d7d456, 8, 2>(); }
void __cdecl start_integer_profile_bank_005895f0() { start_integer_profiles<0x00d836e8, 0x00d7d456, 8, 0x10>(); }
void __cdecl start_integer_profile_bank_00589aa0() { start_integer_profiles<0x00d82c20, 0x00d7d453, 50, 8>(); }
void __cdecl start_integer_profile_bank_00589b20() { start_integer_profiles<0x00d7f3b0, 0x00d7d453, 50, 0x10>(); }

void __cdecl start_bool_profile_bank_005890d0() { start_bool_profiles<0x00d7f028, 0x00d7d452, 6, 1>(); }
void __cdecl start_bool_profile_bank_00589260() { start_bool_profiles<0x00d83858, 0x00d7d455, 2, 1>(); }
void __cdecl start_bool_profile_bank_005893e0() { start_bool_profiles<0x00d85cf0, 0x00d7d456, 8, 1>(); }
void __cdecl start_bool_profile_bank_00589570() { start_bool_profiles<0x00d83530, 0x00d7d456, 8, 8>(); }

void __cdecl start_short_string_profile_bank_00589360() {
    start_profile_bank<SeasonStringProfile<short_string_size>, short_string_table_006ed430,
                       0x00d7fe20, 0x00d7d455, 6, 4>();
}

void __cdecl start_float_profile_bank_004fdc60() {
    start_profile_bank<FloatProfile, float_table_006ec6e8, 0x00b6dee8, 0x00b6e4ca, 15, 1>();
}
void __cdecl start_float_profile_bank_004fdce0() {
    start_profile_bank<FloatProfile, float_table_006ec6e8, 0x00b6db90, 0x00b6e4cc, 15, 1>();
}

void __cdecl season_startup_005805d0() {
    startup_profiles<season_name_profile_00d49e70>(name_table_006eb8a4);
}
void __cdecl season_startup_00580630() {
    startup_profiles<season_year_profile_00d49e40>(integer_table_006eb710);
}
void __cdecl season_startup_00580690() {
    startup_profiles<season_event_count_profile_00d64cb8>(integer_table_006eb710);
}
void __cdecl season_startup_005806f0() {
    startup_profiles<season_track_profiles_00d5b338>(track_table_006ee59c);
}
void __cdecl season_startup_00580760() {
    startup_profiles<season_event_name_profiles_00d65868>(event_name_table_006f5804);
}
void __cdecl season_startup_005807d0() {
    startup_profiles<season_short_name_profiles_00d47cc0>(event_name_table_006f5804);
}
void __cdecl season_startup_00580840() {
    startup_profiles<season_artwork_profiles_00d51118>(track_table_006ee59c);
}
void __cdecl season_startup_005808b0() {
    startup_profiles<season_month_profiles_00d64038>(integer_table_006eb710);
}
void __cdecl season_startup_00580920() {
    startup_profiles<season_day_profiles_00d64ce8>(integer_table_006eb710);
}
void __cdecl season_startup_00580990() {
    startup_profiles<season_lap_profiles_00d50598>(integer_table_006eb710);
}
void __cdecl season_startup_00580a00() {
    startup_profiles<season_grid_profiles_00d5d8b8>(integer_table_006eb710);
}
void __cdecl season_startup_00580a70() {
    startup_profiles<season_session_count_profiles_00d54bb8>(integer_table_006eb710);
}
void __cdecl season_startup_00580ae0() {
    startup_profiles<season_session_day_profiles_00d4a098>(integer_table_006eb710);
}
void __cdecl season_startup_00580b50() {
    startup_profiles<season_session_hour_profiles_00d55738>(integer_table_006eb710);
}
void __cdecl season_startup_00580bc0() {
    startup_profiles<season_session_minute_profiles_00d5e438>(integer_table_006eb710);
}

// Server 00581220..005817C9. CRT table callbacks above run before game main.
void __cdecl begin_00581220() {
    for (int event = 0; event != season_event_capacity; ++event)
        format_006c4a91(season_event_labels_00d67b20[event], "Event%d", event + 1);
    for (int session = 0; session != season_session_capacity; ++session) {
        format_006c4a91(season_day_labels_00d67a00[session], "session%dDay", session + 1);
        format_006c4a91(season_hour_labels_00d46e38[session], "session%dHour", session + 1);
        format_006c4a91(season_minute_labels_00d67a98[session], "session%dMinute", session + 1);
    }

    register_string(season_name_profile_00d49e70, season_name_00d67f28, name_section_0074ef3c,
                    "name", "Name of the season");
    register_integer(season_year_profile_00d49e40, season_year_00d68028, year_section_0074ef60,
                     "year", "Year for the season");
    register_integer(season_event_count_profile_00d64cb8, season_event_count_00d6802c, count_section_0074ef94,
                     "numEvents", "Number of events in the season");

    for (int event = 0; event != season_event_capacity; ++event) {
        const char* const section = season_event_labels_00d67b20[event];
        register_string(season_track_profiles_00d5b338[event], season_track_names_00d53298[event], section,
                        "trackDirectory", "Directory for the track data");
        register_string(season_event_name_profiles_00d65868[event], season_event_names_00d5ccb8[event], section,
                        "name", "Name of the event");
        register_string(season_short_name_profiles_00d47cc0[event], season_short_names_00d470c0[event], section,
                        "shortname", "Short Name of the event");
        register_string(season_artwork_profiles_00d51118[event], season_artwork_names_00d4fc98[event], section,
                        "eventArtwork", "Artwork filename of the event (*.stp)");
        register_integer(season_month_profiles_00d64038[event], season_months_00d64bb8[event], section,
                         "month", "Month of the event [1-12]");
        register_integer(season_day_profiles_00d64ce8[event], season_days_00d46ec0[event], section,
                         "day", "Day of the event [1-31]");
        register_integer(season_lap_profiles_00d50598[event], season_laps_00d53a98[event], section,
                         "numberOfLaps", "Number of laps for the race session");
        register_integer(season_grid_profiles_00d5d8b8[event], season_grids_00d46fc0[event], section,
                         "startingGrid", "Starting grid pattern for the race");
        register_integer(season_session_count_profiles_00d54bb8[event], season_session_counts_00d50498[event], section,
                         "numSessions", "Number of sessions in the event");
        for (int session = 0; session != season_session_capacity; ++session) {
            register_integer(season_session_day_profiles_00d4a098[event][session], season_session_days_00d54398[event][session],
                             section, season_day_labels_00d67a00[session], "Number of days after start of event");
            register_integer(season_session_hour_profiles_00d55738[event][session], season_session_hours_00d52a98[event][session],
                             section, season_hour_labels_00d46e38[session], "Hour that the event will start in [0-23]");
            register_integer(season_session_minute_profiles_00d5e438[event][session], season_session_minutes_00d53b98[event][session],
                             section, season_minute_labels_00d67a98[session], "Minute that the event will start at [0-59]");
        }
    }

    for (auto& value : season_reset_values_00d54b98) value = 0;
}

} // namespace nr2003::server
