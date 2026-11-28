#include "track_sections.h"
#include "core/server_season_startup.h"
#include "core/task_thread.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts.h"

using FlaggerProfileBase = nr2003::core::SeriesProfileValue;
extern "C" void __fastcall server_season_initialize_005cf7d6(FlaggerProfileBase*, void*,
    std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
extern "C" void __fastcall server_season_uninitialize_005cf7d0(FlaggerProfileBase*, void*);
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);
}
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
using FlaggerProfile = nr2003::server::SeasonStringProfile<256>;
constexpr unsigned max_actions = 20;
constexpr int flagger_file_id = 0x69;

#pragma pack(push, 1)
struct PackedWord { std::uint32_t value; };
#pragma pack(pop)

#if defined(NR2003_SERVER_FOREGROUND)
template <std::uint32_t Address>
constexpr auto* zero_at = nr2003::server::server_zero_state_00760000 + (Address - 0x760000);

constexpr auto profiles = zero_at<0x765be0>;
constexpr auto action_keys = zero_at<0x765958>;
constexpr auto profile_text = zero_at<0x768948>;
constexpr auto left_model_name = zero_at<0x768700>;
constexpr auto right_model_name = zero_at<0x768848>;
constexpr auto start_finish_actions = zero_at<0x7686d8>;
constexpr auto stop_go_actions = zero_at<0x768810>;
constexpr auto pit_actions = zero_at<0x768830>;

char left_key[] = "file_l"; // 0072074C
char right_key[] = "file_r"; // 00720754
const char* volatile file_keys[] = {left_key, right_key}; // 0072075C
char file_section[] = "sf_flagger"; // 00720764
char model_file[] = "flaggers.ini"; // 00720770
char left_extension[] = ".3do"; // 00720780
char right_extension[] = ".3do"; // 00720788
char start_finish_format[] = "action_%d"; // 00720790
char start_finish_section[] = "sf_flagger"; // 0072079C
char start_finish_file[] = "flaggers.ini"; // 007207A8
char stop_go_format[] = "action_%d"; // 007207C0
char stop_go_section[] = "stop_go_man"; // 007207CC
char stop_go_file[] = "flaggers.ini"; // 007207D8
char pit_format[] = "action_%d"; // 007207F0
char pit_section[] = "pit_flagger"; // 007207FC
char pit_file[] = "flaggers.ini"; // 00720808
constexpr const char* start_finish_pair = nullptr;
constexpr const char* stop_go_pair = nullptr;
constexpr const char* pit_pair = nullptr;
constexpr auto format_action = nr2003::server::format_006c4a91;
#else
constexpr auto profiles = track_section_view_00766b70;
constexpr auto action_keys = track_section_view_007668e8;
constexpr auto profile_text = track_section_view_007698d8;
constexpr auto left_model_name = track_section_view_00769690;
constexpr auto right_model_name = track_section_view_007697d8;
constexpr auto start_finish_actions = track_section_view_00769668;
constexpr auto stop_go_actions = track_section_view_007697a0;
constexpr auto pit_actions = track_section_view_007697c0;

auto* const file_keys = reinterpret_cast<const char* const volatile*>(track_section_view_0072175c);
const auto* const file_section = reinterpret_cast<const char*>(track_section_view_00721764);
const auto* const model_file = reinterpret_cast<const char*>(track_section_view_00721770);
const auto* const left_extension = reinterpret_cast<const char*>(track_section_view_00721780);
const auto* const right_extension = reinterpret_cast<const char*>(track_section_view_00721788);
const auto* const start_finish_format = reinterpret_cast<const char*>(track_section_view_00721790);
const auto* const start_finish_section = reinterpret_cast<const char*>(track_section_view_0072179c);
const auto* const start_finish_file = reinterpret_cast<const char*>(track_section_view_007217a8);
const auto* const start_finish_pair = reinterpret_cast<const char*>(track_section_view_007217b8);
const auto* const stop_go_format = reinterpret_cast<const char*>(track_section_view_007217c0);
const auto* const stop_go_section = reinterpret_cast<const char*>(track_section_view_007217cc);
const auto* const stop_go_file = reinterpret_cast<const char*>(track_section_view_007217d8);
const auto* const stop_go_pair = reinterpret_cast<const char*>(track_section_view_007217e8);
const auto* const pit_format = reinterpret_cast<const char*>(track_section_view_007217f0);
const auto* const pit_section = reinterpret_cast<const char*>(track_section_view_007217fc);
const auto* const pit_file = reinterpret_cast<const char*>(track_section_view_00721808);
const auto* const pit_pair = reinterpret_cast<const char*>(track_section_view_00721818);
constexpr auto format_action = nr2003::core::format_006c4f81;
#endif

FlaggerProfile& profile_at(unsigned index) {
    return *reinterpret_cast<FlaggerProfile*>(profiles + index * sizeof(FlaggerProfile));
}

char* text_at(unsigned index) {
    return reinterpret_cast<char*>(profile_text + index * sizeof(FlaggerProfile::default_value));
}

void register_profile(unsigned index, const char* section, const char* key) {
    auto& profile = profile_at(index);
#if defined(NR2003_SERVER_FOREGROUND)
    server_season_initialize_005cf7d6(&profile.value, nullptr, flagger_file_id, section, key, nullptr, 2, 2);
#else
    profile.value.initialize_005cfcc6(flagger_file_id, section, key, nullptr, 2, 2);
#endif
    profile.destination = text_at(index);
    nr2003::core::copy_n_006c4b00(profile.default_value, profile.destination, sizeof(profile.default_value));
    nr2003::core::copy_n_006c4b00(profile.current_value, profile.default_value, sizeof(profile.current_value));
}

