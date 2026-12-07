#include "../platform/msvc_alias.h"
#include "server_season_startup.h"

#include "crt_error_text.h"
#include "crt_strings.h"
#include "profile_cstring_exports.h"
#define NR2003_SINGLE_SERVER
#include "profile_single_value_exports.h"
#undef NR2003_SINGLE_SERVER
#include "../graphics/startup_graphics_options.h"
#include "../runtime/rts_startup.h"
#include "season_profile_fields.h"
#include "task_thread.h"

#pragma STDC FENV_ACCESS ON

// Server jumps to these RTS exports through its own IAT. Dummy EDX preserves
// thiscall's stack.
using ServerProfileBase = nr2003::core::SeriesProfileValue;
extern "C" {
void __fastcall server_construct_profile_005cf812(ServerProfileBase *, void *,
                                                  std::int32_t, const char *,
                                                  const char *, const char *,
                                                  std::int32_t, std::int32_t);
void __fastcall server_season_initialize_005cf7d6(ServerProfileBase *, void *,
                                                  std::int32_t, const char *,
                                                  const char *, const char *,
                                                  std::int32_t, std::int32_t);
void __fastcall server_season_uninitialize_005cf7d0(ServerProfileBase *,
                                                    void *);
void __fastcall server_season_destroy_005cf7e2(ServerProfileBase *, void *);
}
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_season_initialize_005cf7d6@32=?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_season_uninitialize_005cf7d0@8=?Uninitialize@ProfileValue@@UAEXXZ")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_season_destroy_005cf7e2@8=??1ProfileValue@@UAE@XZ")

namespace nr2003::server {

using core::SeriesIntegerProfile;

std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
int __cdecl crt_classify_006cb68b(int, int);
extern const std::uint16_t *volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
extern volatile std::uint32_t crt_decimal_point_0075c4d0;
using CrtFloatFunction = void(__cdecl *)();
extern CrtFloatFunction volatile crt_float_entries_0075c4d8[6];
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern char renderer_filename_0072b6f8[256];
std::uint32_t employ_roof_flaps_0071e904 = 1;

namespace {

using Base = ServerProfileBase;
using BoolProfile = graphics::ProfileSingleValueBool;
// Server 006C4610, 006C4AF0 and 006CB610 are byte-identical to these stateless
// implementations.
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
  if (crt_character_width_0075c4cc > 1)
    return crt_classify_006cb68b(character, mask);
  const auto address = reinterpret_cast<std::uintptr_t>(crt_ctype_0075c2c0) +
                       static_cast<std::uint32_t>(character) * 2u;
  return *reinterpret_cast<const volatile std::uint8_t *>(address) & mask;
}

// Server 006C45D9 uses 006CAB5B to scan "%d" into a wrapping word.
struct ProfileIntegerInput {
  const char *text;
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
    while (classify_profile_character(character, 8))
      read();
  }

  bool scan(std::uint32_t &output) {
    skip_space();
    const bool negative = character == '-';
    if (negative || character == '+')
      read();
    if (!classify_profile_character(character, 4))
      return false;
    std::uint32_t number = 0;
    do {
      number = number * 10u + static_cast<std::uint32_t>(character - '0');
      read();
    } while (classify_profile_character(character, 4));
    output = negative ? 0u - number : number;
    return true;
  }
};

bool scan_profile_integer(const char *text, std::uint32_t &output) {
  ProfileIntegerInput input{text, crt_strlen_006cbb00(text)};
  input.read();
  return input.scan(output);
}

template <class Profile>
Profile *__fastcall delete_profile(Profile *profile, void *,
                                   std::uint8_t flags) {
  server_season_destroy_005cf7e2(&profile->value, nullptr);
  if ((flags & 1) != 0 && profile)
    ::_memFree(profile); // 005CF7DC
  return profile;
}

} // namespace

void __fastcall found_in_file_00401170(core::SeriesProfileValue *profile,
                                       void *, std::uint8_t value) {
  profile->unknown_04[0x18] = value;
}

void __fastcall
found_on_command_line_00401180(core::SeriesProfileValue *profile, void *,
                               std::uint8_t value) {
  profile->unknown_04[0x19] = value;
}

