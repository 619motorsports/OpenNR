#include "series_profiles.h"

#include "crt_strings.h"
#include "series_flag.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "../menus/bff_tree.h"
#include "../menus/resource_balance.h"
#include "../runtime/rts.h"
#include "car_resources.h"
#include "server_race_restore_providers.h"
#include <intrin.h>
#include <new>
#else
#include "profile_series.h"
#endif

#include <algorithm>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileFindFirst(char *, const char *);
__declspec(dllimport) success __cdecl fileFindNext(char *);
#endif

namespace nr2003 {
namespace {

using core::SeriesIntegerProfile;
using core::SeriesProfileValue;
using core::SeriesState;

#if defined(NR2003_SERVER_FOREGROUND)
extern "C" {
void __fastcall server_season_initialize_005cf7d6(SeriesProfileValue *, void *,
                                                  std::int32_t, const char *,
                                                  const char *, const char *,
                                                  std::int32_t, std::int32_t);
void __fastcall server_season_uninitialize_005cf7d0(SeriesProfileValue *,
                                                    void *);
}

const char *home_directory() { return ::fileGetHomeDir(); }
bool change_directory(const char *name) {
  return static_cast<int>(::fileChDir(name)) != 0;
}
bool first_directory(char *name) {
  return static_cast<int>(::fileFindFirstDir(name, "*")) != 0;
}
bool next_directory(char *name) {
  return static_cast<int>(::fileFindNextDir(name)) != 0;
}
void finish_directory() { ::fileFindDone(); }
bool has_series_profile() { return ::fileExists("series.def"); }
bool load_series_profile() {
  return static_cast<int>(::ProfileManager::Load(0x6e, "series.def")) != 0;
}
void initialize_profile(SeriesProfileValue &value, const char *key,
                        const char *description) {
  server_season_initialize_005cf7d6(&value, nullptr, 0x6e, "Series", key,
                                    description, 2, 2);
}
void uninitialize_profile(SeriesProfileValue &value) {
  server_season_uninitialize_005cf7d0(&value, nullptr);
}
#else
const char *home_directory() { return core::file_home_directory_005cfd1a(); }
bool change_directory(const char *name) {
  return core::file_change_directory_005cfd14(name) != 0;
}
bool first_directory(char *name) {
  return core::file_find_first_directory_005cfd3e(name, "*") != 0;
}
bool next_directory(char *name) {
  return core::file_find_next_directory_005cfd38(name) != 0;
}
void finish_directory() { core::file_find_done_005cfd32(); }
bool has_series_profile() { return core::file_exists_005cfd74("series.def"); }
bool load_series_profile() {
  return core::load_profile_005cfd26(0x6e, "series.def") != 0;
}
void initialize_profile(SeriesProfileValue &value, const char *key,
                        const char *description) {
  value.initialize_005cfcc6(0x6e, "Series", key, description, 2, 2);
}
void uninitialize_profile(SeriesProfileValue &value) {
  value.uninitialize_005cfcc0();
}
#endif

// Main 0056BD60 and Server 0056B870 use the same row and profile layout.
template <auto KnownClass>
void load_series_catalog(SeriesState &series_state,
                         SeriesIntegerProfile &category_profile,
                         const char *const *category_names, const char *root) {
  std::memset(series_state.records, 0, sizeof(series_state.records));
  series_state.car_counts[0] = 0;
  series_state.car_counts[1] = 0;
  series_state.car_counts[2] = 0;
  series_state.selected = 0;
  std::fill_n(series_state.class_counts, 32, 0);
  series_state.car_counts[3] = 0;
  series_state.car_entries_address = 0;
  series_state.car_capacity = 0;

  if (!change_directory(home_directory()) || !change_directory(root))
    return;
  std::int32_t accepted = 0;
  char name[0x404];
  if (!first_directory(name))
    return;
  do {
    if (name[0] != '.' && std::strlen(name) < 0x20 &&
        change_directory(home_directory()) && change_directory("series") &&
        change_directory(name) && has_series_profile()) {
      auto &record = series_state.records[accepted];
      auto &given_name = series_state.name_profile;
      auto &classes = series_state.class_profile;
      initialize_profile(given_name.value, "given_name",
                         "Unlocalized series name");
      given_name.destination = record.given_name;
      core::copy_n_006c4b00(given_name.default_value, record.given_name, 0x20);
      core::copy_n_006c4b00(given_name.current_value, given_name.default_value,
                            0x20);

      initialize_profile(category_profile.value, "type",
                         "(0=cup, 1=gns, 2=truck)");
      category_profile.default_value =
          static_cast<std::uint32_t>(series_state.category_value);
      category_profile.destination =
          reinterpret_cast<std::uint32_t *>(&series_state.category_value);
      category_profile.current_value =
          static_cast<std::uint32_t>(series_state.category_value);

      initialize_profile(classes.value, "car_classes",
                         "bitwise-or of allowed classes");
      classes.default_value = record.allowed_classes;
      classes.destination = &record.allowed_classes;
      classes.current_value = record.allowed_classes;

      if (load_series_profile() && series_state.category_value >= 0 &&
          series_state.category_value < 4) {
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
          std::strcpy(record.category_name,
                      category_names[series_state.category_value]);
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
void __cdecl clear_cars_0056c380();
std::int32_t __fastcall load_profile_car_004fdd90(core::ProfileCar *, void *,
                                                  const char *, std::uint32_t,
                                                  std::int32_t, std::int32_t);
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
struct CrtThreadState;
CrtThreadState *__cdecl crt_get_thread_data_006cf609();

using CarSortKey = const char *(__fastcall *)(const core::ProfileCar *);
using NumericCarSortKey = float(__fastcall *)(const core::ProfileCar *);

namespace {
constexpr std::uint32_t series_state_address = 0x00c5b350;
static_assert(series_state_address + offsetof(SeriesState, car_capacity) ==
              0x00c5b354);
static_assert(series_state_address +
                  offsetof(SeriesState, car_entries_address) ==
              0x00c5b358);
static_assert(series_state_address + offsetof(SeriesState, car_count_address) ==
              0x00c5ba94);
static_assert(series_state_address + offsetof(SeriesState, car_counts) ==
              0x00c5ba98);
static_assert(series_state_address + offsetof(SeriesState, class_counts) ==
              0x00c5baa8);
static_assert(series_state_address + offsetof(SeriesState, extra_cars) ==
              0x00c5bb64);

template <class T> T &server_series_cell(std::uint32_t address) {
  return *reinterpret_cast<T *>(server_zero_state_00760000 +
                                (address - 0x00760000));
}

auto &server_series_state() {
  return server_series_cell<SeriesState>(series_state_address);
}
auto &server_category_profile() {
  return *reinterpret_cast<SeriesIntegerProfile *>(server_zero_state_00760000 +
                                                   (0xc5b31c - 0x760000));
}
std::int32_t car_classes_00721328[]{0, 1, 2, 3, 4};
const char *const category_names_0074dde8[]{"cup", "gns", "cts", "pta"};
} // namespace

std::int32_t *__cdecl car_classes_004279f0(std::int32_t *count) {
  *count = 5;
  return car_classes_00721328;
}

bool __cdecl known_car_class_00427a00(std::int32_t car_class) {
  for (const auto value : car_classes_00721328)
    if (value == car_class)
      return true;
  return false;
}

// Server 0056BC60..0056BC9D.
bool __cdecl allows_class_0056bc60(std::int32_t car_class, std::int32_t index) {
  const volatile auto &state = server_series_state();
  if (index < 0)
    index = state.selected;
  if (index >= state.count || car_class < 0 || car_class >= 5)
    return false;
  return (state.records[index].allowed_classes & (1u << car_class)) != 0;
}

namespace {

volatile SeriesState &live_roster() { return server_series_state(); }

volatile std::int32_t &roster_size() {
  return *reinterpret_cast<volatile std::int32_t *>(
      live_roster().car_count_address);
}

core::CarEntry *roster_entries() {
  return reinterpret_cast<core::CarEntry *>(live_roster().car_entries_address);
}

const char *selected_series_directory() {
  const auto &state =
      static_cast<const volatile SeriesState &>(server_series_state());
  const auto selected = state.selected;
  return selected < state.count
             ? server_series_state().records[selected].directory
             : &server_series_state().missing_directory;
}

// 0056BCF0 changes to the composed directory without pushing or restoring CWD.
bool enter_series_cars_directory() {
  char path[0x404];
  const auto *directory = selected_series_directory();
  format_006c4a91(path, "%s\\%s\\%s\\%s", ::fileGetHomeDir(), "series",
                  directory, "cars");
  return ::fileChDir(path) != 0;
}

// 0056BE50 searches all accepted rows, including inactive ones.
bool roster_contains(const char *name) {
  for (std::int32_t i = 0; i < roster_size(); ++i)
    if (compare_strings_006c6040(name, roster_entries()[i].car->filename) == 0)
      return true;
  return false;
}

void grow_roster() {
  auto &state = live_roster();
  const auto capacity = state.car_capacity + 0x80;
  void *allocation;
  if (!::_memAlloc(&allocation, capacity * sizeof(core::CarEntry)) ||
      !allocation)
    return;
  const auto previous = state.car_capacity;
  auto *const entries = roster_entries();
  auto *const replacement = static_cast<core::CarEntry *>(allocation);
  if (previous > 0)
    std::memcpy(replacement, entries, previous * sizeof(core::CarEntry));
  std::memset(replacement + previous, 0,
              (capacity - previous) * sizeof(core::CarEntry));
  if (entries)
    ::_memFree(entries);
  const auto next_capacity = state.car_capacity + 0x80;
  state.car_entries_address = reinterpret_cast<std::uintptr_t>(replacement);
  state.car_capacity = next_capacity;
}

core::ProfileCar *allocate_roster_car() {
  void *allocation;
  if (!::_memAlloc(&allocation, sizeof(core::ProfileCar)) || !allocation)
    return nullptr;
  auto *const car = ::new (allocation) core::ProfileCar;
  car->loaded_mask = 0;
  car->category = 0;
  car->available = 0;
  car->value_dd = -1;
  std::memset(car->text_d9, 0, sizeof(car->text_d9));
  car->value_119 = 0;
  car->allocation_199 = nullptr;
  car->resource_19d = nullptr;
  car->resource_1a1 = nullptr;
  car->resource_1a5 = nullptr;
  car->byte_1a9 = 0;
  car->byte_1aa = 1;
  std::memset(car->filename, 0, sizeof(car->filename));
  car->reset_metadata_004fea10();
  return car;
}

// 0056BEA0 reserves a slot before checking the file and publishes its pointer
// before invoking the parser. Only an accepted car contributes to the counts.
bool append_roster_car(std::uint8_t active, const char *name,
                       std::uint32_t mask) {
  auto &state = live_roster();
  if (roster_size() == state.car_capacity)
    grow_roster();
  if (roster_size() >= state.car_capacity || !::fileExists(name))
    return false;
  auto *car = allocate_roster_car();
  roster_entries()[roster_size()].car = car;
  if (!car)
    return false;

  const auto loaded = load_profile_car_004fdd90(car, nullptr, name, mask, 0, 1);
  auto &slot = roster_entries()[roster_size()];
  car = slot.car;
  if (loaded && car->category >= 0 && car->category < 3 &&
      allows_class_0056bc60(car->class_d5, -1)) {
    slot.flag = active;
    ++state.car_counts[car->category];
    ++state.class_counts[car->class_d5];
    ++roster_size();
    return true;
  }
  if (car) {
    car->clear_004fdf30(0x3f);
    ::_memFree(car);
  }
  roster_entries()[roster_size()].car = nullptr;
  return false;
}

// The 006C5657 continuation cursor lives in the Server CRT's TLS record.
// The roster passes only TAB, CR and LF as separators; spaces are filename
// bytes.
char *next_roster_token(char *cursor) {
  auto *const cursor_cell =
      reinterpret_cast<std::uint8_t *>(crt_get_thread_data_006cf609()) + 0x18;
  if (!cursor)
    std::memcpy(&cursor, cursor_cell, sizeof(cursor));
  const auto separator = [](char ch) {
    return ch == '\t' || ch == '\r' || ch == '\n';
  };
  while (separator(*cursor))
    ++cursor;
  auto *const token = cursor;
  while (*cursor && !separator(*cursor))
    ++cursor;
  if (*cursor)
    *cursor++ = '\0';
  std::memcpy(cursor_cell, &cursor, sizeof(cursor));
  return cursor != token ? token : nullptr;
}

// 0056C110 consumes explicit roster entries before the optional directory scan.
void read_roster_file(bool include_inactive, const char *name,
                      std::uint32_t mask) {
  PapyFile *file;
  if (!::fileOpenRead(&file, name))
    return;
  const auto size = ::fileSize(file);
  void *allocation;
  if (::_memAlloc(&allocation, size + 1) && allocation) {
    auto *const bytes = static_cast<char *>(allocation);
    if (static_cast<std::int32_t>(size) > 0 &&
        ::_fileReadExact(file, bytes, size)) {
      bytes[size] = '\0';
      for (auto *token = next_roster_token(bytes); token;
           token = next_roster_token(nullptr)) {
        const bool active = *token != '-';
        if (*token == '+' || *token == '-')
          ++token;
        if ((active || include_inactive) && !roster_contains(token) &&
            !append_roster_car(active, token, mask))
          live_roster().extra_cars = 1;
      }
    }
    ::_memFree(allocation);
  }
  ::fileClose(file);
}

#pragma pack(push, 1)
struct RosterSortNode {
  menus::ResourceNodeBase links;
  core::CarEntry entry;
};
#pragma pack(pop)
static_assert(sizeof(RosterSortNode) == 0x15 &&
              offsetof(RosterSortNode, entry) == 0x10);

// 0056D070 publishes the shared allocator guard even though 0045BAA0
// only uses the size argument. The exit target at 0056D0A0 is a single RET.
void __cdecl release_roster_sort_allocator_0056d0a0() {}

void touch_roster_sort_allocator() {
  auto &guard = server_series_cell<volatile std::uint8_t>(0x00fa8d96);
  const auto flags = guard;
  if (!(flags & 1u)) {
    guard = flags | 1u;
    register_exit_006c4a50(release_roster_sort_allocator_0056d0a0);
  }
}

CarSortKey volatile &roster_sort_key() {
  return server_series_cell<CarSortKey volatile>(0x00c5bb5c);
}
NumericCarSortKey volatile &roster_numeric_sort_key() {
  return server_series_cell<NumericCarSortKey volatile>(0x00c5bb60);
}

// 0056CE20 evaluates the candidate before the resident key at each comparison.
bool roster_less(const core::ProfileCar *left, const core::ProfileCar *right) {
  if (const auto key = roster_sort_key()) {
    const auto *a = key(left);
    const auto *b = roster_sort_key()(right);
    if (a == b)
      return false;
    if (!a)
      return true;
    if (!b)
      return false;
    return compare_strings_006c6040(a, b) < 0;
  }
  const float a = roster_numeric_sort_key()(left);
  return a < roster_numeric_sort_key()(right);
}

void insert_roster_sort_node(menus::ResourceTree &tree,
                             const core::CarEntry &entry) {
  touch_roster_sort_allocator();
  void *allocation = nullptr;
  if (!::_memAlloc(&allocation, sizeof(RosterSortNode)) || !allocation)
    return;
  auto *const node = ::new (allocation) RosterSortNode{{}, entry};
  auto *parent = &tree.sentinel;
  bool left = true;
  for (auto *cursor = parent->left; cursor;) {
    parent = cursor;
    left = roster_less(
        entry.car, reinterpret_cast<const RosterSortNode *>(cursor)->entry.car);
    cursor = left ? cursor->left : cursor->right;
  }
  node->links.parent = parent;
  (left ? parent->left : parent->right) = &node->links;
  node->links.color = 1;
  menus::rebalance_resource_node(tree, &node->links);
}

menus::ResourceNodeBase *first_roster_sort_node(menus::ResourceTree &tree) {
  auto *const root = tree.sentinel.left;
  return root ? menus::bff_minimum_0045b2b0(root) : &tree.sentinel;
}

void pop_roster_sort_node(menus::ResourceTree &tree) {
  auto *const node = first_roster_sort_node(tree);
  --tree.count;
  tree.sentinel.remove_10012af0(node);
  node->left = nullptr;
  node->right = nullptr;
  node->parent = nullptr;
  touch_roster_sort_allocator();
  touch_roster_sort_allocator();
  ::_memFree(node);
}

} // namespace

// Server 0056C530 reads the first slot for a null name without checking count.
core::ProfileCar *__cdecl series_car_by_name_0056c530(const char *name) {
  if (!name)
    return roster_entries()[0].car;

  for (std::int32_t index = 0; index < roster_size(); ++index) {
    if (compare_strings_006c6040(name, roster_entries()[index].car->filename) ==
        0)
      return roster_entries()[index].car;
  }
  return nullptr;
}

// Server 0056BD40: mode 0 reads active rows only, mode >= 1 reads inactive
// rows too, and mode 2 also appends unlisted cars from the directory.
std::int32_t __cdecl load_series_cars_0056bd40(std::int32_t mode,
                                               const char *name,
                                               std::uint32_t mask) {
  clear_cars_0056c380();
  char default_name[0x24];
  if (!name) {
    const auto *directory = selected_series_directory();
    constexpr char extension[] = ".lst";
    const auto length = (std::min)(std::strlen(directory),
                                   sizeof(default_name) - sizeof(extension));
    std::memcpy(default_name, directory, length);
    std::memcpy(default_name + length, extension, sizeof(extension));
    name = default_name;
  }
  if (!enter_series_cars_directory())
    return 0;
  read_roster_file(mode >= 1, name, mask);
  char filename[0x404];
  if (mode == 2 && ::fileFindFirst(filename, "*.car")) {
    do {
      if (!roster_contains(filename) && append_roster_car(0, filename, mask))
        live_roster().extra_cars = 1;
    } while (::fileFindNext(filename));
    ::fileFindDone();
  }
  return 1;
}

// Server 0056C5A0: traverse the same ascending tree in both directions.
// Descending reverses the write positions, including the order of equal keys.
__declspec(noinline) std::int32_t __cdecl
sort_series_cars_0056c5a0(CarSortKey key, std::int32_t direction) {
  if (!roster_entries())
    return 1;
  roster_sort_key() = key;
  roster_numeric_sort_key() = nullptr;
  menus::ResourceTree tree{};
  tree.sentinel.parent = &tree.sentinel;
  std::int32_t index = 0;
  for (; index < live_roster().car_counts[3]; ++index) {
    const auto entry =
        index < roster_size() ? roster_entries()[index] : core::CarEntry{};
    insert_roster_sort_node(tree, entry);
  }
  auto *node = first_roster_sort_node(tree);
  const auto caller_address =
      reinterpret_cast<std::uintptr_t>(_ReturnAddress());
  const auto write_entry = [&](std::int32_t target) {
    if (node == &tree.sentinel) {
      // On node allocation failure the native loop still writes the live
      // count. The sentinel's five payload bytes are the caller return
      // address followed by the low byte of the final insertion index.
      const auto car_bits =
          (caller_address >> 8) |
          (std::uint32_t(static_cast<std::uint8_t>(index)) << 24);
      roster_entries()[target] = {
          static_cast<std::uint8_t>(caller_address),
          reinterpret_cast<core::ProfileCar *>(car_bits)};
    } else {
      roster_entries()[target] =
          reinterpret_cast<const RosterSortNode *>(node)->entry;
    }
    node = menus::bff_successor_0045b280(node);
  };
  if (static_cast<std::uint8_t>(direction)) {
    for (std::int32_t position = 0; position < live_roster().car_counts[3];
         ++position)
      write_entry(position);
  } else {
    for (auto position = live_roster().car_counts[3] - 1; position >= 0;
         --position)
      write_entry(position);
  }
  while (tree.count)
    pop_roster_sort_node(tree);
  roster_sort_key() = nullptr;
  roster_numeric_sort_key() = nullptr;
  return 1;
}

// Server 004233C0..004233E3 checks each class against the live series.
std::int32_t __cdecl first_nonzero_class_004233c0() {
  for (std::int32_t car_class = 1; car_class < 5; ++car_class) {
    if (allows_class_0056bc60(car_class, -1))
      return car_class;
  }
  return -1;
}

// 0056B850 -> 0056B860, CRT slot 2636.
void __cdecl cpp_initializer_0056b850() {
  auto &state = server_series_state();
  state.car_count_address =
      reinterpret_cast<std::uintptr_t>(&state.car_counts[3]);
}

void __cdecl load_series_0056b870() {
  load_series_catalog<known_car_class_00427a00>(
      server_series_state(), server_category_profile(), category_names_0074dde8,
      "series");
}
} // namespace server
#else
namespace core {
static char category_name_0074ed70[] = "cup";
static char category_name_0074ed74[] = "gns";
static char category_name_0074ed78[] = "cts";
static char category_name_0074ed7c[] = "pta";
char *category_names_0074ed80[4] = {
    category_name_0074ed70, category_name_0074ed74, category_name_0074ed78,
    category_name_0074ed7c};

void __cdecl cpp_initializer_0056bd40() {
  series_state.car_count_address =
      reinterpret_cast<std::uintptr_t>(&series_state.car_counts[3]);
}

void __cdecl load_series_0056bd60() {
  load_series_catalog<known_car_class_00427a00>(
      series_state, category_profile_00c5c2ac, category_names_0074ed80,
      series_root_0056c020());
}
} // namespace core
#endif
} // namespace nr2003
