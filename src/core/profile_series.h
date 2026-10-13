#pragma once

#include <cstdint>

namespace nr2003 {
namespace core {

struct ProfileCar {
    void __thiscall clear_004fe420(std::uint8_t mask);
    std::int32_t __thiscall load_004fe280(const char* filename, std::uint32_t mask,
                                       std::int32_t argument_3, std::int32_t argument_4);
};

extern ProfileCar profile_car_00897918;
extern ProfileCar profile_car_00897ac3;
extern char profile_series_directory_00897230[0x20];
const char* __cdecl profile_series_directory_00445140();
const char* __cdecl cars_directory_004fe250();
const char* __cdecl profile_car_filename_00445590(std::int32_t slot, std::int32_t index);
void __cdecl select_fallback_cars_004453a0();
char* __cdecl file_home_directory_005cfd1a();
std::int32_t __cdecl file_change_directory_005cfd14(const char* directory);

}

namespace menus {

void __cdecl change_profile_series_00445150(const char* directory);

}
}