namespace {

// Every slot receives ECX=this. The FASTCALL signatures retain the native
// callee-pop ABI.
template <class Profile, class Destination> struct ProfileTable {
  Profile *(__fastcall *destroy)(Profile *, void *, std::uint8_t);
  decltype(&server_season_initialize_005cf7d6) initialize_base;
  decltype(&server_season_uninitialize_005cf7d0) uninitialize;
  void(__fastcall *set)(Profile *, void *, char *, std::uint8_t);
  void(__fastcall *restore_default)(Profile *, void *);
  bool(__fastcall *equals_default)(Profile *, void *);
  using StringGetter = const char *(__fastcall *)(Profile *, void *, char *,
                                                  std::uint32_t);
  StringGetter value;
  StringGetter default_value;
  StringGetter current_value;
  decltype(&found_in_file_00401170) found_in_file;
  decltype(&found_on_command_line_00401180) found_on_command_line;
  void(__fastcall *initialize)(Profile *, void *, std::int32_t, const char *,
                               const char *, const char *, Destination *,
                               std::int32_t, std::int32_t);
  void(__fastcall *reset_default)(Profile *, void *);
};

template <std::size_t Length> constexpr auto string_table() {
  using Methods = core::ServerCString<Length>;
  struct Table {
    decltype(&delete_profile<SeasonStringProfile<Length>>) destroy;
    decltype(&server_season_initialize_005cf7d6) initialize_base;
    decltype(&server_season_uninitialize_005cf7d0) uninitialize;
    decltype(&Methods::set) set;
    decltype(&Methods::restore) restore;
    decltype(&Methods::equals) equals;
    decltype(&Methods::live) live, saved, parsed;
    decltype(&found_in_file_00401170) found_in_file;
    decltype(&found_on_command_line_00401180) found_on_command_line;
    decltype(&Methods::initialize) initialize;
    decltype(&Methods::reset) reset;
  };
  NR_ASSERT_LAYOUT_32((sizeof(Table) == 0x34), "");
  return Table{delete_profile<SeasonStringProfile<Length>>,
               server_season_initialize_005cf7d6,
               server_season_uninitialize_005cf7d0,
               Methods::set,
               Methods::restore,
               Methods::equals,
               Methods::live,
               Methods::saved,
               Methods::parsed,
               found_in_file_00401170,
               found_on_command_line_00401180,
               Methods::initialize,
               Methods::reset};
}

constexpr auto name_table_006eb8a4 = string_table<256>();
constexpr auto track_table_006ee59c = string_table<32>();
constexpr auto event_name_table_006f5804 = string_table<48>();
constexpr auto short_string_table_006ed430 = string_table<short_string_size>();
constexpr auto race_name_table_006f1418 =
    string_table<core::race_profile_string_size>();
// Server 006EEA4C, ProfileCString<64>. SetValue keeps its pre-call destination
// in EBX.
constexpr auto track_ini_table_006eea4c = string_table<64>();
constexpr auto inner_loop_table_006ec758 = string_table<128>();
const void *const integer_table_006eb710[13] = {
    reinterpret_cast<const void *>(delete_profile<SeriesIntegerProfile>),
    reinterpret_cast<const void *>(server_season_initialize_005cf7d6),
    reinterpret_cast<const void *>(server_season_uninitialize_005cf7d0),
    reinterpret_cast<const void *>(core::single_set_integer),
    reinterpret_cast<const void *>(core::single_restore_integer),
    reinterpret_cast<const void *>(core::single_equal_integer),
    reinterpret_cast<const void *>(core::single_live_integer),
    reinterpret_cast<const void *>(core::single_saved_integer),
    reinterpret_cast<const void *>(core::single_parsed_integer),
    reinterpret_cast<const void *>(found_in_file_00401170),
    reinterpret_cast<const void *>(found_on_command_line_00401180),
    reinterpret_cast<const void *>(core::single_initialize_integer),
    reinterpret_cast<const void *>(core::single_reset_integer)};
const void *const bool_table_006ec680[13] = {
    reinterpret_cast<const void *>(delete_profile<BoolProfile>),
    reinterpret_cast<const void *>(server_season_initialize_005cf7d6),
    reinterpret_cast<const void *>(server_season_uninitialize_005cf7d0),
    reinterpret_cast<const void *>(core::single_set_boolean),
    reinterpret_cast<const void *>(core::single_restore_boolean),
    reinterpret_cast<const void *>(core::single_equal_boolean),
    reinterpret_cast<const void *>(core::single_live_boolean),
    reinterpret_cast<const void *>(core::single_saved_boolean),
    reinterpret_cast<const void *>(core::single_parsed_boolean),
    reinterpret_cast<const void *>(found_in_file_00401170),
    reinterpret_cast<const void *>(found_on_command_line_00401180),
    reinterpret_cast<const void *>(core::single_initialize_boolean),
    reinterpret_cast<const void *>(core::single_reset_boolean)};

#pragma pack(push, 1)
struct FloatProfile {
  Base value;
  float *destination;
  float default_value, current_value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(FloatProfile) == 0x2e &&
              offsetof(FloatProfile, current_value) == 0x2a), "");

