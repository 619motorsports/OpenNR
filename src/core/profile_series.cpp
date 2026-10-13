#include "profile_series.h"

#include "series_flag.h"
#include "series_selection.h"

#include <cstring>

namespace nr2003 {
namespace core {

char profile_series_directory_00897230[0x20]{};

const char* __cdecl profile_series_directory_00445140() {
    return profile_series_directory_00897230;
}

const char* __cdecl cars_directory_004fe250() {
    return "cars";
}

}

namespace menus {

void __cdecl change_profile_series_00445150(const char* directory) {
    std::int32_t index;
    if (core::find_series_directory_0056c190(directory, &index) == 0 ||
        core::select_series_0056c050(index) == 0) {
        return;
    }
    std::strncpy(core::profile_series_directory_00897230, directory, 0x20);
    core::profile_series_directory_00897230[0x1F] = '\0';
    core::profile_car_00897918.clear_004fe420(0x3F);
    core::profile_car_00897ac3.clear_004fe420(0x3F);

    if (core::file_change_directory_005cfd14(core::file_home_directory_005cfd1a()) != 0 &&
        core::file_change_directory_005cfd14(core::series_root_0056c020()) != 0 &&
        core::file_change_directory_005cfd14(core::profile_series_directory_00445140()) != 0 &&
        core::file_change_directory_005cfd14(core::cars_directory_004fe250()) != 0 &&
        core::profile_car_00897918.load_004fe280(
            core::profile_car_filename_00445590(0, -1), 3, 0, 1) != 0 &&
        core::profile_car_00897ac3.load_004fe280(
            core::profile_car_filename_00445590(1, -1), 3, 0, 1) != 0) {
        return;
    }

    core::profile_car_00897918.clear_004fe420(0x3F);
    core::profile_car_00897ac3.clear_004fe420(0x3F);
    core::select_fallback_cars_004453a0();

    if (core::file_change_directory_005cfd14(core::file_home_directory_005cfd1a()) != 0 &&
        core::file_change_directory_005cfd14(core::series_root_0056c020()) != 0 &&
        core::file_change_directory_005cfd14(core::profile_series_directory_00445140()) != 0 &&
        core::file_change_directory_005cfd14(core::cars_directory_004fe250()) != 0 &&
        core::profile_car_00897918.load_004fe280(
            core::profile_car_filename_00445590(0, -1), 3, 0, 1) != 0) {
        core::profile_car_00897ac3.load_004fe280(
            core::profile_car_filename_00445590(1, -1), 3, 0, 1);
    }
}

}
}
