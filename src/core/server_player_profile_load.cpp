#include "../menus/player_target_reset.h"
#include "../runtime/rts.h"
#include "car_resources.h"
#include "season_profile_fields.h"
#include "session_model_geometry.h"
#include "task_thread.h"

#include <cstring>

extern "C" void __fastcall
server_season_initialize_005cf7d6(nr2003::core::SeriesProfileValue *, void *,
                                  std::int32_t, const char *, const char *,
                                  const char *, std::int32_t, std::int32_t);
extern "C" void __cdecl server_restore_profile_defaults_005cf8fc(std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_server_restore_profile_defaults_005cf8fc=?RestoreDefaults@ProfileManager@@SAXH@Z")

namespace nr2003::server {

void __cdecl format_player_directory_00445a80(char *, std::uint32_t,
                                              const char *, const char *);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
std::int32_t __cdecl load_player_controls_0043f1c0();
std::uint8_t __cdecl controls_profile_ready_0043f840();
void __cdecl apply_player_graphics_00441e50();
void __cdecl apply_control_assists_00443180();
std::int32_t __cdecl apply_audio_options_00443fc0();

std::int32_t __fastcall load_track_target_bank_00458910(std::uint8_t *, void *,
                                                        const char *);
std::uint32_t __cdecl tapi_available_devices_005c9d40();
std::int32_t __cdecl tapi_device_name_005c9d60(std::uint32_t, void *);
void __cdecl clear_cars_0056c380();
std::int32_t __cdecl load_series_cars_0056bd40(std::int32_t, const char *,
                                               std::uint32_t);
using CarSortKey = const char *(__fastcall *)(const core::ProfileCar *);
std::int32_t __cdecl sort_series_cars_0056c5a0(CarSortKey, std::int32_t);
std::int32_t __fastcall load_profile_car_004fdd90(core::ProfileCar *, void *,
                                                  const char *, std::uint32_t,
                                                  std::int32_t, std::int32_t);

volatile std::uint8_t player_profile_missing_0073a6aa = 1;
volatile std::uint8_t player_controls_missing_0073a6ab = 1;
extern char selected_player_profile_0073a6b0[0x405];
volatile std::int32_t dedicated_race_rotation_index_0074deec = -1;

namespace {

constexpr std::uint8_t *at(unsigned address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

char *text(unsigned address) { return reinterpret_cast<char *>(at(address)); }

std::int32_t series_index_0056bb50() {
  return *reinterpret_cast<const volatile std::int32_t *>(at(0x00c5b350));
}

std::int32_t series_count_0056bb40() {
  return *reinterpret_cast<const volatile std::int32_t *>(at(0x00c5ba90));
}

const char *series_root_0056bb30() { return "series"; }
const char *cars_directory_004fdd60() { return "cars"; }
const char *profile_series_directory_00445140() { return text(0x008962a0); }

constexpr std::int32_t series_record_size = 0x6c;

__declspec(noinline) const char *__cdecl
series_directory_0056bbd0(std::int32_t index) {
  if (index <= -1)
    index = series_index_0056bb50();
  return index < series_count_0056bb40()
             ? text(0x00c5b3f4 + series_record_size * index)
             : text(0x00c5bb66);
}

std::int32_t series_car_category_0056bc30(std::int32_t index) {
  if (index <= -1)
    index = series_index_0056bb50();
  return index < series_count_0056bb40()
             ? *reinterpret_cast<const std::int32_t *>(
                   at(0x00c5b434 + series_record_size * index))
             : 0;
}

__declspec(noinline) std::int32_t __fastcall
set_series_rules_005990b0(void *rules, void *, std::int32_t category) {
  const auto table = *static_cast<void ***>(rules);
  using AcceptCategory = std::uint8_t(__thiscall *)(void *, std::int32_t);
  if (!reinterpret_cast<AcceptCategory>(table[7])(rules, category))
    return 0;
  static_cast<std::int32_t *>(rules)[1] = category;
  return 1;
}

__declspec(noinline) std::int32_t __cdecl
select_series_0056bb60(std::int32_t index) {
  if (index < 0 || index >= series_count_0056bb40())
    return 0;
  clear_cars_0056c380();
  *reinterpret_cast<volatile std::int32_t *>(at(0x00c5b350)) = index;
  const auto category = *reinterpret_cast<const std::int32_t *>(
      at(0x00c5b434 + series_record_size * index));
  set_series_rules_005990b0(at(0x00d946fc), nullptr, category);
  return 1;
}

__declspec(noinline) std::int32_t __cdecl
find_series_directory_0056bca0(const char *name, std::int32_t *index) {
  for (std::int32_t i = 0; i < series_count_0056bb40(); ++i) {
    if (compare_strings_006c6040(name, series_directory_0056bbd0(i)) == 0) {
      *index = i;
      return 1;
    }
  }
  return 0;
}

constexpr unsigned profile_group = 20;
constexpr unsigned car_filename_bank = 0x00895e08;

char *car_filename_row(std::int32_t slot, std::int32_t index) {
  return text(car_filename_bank + (16 * slot + index) * 0x20);
}

template <class T> T &field(unsigned address) {
  return *reinterpret_cast<T *>(at(address));
}

__declspec(noinline) const char *__cdecl
profile_car_filename_00445590(std::int32_t slot, std::int32_t index) {
  if (index <= -1)
    return car_filename_row(slot, series_index_0056bb50());
  return index < series_count_0056bb40() ? car_filename_row(slot, index)
                                         : text(0x008977f5);
}

core::ProfileCar &profile_car(std::int32_t slot) {
  return *reinterpret_cast<core::ProfileCar *>(at(0x00896988) +
                                               sizeof(core::ProfileCar) * slot);
}
} // namespace

namespace {

bool enter_profile_cars_directory() {
  return ::fileChDir(::fileGetHomeDir()) &&
         ::fileChDir(series_root_0056bb30()) &&
         ::fileChDir(profile_series_directory_00445140()) &&
         ::fileChDir(cars_directory_004fdd60());
}

std::int32_t load_selected_profile_car(std::int32_t slot) {
  return load_profile_car_004fdd90(&profile_car(slot), nullptr,
                                   profile_car_filename_00445590(slot, -1), 3,
                                   0, 1);
}

void clear_selected_profile_cars() {
  profile_car(0).clear_004fdf30(0x3f);
  profile_car(1).clear_004fdf30(0x3f);
}

bool load_selected_profile_cars() {
  return enter_profile_cars_directory() && load_selected_profile_car(0) &&
         load_selected_profile_car(1);
}

void __cdecl select_fallback_cars_004453a0();

// Unlike directly setting the series index, this entry also rewrites the
// profile string and reloads both car records with the selected series.
__declspec(noinline) void __cdecl
change_profile_series_00445150(const char *directory) {
  std::int32_t index;
  if (!find_series_directory_0056bca0(directory, &index) ||
      !select_series_0056bb60(index))
    return;
  auto *const destination = text(0x008962a0);
  core::copy_n_006c4b00(destination, directory, 0x20);
  destination[0x1f] = 0;
  clear_selected_profile_cars();
  if (load_selected_profile_cars())
    return;
  clear_selected_profile_cars();
  select_fallback_cars_004453a0();
  load_selected_profile_cars();
}

__declspec(noinline) void __cdecl
select_profile_car_004455e0(std::int32_t slot, const char *name,
                            std::int32_t index) {
  const auto length = std::strlen(name);
  if (index <= -1 || index == series_index_0056bb50()) {
    if (length >= 0x20)
      return;
    auto *const destination = car_filename_row(slot, series_index_0056bb50());
    for (std::size_t i = 0; i <= length; ++i)
      destination[i] = name[i];
    profile_car(slot).clear_004fdf30(0x3f);
    if (enter_profile_cars_directory())
      load_selected_profile_car(slot);
  } else if (index < series_count_0056bb40() && length < 0x20) {
    auto *const destination = car_filename_row(slot, index);
    for (std::size_t i = 0; i <= length; ++i)
      destination[i] = name[i];
  }
}

std::int32_t series_car_count_0056c450(std::int32_t category) {
  if (category < 0 || category > 3)
    return 0;
  return *reinterpret_cast<const volatile std::int32_t *>(
      at(0x00c5ba98 + 4 * category));
}

core::ProfileCar *series_car_0056c500(std::int32_t index) {
  if (index < 0)
    return nullptr;
  const auto *const size =
      *reinterpret_cast<const std::int32_t *const *>(at(0x00c5ba94));
  if (index >= *size)
    return nullptr;
  const auto *const entries =
      *reinterpret_cast<const core::CarEntry *const *>(at(0x00c5b358));
  return entries[index].car;
}

__declspec(noinline) std::int32_t __cdecl
find_fallback_car_004452f0(std::int32_t available, const char *name) {
  for (std::int32_t i = 0; i < series_car_count_0056c450(3); ++i) {
    if (compare_strings_006c6040(name, series_car_0056c500(i)->filename) == 0 &&
        (!available || series_car_0056c500(i)->available))
      return i;
  }
  return -1;
}

__declspec(noinline) std::int32_t __cdecl
first_fallback_car_00445350(std::int32_t slot) {
  for (std::int32_t i = 0; i < series_car_count_0056c450(3); ++i) {
    if (slot != 1 || series_car_0056c500(i)->available)
      return i;
  }
  return -1;
}

const char *__fastcall
default_car_sort_key_00445f60(const core::ProfileCar *car) {
  return car->text_d9;
}

__declspec(noinline) void __cdecl select_fallback_cars_004453a0() {
  clear_cars_0056c380();
  if (!load_series_cars_0056bd40(2, nullptr, 3))
    return;
  sort_series_cars_0056c5a0(default_car_sort_key_00445f60, 1);

  auto local =
      find_fallback_car_004452f0(0, profile_car_filename_00445590(0, -1));
  auto network =
      find_fallback_car_004452f0(0, profile_car_filename_00445590(0, -1));
  if (local >= 0 && network >= 0)
    return;
  if (series_car_category_0056bc30(-1) == 0) {
    std::int32_t index = 0;
    for (; index < series_car_count_0056c450(3); ++index) {
      if (series_car_0056c500(index)->value_dd == 0x56)
        break;
    }
    if (index < series_car_count_0056c450(3)) {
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
  if (local < 0 || network < 0 || !series_car_0056c500(local) ||
      !series_car_0056c500(network))
    return;
  select_profile_car_004455e0(0, series_car_0056c500(local)->filename, -1);
  select_profile_car_004455e0(1, series_car_0056c500(network)->filename, -1);
}

template <class Record>
void register_text_option(Record &record, char *destination,
                          const char *section, const char *key,
                          const char *description, std::int32_t save_default) {
  server_season_initialize_005cf7d6(&record.value, nullptr, profile_group,
                                    section, key, description, 2, save_default);
  record.destination = destination;
  core::copy_n_006c4b00(record.default_value, destination,
                        sizeof(record.default_value));
  core::copy_n_006c4b00(record.current_value, record.default_value,
                        sizeof(record.default_value));
}

#pragma pack(push, 1)
struct BooleanProfile {
  core::SeriesProfileValue value;
  std::uint8_t *destination;
  std::uint8_t default_value;
  std::uint8_t current_value;
};
#pragma pack(pop)
static_assert(sizeof(BooleanProfile) == 0x28);

template <class Record, class Value>
void register_numeric_option(Record &record, Value &destination,
                             const char *section, const char *key,
                             const char *description,
                             std::int32_t save_default) {
  server_season_initialize_005cf7d6(&record.value, nullptr, profile_group,
                                    section, key, description, 2, save_default);
  record.destination = &destination;
  const auto value = static_cast<const volatile Value &>(destination);
  record.default_value = value;
  record.current_value = value;
}

__declspec(noinline) void __cdecl
initialize_dedicated_race_rotation_0056db10() {
  std::memset(at(0x00c5bb90), 0, 0x800);
  std::memset(at(0x00c5c580), 0, 0x300);
  auto &registered = field<volatile std::uint8_t>(0x00c5e496);
  if (!registered) {
    for (std::int32_t i = 0; i < 0x40; ++i) {
      auto *const key = text(0x00c5c580 + 0x0c * i);
      format_006c4a91(key, "Race%d", i);
      register_text_option(
          field<core::SeriesNameProfile>(0x00c5c948 + 0x66 * i),
          text(0x00c5bb90 + 0x20 * i), "Dedicated Server", key,
          "Next track at which to run a race", i == 0 ? 2 : 0);
    }
    registered = 1;
  }
  dedicated_race_rotation_index_0074deec = -1;
}

std::int32_t ipv4_device_count_005c7890() {
  if (!field<volatile std::uint8_t>(0x00f5333c) ||
      !field<volatile std::uint8_t>(0x00f5333d))
    return 0;
  return field<volatile std::int32_t>(0x00f53340);
}

std::int32_t ipx_device_count_005c79b0() {
  if (!field<volatile std::uint8_t>(0x00f5333c) ||
      !field<volatile std::uint8_t>(0x00f53344))
    return 0;
  return field<volatile std::int32_t>(0x00f53348);
}

std::int32_t serial_device_count_005cb6e0() {
  return field<volatile std::int32_t>(0x00f59288);
}

std::int32_t serial_device_name_005cb6f0(std::uint32_t index, char *name) {
  if (index >= static_cast<std::uint32_t>(serial_device_count_005cb6e0()))
    return 0;
  std::memcpy(name, at(0x00f59190 + 0x31 * index), 5);
  return 1;
}

struct SerialSpeeds {
  std::uint32_t default_rate;
  std::int32_t count;
  std::uint32_t rates[3];
  std::uint32_t line_options[6];
};
static_assert(sizeof(SerialSpeeds) == 0x2c);

std::int32_t serial_device_speeds_005cb730(std::uint32_t index,
                                           SerialSpeeds *speeds) {
  if (index >= static_cast<std::uint32_t>(serial_device_count_005cb6e0()))
    return 0;
  std::memcpy(speeds, at(0x00f59195 + 0x31 * index), sizeof(*speeds));
  return 1;
}

template <std::size_t AddressWidth, auto DeviceCount>
void register_socket_profiles(std::int32_t count, const char *section_format,
                              unsigned section_address,
                              unsigned selected_address,
                              unsigned capacity_address, unsigned address_text,
                              unsigned selected_records,
                              unsigned capacity_records,
                              unsigned address_records) {
  auto &registered = field<volatile std::uint8_t>(0x00d8605e);
  using AddressProfile = core::BoundedStringProfile<AddressWidth>;
  for (std::int32_t i = 0; i < count; ++i) {
    auto &selected = field<std::uint8_t>(selected_address + i);
    auto &capacity = field<std::uint32_t>(capacity_address + 4 * i);
    auto *const address = text(address_text + AddressWidth * i);
    selected = 0;
    capacity = 10;
    address[0] = 0;
    if (registered)
      continue;
    auto *const section = text(section_address + 0x0c * i);
    format_006c4a91(section, section_format, i);
    const auto save_default = i < DeviceCount() ? 2 : 0;
    register_numeric_option(
        field<BooleanProfile>(selected_records + sizeof(BooleanProfile) * i),
        selected, section, "selected", "Device is selected", save_default);
    register_numeric_option(
        field<core::SeriesIntegerProfile>(
            capacity_records + sizeof(core::SeriesIntegerProfile) * i),
        capacity, section, "max_players", "Max players allowed", save_default);
    register_text_option(
        field<AddressProfile>(address_records + sizeof(AddressProfile) * i),
        address, section, "addr", "Informational only!", save_default);
  }
}

__declspec(noinline) void __cdecl
initialize_connection_device_profiles_0058a7c0() {
  register_socket_profiles<0x40, ipv4_device_count_005c7890>(
      6, "ip%d", 0x00d85c48, 0x00d80558, 0x00d7f010, 0x00d85a00, 0x00d7f028,
      0x00d80a90, 0x00d7e0d8);
  register_socket_profiles<0x18, ipx_device_count_005c79b0>(
      2, "ipx%d", 0x00d7e9b4, 0x00d8055e, 0x00d8351c, 0x00d836a0, 0x00d83858,
      0x00d7e950, 0x00d7fe20);

  auto &registered = field<volatile std::uint8_t>(0x00d8605e);
  using DeviceName = core::BoundedStringProfile<0x40>;
  char device_name[0x40];
  for (std::int32_t i = 0; i < 8; ++i) {
    auto &selected = field<std::uint8_t>(0x00d83528 + i);
    auto &speed = field<std::uint32_t>(0x00d83970 + 4 * i);
    auto *const name = text(0x00d7e4f8 + 0x40 * i);
    selected = 0;
    speed = 0;
    std::memset(name, 0, 0x40);
    if (registered)
      continue;
    auto *const section = text(0x00d7f350 + 0x0c * i);
    format_006c4a91(section, "modem%d", i);
    const auto present =
        i < static_cast<std::int32_t>(tapi_available_devices_005c9d40());
    if (present) {
      tapi_device_name_005c9d60(i, device_name);
      core::copy_n_006c4b00(name, device_name, 0x3f);
    }
    const auto save_default = present ? 2 : 0;
    register_numeric_option(field<BooleanProfile>(0x00d85cf0 + 0x28 * i),
                            selected, section, "selected", "Device is selected",
                            save_default);
    register_numeric_option(
        field<core::SeriesIntegerProfile>(0x00d7fcb0 + 0x2e * i), speed,
        section, "speed", "Speed (0=use what modem says)", save_default);
    register_text_option(field<DeviceName>(0x00d80560 + 0xa6 * i), name,
                         section, "name", "Informational only!", save_default);
  }
  for (std::int32_t i = 0; i < 8; ++i) {
    auto &selected = field<std::uint8_t>(0x00d7e9ac + i);
    auto &speed = field<std::uint32_t>(0x00d85e30 + 4 * i);
    auto *const name = text(0x00d7f120 + 0x40 * i);
    selected = 0;
    std::memset(name, 0, 0x40);
    if (registered)
      continue;
    auto *const section = text(0x00d85c90 + 0x0c * i);
    format_006c4a91(section, "serial%d", i);
    const auto present = i < serial_device_count_005cb6e0();
    if (present) {
      serial_device_name_005cb6f0(i, device_name);
      core::copy_n_006c4b00(name, device_name, 0x3f);
      SerialSpeeds speeds;
      serial_device_speeds_005cb730(i, &speeds);
      speed = 0x9600;
      for (std::int32_t rate = 0; rate < speeds.count; ++rate) {
        if (speeds.rates[rate] >= 0x5460) {
          speed = speeds.rates[rate];
          break;
        }
      }
    }
    const auto save_default = present ? 2 : 0;
    register_numeric_option(field<BooleanProfile>(0x00d83530 + 0x28 * i),
                            selected, section, "selected", "Device is selected",
                            save_default);
    register_numeric_option(
        field<core::SeriesIntegerProfile>(0x00d836e8 + 0x2e * i), speed,
        section, "speed", "Selected speed", save_default);
    register_text_option(field<DeviceName>(0x00d80028 + 0xa6 * i), name,
                         section, "name", "Informational only!", save_default);
  }
  registered = 1;
}

void reset_profile_selection_banks() {
  auto &registered = *reinterpret_cast<volatile std::uint8_t *>(at(0x00896fd8));
  std::memset(at(car_filename_bank), 0, 0x400);
  if (!registered) {
    constexpr const char *keys[] = {"SelectedCarFile", "SelectedCarFileMulti"};
    auto *const records =
        reinterpret_cast<core::SeriesNameProfile *>(at(0x00895148));
    for (std::int32_t slot = 0; slot != 2; ++slot) {
      for (std::int32_t index = 0; index < series_count_0056bb40(); ++index) {
        register_text_option(
            records[16 * slot + index], car_filename_row(slot, index),
            series_directory_0056bbd0(index), keys[slot], ".car file name", 2);
      }
    }
  }
  auto *const rosters = text(0x00896d08);
  std::memset(rosters, 0, 0x200);
  if (!registered) {
    auto *const records =
        reinterpret_cast<core::SeriesNameProfile *>(at(0x008962c0));
    for (std::int32_t index = 0; index < series_count_0056bb40(); ++index) {
      register_text_option(records[index], rosters + 0x20 * index,
                           series_directory_0056bbd0(index), "SelectedRoster",
                           ".lst file name", 2);
    }
  }
  registered = 1;
}

__declspec(noinline) void __cdecl
build_player_directory_00445080(char *output, std::uint32_t capacity) {
  format_player_directory_00445a80(output, capacity, text(0x00896fac),
                                   text(0x00896fbc));
}

bool load_requested_player_ini(const char *name) {
  if (!name || !*name || !::fileChDir(::fileGetHomeDir()) ||
      !::fileChDir("players") || !::fileChDir(name) ||
      !::ProfileManager::Load(profile_group, "player.ini"))
    return false;
  char formatted[0x405]{
      *reinterpret_cast<const volatile char *>(at(0x008977f0))};
  build_player_directory_00445080(formatted, sizeof(formatted));
  return compare_strings_006c6040(name, formatted) == 0;
}

std::int32_t load_requested_player_cars() {
  std::int32_t index;
  if (!find_series_directory_0056bca0(profile_series_directory_00445140(),
                                      &index) ||
      !select_series_0056bb60(index)) {
    select_series_0056bb60(0);
    change_profile_series_00445150(series_directory_0056bbd0(-1));
  }

  clear_selected_profile_cars();
  if (load_selected_profile_cars())
    return 1;
  clear_selected_profile_cars();
  select_fallback_cars_004453a0();
  if (load_selected_profile_cars())
    return 1;
  if (profile_car(0).loaded_mask == 0)
    select_profile_car_004455e0(0, text(0x008977f1), -1);
  if (profile_car(1).loaded_mask == 0)
    select_profile_car_004455e0(1, text(0x008977f2), -1);
  return 0;
}

// Server 0045AB20 loads the same target bank that 0045AB30 resets.
__declspec(noinline) std::int32_t __cdecl
load_profile_targets_0045ab20(const char *name) {
  return load_track_target_bank_00458910(at(0x008b0c70), nullptr, name);
}

} // namespace

// Server 00444BB0..00444FBF. Restore defaults only on profile validation
// failure; a valid profile with missing cars still applies its options.
std::int32_t __cdecl load_player_profile_00444bb0(const char *name) {
  reset_profile_targets_0045ab30();
  reset_profile_selection_banks();
  initialize_dedicated_race_rotation_0056db10();
  initialize_connection_device_profiles_0058a7c0();

  std::int32_t result = 0;
  if (load_requested_player_ini(name)) {
    result = load_requested_player_cars();
  } else {
    server_restore_profile_defaults_005cf8fc(profile_group);
    std::memset(at(car_filename_bank), 0, 0x400);
  }

  load_profile_targets_0045ab20(nullptr);
  load_player_controls_0043f1c0();
  apply_player_graphics_00441e50();
  apply_control_assists_00443180();
  apply_audio_options_00443fc0();
  return result;
}

// The returned screen is the static object constructed by 004888F0.
void *__cdecl foreground_window_004888c0() {
  player_profile_missing_0073a6aa =
      load_player_profile_00444bb0(selected_player_profile_0073a6b0) == 0;
  player_controls_missing_0073a6ab = controls_profile_ready_0043f840() == 0;
  return at(0x008c4c40);
}

} // namespace nr2003::server