bool load_registered_profiles(const char* file, unsigned count) {
#if defined(NR2003_SERVER_FOREGROUND)
    const auto loaded = static_cast<int>(::ProfileManager::Load(flagger_file_id, file));
#else
    const auto loaded = nr2003::core::load_profile_005cfd26(flagger_file_id, file);
#endif
    for (unsigned i = 0; i < count; ++i) {
#if defined(NR2003_SERVER_FOREGROUND)
        server_season_uninitialize_005cf7d0(&profile_at(i).value, nullptr);
#else
        profile_at(i).value.uninitialize_005cfcc0();
#endif
    }
    return loaded != 0;
}

void copy_name(const volatile std::uint8_t* source, volatile std::uint8_t* destination) {
    std::uint8_t value;
    do { value = *source++; *destination++ = value; } while (value != 0);
}

void copy_model_name(unsigned index, const char* extension, std::uint8_t* destination) {
    auto* const text = reinterpret_cast<volatile std::uint8_t*>(text_at(index));
    if (!*text) return;
    auto* end = text;
    while (*end) ++end;
    reinterpret_cast<volatile PackedWord*>(end)->value =
        reinterpret_cast<const volatile PackedWord*>(extension)->value;
    end[4] = static_cast<std::uint8_t>(static_cast<const volatile char*>(extension)[4]);
    copy_name(text, destination);
}

bool load_flagger_actions(const char* section, const char* key_format, const char* file) {
    clear_flagger_profile_buffer_004126a0();
    for (unsigned i = 0; i < max_actions; ++i) {
        auto* const key = reinterpret_cast<char*>(action_keys + i * 0x20);
        format_action(key, key_format, static_cast<int>(i));
        register_profile(i, section, key);
    }
    return load_registered_profiles(file, max_actions);
}

bool read_action(unsigned index, [[maybe_unused]] const char* format, std::int32_t& first, std::int32_t& second) {
#if defined(NR2003_SERVER_FOREGROUND)
    return nr2003::server::scan_track_profile_integer_pair(text_at(index), first, second);
#else
    return nr2003::core::scan_006c4ac9(text_at(index), format, &first, &second) == 2;
#endif
}

void save_action_pairs(const char* format, std::uint8_t* output, unsigned count) {
    auto* const pairs = reinterpret_cast<volatile std::int32_t*>(output);
    for (unsigned i = 0; i < max_actions; ++i) {
        std::int32_t first, second;
        if (!read_action(i, format, first, second)) break;
        if (i < count) {
            pairs[2 * i] = first;
            pairs[2 * i + 1] = second;
        }
    }
}
}

// Main and Server 004126A0: clear all 20 text rows.
void __cdecl clear_flagger_profile_buffer_004126a0() {
    auto* const words = reinterpret_cast<volatile std::uint32_t*>(profile_text);
    for (unsigned i = 0; i < 0x500; ++i) words[i] = 0;
}

// Main and Server 004126C0: load model names before action ranges.
std::uint8_t __cdecl load_start_finish_flagger_profile_004126c0() {
    clear_flagger_profile_buffer_004126a0();
    for (unsigned i = 0; i < 2; ++i) register_profile(i, file_section, file_keys[i]);
    if (!load_registered_profiles(model_file, 2)) return 0;
    copy_model_name(0, left_extension, left_model_name);
    copy_model_name(1, right_extension, right_model_name);
    if (!*static_cast<volatile std::uint8_t*>(left_model_name) &&
        !*static_cast<volatile std::uint8_t*>(right_model_name)) return 1;

    if (!load_flagger_actions(start_finish_section, start_finish_format, start_finish_file)) return 0;
    auto* const actions = reinterpret_cast<volatile std::int32_t*>(start_finish_actions);
    for (unsigned i = 0; i < max_actions; ++i) {
        std::int32_t first, second;
        if (!read_action(i, start_finish_pair, first, second)) break;
        switch (i) {
            case 0: actions[0] = first; break;
            case 1: actions[1] = second; break;
            case 2: actions[2] = first; actions[3] = second; break;
            case 9: actions[4] = first; actions[5] = second; break;
        }
    }
    return 1;
}

// Main and Server 00412930.
std::uint8_t __cdecl load_stop_go_flagger_profile_00412930() {
    if (!load_flagger_actions(stop_go_section, stop_go_format, stop_go_file)) return 0;
    save_action_pairs(stop_go_pair, stop_go_actions, 4);
    return 1;
}

// Main and Server 00412AA0.
std::uint8_t __cdecl load_pit_flagger_profile_00412aa0() {
    if (!load_flagger_actions(pit_section, pit_format, pit_file)) return 0;
    save_action_pairs(pit_pair, pit_actions, 3);
    return 1;
}

// Main and Server 00412BE0.
std::uint8_t __cdecl initialize_flagger_profiles_00412be0() {
    return load_start_finish_flagger_profile_004126c0() &&
           load_stop_go_flagger_profile_00412930() &&
           load_pit_flagger_profile_00412aa0();
}

// Main and Server 00412C10.
std::uint32_t __cdecl copy_flagger_model_name_00412c10(std::int32_t kind, char* output) {
    if (kind == 1) copy_name(left_model_name, reinterpret_cast<std::uint8_t*>(output));
    else if (kind == 2) copy_name(right_model_name, reinterpret_cast<std::uint8_t*>(output));
    return 1;
}
}
