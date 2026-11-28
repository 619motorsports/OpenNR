#include "coefficient_loader.h"
#include "ai_coefficient_strings.h"
#include "core/profile_series.h"
#include "core/series_flag.h"
#include "core/series_selection.h"
#include "core/crt_startup.h"
#include "core/x87_trig.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/season_profile_fields.h"
#include "profile_dependencies.h"
#include "runtime/rts.h"
#include "track_material_profile.h"

using nr2003::core::SeriesProfileValue;
extern "C" {
void __fastcall server_season_initialize_005cf7d6(SeriesProfileValue*, void*, std::int32_t,
    const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall server_season_uninitialize_005cf7d0(SeriesProfileValue*, void*);
void __fastcall server_season_destroy_005cf7e2(SeriesProfileValue*, void*);
}
#endif

#pragma STDC FENV_ACCESS ON

namespace nr::physics {

using namespace nr2003::core;

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 00402A20 uses an ordered x87 comparison.
bool __thiscall PhysicsFloatProfile::equals_default_00402a20() {
    return binding_equal_float(*destination, default_value);
}
#endif


namespace {
#pragma pack(push, 1)
struct FloatProfileInitializationWord {
    volatile std::uint32_t value;
};
#pragma pack(pop)
static_assert(sizeof(FloatProfileInitializationWord) == 4);
static_assert(alignof(FloatProfileInitializationWord) == 1);

__forceinline long double read_profile_default(const volatile float& cell) {
    long double value;
    __asm__ volatile("flds %1" : "=t"(value) : "m"(cell) : "memory");
    return value;
}

__forceinline void store_profile_default(PhysicsFloatProfile& profile, long double value) {
    __asm__ volatile("fsts %0; fstps %1"
                     : "=m"(profile.default_value), "=m"(profile.current_value) : "t"(value) : "st", "memory");
}

#if !defined(NR2003_SERVER_FOREGROUND)
void initialize_float_profiles(PhysicsFloatProfile (&profiles)[144]) {
    auto cursor = reinterpret_cast<std::uintptr_t>(profiles);
    for (unsigned remaining = 144; remaining != 0; --remaining) {
        reinterpret_cast<FloatProfileInitializationWord*>(cursor + 8)->value = 0;
        reinterpret_cast<FloatProfileInitializationWord*>(cursor + 0xc)->value = 0;
        reinterpret_cast<FloatProfileInitializationWord*>(cursor + 0x10)->value = 0;
        *reinterpret_cast<volatile std::uint8_t*>(cursor + 0x1c) = 0;
        *reinterpret_cast<volatile std::uint8_t*>(cursor + 0x1d) = 0;
        reinterpret_cast<FloatProfileInitializationWord*>(cursor + 0x1e)->value = 0;
        reinterpret_cast<FloatProfileInitializationWord*>(cursor)->value =
            reinterpret_cast<std::uintptr_t>(float_profile_table_006ed6e8);
        cursor += sizeof(PhysicsFloatProfile);
    }
}

void destroy_float_profiles(PhysicsFloatProfile (&profiles)[144]) {
    auto cursor = reinterpret_cast<std::uintptr_t>(profiles) + sizeof(profiles);
    for (unsigned remaining = 144; remaining != 0; --remaining) {
        cursor -= sizeof(PhysicsFloatProfile);
        reinterpret_cast<SeriesProfileValue*>(cursor)->destroy_005cfcd2();
    }
}
#endif
}

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 0050EC60..0050EC8A, 43 original bytes.
void __cdecl initialize_general_profiles_0050ec60() {
    initialize_float_profiles(general_profiles_00b91618);
}

// Main 0050ECA0..0050ECBB, 28 original bytes.
void __cdecl destroy_general_profiles_0050eca0() {
    destroy_float_profiles(general_profiles_00b91618);
}

// Main 0050EC90..0050EC9B, 12 original bytes.
std::int32_t __cdecl register_general_profiles_0050ec90() {
    return register_exit_006c4f40(destroy_general_profiles_0050eca0);
}

// Main 0050EC50..0050EC59, 10 original bytes.
std::int32_t __cdecl start_general_profiles_0050ec50() {
    initialize_general_profiles_0050ec60();
    return register_general_profiles_0050ec90();
}

// Main 0050ECD0..0050ECFA, 43 original bytes.
void __cdecl initialize_track_profiles_0050ecd0() {
    initialize_float_profiles(track_profiles_00b8fbf8);
}

// Main 0050ED10..0050ED2B, 28 original bytes.
void __cdecl destroy_track_profiles_0050ed10() {
    destroy_float_profiles(track_profiles_00b8fbf8);
}

// Main 0050ED00..0050ED0B, 12 original bytes.
std::int32_t __cdecl register_track_profiles_0050ed00() {
    return register_exit_006c4f40(destroy_track_profiles_0050ed10);
}

// Main 0050ECC0..0050ECC9, 10 original bytes.
std::int32_t __cdecl start_track_profiles_0050ecc0() {
    initialize_track_profiles_0050ecd0();
    return register_track_profiles_0050ed00();
}
#endif


namespace {
template<class Image>
void load_ai_coefficients(const char* track, CoefficientRecord (&records)[144],
                          PhysicsFloatProfile (&general_profiles)[144],
                          PhysicsFloatProfile (&track_profiles)[144],
                          std::uint8_t (&track_enabled)[144], float (&track_overrides)[144],
                          char (&track_section)[64]) {
    constexpr std::uint32_t unset_override = 0xcceb79a3;
    auto& override_words = reinterpret_cast<volatile std::uint32_t (&)[144]>(track_overrides);

    auto* end = track_section;
    for (const auto* prefix = Image::prefix; (*end = *prefix) != '\0'; ++end, ++prefix) {}
    for (const auto* category = Image::category_name(-1); (*end = *category) != '\0'; ++end, ++category) {}

    for (std::size_t i = 0; i != 144; ++i) {
        auto& record = static_cast<volatile CoefficientRecord&>(records[i]);
        auto& general = general_profiles[i];
        Image::initialize(general.base, record.file_id, record.section, record.key, record.description);
        const auto default_value = read_profile_default(record.value);
        const char* section = record.section;
        store_profile_default(general, default_value);
        static_cast<float* volatile&>(general.destination) = const_cast<float*>(&record.value);

        if (Image::compare(Image::section, section) != 0) {
            track_enabled[i] = 0;
            continue;
        }

        const auto description = record.description;
        const auto key = record.key;
        const auto file_id = record.file_id;
        auto& profile = track_profiles[i];
        auto& override_value = static_cast<volatile float&>(track_overrides[i]);
        track_enabled[i] = 1;
        override_words[i] = unset_override;
        Image::initialize(profile.base, file_id, track_section, key, description);
        const auto track_default = read_profile_default(override_value);
        static_cast<float* volatile&>(profile.destination) = const_cast<float*>(&override_value);
        store_profile_default(profile, track_default);
    }

    Image::change_directory(Image::home_directory());
    Image::load(0x42, Image::general_file);
    Image::load_category();
    Image::change_directory(Image::tracks);
    Image::change_directory(track);
    Image::load(0x45, Image::track_file);

    for (std::size_t i = 0; i != 144; ++i) {
        if (track_enabled[i]) {
            const auto value = override_words[i];
            if (value != unset_override)
                reinterpret_cast<volatile std::uint32_t&>(records[i].value) = value;
            Image::uninitialize(track_profiles[i].base);
        }
        Image::uninitialize(general_profiles[i].base);
    }
    Image::load_pit_lane();
}
}

#if !defined(NR2003_SERVER_FOREGROUND)
namespace {
struct MainCoefficientImage {
    static constexpr auto& prefix = ai_track_prefix_0074b84c;
    static constexpr auto& section = ai_track_section_0074b858;
    static constexpr auto& general_file = ai_profile_filename_0074b864;
    static constexpr auto& tracks = ai_tracks_directory_0074b870;
    static constexpr auto& track_file = ai_track_filename_0074b878;
    static constexpr auto category_name = series_category_name_0056c0f0;
    static constexpr auto compare = compare_strings_006c6530;
    static constexpr auto change_directory = file_change_directory_005cfd14;
    static constexpr auto home_directory = file_home_directory_005cfd1a;
    static constexpr auto load = load_profile_005cfd26;
    static constexpr auto load_category = load_category_coefficients_00529b90;
    static constexpr auto load_pit_lane = initialize_pit_lane_profiles_004ffe10;
    static void initialize(SeriesProfileValue& profile, std::int32_t file, const char* section_name,
                           const char* key, const char* description) {
        profile.initialize_005cfcc6(file, section_name, key, description, 2, 2);
    }
    static void uninitialize(SeriesProfileValue& profile) { profile.uninitialize_005cfcc0(); }
};
}

// Main 0050EE70.
void __cdecl load_ai_coefficients_0050ee70(const char* track) {
    load_ai_coefficients<MainCoefficientImage>(track, coefficient_records_0074aa70,
        general_profiles_00b91618, track_profiles_00b8fbf8, track_enabled_00b8fb20,
        track_overrides_00b93050, track_section_00b915d8);
}
#endif

}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
const void* startup_float_methods();
std::int32_t __cdecl compare_strings_006c6040(const char*, const char*);
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
std::int32_t __cdecl format_006c4a91(char*, const char*, ...);

namespace {
using nr::physics::PhysicsFloatProfile;

template<std::uintptr_t Address, class T>
T& ai_state() {
    static_assert(Address >= 0x760000 && Address - 0x760000 + sizeof(T) <= sizeof(server_zero_state_00760000));
    return *reinterpret_cast<T*>(server_zero_state_00760000 + (Address - 0x760000));
}

struct ServerCoefficientImage {
    static constexpr char prefix[] = "ai_track_";   // 0074A8B4
    static constexpr char section[] = "ai_track";   // 0074A8C0
    static constexpr char general_file[] = "papy_ai.ini"; // 0074A8CC
    static constexpr char tracks[] = "tracks";      // 0074A8D8
    static constexpr char track_file[] = "track.ini"; // 0074A8E0
    static constexpr auto category_name = series_category_name_0056bc00;
    static constexpr auto compare = compare_strings_006c6040;
    static void change_directory(const char* name) { ::fileChDir(name); }
    static const char* home_directory() { return ::fileGetHomeDir(); }
    static void load(std::int32_t id, const char* name) { ::ProfileManager::Load(id, name); }
    static constexpr auto load_category = load_category_coefficients_005296a0;
    static constexpr auto load_pit_lane = initialize_pit_lane_profiles_004ff920;
    static void initialize(SeriesProfileValue& profile, std::int32_t file, const char* section_name,
                           const char* key, const char* description) {
        server_season_initialize_005cf7d6(&profile, nullptr, file, section_name, key, description, 2, 2);
    }
    static void uninitialize(SeriesProfileValue& profile) {
        server_season_uninitialize_005cf7d0(&profile, nullptr);
    }
};

void construct_profile(PhysicsFloatProfile& profile, const void* methods) {
    auto& fields = reinterpret_cast<core::ProfileStartupWords&>(profile.base);
    core::clear_profile_startup_fields(fields);
    fields.table = methods;
}

void bind_profile(PhysicsFloatProfile& profile, volatile float& destination) {
    const auto value = nr::physics::read_profile_default(destination);
    static_cast<float* volatile&>(profile.destination) = const_cast<float*>(&destination);
    nr::physics::store_profile_default(profile, value);
}

using PitProfiles = PhysicsFloatProfile[30];

// Server 004FFA20.
void __cdecl destroy_pit_lane_profiles_004ffa20() {
    auto& profiles = ai_state<0x00B6E5D0, PitProfiles>();
    for (unsigned i = 30; i != 0; --i)
        server_season_destroy_005cf7e2(&profiles[i - 1].base, nullptr);
}
}

// Server 005296A0. Two temporary profiles per class, before track overrides.
void __cdecl load_category_coefficients_005296a0() {
    alignas(4) std::uint8_t slots[2 * sizeof(PhysicsFloatProfile)];
    auto& profiles = *reinterpret_cast<PhysicsFloatProfile (*)[2]>(slots);
    auto& values = ai_state<0x00BD6A50, volatile float[5][2]>();
    const auto* methods = startup_float_methods();
    for (unsigned category = 0; category != 5; ++category) {
        for (auto& profile : profiles) construct_profile(profile, methods);
        for (unsigned i = 0; i != 2; ++i) {
            const auto& record = static_cast<const volatile nr::physics::CoefficientRecord&>(
                coefficient_records_00749ad8[static_cast<volatile std::int32_t&>(category_coefficient_indices_0074ac7c[i])]);
            const auto* description = record.description;
            const auto* key = record.key;
            const auto value = nr::physics::read_profile_default(record.value);
            const auto* section = static_cast<const char* volatile&>(category_sections_0071d840[category]);
            auto& destination = values[category][i];
            __asm__ volatile("fstps %0" : "=m"(destination) : "t"(value) : "st", "memory");
            ServerCoefficientImage::initialize(profiles[i].base, 0x48, section, key, description);
            bind_profile(profiles[i], destination);
        }
        ::ProfileManager::Load(0x48, "papy_ai.ini"); // 0074AD30
        for (auto& profile : profiles) ServerCoefficientImage::uninitialize(profile.base);
        for (unsigned i = 2; i != 0; --i) server_season_destroy_005cf7e2(&profiles[i - 1].base, nullptr);
    }
}

// Server 004FF920. The bindings persist; track.ini is loaded on every call.
void __cdecl initialize_pit_lane_profiles_004ff920() {
    auto& profiles = ai_state<0x00B6E5D0, PitProfiles>();
    auto& construction = ai_state<0x00B6E4D8, volatile std::uint8_t>();
    const auto flags = construction;
    if ((flags & 1u) == 0) {
        construction = static_cast<std::uint8_t>(flags | 1u);
        const auto* methods = startup_float_methods();
        for (auto& profile : profiles) construct_profile(profile, methods);
        register_exit_006c4a50(destroy_pit_lane_profiles_004ffa20);
    }

    auto& initialized = ai_state<0x00B6EB38, volatile std::uint8_t>();
    if (initialized == 0) {
        auto& sections = ai_state<0x00B6E578, char[2][32]>();
        auto& records = ai_state<0x00B6E4F0, nr::physics::PitLaneRecord[2]>();
        for (int lane = 0; lane != 2; ++lane) {
            auto* section = sections[lane];
            format_006c4a91(section, "pit_lane_%d", lane); // 00747F50
            for (unsigned i = 0; i != 15; ++i) {
                const auto& parameter = static_cast<const volatile nr::physics::CoefficientRecord&>(pit_lane_parameters_00747de8[i]);
                const auto* description = parameter.description;
                const auto* key = parameter.key;
                auto& destination = static_cast<volatile float&>(records[lane].values[i]);
                reinterpret_cast<volatile std::uint32_t&>(destination) =
                    reinterpret_cast<const volatile std::uint32_t&>(parameter.value);
                auto& profile = profiles[lane * 15 + i];
                ServerCoefficientImage::initialize(profile.base, 0x45, section, key, description);
                bind_profile(profile, destination);
            }
        }
        initialized = 1;
    }
    ::ProfileManager::Load(0x45, "track.ini"); // 00747F5C
}

// Server 0050E980. The static profile banks are constructed at CRT startup.
void __cdecl load_ai_coefficients_0050e980(const char* track) {
    nr::physics::load_ai_coefficients<ServerCoefficientImage>(track, coefficient_records_00749ad8,
        ai_state<0x00B90688, PhysicsFloatProfile[144]>(), ai_state<0x00B8EC68, PhysicsFloatProfile[144]>(),
        ai_state<0x00B8EB90, std::uint8_t[144]>(), ai_state<0x00B920C0, float[144]>(),
        ai_state<0x00B90648, char[64]>());
}
}
#endif
