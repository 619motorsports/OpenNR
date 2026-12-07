#include "../platform/msvc_alias.h"
#define NR_CSTRING_DEFINITIONS
#include "core/profile_cstring_exports.h"
#undef NR_CSTRING_DEFINITIONS
#include "core/crt_startup.h"
#include "core/crt_strings.h"
#include "core/task_thread.h"
#include "runtime/rts_startup.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(__clang__) || !defined(_M_IX86))
#error Use Clang i386 for the native thiscall entries and COFF symbol names.
#endif

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
extern "C" void __fastcall
server_season_initialize_005cf7d6(nr2003::core::SeriesProfileValue *, void *,
                                  int, const char *, const char *, const char *,
                                  int, int);
extern "C" void __fastcall
server_construct_profile_005cf812(nr2003::core::SeriesProfileValue *, void *,
                                  int, const char *, const char *, const char *,
                                  int, int);
extern "C" void __fastcall
server_season_uninitialize_005cf7d0(nr2003::core::SeriesProfileValue *, void *);
extern "C" void __fastcall
server_season_destroy_005cf7e2(nr2003::core::SeriesProfileValue *, void *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_season_initialize_005cf7d6@32=?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_construct_profile_005cf812@32=??0ProfileValue@@QAE@HQBD00W4SaveOption@0@1@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_season_uninitialize_005cf7d0@8=?Uninitialize@ProfileValue@@UAEXXZ")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_season_destroy_005cf7e2@8=??1ProfileValue@@UAE@XZ")
namespace nr2003::server {
const void *startup_name_methods();
const void *startup_long_name_methods();
const void *startup_race_name_methods_006f1418();
const void *startup_short_string_methods_006ed430();
const void *startup_event_name_methods_006f5804();
const void *track_ini_profile_methods_006eea4c();
const void *startup_inner_loop_methods_006ec758();
const void *network_string_methods_006ee534();
const void *network_string_methods_006eff88();
const void *network_string_methods_006eff54();
void __fastcall found_in_file_00401170(core::SeriesProfileValue *, void *,
                                       std::uint8_t);
void __fastcall found_on_command_line_00401180(core::SeriesProfileValue *,
                                               void *, std::uint8_t);
extern const std::uint16_t *volatile crt_ctype_0075c2c0;
extern volatile std::int32_t crt_character_width_0075c4cc;
int __cdecl crt_classify_006cb68b(int, int);
} // namespace nr2003::server
#else
#include "core/season_lifetime.h"
#include "network/discovery_target_profile.h"
#include "physics/track_model_group_profile.h"
namespace nr2003::core {
const void *startup_race_name_methods_006f2418();
const void *startup_short_string_methods_006ee430();
const void *network_string_methods_006ef534();
const void *network_string_methods_006f0f88();
const void *network_string_methods_006f0f54();
SeriesProfileValue *__fastcall
construct_profile_005cfd02(SeriesProfileValue *, void *, int, const char *,
                           const char *, const char *, int, int);
} // namespace nr2003::core
extern "C" void __fastcall
season_base_initialize(nr2003::core::SeriesProfileValue *, void *, int,
                       const char *, const char *, const char *, int, int);
extern "C" void __fastcall
season_base_uninitialize(nr2003::core::SeriesProfileValue *, void *);
extern "C" void __fastcall
season_base_found_file(nr2003::core::SeriesProfileValue *, void *,
                       std::uint8_t);
extern "C" void __fastcall
season_base_found_command(nr2003::core::SeriesProfileValue *, void *,
                          std::uint8_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@season_base_initialize@32=?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@season_base_uninitialize@8=?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@season_base_found_file@12=?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@season_base_found_command@12=?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#endif

namespace nr2003::core {
namespace {
using Word = std::uint32_t;

template <std::size_t Width>
void copy_defaults(BoundedStringProfile<Width> *profile, char *output) {
  copy_n_006c4b00(profile->default_value, output, Width);
  copy_n_006c4b00(profile->current_value, profile->default_value, Width);
}

bool is_profile_space(int character) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  if (server::crt_character_width_0075c4cc > 1)
    return server::crt_classify_006cb68b(character, 8) != 0;
  const auto cell =
      reinterpret_cast<std::uintptr_t>(server::crt_ctype_0075c2c0) +
      static_cast<std::uint32_t>(character) * 2u;
  return (*reinterpret_cast<const volatile std::uint8_t *>(cell) & 8) != 0;
#else
  return is_space_006c4cd1(character) != 0;
#endif
}

void initialize_base(SeriesProfileValue *value, int file, const char *section,
                     const char *key, const char *description, int save,
                     int save_default) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  server_season_initialize_005cf7d6(value, nullptr, file, section, key,
                                    description, save, save_default);
#else
  value->initialize_005cfcc6(file, section, key, description, save,
                             save_default);
#endif
}

void construct_base(SeriesProfileValue *value, int file, const char *section,
                    const char *key, const char *description, int save,
                    int save_default) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  server_construct_profile_005cf812(value, nullptr, file, section, key,
                                    description, save, save_default);
#else
  construct_profile_005cfd02(value, nullptr, file, section, key, description,
                             save, save_default);
#endif
}