// The fixed floating conversions of 006C45D9 share token extraction.
int scan_profile_float(const char *text, void *destination,
                       const char **remainder = nullptr,
                       int assignment_type = 0) {
  constexpr int eof = -1;
  auto read = [&]() -> int {
    return *text ? static_cast<unsigned char>(*text++) : eof;
  };
  auto decimal = [] {
    return *reinterpret_cast<const volatile unsigned char *>(
        &crt_decimal_point_0075c4d0);
  };
  int c;
  do {
    c = read();
  } while (classify_profile_character(c, 8));

  char token[352];
  auto *tail = token;
  if (c == '-')
    *tail++ = '-';
  if (c == '-' || c == '+')
    c = read();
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
    if (c == '-')
      *tail++ = '-';
    if (c == '-' || c == '+') {
      if (remaining-- != 0)
        c = read();
      else
        remaining = 0;
    }
    read_digits();
  }
  if (!matched)
    return c == eof ? eof : 0;
  // 006CAF55 pushes back one non-EOF byte before calling the assignment slot.
  if (remainder)
    *remainder = c == eof ? text : text - 1;
  *tail = '\0';
  using Assign = void *(__cdecl *)(int, void *, const char *);
  reinterpret_cast<Assign>(crt_float_entries_0075c4d8[2])(assignment_type,
                                                          destination, token);
  return 1;
}

const void *const float_table_006ec6e8[13] = {
    reinterpret_cast<const void *>(delete_profile<FloatProfile>),
    reinterpret_cast<const void *>(server_season_initialize_005cf7d6),
    reinterpret_cast<const void *>(server_season_uninitialize_005cf7d0),
    reinterpret_cast<const void *>(core::single_set_float),
    reinterpret_cast<const void *>(core::single_restore_float),
    reinterpret_cast<const void *>(core::single_equal_float),
    reinterpret_cast<const void *>(core::single_live_float),
    reinterpret_cast<const void *>(core::single_saved_float),
    reinterpret_cast<const void *>(core::single_parsed_float),
    reinterpret_cast<const void *>(found_in_file_00401170),
    reinterpret_cast<const void *>(found_on_command_line_00401180),
    reinterpret_cast<const void *>(core::single_initialize_float),
    reinterpret_cast<const void *>(core::single_reset_float)};
NR_ASSERT_LAYOUT_32((sizeof(float_table_006ec6e8) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(name_table_006eb8a4) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(track_table_006ee59c) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(event_name_table_006f5804) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(short_string_table_006ed430) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(race_name_table_006f1418) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(integer_table_006eb710) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(bool_table_006ec680) == 0x34), "");

void destroy_bank_profile(Base &profile) {
  server_season_destroy_005cf7e2(&profile, nullptr);
}

template <class Profile, auto &Table, std::size_t Records, std::size_t Guard,
          std::size_t Count, std::uint8_t Bit>
