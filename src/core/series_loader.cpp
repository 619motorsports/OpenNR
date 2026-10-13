#include "series_profiles.h"

#include "profile_series.h"
#include "series_flag.h"

#include <algorithm>
#include <cstring>

namespace nr2003 {
namespace core {

static char category_name_0074ed70[] = "cup";
static char category_name_0074ed74[] = "gns";
static char category_name_0074ed78[] = "cts";
static char category_name_0074ed7c[] = "pta";
char* category_names_0074ed80[4] = {
    category_name_0074ed70, category_name_0074ed74,
    category_name_0074ed78, category_name_0074ed7c
};

void __cdecl load_series_0056bd60() {
    std::memset(series_state.records, 0, sizeof(series_state.records));
    series_state.car_counts[0] = 0;
    series_state.car_counts[1] = 0;
    series_state.car_counts[2] = 0;
    series_state.selected = 0;
    std::fill_n(series_state.class_counts, 32, 0);
    series_state.car_counts[3] = 0;
    series_state.car_entries_address = 0;
    series_state.car_capacity = 0;

    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) == 0 ||
        file_change_directory_005cfd14(series_root_0056c020()) == 0) {
        return;
    }
    std::int32_t accepted = 0;
    char name[0x404];
    if (file_find_first_directory_005cfd3e(name, "*") == 0) {
        return;
    }
    do {
        if (name[0] != '.' && std::strlen(name) < 0x20 &&
            file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 0 &&
            file_change_directory_005cfd14("series") != 0 &&
            file_change_directory_005cfd14(name) != 0 && file_exists_005cfd74("series.def")) {
            SeriesRecord& record = series_state.records[accepted];
            SeriesNameProfile& given_name = series_state.name_profile;
            SeriesIntegerProfile& classes = series_state.class_profile;
            given_name.value.initialize_005cfcc6(
                0x6E, "Series", "given_name", "Unlocalized series name", 2, 2);
            given_name.destination = record.given_name;
            std::strncpy(given_name.default_value, record.given_name, 0x20);
            std::strncpy(given_name.current_value, given_name.default_value, 0x20);

            category_profile_00c5c2ac.value.initialize_005cfcc6(
                0x6E, "Series", "type", "(0=cup, 1=gns, 2=truck)", 2, 2);
            category_profile_00c5c2ac.default_value = static_cast<std::uint32_t>(series_state.category_value);
            category_profile_00c5c2ac.destination = reinterpret_cast<std::uint32_t*>(&series_state.category_value);
            category_profile_00c5c2ac.current_value = static_cast<std::uint32_t>(series_state.category_value);

            classes.value.initialize_005cfcc6(
                0x6E, "Series", "car_classes", "bitwise-or of allowed classes", 2, 2);
            classes.default_value = record.allowed_classes;
            classes.destination = &record.allowed_classes;
            classes.current_value = record.allowed_classes;

            if (load_profile_005cfd26(0x6E, "series.def") != 0 &&
                series_state.category_value >= 0 && series_state.category_value < 4) {
                std::int32_t bit = 31;
                while (bit >= 0) {
                    if ((record.allowed_classes & (std::uint32_t{1} << bit)) != 0 &&
                        !known_car_class_00427a00(bit)) {
                        break;
                    }
                    --bit;
                }
                if (bit == -1) {
                    record.category = series_state.category_value;
                    std::strcpy(record.directory, name);
                    std::strcpy(record.category_name, category_names_0074ed80[series_state.category_value]);
                    ++accepted;
                }
            }
            given_name.value.uninitialize_005cfcc0();
            category_profile_00c5c2ac.value.uninitialize_005cfcc0();
            classes.value.uninitialize_005cfcc0();
        }
        if (accepted >= 16) {
            break;
        }
    } while (file_find_next_directory_005cfd38(name) != 0);
    file_find_done_005cfd32();
    series_state.count = accepted;
}

}
}