void install_table(SeriesProfileValue &value, const void *table) {
  static_cast<void **volatile &>(value.table) =
      static_cast<void **>(const_cast<void *>(table));
}

// These are the tables already installed by the corresponding startup paths.
// In particular, no export constructor may install a second copy of a table.
const void *table_32() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return server::startup_name_methods();
#else
  return name_profile_table_006ef59c;
#endif
}

const void *table_256() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return server::startup_long_name_methods();
#else
  return season_name_profile_table_006ec8a4;
#endif
}

const void *table_257() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return server::startup_race_name_methods_006f1418();
#else
  return startup_race_name_methods_006f2418();
#endif
}
} // namespace

// Separate COFF providers preserve image-local EAT and vtable identity.
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define CSTRING_PREFIX NR_CSTRING_SERVER
#define CSTRING_METHOD ServerCStringImplementation
#else
#define CSTRING_PREFIX NR_CSTRING_MAIN
#define CSTRING_METHOD MainCStringImplementation
#endif
#define STRING_METHODS(width)                                                  \
  using String##width = BoundedStringProfile<width>;                           \
  NR_ASSERT_LAYOUT_32((sizeof(String##width) == 0x26 + 2 * width), "");                    \
  NR_ASSERT_LAYOUT_32((offsetof(String##width, destination) == 0x22), "");                 \
  NR_ASSERT_LAYOUT_32((offsetof(String##width, current_value) == 0x26 + width), "");       \
  const char *__thiscall CSTRING_METHOD<width>::live(String##width *profile,   \
                                                     char *, Word) {           \
    return profile->destination;                                               \
  }                                                                            \
  const char *__thiscall CSTRING_METHOD<width>::saved(String##width *profile,  \
                                                      char *, Word) {          \
    return profile->default_value;                                             \
  }                                                                            \
  const char *__thiscall CSTRING_METHOD<width>::parsed(String##width *profile, \
                                                       char *, Word) {         \
    return profile->current_value;                                             \
  }                                                                            \
  Word __thiscall CSTRING_METHOD<width>::equals(String##width *profile) {      \
    return compare_n_006c4fe0(profile->destination, profile->default_value,    \
                              width) == 0;                                     \
  }                                                                            \
  void __thiscall CSTRING_METHOD<width>::reset(String##width *profile) {       \
    copy_n_006c4b00(profile->default_value, profile->destination, width);      \
  }                                                                            \
  void __thiscall CSTRING_METHOD<width>::restore(String##width *profile) {     \
    copy_n_006c4b00(profile->destination, profile->default_value, width);      \
  }                                                                            \
  __declspec(noinline) void __thiscall CSTRING_METHOD<width>::set(             \
      String##width *profile, char *input, Word) {                             \
    const auto *homes =                                                        \
        static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()); \
    auto *output = profile->destination;                                       \
    copy_profile_string(output, input, width, is_profile_space,                \
                        copy_n_006c4b00);                                      \
    if (homes[2 * sizeof(Word)] != 0) {                                        \
      if constexpr (width == 48)                                               \
        output = static_cast<volatile String##width *>(profile)->destination;  \
      copy_n_006c4b00(profile->current_value, output, width);                  \
    }                                                                          \
  }                                                                            \
  __declspec(noinline) void __thiscall CSTRING_METHOD<width>::initialize(      \
      String##width *profile, int file, const char *section, const char *key,  \
      const char *description, char *, int save, int save_default) {           \
    auto *homes =                                                              \
        static_cast<char *const volatile *>(_AddressOfReturnAddress()) + 1;    \
    initialize_base(&profile->value, file, section, key, description, save,    \
                    save_default);                                             \
    auto *output = homes[4];                                                   \
    profile->destination = output;                                             \
    copy_defaults(profile, output);                                            \
  }

STRING_METHODS(8)
STRING_METHODS(16)
STRING_METHODS(20)
STRING_METHODS(24)
STRING_METHODS(32)
STRING_METHODS(36)
STRING_METHODS(48)
STRING_METHODS(52)
STRING_METHODS(64)
STRING_METHODS(68)
STRING_METHODS(80)
STRING_METHODS(81)
STRING_METHODS(96)
STRING_METHODS(128)
STRING_METHODS(256)
STRING_METHODS(257)
STRING_METHODS(1029)

#undef STRING_METHODS

namespace {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
constexpr auto base_initialize = server_season_initialize_005cf7d6;
constexpr auto base_uninitialize = server_season_uninitialize_005cf7d0;
constexpr auto base_found_file = server::found_in_file_00401170;
constexpr auto base_found_command = server::found_on_command_line_00401180;
#else
constexpr auto base_initialize = season_base_initialize;
constexpr auto base_uninitialize = season_base_uninitialize;
constexpr auto base_found_file = season_base_found_file;
constexpr auto base_found_command = season_base_found_command;
#endif

// The stock slot calls the base destructor first. The base destructor replaces
// the derived table; only then does this slot consult the caller's delete bit.
template <std::size_t Width>
__declspec(noinline) BoundedStringProfile<Width> *__thiscall
deleting_destructor(BoundedStringProfile<Width> *profile, Word) {
  const auto *homes =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress());
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  server_season_destroy_005cf7e2(&profile->value, nullptr);
#else
  profile->value.destroy_005cfcd2();
#endif
  if ((homes[sizeof(Word)] & 1u) != 0 && profile != nullptr)
    ::_memFree(profile);
  return profile;
}

template <class Profile> struct StringTable {
  using Repr = const char *(__thiscall *)(Profile *, char *, Word);
  Profile *(__thiscall *destroy)(Profile *, Word);
  decltype(+base_initialize) initialize_base;
  decltype(+base_uninitialize) uninitialize;
  void(__thiscall *set)(Profile *, char *, Word);
  void(__thiscall *restore)(Profile *);
  Word(__thiscall *equals)(Profile *);
  Repr live, saved, parsed;
  decltype(+base_found_file) found_file;
  decltype(+base_found_command) found_command;
  void(__thiscall *initialize)(Profile *, int, const char *, const char *,
                               const char *, char *, int, int);
  void(__thiscall *reset)(Profile *);
};

// No other source owns these tables. Keep the image-specific stock table and
// slot-zero addresses here, in Main/Server order.
#define STRING_TABLE(width)                                                    \
  NR_ASSERT_LAYOUT_32((sizeof(StringTable<String##width>) == 0x34), "");                   \
  constexpr StringTable<String##width> native_table_##width = {                \
      deleting_destructor<width>,                                              \
      base_initialize,                                                         \
      base_uninitialize,                                                       \
      CSTRING_METHOD<width>::set,                                              \
      CSTRING_METHOD<width>::restore,                                          \
      CSTRING_METHOD<width>::equals,                                           \
      CSTRING_METHOD<width>::live,                                             \
      CSTRING_METHOD<width>::saved,                                            \
      CSTRING_METHOD<width>::parsed,                                           \
      base_found_file,                                                         \
      base_found_command,                                                      \
      CSTRING_METHOD<width>::initialize,                                       \
      CSTRING_METHOD<width>::reset};
STRING_TABLE(8)    // 006F3F2C/006F2F2C, 004FFB10/004FF620
STRING_TABLE(20)   // 006EF568/006EE568, 004460E0/004460E0
STRING_TABLE(36)   // 006F3EF8/006F2EF8, 004FFAE0/004FF5F0
STRING_TABLE(80)   // 006EE3CC/006ED3CC, 00426CE0/00426CE0
STRING_TABLE(81)   // 006F69D8/006F59D8, 005912F0/00590E00
STRING_TABLE(96)   // 006F036C/006EF36C, 004722C0/00472290
STRING_TABLE(1029) // 006F0D3C/006EFD3C, 00489840/00489820
#undef STRING_TABLE
} // namespace

// The default roots inline only the base's selective clear, not registration.
// In both forms the published table owns the scalar deleting destructor slot.
#define STRING_DEFAULT_CTOR(width, table)                                      \
  String##width *__thiscall default_construct_##width(                         \
      String##width *) NR_MSVC_ALIAS(CSTRING_PREFIX                                  \
                               "??0" NR_CSTRING_CLASS(width) "QAE@XZ");        \
  String##width *__thiscall default_construct_##width(                         \
      String##width *profile) {                                                \
    clear_profile_startup_fields(                                              \
        *reinterpret_cast<ProfileStartupWords *>(&profile->value));            \
    install_table(profile->value, table);                                      \
    return profile;                                                            \
  }
#define STRING_CONFIGURED_CTOR(width, table)                                   \
  String##width *__thiscall construct_##width(                                 \
      String##width *, int, const char *, const char *, const char *, char *,  \
      int,                                                                     \
      int) NR_MSVC_ALIAS(CSTRING_PREFIX                                              \
                   "??0" NR_CSTRING_CLASS(                                     \
                       width) "QAE@HQBD00QADW4SaveOption@ProfileValue@@2@Z");  \
  __declspec(noinline) String##width *__thiscall construct_##width(            \
      String##width *profile, int file, const char *section, const char *key,  \
      const char *description, char *, int save, int save_default) {           \
    auto *homes =                                                              \
        static_cast<char *const volatile *>(_AddressOfReturnAddress()) + 1;    \
    construct_base(&profile->value, file, section, key, description, save,     \
                   save_default);                                              \
    auto *output = homes[4];                                                   \
    static_cast<char *volatile &>(profile->destination) = output;              \
    install_table(profile->value, table);                                      \
    copy_defaults(profile, output);                                            \
    return profile;                                                            \
  }

STRING_DEFAULT_CTOR(8, &native_table_8)
STRING_DEFAULT_CTOR(20, &native_table_20)
STRING_CONFIGURED_CTOR(20, &native_table_20)
STRING_DEFAULT_CTOR(36, &native_table_36)
STRING_CONFIGURED_CTOR(80, &native_table_80)
STRING_CONFIGURED_CTOR(81, &native_table_81)
STRING_CONFIGURED_CTOR(96, &native_table_96)
STRING_CONFIGURED_CTOR(1029, &native_table_1029)
STRING_DEFAULT_CTOR(32, table_32())
STRING_CONFIGURED_CTOR(32, table_32())
STRING_DEFAULT_CTOR(256, table_256())
STRING_CONFIGURED_CTOR(256, table_256())
STRING_CONFIGURED_CTOR(257, table_257())

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
STRING_DEFAULT_CTOR(16, server::network_string_methods_006ee534())
STRING_CONFIGURED_CTOR(16, server::network_string_methods_006ee534())
STRING_DEFAULT_CTOR(24, server::startup_short_string_methods_006ed430())
STRING_CONFIGURED_CTOR(24, server::startup_short_string_methods_006ed430())
STRING_DEFAULT_CTOR(48, server::startup_event_name_methods_006f5804())
STRING_CONFIGURED_CTOR(52, server::network_string_methods_006eff88())
STRING_DEFAULT_CTOR(64, server::track_ini_profile_methods_006eea4c())
STRING_CONFIGURED_CTOR(64, server::track_ini_profile_methods_006eea4c())
STRING_CONFIGURED_CTOR(68, server::network_string_methods_006eff54())
STRING_DEFAULT_CTOR(128, server::startup_inner_loop_methods_006ec758())
STRING_CONFIGURED_CTOR(128, server::startup_inner_loop_methods_006ec758())
#else
STRING_DEFAULT_CTOR(16, network_string_methods_006ef534())
STRING_CONFIGURED_CTOR(16, network_string_methods_006ef534())
STRING_DEFAULT_CTOR(24, startup_short_string_methods_006ee430())
STRING_CONFIGURED_CTOR(24, startup_short_string_methods_006ee430())
STRING_CONFIGURED_CTOR(52, network_string_methods_006f0f88())
STRING_CONFIGURED_CTOR(68, network_string_methods_006f0f54())
STRING_DEFAULT_CTOR(48, season_event_profile_table_006f6804)
STRING_DEFAULT_CTOR(64, nr::physics::track_model_profile_table_006efa4c)
STRING_CONFIGURED_CTOR(64, nr::physics::track_model_profile_table_006efa4c)
STRING_DEFAULT_CTOR(128, network::discovery_target_profile_table_006ed758)
STRING_CONFIGURED_CTOR(128, network::discovery_target_profile_table_006ed758)
#endif

#undef STRING_DEFAULT_CTOR
#undef STRING_CONFIGURED_CTOR
} // namespace nr2003::core

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define CAR_INI_IMAGE(main, server) server
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
#else
#define CAR_INI_IMAGE(main, server) main
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

const void *CAR_INI_IMAGE(player_last_name_methods_006ef568,
                          player_last_name_methods_006ee568)() {
  return &core::native_table_20;
}

const void *CAR_INI_IMAGE(network_string_methods_006f69d8,
                         network_string_methods_006f59d8)() {
  return &core::native_table_81;
}

const void *CAR_INI_IMAGE(network_string_methods_006f036c,
                          network_string_methods_006ef36c)() {
  return &core::native_table_96;
}

const void *CAR_INI_IMAGE(network_string_methods_006f0d3c,
                          network_string_methods_006efd3c)() {
  return &core::native_table_1029;
}

namespace {
constexpr auto &car_ini_state =
    CAR_INI_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
constexpr auto car_ini_base = CAR_INI_IMAGE(0x00761000u, 0x00760000u);
constexpr auto register_car_ini_exit =
    CAR_INI_IMAGE(register_exit_006c4f40, register_exit_006c4a50);

template <std::uintptr_t Record, std::uintptr_t Guard, std::uint8_t Bit>
struct CarIniProfileStartup {
  NR_ASSERT_LAYOUT_32((Record >= car_ini_base &&
                Record - car_ini_base + sizeof(core::ProfileStartupWords) <=
                    sizeof(car_ini_state)), "");
  NR_ASSERT_LAYOUT_32((Guard >= car_ini_base &&
                Guard - car_ini_base < sizeof(car_ini_state)), "");

  static std::int32_t start(const void *table) {
    auto &fields = *reinterpret_cast<core::ProfileStartupWords *>(record());
    fields.table = table;
    core::clear_profile_startup_fields(fields);
    return register_car_ini_exit(finish);
  }

private:
  static std::uint8_t *record() {
    return car_ini_state + (Record - car_ini_base);
  }

  static void __cdecl finish() {
    auto &guard = static_cast<volatile std::uint8_t &>(
        car_ini_state[Guard - car_ini_base]);
    const auto prior = guard;
    if (prior & Bit)
      return;
    guard = prior | Bit;
    auto *profile = reinterpret_cast<core::SeriesProfileValue *>(record());
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    server_season_destroy_005cf7e2(profile, nullptr);
#else
    profile->destroy_005cfcd2();
#endif
  }
};
} // namespace

// Main/Server CRT 2016–2018 and 2024 publish the table before the six clears.
std::int32_t __cdecl CAR_INI_IMAGE(cpp_initializer_004fdce0,
                                   cpp_initializer_004fd7f0)() {
  return CarIniProfileStartup<CAR_INI_IMAGE(0x00b6ee28, 0x00b6de98),
                              CAR_INI_IMAGE(0x00b6f455, 0x00b6e4c5), 1>::
      start(CAR_INI_IMAGE(network_string_methods_006ef534(),
                          network_string_methods_006ee534()));
}

std::int32_t __cdecl CAR_INI_IMAGE(cpp_initializer_004fdd50,
                                   cpp_initializer_004fd860)() {
  return CarIniProfileStartup<CAR_INI_IMAGE(0x00b6edd8, 0x00b6de48),
                              CAR_INI_IMAGE(0x00b6f454, 0x00b6e4c4),
                              1>::start(&core::native_table_20);
}

std::int32_t __cdecl CAR_INI_IMAGE(cpp_initializer_004fddc0,
                                   cpp_initializer_004fd8d0)() {
  return CarIniProfileStartup<CAR_INI_IMAGE(0x00b6eaa8, 0x00b6db18),
                              CAR_INI_IMAGE(0x00b6f458, 0x00b6e4c8),
                              1>::start(&core::native_table_36);
}

std::int32_t __cdecl CAR_INI_IMAGE(cpp_initializer_004fe060,
                                   cpp_initializer_004fdb70)() {
  return CarIniProfileStartup<CAR_INI_IMAGE(0x00b6ea70, 0x00b6dae0),
                              CAR_INI_IMAGE(0x00b6f459, 0x00b6e4c9),
                              2>::start(&core::native_table_8);
}
}
#undef CAR_INI_IMAGE