void start_profile_bank() {
  core::GuardedProfileBank<Profile, server_zero_state_00760000, 0x00760000,
                           Records, Guard, Count, Bit, destroy_bank_profile,
                           register_exit_006c4a50>::start(&Table);
}

template <std::size_t Records, std::size_t Guard, std::size_t Count,
          std::uint8_t Bit>
void start_integer_profiles() {
  start_profile_bank<SeriesIntegerProfile, integer_table_006eb710, Records,
                     Guard, Count, Bit>();
}

template <std::size_t Records, std::size_t Guard, std::size_t Count,
          std::uint8_t Bit>
void start_bool_profiles() {
  start_profile_bank<BoolProfile, bool_table_006ec680, Records, Guard, Count,
                     Bit>();
}

NR_ASSERT_LAYOUT_32((sizeof(core::BoundedStringProfile<64>) == 0xa6), "");

template <std::size_t Records, std::size_t Guard, std::size_t Count,
          std::uint8_t Bit>
void start_client_string_profiles() {
  start_profile_bank<core::BoundedStringProfile<64>, track_ini_table_006eea4c,
                     Records, Guard, Count, Bit>();
}

// Native constructors set only the vptr and selected ProfileValue fields; no
// payload is cleared.
template <class Profile>
void initialize_profiles(Profile &profile, void **table) {
  core::initialize_profile_fields(profile.value, table);
}

template <class Profile, std::size_t Count>
void initialize_profiles(Profile (&profiles)[Count], void **table) {
  for (auto &profile : profiles)
    initialize_profiles(profile, table);
}

template <class Profile> void destroy_profiles(Profile &profile) {
  server_season_destroy_005cf7e2(&profile.value, nullptr);
}

template <class Profile, std::size_t Count>
void destroy_profiles(Profile (&profiles)[Count]) {
  for (std::size_t i = Count; i != 0; --i)
    destroy_profiles(profiles[i - 1]);
}

template <auto &Profiles> void __cdecl destroy_at_exit() {
  destroy_profiles(Profiles);
}

template <auto &Profiles, class Table>
void startup_profiles(const Table &table) {
  initialize_profiles(Profiles,
                      reinterpret_cast<void **>(const_cast<Table *>(&table)));
  register_exit_006c4a50(destroy_at_exit<Profiles>);
}

template <std::size_t Length>
void register_string(SeasonStringProfile<Length> &profile,
                     char (&destination)[Length], const char *section,
                     const char *key, const char *description) {
  destination[0] = '\0';
  using Methods = core::ServerCString<Length>;
  Methods::initialize(reinterpret_cast<typename Methods::Profile *>(&profile),
                      nullptr, season_file_id, section, key, description,
                      destination, value_save_option, default_save_option);
}

void register_integer(SeriesIntegerProfile &profile, std::uint32_t &destination,
                      const char *section, const char *key,
                      const char *description) {
  destination = 0;
  core::single_initialize_integer(&profile, nullptr, season_file_id, section,
                                  key, description, &destination,
                                  value_save_option, default_save_option);
}

SeriesIntegerProfile &roof_flap_profile() {
  return *reinterpret_cast<SeriesIntegerProfile *>(server_zero_state_00760000 +
                                                   (0x007626e8 - 0x00760000));
}

void __cdecl destroy_roof_flap_profile_004101b0() {
  server_season_destroy_005cf7e2(&roof_flap_profile().value, nullptr);
}

using RendererNameProfile =
    core::BoundedStringProfile<sizeof renderer_filename_0072b6f8>;
constexpr auto renderer_profile_offset = 0x00893f60u - 0x00760000u;
NR_ASSERT_LAYOUT_32((renderer_profile_offset + sizeof(RendererNameProfile) <=
              sizeof server_zero_state_00760000), "");

RendererNameProfile &renderer_name_profile() {
  return *reinterpret_cast<RendererNameProfile *>(server_zero_state_00760000 +
                                                  renderer_profile_offset);
}

void __cdecl destroy_renderer_name_profile_0043fb10() {
  server_season_destroy_005cf7e2(&renderer_name_profile().value, nullptr);
}

constexpr auto track_model_profile_stride =
    sizeof(core::BoundedStringProfile<64>);
