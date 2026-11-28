#include "series_profiles.h"

#include "crt_strings.h"
#include "series_flag.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "../runtime/rts.h"
#else
#include "profile_series.h"
#endif

#include <algorithm>
#include <cstring>

namespace nr2003 {
namespace {

using core::SeriesIntegerProfile;
using core::SeriesProfileValue;
using core::SeriesState;

#if defined(NR2003_SERVER_FOREGROUND)
extern "C" {
void __fastcall server_season_initialize_005cf7d6(SeriesProfileValue*, void*, std::int32_t,
    const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall server_season_uninitialize_005cf7d0(SeriesProfileValue*, void*);
}

const char* home_directory() { return ::fileGetHomeDir(); }
bool change_directory(const char* name) { return static_cast<int>(::fileChDir(name)) != 0; }
bool first_directory(char* name) { return static_cast<int>(::fileFindFirstDir(name, "*")) != 0; }
bool next_directory(char* name) { return static_cast<int>(::fileFindNextDir(name)) != 0; }
void finish_directory() { ::fileFindDone(); }
bool has_series_profile() { return ::fileExists("series.def"); }
bool load_series_profile() { return static_cast<int>(::ProfileManager::Load(0x6e, "series.def")) != 0; }
void initialize_profile(SeriesProfileValue& value, const char* key, const char* description) {
    server_season_initialize_005cf7d6(&value, nullptr, 0x6e, "Series", key, description, 2, 2);
}
void uninitialize_profile(SeriesProfileValue& value) { server_season_uninitialize_005cf7d0(&value, nullptr); }
#else
const char* home_directory() { return core::file_home_directory_005cfd1a(); }
bool change_directory(const char* name) { return core::file_change_directory_005cfd14(name) != 0; }
bool first_directory(char* name) { return core::file_find_first_directory_005cfd3e(name, "*") != 0; }
bool next_directory(char* name) { return core::file_find_next_directory_005cfd38(name) != 0; }
void finish_directory() { core::file_find_done_005cfd32(); }
bool has_series_profile() { return core::file_exists_005cfd74("series.def"); }
bool load_series_profile() { return core::load_profile_005cfd26(0x6e, "series.def") != 0; }
void initialize_profile(SeriesProfileValue& value, const char* key, const char* description) {
    value.initialize_005cfcc6(0x6e, "Series", key, description, 2, 2);
}
void uninitialize_profile(SeriesProfileValue& value) { value.uninitialize_005cfcc0(); }
#endif

// Main 0056BD60 and Server 0056B870 use the same row and profile layout.
template<auto KnownClass>
void load_series_catalog(SeriesState& series_state, SeriesIntegerProfile& category_profile,
                         const char* const* category_names, const char* root) {
    std::memset(series_state.records, 0, sizeof(series_state.records));
    series_state.car_counts[0] = 0;
    series_state.car_counts[1] = 0;
    series_state.car_counts[2] = 0;
    series_state.selected = 0;
    std::fill_n(series_state.class_counts, 32, 0);
    series_state.car_counts[3] = 0;
    series_state.car_entries_address = 0;
    series_state.car_capacity = 0;

    if (!change_directory(home_directory()) || !change_directory(root)) return;
    std::int32_t accepted = 0;
    char name[0x404];
    if (!first_directory(name)) return;
    do {
        if (name[0] != '.' && std::strlen(name) < 0x20 &&
            change_directory(home_directory()) && change_directory("series") &&
            change_directory(name) && has_series_profile()) {
            auto& record = series_state.records[accepted];
            auto& given_name = series_state.name_profile;
            auto& classes = series_state.class_profile;
            initialize_profile(given_name.value, "given_name", "Unlocalized series name");
            given_name.destination = record.given_name;
            core::copy_n_006c4b00(given_name.default_value, record.given_name, 0x20);
            core::copy_n_006c4b00(given_name.current_value, given_name.default_value, 0x20);

            initialize_profile(category_profile.value, "type", "(0=cup, 1=gns, 2=truck)");
            category_profile.default_value = static_cast<std::uint32_t>(series_state.category_value);
            category_profile.destination = reinterpret_cast<std::uint32_t*>(&series_state.category_value);
            category_profile.current_value = static_cast<std::uint32_t>(series_state.category_value);

            initialize_profile(classes.value, "car_classes", "bitwise-or of allowed classes");
            classes.default_value = record.allowed_classes;
            classes.destination = &record.allowed_classes;
            classes.current_value = record.allowed_classes;

            if (load_series_profile() &&
                series_state.category_value >= 0 && series_state.category_value < 4) {
                std::int32_t bit = 31;
                while (bit >= 0) {
                    if ((record.allowed_classes & (std::uint32_t{1} << bit)) != 0 &&
                        !KnownClass(bit)) {
                        break;
                    }
                    --bit;
                }
                if (bit == -1) {
                    record.category = series_state.category_value;
                    std::strcpy(record.directory, name);
                    std::strcpy(record.category_name, category_names[series_state.category_value]);
                    ++accepted;
                }
            }
            uninitialize_profile(given_name.value);
            uninitialize_profile(category_profile.value);
            uninitialize_profile(classes.value);
        }
        if (accepted >= 16) {
            break;
        }
    } while (next_directory(name));
    finish_directory();
    series_state.count = accepted;
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
auto& server_series_state() {
    return *reinterpret_cast<SeriesState*>(server_zero_state_00760000 + (0xc5b350 - 0x760000));
}
auto& server_category_profile() {
    return *reinterpret_cast<SeriesIntegerProfile*>(server_zero_state_00760000 + (0xc5b31c - 0x760000));
}
std::int32_t car_classes_00721328[]{0, 1, 2, 3, 4};
const char* const category_names_0074dde8[]{"cup", "gns", "cts", "pta"};
}

std::int32_t* __cdecl car_classes_004279f0(std::int32_t* count) {
    *count = 5;
    return car_classes_00721328;
}

bool __cdecl known_car_class_00427a00(std::int32_t car_class) {
    for (const auto value : car_classes_00721328) if (value == car_class) return true;
    return false;
}

// Server 0056BC60..0056BC9D.
bool __cdecl allows_class_0056bc60(std::int32_t car_class, std::int32_t index) {
    const volatile auto& state = server_series_state();
    if (index < 0) index = state.selected;
    if (index >= state.count || car_class < 0 || car_class >= 5) return false;
    return (state.records[index].allowed_classes & (1u << car_class)) != 0;
}

// Server 004233C0..004233E3 checks each class against the live series.
std::int32_t __cdecl first_nonzero_class_004233c0() {
    for (std::int32_t car_class = 1; car_class < 5; ++car_class) {
        if (allows_class_0056bc60(car_class, -1)) return car_class;
    }
    return -1;
}

// 0056B850 -> 0056B860, CRT slot 2636.
void __cdecl cpp_initializer_0056b850() {
    auto& state = server_series_state();
    state.car_count_address = reinterpret_cast<std::uintptr_t>(&state.car_counts[3]);
}

void __cdecl load_series_0056b870() {
    load_series_catalog<known_car_class_00427a00>(
        server_series_state(), server_category_profile(), category_names_0074dde8, "series");
}
} // namespace server
#else
namespace core {
static char category_name_0074ed70[] = "cup";
static char category_name_0074ed74[] = "gns";
static char category_name_0074ed78[] = "cts";
static char category_name_0074ed7c[] = "pta";
char* category_names_0074ed80[4] = {
    category_name_0074ed70, category_name_0074ed74,
    category_name_0074ed78, category_name_0074ed7c
};

void __cdecl cpp_initializer_0056bd40() {
    series_state.car_count_address = reinterpret_cast<std::uintptr_t>(&series_state.car_counts[3]);
}

void __cdecl load_series_0056bd60() {
    load_series_catalog<known_car_class_00427a00>(
        series_state, category_profile_00c5c2ac, category_names_0074ed80, series_root_0056c020());
}
} // namespace core
#endif
} // namespace nr2003
