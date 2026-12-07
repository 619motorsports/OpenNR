#include "../platform/msvc_alias.h"
#include "profile_series.h"

#include "series_flag.h"
#include "series_selection.h"

#include <cstring>

namespace nr2003 {
namespace core {

extern std::uint8_t main_zero_state_00761000[0x84f000];

using CarSortKey = const char *(__fastcall *)(const ProfileCar *);
std::int32_t __cdecl load_series_cars_0056c230(std::int32_t mode,
                                               const char *name,
                                               std::uint32_t mask);
std::int32_t __cdecl sort_series_cars_0056ca90(CarSortKey key,
                                               std::int32_t direction);
std::int32_t __cdecl series_car_count_0056c940(std::int32_t category);
ProfileCar *__cdecl series_car_0056c9f0(std::int32_t index);

namespace {

char *profile_car_filename_row(std::int32_t slot, std::int32_t index) {
  constexpr auto filenames = 0x00896d98u - 0x00761000u;
  NR_ASSERT_LAYOUT_32((filenames + 0x400 <= sizeof main_zero_state_00761000), "");
  const auto row = static_cast<std::uint32_t>(slot) * 16u +
                   static_cast<std::uint32_t>(index);
  const auto bank =
      reinterpret_cast<std::uintptr_t>(main_zero_state_00761000 + filenames);
  return reinterpret_cast<char *>(bank + row * 0x20u);
}

} // namespace

const char *__cdecl profile_series_directory_00445140() {
  return profile_series_directory_00897230;
}

const char *__cdecl cars_directory_004fe250() { return "cars"; }

// Main 00445590. A negative index selects the active series.
__declspec(noinline) const char *__cdecl
profile_car_filename_00445590(std::int32_t slot, std::int32_t index) {
  constexpr auto missing_name = 0x00898785u - 0x00761000u;
  NR_ASSERT_LAYOUT_32((missing_name < sizeof main_zero_state_00761000), "");

  if (index < 0)
    index = selected_series_0056c040();
  else if (index >= series_count_0056c030())
    return reinterpret_cast<const char *>(main_zero_state_00761000 +
                                          missing_name);

  return profile_car_filename_row(slot, index);
}

namespace {

// Main 004452F0..0044534E. Fetch the matching row again for the flag.
__declspec(noinline) std::int32_t __cdecl
find_fallback_car_004452f0(std::int32_t require_available, const char *name) {
  for (std::int32_t i = 0; i < series_car_count_0056c940(3); ++i) {
    if (compare_strings_006c6530(name, series_car_0056c9f0(i)->filename) == 0 &&
        (!require_available || series_car_0056c9f0(i)->available)) {
      return i;
    }
  }
  return -1;
}

// Main 00445350..00445394. Only slot 1 checks availability.
__declspec(noinline) std::int32_t __cdecl
first_fallback_car_00445350(std::int32_t slot) {
  for (std::int32_t i = 0; i < series_car_count_0056c940(3); ++i) {
    if (slot != 1 || series_car_0056c9f0(i)->available)
      return i;
  }
  return -1;
}

// Main 00445F60..00445F66. The car arrives in ECX.
const char *__fastcall default_car_sort_key_00445f60(const ProfileCar *car) {
  return car->text_d9;
}

void copy_profile_car_filename(volatile char *destination,
                               const volatile char *source) {
  // Stop at the NUL read during the copy, not at the earlier length.
  char byte;
  do {
    byte = *source++;
    *destination++ = byte;
  } while (byte != '\0');
}

// Main 004455E0..004456EE.
__declspec(noinline) void __cdecl
select_profile_car_004455e0(std::int32_t slot, const char *name,
                            std::int32_t index) {
  const volatile char *const source = name;
  std::uint32_t length = 0;
  while (source[length] != '\0')
    ++length;
  if ((index < 0 || index == selected_series_0056c040()) && length < 0x20) {
    copy_profile_car_filename(
        profile_car_filename_row(slot, selected_series_0056c040()), source);
    NR_ASSERT_LAYOUT_32((0x00897918 + sizeof(ProfileCar) == 0x00897ac3), "");
    const auto record =
        reinterpret_cast<std::uintptr_t>(&profile_car_00897918) +
        static_cast<std::uint32_t>(slot) * sizeof(ProfileCar);
    auto &car = *reinterpret_cast<ProfileCar *>(record);
    car.clear_004fe420(0x3f);
    if (file_change_directory_005cfd14(file_home_directory_005cfd1a()) != 0 &&
        file_change_directory_005cfd14(series_root_0056c020()) != 0 &&
        file_change_directory_005cfd14(profile_series_directory_00445140()) !=
            0 &&
        file_change_directory_005cfd14(cars_directory_004fe250()) != 0) {
      car.load_004fe280(profile_car_filename_00445590(slot, -1), 3, 0, 1);
    }
  } else if (index < series_count_0056c030() && length < 0x20) {
    copy_profile_car_filename(profile_car_filename_row(slot, index), source);
  }
}

} // namespace

// Main 004453A0..004454C2.
__declspec(noinline) void __cdecl select_fallback_cars_004453a0() {
  clear_cars_0056c870();
  if (!load_series_cars_0056c230(2, nullptr, 3))
    return;
  sort_series_cars_0056ca90(default_car_sort_key_00445f60, 1);

  // Each lookup reads slot 0 and fetches the active series again.
  auto local =
      find_fallback_car_004452f0(0, profile_car_filename_00445590(0, -1));
  auto network =
      find_fallback_car_004452f0(0, profile_car_filename_00445590(0, -1));
  if (local >= 0 && network >= 0)
    return;

  if (series_category_0056c120(-1) == 0) {
    std::int32_t index = 0;
    for (; index < series_car_count_0056c940(3); ++index) {
      if (series_car_0056c9f0(index)->value_dd == 0x56)
        break;
    }
    if (index < series_car_count_0056c940(3)) {
      if (local < 0)
        local = index;
      if (network < 0)
        network = index;
    }
  }
  if (local < 0)
    local = first_fallback_car_00445350(0);
  if (network < 0)
    network = first_fallback_car_00445350(1);
  if (local < 0 || network < 0 || !series_car_0056c9f0(local) ||
      !series_car_0056c9f0(network)) {
    return;
  }
  // Validate both rows before fetching each name again for its setter.
  select_profile_car_004455e0(0, series_car_0056c9f0(local)->filename, -1);
  select_profile_car_004455e0(1, series_car_0056c9f0(network)->filename, -1);
}

} // namespace core

namespace menus {

void __cdecl change_profile_series_00445150(const char *directory) {
  std::int32_t index;
  if (core::find_series_directory_0056c190(directory, &index) == 0 ||
      core::select_series_0056c050(index) == 0) {
    return;
  }
  std::strncpy(core::profile_series_directory_00897230, directory, 0x20);
  core::profile_series_directory_00897230[0x1F] = '\0';
  core::profile_car_00897918.clear_004fe420(0x3F);
  core::profile_car_00897ac3.clear_004fe420(0x3F);

  if (core::file_change_directory_005cfd14(
          core::file_home_directory_005cfd1a()) != 0 &&
      core::file_change_directory_005cfd14(core::series_root_0056c020()) != 0 &&
      core::file_change_directory_005cfd14(
          core::profile_series_directory_00445140()) != 0 &&
      core::file_change_directory_005cfd14(core::cars_directory_004fe250()) !=
          0 &&
      core::profile_car_00897918.load_004fe280(
          core::profile_car_filename_00445590(0, -1), 3, 0, 1) != 0 &&
      core::profile_car_00897ac3.load_004fe280(
          core::profile_car_filename_00445590(1, -1), 3, 0, 1) != 0) {
    return;
  }

  core::profile_car_00897918.clear_004fe420(0x3F);
  core::profile_car_00897ac3.clear_004fe420(0x3F);
  core::select_fallback_cars_004453a0();

  if (core::file_change_directory_005cfd14(
          core::file_home_directory_005cfd1a()) != 0 &&
      core::file_change_directory_005cfd14(core::series_root_0056c020()) != 0 &&
      core::file_change_directory_005cfd14(
          core::profile_series_directory_00445140()) != 0 &&
      core::file_change_directory_005cfd14(core::cars_directory_004fe250()) !=
          0 &&
      core::profile_car_00897918.load_004fe280(
          core::profile_car_filename_00445590(0, -1), 3, 0, 1) != 0) {
    core::profile_car_00897ac3.load_004fe280(
        core::profile_car_filename_00445590(1, -1), 3, 0, 1);
  }
}

} // namespace menus
} // namespace nr2003