constexpr auto *track_model_profile_bank =
    server_zero_state_00760000 + (0x00bd13f8 - 0x00760000);
constexpr auto *track_model_profile_end =
    track_model_profile_bank + 51 * track_model_profile_stride;
NR_ASSERT_LAYOUT_32((track_model_profile_end ==
              server_zero_state_00760000 + (0x00bd350a - 0x00760000)), "32-bit track model profile end");

// 00525660
void initialize_track_model_profiles() {
  for (auto *row = track_model_profile_bank; row != track_model_profile_end;
       row += track_model_profile_stride) {
    auto &fields = *reinterpret_cast<core::ProfileStartupWords *>(row);
    core::clear_profile_startup_fields(fields);
    fields.table = &track_ini_table_006eea4c;
  }
}

// 005256A0
void __cdecl destroy_track_model_profiles() {
  auto *row = track_model_profile_end;
  while (row != track_model_profile_bank) {
    row -= track_model_profile_stride;
    server_season_destroy_005cf7e2(reinterpret_cast<Base *>(row), nullptr);
  }
}

} // namespace

std::int32_t __cdecl start_track_model_profiles_00525650() {
  initialize_track_model_profiles();
  return register_exit_006c4a50(destroy_track_model_profiles); // 00525690
}

// Server 00410140/00410150 installs the integer table after the RTS
// constructor.
void __cdecl cpp_initializer_00410140() {
  auto &profile = roof_flap_profile();
  server_construct_profile_005cf812(&profile.value, nullptr, 0x14,
                                    "Aerodynamics", "employRoofFlaps",
                                    "are roof flaps effective?", 2, 2);
  const auto seed =
      static_cast<const volatile std::uint32_t &>(employ_roof_flaps_0071e904);
  auto &fields = static_cast<volatile SeriesIntegerProfile &>(profile);
  fields.destination = &employ_roof_flaps_0071e904;
  fields.default_value = seed;
  fields.current_value = seed;
  reinterpret_cast<volatile core::ProfileStartupWords &>(profile.value).table =
      &integer_table_006eb710;
  register_exit_006c4a50(destroy_roof_flap_profile_004101b0);
}

// Server 0043FA90 registers the same filename that the renderer reads.
void __cdecl cpp_initializer_0043fa90() {
  static char section[] = "Graphics";
  static char key[] = "lastRendererDLL";
  static char description[] = "Last renderer DLL selected";
  auto &profile = renderer_name_profile();
  server_construct_profile_005cf812(&profile.value, nullptr, 10, section, key,
                                    description, 2, 2);
  static_cast<volatile RendererNameProfile &>(profile).destination =
      renderer_filename_0072b6f8;
  reinterpret_cast<volatile core::ProfileStartupWords &>(profile.value).table =
      &name_table_006eb8a4;
  copy_n_006c4b00(profile.default_value, renderer_filename_0072b6f8,
                  sizeof profile.default_value);
  copy_n_006c4b00(profile.current_value, profile.default_value,
                  sizeof profile.current_value);
  register_exit_006c4a50(destroy_renderer_name_profile_0043fb10);
}

const void *track_ini_profile_methods_006eea4c() {
  return &track_ini_table_006eea4c;
}

void scan_track_profile_integer(const char *text, std::int32_t &destination) {
  scan_profile_integer(text, reinterpret_cast<std::uint32_t &>(destination));
}

int scan_track_profile_float(const char *text, float &destination) {
  return scan_profile_float(text, &destination);
}

// The EXE's %d and %ld both assign one wrapping 32-bit word; %lf
// selects the double assignment slot of the same float scanner.
bool scan_single_value_integer(const char *text, void *destination) {
  std::uint32_t value;
  if (!scan_profile_integer(text, value))
    return false;
  std::memcpy(destination, &value, sizeof(value));
  return true;
}

int scan_single_value_float(const char *text, void *destination,
                            int assignment_type) {
  return scan_profile_float(text, destination, nullptr, assignment_type);
}

