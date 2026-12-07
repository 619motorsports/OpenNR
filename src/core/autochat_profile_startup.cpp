#include "../platform/msvc_alias.h"
#include "crt_startup.h"
#include "season_profile_fields.h"

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#define AUTOCHAT_IMAGE(main, server) server
namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
#else
#define AUTOCHAT_IMAGE(main, server) main
namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
#endif

namespace {
using Profile = nr2003::core::BoundedStringProfile<80>;
using ProfileValue = nr2003::core::SeriesProfileValue;
constexpr auto &zero_state =
    AUTOCHAT_IMAGE(main_zero_state_00761000, server_zero_state_00760000);
constexpr auto zero_base = AUTOCHAT_IMAGE(0x00761000u, 0x00760000u);
constexpr auto messages_home = AUTOCHAT_IMAGE(0x008722d8u, 0x00871348u);
constexpr auto changed_home = AUTOCHAT_IMAGE(0x00872602u, 0x00871672u);
constexpr auto descriptions_home = AUTOCHAT_IMAGE(0x00872614u, 0x00871684u);
constexpr std::size_t message_stride = 81;
constexpr std::size_t message_count = 10;
static_assert(changed_home == messages_home + message_count * message_stride);
NR_ASSERT_LAYOUT_32((descriptions_home - zero_base + message_count <=
              sizeof(zero_state)), "");
NR_ASSERT_LAYOUT_32((sizeof(Profile) == 0xc6 &&
              offsetof(Profile, current_value) == 0x76), "");
} // namespace

// The wrappers inline the configured ProfileCString<80> constructor at
// 00426B10. Use each image's canonical provider, which installs 006EE3CC /
// 006ED3CC.
Profile *__thiscall construct_autochat_profile(
    Profile *, int, const char *, const char *, const char *, char *, int,
    int) NR_MSVC_ALIAS(AUTOCHAT_IMAGE("?nr2003_main_",
                                "?nr2003_server_") "??0?$ProfileCString@$0FA@@@"
                                                   "QAE@HQBD00QADW4SaveOption@"
                                                   "ProfileValue@@2@Z");
void __thiscall
destroy_profile_base(ProfileValue *) NR_MSVC_ALIAS("??1ProfileValue@@UAE@XZ");

struct AutochatProfileName {
  char key[12];
  char section[20];
};
struct AutochatProfileData {
  unsigned char *volatile messages;
  const AutochatProfileName names[message_count];
};
NR_ASSERT_LAYOUT_32((sizeof(AutochatProfileName) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(AutochatProfileData, names) == 4), "");

// The file-backed pointer is a static relocation into the image's zero tail.
AutochatProfileData AUTOCHAT_IMAGE(autochat_profile_data_007220ec,
                                   autochat_profile_data_007210ec){
    zero_state + (messages_home - zero_base),
    {
        {"autochat_01", "Autochat Messages"},
        {"autochat_02", "Autochat Messages"},
        {"autochat_03", "Autochat Messages"},
        {"autochat_04", "Autochat Messages"},
        {"autochat_05", "Autochat Messages"},
        {"autochat_06", "Autochat Messages"},
        {"autochat_07", "Autochat Messages"},
        {"autochat_08", "Autochat Messages"},
        {"autochat_09", "Autochat Messages"},
        {"autochat_10", "Autochat Messages"},
    },
};

namespace {
auto &autochat_data = AUTOCHAT_IMAGE(autochat_profile_data_007220ec,
                                     autochat_profile_data_007210ec);
constexpr auto register_exit = AUTOCHAT_IMAGE(
    nr2003::core::register_exit_006c4f40, register_exit_006c4a50);

template <std::uintptr_t Address> Profile *profile_at() {
  NR_ASSERT_LAYOUT_32((Address >= zero_base &&
                Address - zero_base + sizeof(Profile) <= sizeof(zero_state)), "");
  return reinterpret_cast<Profile *>(zero_state + (Address - zero_base));
}

template <std::uintptr_t Address> void __cdecl destroy_autochat_profile() {
  // The exit callbacks jump straight to the base destructor, not the deleting
  // slot.
  destroy_profile_base(&profile_at<Address>()->value);
}

template <std::size_t Index, std::uintptr_t Address>
void start_autochat_profile() {
  static_assert(Index < message_count);
  auto *const message =
      reinterpret_cast<char *>(autochat_data.messages + Index * message_stride);
  const auto &name = autochat_data.names[Index];
  const auto *const description = reinterpret_cast<const char *>(
      zero_state + (descriptions_home - zero_base) + Index);
  construct_autochat_profile(profile_at<Address>(), 20, name.section, name.key,
                             description, message, 2, 2);
  register_exit(destroy_autochat_profile<Address>);
}

// The message bank itself has a trivial cleanup; the 00426420 callback is one
// RET.
void __cdecl finish_autochat_messages_00426420() {}
} // namespace

void __cdecl initialize_autochat_messages_004263f0() {
  static_cast<volatile unsigned char &>(zero_state[changed_home - zero_base]) =
      0;
  register_exit(finish_autochat_messages_00426420);
}

void __cdecl initialize_autochat_message_01_00426430() {
  start_autochat_profile<0, AUTOCHAT_IMAGE(0x00871ed0u, 0x00870f40u)>();
}
void __cdecl initialize_autochat_message_02_004264c0() {
  start_autochat_profile<1, AUTOCHAT_IMAGE(0x00871f98u, 0x00871008u)>();
}
void __cdecl initialize_autochat_message_03_00426550() {
  start_autochat_profile<2, AUTOCHAT_IMAGE(0x00872060u, 0x008710d0u)>();
}
void __cdecl initialize_autochat_message_04_004265e0() {
  start_autochat_profile<3, AUTOCHAT_IMAGE(0x008721f0u, 0x00871260u)>();
}
void __cdecl initialize_autochat_message_05_00426670() {
  start_autochat_profile<4, AUTOCHAT_IMAGE(0x00871ae8u, 0x00870b58u)>();
}
void __cdecl initialize_autochat_message_06_00426700() {
  start_autochat_profile<5, AUTOCHAT_IMAGE(0x00871bb0u, 0x00870c20u)>();
}
void __cdecl initialize_autochat_message_07_00426790() {
  start_autochat_profile<6, AUTOCHAT_IMAGE(0x00871c78u, 0x00870ce8u)>();
}
void __cdecl initialize_autochat_message_08_00426820() {
  start_autochat_profile<7, AUTOCHAT_IMAGE(0x00871d40u, 0x00870db0u)>();
}
void __cdecl initialize_autochat_message_09_004268b0() {
  start_autochat_profile<8, AUTOCHAT_IMAGE(0x00871e08u, 0x00870e78u)>();
}
void __cdecl initialize_autochat_message_10_00426940() {
  start_autochat_profile<9, AUTOCHAT_IMAGE(0x00872128u, 0x00871198u)>();
}

} // namespace nr2003::core / nr2003::server
#undef AUTOCHAT_IMAGE