// 006CABC3..006CAD9F and 006CAFB2 use the same lookahead for %f %f and %f%c.
int scan_track_profile_distance(const char *text, float &destination,
                                char &unit) {
  const char *remainder;
  const int count = scan_profile_float(text, &destination, &remainder);
  if (count != 1 || *remainder == '\0')
    return count;
  unit = *remainder;
  return 2;
}

void scan_track_profile_float_pair(const char *text, float &first,
                                   float &second) {
  const char *remainder;
  if (scan_profile_float(text, &first, &remainder) == 1 && *remainder)
    scan_profile_float(remainder, &second);
}

// 006C45D9 consumes three float conversions with the same lookahead.
bool scan_track_profile_position(const char *text, float (&position)[3]) {
  for (auto &coordinate : position) {
    if (scan_profile_float(text, &coordinate, &text) != 1)
      return false;
  }
  return true;
}

// 00450D57 uses "%lf %lf %s". Each conversion writes before the next starts.
int scan_named_track_section(const char *text, void *start, void *end,
                             char *name) {
  const auto first = scan_profile_float(text, start, &text, 1);
  if (first != 1)
    return first;
  if (scan_profile_float(text, end, &text, 1) != 1)
    return 1;
  while (*text &&
         classify_profile_character(static_cast<unsigned char>(*text), 8))
    ++text;
  // The narrow %s conversion uses the fixed space set at 0075C2B0.
  auto *output = name;
  while (const auto byte = static_cast<unsigned char>(*text)) {
    if (byte == ' ' || (byte >= '\t' && byte <= '\r'))
      break;
    *output++ = *text++;
  }
  if (output == name)
    return 2;
  *output = '\0';
  return 3;
}

bool scan_track_profile_values(const char *text, float *values,
                               unsigned count) {
  for (unsigned i = 0; i != count; ++i)
    if (scan_profile_float(text, values + i, &text) != 1)
      return false;
  return true;
}

void scan_track_profile_pit_position(const char *text, float *x, float *y,
                                     float *z) {
  if (scan_profile_float(text, x, &text) == 1 &&
      scan_profile_float(text, y, &text) == 1)
    scan_profile_float(text, z);
}

// 00537EF9 scans "%f %f %f %f %d"; a failed conversion leaves the remaining
// fields alone.
void scan_track_profile_checkpoint(const char *text, float (&coordinates)[4],
                                   std::int32_t &flag) {
  for (auto &coordinate : coordinates) {
    if (scan_profile_float(text, &coordinate, &text) != 1)
      return;
  }
  scan_track_profile_integer(text, flag);
}

// Server 006C45D9 with "%d %d": the second conversion starts at the first
// lookahead.
bool scan_track_profile_integer_pair(const char *text, std::int32_t &first,
                                     std::int32_t &second) {
  ProfileIntegerInput input{text, crt_strlen_006cbb00(text)};
  input.read();
  std::uint32_t word;
  if (!input.scan(word) || input.character == -1)
    return false;
  first = static_cast<std::int32_t>(word);
  input.skip_space();
  if (!input.scan(word))
    return false;
  second = static_cast<std::int32_t>(word);
  return true;
}

const void *startup_integer_methods() { return &integer_table_006eb710; }
const void *startup_bool_methods() { return &bool_table_006ec680; }
const void *startup_float_methods() { return &float_table_006ec6e8; }
const void *startup_name_methods() { return &track_table_006ee59c; }
const void *startup_long_name_methods() { return &name_table_006eb8a4; }
const void *startup_race_name_methods_006f1418() {
  return &race_name_table_006f1418;
}
const void *startup_short_string_methods_006ed430() {
  return &short_string_table_006ed430;
}
const void *startup_event_name_methods_006f5804() {
  return &event_name_table_006f5804;
}
const void *startup_inner_loop_methods_006ec758() {
  return &inner_loop_table_006ec758;
}

namespace {
auto &inner_loop_profiles() {
  return *reinterpret_cast<SeasonStringProfile<128>(*)[2]>(
      server_zero_state_00760000 + (0x86e2b0 - 0x760000));
}

// 00421930 destroys the two records in reverse.
void __cdecl destroy_inner_loop_profiles_00421930() {
  auto &profiles = inner_loop_profiles();
  server_season_destroy_005cf7e2(&profiles[1].value, nullptr);
  server_season_destroy_005cf7e2(&profiles[0].value, nullptr);
}
} // namespace

void start_inner_loop_track_profiles() {
  auto &guard = static_cast<volatile std::uint8_t &>(
      server_zero_state_00760000[0x86e6f0 - 0x760000]);
  const auto prior = guard;
  if (prior & 1)
    return;
  guard = prior | 1;
  for (auto &profile : inner_loop_profiles()) {
    auto &fields = reinterpret_cast<core::ProfileStartupWords &>(profile.value);
    fields.table = &inner_loop_table_006ec758;
    core::clear_profile_startup_fields(fields);
  }
  register_exit_006c4a50(destroy_inner_loop_profiles_00421930);
}

void __cdecl start_integer_profile_bank_004fdbe0() {
  start_integer_profiles<0x00b6e1d0, 0x00b6e4cb, 14, 1>();
}
void __cdecl start_integer_profile_bank_00589150() {
  start_integer_profiles<0x00d80a90, 0x00d7d451, 6, 1>();
}
void __cdecl start_integer_profile_bank_005892e0() {
  start_integer_profiles<0x00d7e950, 0x00d7d455, 2, 2>();
}
void __cdecl start_integer_profile_bank_00589460() {
  start_integer_profiles<0x00d7fcb0, 0x00d7d456, 8, 2>();
}
void __cdecl start_integer_profile_bank_005895f0() {
  start_integer_profiles<0x00d836e8, 0x00d7d456, 8, 0x10>();
}
void __cdecl start_integer_profile_bank_00589aa0() {
  start_integer_profiles<0x00d82c20, 0x00d7d453, 50, 8>();
}
void __cdecl start_integer_profile_bank_00589b20() {
  start_integer_profiles<0x00d7f3b0, 0x00d7d453, 50, 0x10>();
}

void __cdecl start_bool_profile_bank_005890d0() {
  start_bool_profiles<0x00d7f028, 0x00d7d452, 6, 1>();
}
void __cdecl start_bool_profile_bank_00589260() {
  start_bool_profiles<0x00d83858, 0x00d7d455, 2, 1>();
}
void __cdecl start_bool_profile_bank_005893e0() {
  start_bool_profiles<0x00d85cf0, 0x00d7d456, 8, 1>();
}
void __cdecl start_bool_profile_bank_00589570() {
  start_bool_profiles<0x00d83530, 0x00d7d456, 8, 8>();
}

void __cdecl start_short_string_profile_bank_00589360() {
  start_profile_bank<SeasonStringProfile<short_string_size>,
                     short_string_table_006ed430, 0x00d7fe20, 0x00d7d455, 6,
                     4>();
}

void __cdecl start_connection_device_name_profiles_005891d0() {
  start_client_string_profiles<0x00d7e0d8, 0x00d7d450, 6, 1>();
}

void __cdecl start_modem_name_profiles_005894e0() {
  start_client_string_profiles<0x00d80560, 0x00d7d456, 8, 4>();
}
void __cdecl start_serial_name_profiles_00589670() {
  start_client_string_profiles<0x00d80028, 0x00d7d456, 8, 0x20>();
}
void __cdecl start_client_entry_name_profiles_00589ba0() {
  start_client_string_profiles<0x00d83990, 0x00d7d453, 50, 0x20>();
}
void __cdecl start_client_entry_address_profiles_00589c30() {
  start_client_string_profiles<0x00d80ba8, 0x00d7d453, 50, 0x40>();
}

void __cdecl start_float_profile_bank_004fdc60() {
  start_profile_bank<FloatProfile, float_table_006ec6e8, 0x00b6dee8, 0x00b6e4ca,
                     15, 1>();
}
void __cdecl start_float_profile_bank_004fdce0() {
  start_profile_bank<FloatProfile, float_table_006ec6e8, 0x00b6db90, 0x00b6e4cc,
                     15, 1>();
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
  startup_profiles<season_event_name_profiles_00d65868>(
      event_name_table_006f5804);
}
void __cdecl season_startup_005807d0() {
  startup_profiles<season_short_name_profiles_00d47cc0>(
      event_name_table_006f5804);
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
  startup_profiles<season_session_count_profiles_00d54bb8>(
      integer_table_006eb710);
}
void __cdecl season_startup_00580ae0() {
  startup_profiles<season_session_day_profiles_00d4a098>(
      integer_table_006eb710);
}
void __cdecl season_startup_00580b50() {
  startup_profiles<season_session_hour_profiles_00d55738>(
      integer_table_006eb710);
}
void __cdecl season_startup_00580bc0() {
  startup_profiles<season_session_minute_profiles_00d5e438>(
      integer_table_006eb710);
}

// Server 00581220..005817C9. CRT table callbacks above run before game main.
void __cdecl begin_00581220() {
  for (int event = 0; event != season_event_capacity; ++event)
    format_006c4a91(season_event_labels_00d67b20[event], "Event%d", event + 1);
  for (int session = 0; session != season_session_capacity; ++session) {
    format_006c4a91(season_day_labels_00d67a00[session], "session%dDay",
                    session + 1);
    format_006c4a91(season_hour_labels_00d46e38[session], "session%dHour",
                    session + 1);
    format_006c4a91(season_minute_labels_00d67a98[session], "session%dMinute",
                    session + 1);
  }

  register_string(season_name_profile_00d49e70, season_name_00d67f28,
                  name_section_0074ef3c, "name", "Name of the season");
  register_integer(season_year_profile_00d49e40, season_year_00d68028,
                   year_section_0074ef60, "year", "Year for the season");
  register_integer(season_event_count_profile_00d64cb8,
                   season_event_count_00d6802c, count_section_0074ef94,
                   "numEvents", "Number of events in the season");

  for (int event = 0; event != season_event_capacity; ++event) {
    const char *const section = season_event_labels_00d67b20[event];
    register_string(season_track_profiles_00d5b338[event],
                    season_track_names_00d53298[event], section,
                    "trackDirectory", "Directory for the track data");
    register_string(season_event_name_profiles_00d65868[event],
                    season_event_names_00d5ccb8[event], section, "name",
                    "Name of the event");
    register_string(season_short_name_profiles_00d47cc0[event],
                    season_short_names_00d470c0[event], section, "shortname",
                    "Short Name of the event");
    register_string(season_artwork_profiles_00d51118[event],
                    season_artwork_names_00d4fc98[event], section,
                    "eventArtwork", "Artwork filename of the event (*.stp)");
    register_integer(season_month_profiles_00d64038[event],
                     season_months_00d64bb8[event], section, "month",
                     "Month of the event [1-12]");
    register_integer(season_day_profiles_00d64ce8[event],
                     season_days_00d46ec0[event], section, "day",
                     "Day of the event [1-31]");
    register_integer(season_lap_profiles_00d50598[event],
                     season_laps_00d53a98[event], section, "numberOfLaps",
                     "Number of laps for the race session");
    register_integer(season_grid_profiles_00d5d8b8[event],
                     season_grids_00d46fc0[event], section, "startingGrid",
                     "Starting grid pattern for the race");
    register_integer(season_session_count_profiles_00d54bb8[event],
                     season_session_counts_00d50498[event], section,
                     "numSessions", "Number of sessions in the event");
    for (int session = 0; session != season_session_capacity; ++session) {
      register_integer(season_session_day_profiles_00d4a098[event][session],
                       season_session_days_00d54398[event][session], section,
                       season_day_labels_00d67a00[session],
                       "Number of days after start of event");
      register_integer(season_session_hour_profiles_00d55738[event][session],
                       season_session_hours_00d52a98[event][session], section,
                       season_hour_labels_00d46e38[session],
                       "Hour that the event will start in [0-23]");
      register_integer(season_session_minute_profiles_00d5e438[event][session],
                       season_session_minutes_00d53b98[event][session], section,
                       season_minute_labels_00d67a98[session],
                       "Minute that the event will start at [0-59]");
    }
  }

  for (auto &value : season_reset_values_00d54b98)
    value = 0;
}

} // namespace nr2003::server
