#include "../platform/msvc_alias.h"
#include "series_profiles.h"

#include "../menus/bff_tree.h"
#include "../menus/resource_balance.h"
#include "../runtime/rts.h"
#include "car_resources.h"
#include "crt_strings.h"
#include "series_flag.h"

#include <intrin.h>
#include <new>

#if defined(NR2003_SERVER_FOREGROUND)
#include "server_race_restore_providers.h"
#else
#include "../menus/view_object_initialize.h"
#include "../network/crt_thread.h"
#include "profile_series.h"
#endif

#include <algorithm>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(dllimport) success __cdecl fileOpenRead(PapyFile **, const char *);
__declspec(dllimport) success __cdecl fileFindFirst(char *, const char *);
__declspec(dllimport) success __cdecl fileFindNext(char *);
#else
// Call the named RTS import-library thunks (rel32 to the IAT tail jump), not
// a direct IAT call or the archive-aware libfile entry points.
success __cdecl fileOpenRead(PapyFile **, const char *);
success __cdecl fileFindFirst(char *, const char *);
success __cdecl fileFindNext(char *);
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
template <auto KnownClass, auto SeriesRoot>
void load_series_catalog(SeriesState &series_state,
                         SeriesIntegerProfile &category_profile,
                         const char *const *category_names) {
  std::memset(series_state.records, 0, sizeof(series_state.records));
  series_state.car_counts[0] = 0;
  series_state.car_counts[1] = 0;
  series_state.car_counts[2] = 0;
  series_state.selected = 0;
  std::fill_n(series_state.class_counts, 32, 0);
  series_state.car_counts[3] = 0;
  series_state.car_entries_address = 0;
  series_state.car_capacity = 0;

  if (!change_directory(home_directory()) || !change_directory(SeriesRoot()))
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
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, selected) ==
              0x00c5b350), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, records) +
                  offsetof(core::SeriesRecord, directory) ==
              0x00c5b3f4), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, count) ==
              0x00c5ba90), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, missing_directory) ==
              0x00c5bb66), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, car_capacity) ==
              0x00c5b354), "");
NR_ASSERT_LAYOUT_32((series_state_address +
                  offsetof(SeriesState, car_entries_address) ==
              0x00c5b358), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, car_count_address) ==
              0x00c5ba94), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, car_counts) ==
              0x00c5ba98), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, class_counts) ==
              0x00c5baa8), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(SeriesState, extra_cars) ==
              0x00c5bb64), "");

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
alignas(4) constexpr char series_root_text_006f4f54[8] = "series";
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

// Server 0056BB30..0056BB36.
__declspec(noinline) const char *__cdecl series_root_0056bb30() {
  return series_root_text_006f4f54;
}

// Server 0056BBD0..0056BBFA.
__declspec(noinline) char *__cdecl series_directory_0056bbd0(
    std::int32_t index) {
  auto &state = server_series_state();
  const volatile auto &live = state;
  if (index < 0)
    index = live.selected;
  if (index >= live.count)
    return &state.missing_directory;

  // A bad live index still forms the native x86 address without reading it.
  NR_ASSERT_LAYOUT_32((sizeof(std::uintptr_t) == 4), "");
  const auto base = reinterpret_cast<std::uintptr_t>(state.records[0].directory);
  return reinterpret_cast<char *>(
      base + static_cast<std::uint32_t>(index) * sizeof(core::SeriesRecord));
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

// 0056BCF0 changes to the composed directory without pushing or restoring CWD.
bool enter_series_cars_directory() {
  char path[0x404];
  const auto *directory = series_directory_0056bbd0(-1);
  const auto *root = series_root_0056bb30();
  format_006c4a91(path, "%s\\%s\\%s\\%s", ::fileGetHomeDir(), root,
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
NR_ASSERT_LAYOUT_32((sizeof(RosterSortNode) == 0x15 &&
              offsetof(RosterSortNode, entry) == 0x10), "");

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
    const auto *directory = series_directory_0056bbd0(-1);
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
  load_series_catalog<known_car_class_00427a00, series_root_0056bb30>(
      server_series_state(), server_category_profile(), category_names_0074dde8);
}
} // namespace server
#else
namespace core {
std::int32_t __cdecl enter_series_cars_directory_0056c1e0();
std::uint32_t __cdecl file_size_005cfe22(PapyFile *);
std::int32_t __cdecl file_read_exact_005cfdb6(PapyFile *, void *,
                                              std::uint32_t);

namespace {
// The canonical series_state view is backed by main_zero_state_00761000.
NR_ASSERT_LAYOUT_32((offsetof(SeriesState, extra_cars) == 0x814), "");
NR_ASSERT_LAYOUT_32((offsetof(CrtThreadData, unknown_18) == 0x18), "");

// The first .lst is scanned for length; the second supplies the writes.
alignas(4) const char series_list_suffixes[] = ".lst\0\0\0\0.lst";
const char series_car_pattern[] = "*.car";
const char series_list_separators[] = "\t\r\n";

__forceinline volatile SeriesState &main_roster_state() { return series_state; }

__forceinline volatile std::int32_t *main_roster_count() {
  return reinterpret_cast<volatile std::int32_t *>(
      main_roster_state().car_count_address);
}

__forceinline volatile CarEntry *main_roster_entries() {
  return reinterpret_cast<volatile CarEntry *>(
      main_roster_state().car_entries_address);
}

__forceinline void increment_roster_count(volatile std::int32_t &value) {
  value = static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 1);
}

// Main 0056C340. The count and entry table stay live across comparisons.
__declspec(noinline) std::uint8_t __cdecl
contains_roster_car_0056c340(const char *name) {
  for (std::int32_t i = 0; i < *main_roster_count(); ++i)
    if (compare_strings_006c6530(name,
                                 main_roster_entries()[i].car->filename) == 0)
      return 1;
  return 0;
}

__forceinline std::int32_t grow_main_roster(std::int32_t capacity,
                                            void **allocation_home) {
  auto &state = main_roster_state();
  const auto next = static_cast<std::uint32_t>(capacity) + 0x80u;
  if (!menus::mem_allocate_005cfce4(allocation_home, next * sizeof(CarEntry)))
    return state.car_capacity;
  auto *const allocation = *reinterpret_cast<void *volatile *>(allocation_home);
  if (!allocation)
    return state.car_capacity;

  auto *const replacement = static_cast<CarEntry *>(allocation);
  // Stock tests next - 1 as signed, then zeros the new rows before the copy.
  if (static_cast<std::int32_t>(next - 1u) >= 0) {
    auto address = reinterpret_cast<std::uintptr_t>(replacement);
    auto remaining = next;
    do {
      volatile auto &entry =
          *::new (reinterpret_cast<void *>(address)) CarEntry;
      entry.flag = 0;
      entry.car = nullptr;
      address += sizeof(CarEntry);
    } while (--remaining);
  }
  auto current = state.car_capacity;
  if (current > 0) {
    auto *const old =
        reinterpret_cast<const unsigned char *>(state.car_entries_address);
    auto *const dest = static_cast<unsigned char *>(allocation);
    const auto bytes = static_cast<std::uint32_t>(current) * sizeof(CarEntry);
    const auto whole = bytes & ~3u;
    __movsd(reinterpret_cast<unsigned long *>(dest),
            reinterpret_cast<const unsigned long *>(old), bytes >> 2);
    __movsb(dest + whole, old + whole, bytes & 3u);
    current = state.car_capacity;
  }
  if (auto *const old = reinterpret_cast<void *>(state.car_entries_address)) {
    memory_free_005cfccc(old);
    current = state.car_capacity;
  }
  current =
      static_cast<std::int32_t>(static_cast<std::uint32_t>(current) + 0x80u);
  state.car_entries_address = reinterpret_cast<std::uintptr_t>(replacement);
  state.car_capacity = current;
  return current;
}

__forceinline ProfileCar *initialize_roster_car(void *allocation) {
  auto *const car = ::new (allocation) ProfileCar;
  auto &fields = static_cast<volatile ProfileCar &>(*car);
  fields.loaded_mask = 0;
  fields.category = 0;
  fields.available = 0;
  fields.value_dd = -1;
  __stosd(reinterpret_cast<unsigned long *>(car->text_d9), 0, 1);
  fields.value_119 = 0;
  fields.allocation_199 = nullptr;
  fields.resource_19d = nullptr;
  fields.resource_1a1 = nullptr;
  fields.resource_1a5 = nullptr;
  fields.byte_1a9 = 0;
  fields.byte_1aa = 1;
  __stosd(reinterpret_cast<unsigned long *>(car->filename), 0, 8);
  car->reset_metadata_004fef00();
  return car;
}

__declspec(noinline) std::int32_t __cdecl
append_main_roster_body(volatile std::uint32_t *homes, void **growth_home) {
  auto *count = main_roster_count();
  auto capacity = main_roster_state().car_capacity;
  if (*count == capacity)
    capacity = grow_main_roster(capacity, growth_home);
  if (*main_roster_count() >= capacity)
    return 0;

  const auto *const name = reinterpret_cast<const char *>(homes[1]);
  if (!file_exists_005cfd74(name))
    return 0;
  ProfileCar *car = nullptr;
  auto **const allocation_home =
      reinterpret_cast<void **>(const_cast<std::uint32_t *>(homes + 1));
  if (menus::mem_allocate_005cfce4(allocation_home, sizeof(ProfileCar)))
    if (auto *const allocation = reinterpret_cast<void *>(homes[1]))
      car = initialize_roster_car(allocation);

  count = main_roster_count();
  auto *entries = main_roster_entries();
  entries[*count].car = car;
  count = main_roster_count();
  entries = main_roster_entries();
  car = entries[*count].car;
  if (!car)
    return 0;

  const auto loaded = car->load_004fe280(name, homes[2], 0, 1);
  count = main_roster_count();
  if (loaded) {
    const auto index = *count;
    auto &slot = main_roster_entries()[index];
    auto *const live_car = static_cast<const volatile ProfileCar *>(slot.car);
    const auto category = live_car->category;
    if (category >= 0 && category < 3 &&
        allows_class_0056c150(live_car->class_d5, -1)) {
      slot.flag = *reinterpret_cast<const volatile std::uint8_t *>(homes);
      count = main_roster_count();
      entries = main_roster_entries();
      auto &state = main_roster_state();
      auto *const category_car =
          static_cast<const volatile ProfileCar *>(entries[*count].car);
      increment_roster_count(state.car_counts[category_car->category]);
      auto *const class_car =
          static_cast<const volatile ProfileCar *>(entries[*count].car);
      increment_roster_count(state.class_counts[class_car->class_d5]);
      increment_roster_count(*count);
      return 1;
    }
  }

  const auto index = *count;
  if (auto *const rejected = main_roster_entries()[index].car) {
    rejected->clear_004fe420(0x3f);
    memory_free_005cfccc(rejected);
    count = main_roster_count();
  }
  const auto rejected_index = *count;
  main_roster_entries()[rejected_index].car = nullptr;
  return 0;
}

// Main 0056C390.
std::int32_t __cdecl
append_roster_car_0056c390(std::uint8_t active, const char *name,
                           std::uint32_t param) {
  volatile std::uint32_t homes[3] = {
      active,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(name)),
      param,
  };
  void *growth_home = nullptr;
  return append_main_roster_body(homes, &growth_home);
}

// Main 006C5B47. One generic delimiter bitmap and one cursor in the CRT TLS
// record; exhaustion still writes the cursor, and freeing a list leaves it.
__declspec(noinline) char *__cdecl
next_roster_token_006c5b47(char *cursor, const char *delimiters) {
  auto &continuation = static_cast<volatile std::uint32_t &>(
      get_thread_data_006cfaf9()->unknown_18[0]);
  std::uint32_t bitmap[8];
  __stosd(reinterpret_cast<unsigned long *>(bitmap), 0, 8);
  for (auto *p = reinterpret_cast<const volatile unsigned char *>(delimiters);
       ;) {
    const auto ch = *p++;
    bitmap[ch >> 5] |= 1u << (ch & 31);
    if (!ch)
      break;
  }
  if (!cursor)
    cursor = reinterpret_cast<char *>(continuation);
  const auto is_delimiter = [&bitmap](unsigned char ch) {
    return (bitmap[ch >> 5] & (1u << (ch & 31))) != 0;
  };
  const auto read_byte = [](const char *p) {
    return *reinterpret_cast<const volatile unsigned char *>(p);
  };
  for (;; ++cursor) {
    const auto ch = read_byte(cursor);
    if (!is_delimiter(ch) || !ch)
      break;
  }
  auto *const token = cursor;
  for (;; ++cursor) {
    const auto ch = read_byte(cursor);
    if (!ch)
      break;
    if (is_delimiter(ch)) {
      *cursor = '\0';
      ++cursor;
      break;
    }
  }
  continuation = reinterpret_cast<std::uintptr_t>(cursor);
  return cursor == token ? nullptr : token;
}

// Main 0056C600.
void __cdecl read_roster_list_0056c600(std::uint8_t include_inactive,
                                       const char *filename,
                                       std::uint32_t param) {
  PapyFile *handle = nullptr;
  if (!fileOpenRead(reinterpret_cast<::PapyFile **>(&handle), filename))
    return;
  const auto size = file_size_005cfe22(handle);
  void *buffer = nullptr;
  if (menus::mem_allocate_005cfce4(&buffer, static_cast<std::uint32_t>(size + 1)) &&
      buffer != nullptr) {
    auto *const text = static_cast<char *>(buffer);
    if (size > 0 && file_read_exact_005cfdb6(handle, text, size)) {
      text[size] = '\0';
      for (char *token = next_roster_token_006c5b47(text, series_list_separators);
           token != nullptr;
           token = next_roster_token_006c5b47(nullptr, series_list_separators)) {
        const char first = token[0];
        const std::uint32_t skip = (first == '-' || first == '+') ? 1u : 0u;
        const std::uint8_t active = (first != '-') ? 1u : 0u;
        const char *const car_name = token + skip;
        if (active == 0 && include_inactive == 0)
          continue;
        if (contains_roster_car_0056c340(car_name))
          continue;
        if (!append_roster_car_0056c390(active, car_name, param)) {
          reinterpret_cast<std::uint8_t *>(&series_state)[0x814] = 1;
        }
      }
    }
    memory_free_005cfccc(buffer);
  }
  file_close_005cfd08(handle);
}
} // namespace

// Main 0056C230.
std::int32_t __cdecl load_series_cars_0056c230(std::int32_t mode,
                                               const char *list_name,
                                               std::uint32_t param) {
  clear_cars_0056c870();
  char default_name[0x24] = {};
  if (!list_name) {
    const std::size_t suffix_len = std::strlen(series_list_suffixes);
    const std::size_t max_copy = 0x23u - suffix_len;
    copy_n_006c4b00(default_name, series_directory_0056c0c0(-1), max_copy);
    const std::size_t prefix_len = std::strlen(default_name);
    std::memcpy(default_name + prefix_len, series_list_suffixes + 8, 5);
    list_name = default_name;
  }
  if (!enter_series_cars_directory_0056c1e0())
    return 0;

  read_roster_list_0056c600(mode >= 1 ? 1u : 0u, list_name, param);
  if (mode == 2) {
    char found_name[0x400] = {};
    if (fileFindFirst(found_name, series_car_pattern)) {
      do {
        if (!contains_roster_car_0056c340(found_name)) {
          if (append_roster_car_0056c390(0, found_name, param)) {
            reinterpret_cast<std::uint8_t *>(&series_state)[0x814] = 1;
          }
        }
      } while (fileFindNext(found_name));
      file_find_done_005cfd32();
    }
  }
  return 1;
}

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
  load_series_catalog<known_car_class_00427a00, series_root_0056c020>(
      series_state, category_profile_00c5c2ac, category_names_0074ed80);
}

extern std::uint8_t main_zero_state_00761000[0x84f000];
using MainRosterStringKey = const char *(__fastcall *)(const ProfileCar *);
using MainRosterNumericKey = float(__fastcall *)(const ProfileCar *);

#pragma runtime_checks("", off)

// Main 0056C940 takes a category. Category 3 is the total, independent of
// the indirect count home consumed by the index accessors.
std::int32_t __declspec(noinline) __cdecl
series_car_count_0056c940(std::int32_t category) {
  const auto &state = main_roster_state();
  return static_cast<std::uint32_t>(category) < 4 ? state.car_counts[category]
                                                  : 0;
}

namespace {
using menus::ResourceNodeBase;
using menus::ResourceTree;

constexpr std::uint32_t main_roster_image = 0x00761000;
constexpr std::uint32_t main_roster_state_address = 0x00c5c2e0;
enum : std::uint32_t {
  main_roster_entries_offset = 0x00c5c2e8 - main_roster_image,
  main_roster_string_offset = 0x00c5caec - main_roster_image,
  main_roster_numeric_offset = 0x00c5caf0 - main_roster_image,
  main_roster_allocator_offset = 0x00fa9d35 - main_roster_image,
  main_roster_guard_offset = 0x00fa9d36 - main_roster_image,
};
NR_ASSERT_LAYOUT_32((main_roster_state_address +
                      offsetof(SeriesState, car_entries_address) ==
                  main_roster_image + main_roster_entries_offset &&
              main_roster_state_address +
                      offsetof(SeriesState, car_count_address) ==
                  0x00c5ca24 &&
              main_roster_state_address + offsetof(SeriesState, car_counts) ==
                  0x00c5ca28 &&
              main_roster_guard_offset < sizeof(main_zero_state_00761000)), "");

template <class T, std::uint32_t Offset> T &main_roster_cell() {
  NR_ASSERT_LAYOUT_32((Offset + sizeof(T) <= sizeof(main_zero_state_00761000)), "");
  return *reinterpret_cast<T *>(main_zero_state_00761000 + Offset);
}

bool valid_main_roster_index(std::int32_t index) {
  return index >= 0 && index < *main_roster_count();
}

volatile CarEntry &main_roster_row(std::uint32_t index) {
  return *reinterpret_cast<volatile CarEntry *>(
      main_roster_state().car_entries_address + index * sizeof(CarEntry));
}

__declspec(noinline) std::uint8_t __cdecl
main_roster_flag_0056c980(std::int32_t index) {
  return valid_main_roster_index(index) ? main_roster_row(index).flag : 0;
}

#pragma pack(push, 1)
struct MainRosterPayload {
  CarEntry row;
  bool __thiscall less_0056d310(const MainRosterPayload *) const;
};
struct MainRosterSortNode {
  ResourceNodeBase links;
  MainRosterPayload payload;
};
// This is the native local and public argument layout, not a copied sentinel.
// The first byte here is at entry ESP (S) minus 0x1d.
struct MainRosterSortFrame {
  ResourceNodeBase *volatile insert_result;
  MainRosterPayload candidate;
  ResourceTree tree;
  std::uint32_t return_address;
  std::uint32_t volatile key_home;
  std::uintptr_t volatile cursor_home;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(MainRosterPayload) == 5 &&
              sizeof(MainRosterSortNode) == 0x15 &&
              offsetof(MainRosterSortNode, payload) == 0x10 &&
              offsetof(MainRosterSortFrame, candidate) == 0x04 &&
              offsetof(MainRosterSortFrame, tree) == 0x09 &&
              offsetof(MainRosterSortFrame, return_address) == 0x1d &&
              offsetof(MainRosterSortFrame, key_home) == 0x21 &&
              offsetof(MainRosterSortFrame, cursor_home) == 0x25), "");

// Preserve the source/destination dword before loading/writing the last byte.
void copy_main_roster_payload(volatile void *destination,
                              const volatile void *source) {
  auto *const dst = static_cast<volatile std::uint8_t *>(destination);
  const auto *const src = static_cast<const volatile std::uint8_t *>(source);
  *reinterpret_cast<volatile std::uint32_t *>(dst) =
      *reinterpret_cast<const volatile std::uint32_t *>(src);
  dst[4] = src[4];
}

// Main 0056D310: compare two roster payloads using the active string or numeric key.
bool __thiscall MainRosterPayload::less_0056d310(
    const MainRosterPayload *other) const {
  auto *const string_key =
      main_roster_cell<MainRosterStringKey volatile, main_roster_string_offset>();
  if (string_key) {
    const char *const candidate_key = string_key(this->row.car);
    const char *const resident_key =
        main_roster_cell<MainRosterStringKey volatile,
                         main_roster_string_offset>()(other->row.car);
    if (candidate_key == resident_key)
      return false;
    if (!candidate_key)
      return true;
    if (!resident_key)
      return false;
    return compare_strings_006c6530(candidate_key, resident_key) < 0;
  }
  const float candidate_value =
      main_roster_cell<MainRosterNumericKey volatile,
                       main_roster_numeric_offset>()(this->row.car);
  const float resident_value =
      main_roster_cell<MainRosterNumericKey volatile,
                       main_roster_numeric_offset>()(other->row.car);
  return resident_value > candidate_value;
}

// The native exit callback at 0056D590 is only RET.
void __cdecl roster_allocator_exit_0056d590() {}

bool main_roster_allocator_initialized() {
  auto &guard =
      main_roster_cell<volatile std::uint8_t, main_roster_guard_offset>();
  const auto flags = guard;
  if (flags & 1u)
    return true;
  guard = static_cast<std::uint8_t>(flags | 1u);
  register_exit_006c4f40(roster_allocator_exit_0056d590);
  return false;
}

void free_main_roster_node(ResourceNodeBase *node) {
  // The second read occurs only when the first read registered the callback.
  if (!main_roster_allocator_initialized())
    main_roster_allocator_initialized();
  memory_free_005cfccc(node);
}

ResourceNodeBase *insert_main_roster_node(ResourceTree &tree,
                                          const MainRosterPayload &candidate) {
  main_roster_allocator_initialized();
  auto &allocator = main_roster_cell<menus::ResourceNodeAllocator,
                                     main_roster_allocator_offset>();
  void *memory = allocator.allocate_0045baa0(
      0x15, 1, menus::node_allocation_name_0073473c);
  if (!memory)
    return &tree.sentinel;
  auto *node = ::new (memory) MainRosterSortNode;
  menus::initialize_node_base_0045b1f0(&node->links);
  copy_main_roster_payload(&node->payload, &candidate);
  auto *parent = &tree.sentinel;
  bool left = true;
  for (auto *cursor = parent->left; cursor;) {
    parent = cursor;
    left = candidate.less_0056d310(
        &reinterpret_cast<const MainRosterSortNode *>(cursor)->payload);
    cursor = left ? cursor->left : cursor->right;
  }
  node->links.parent = parent;
  (left ? parent->left : parent->right) = &node->links;
  node->links.color = 1;
  menus::rebalance_resource_node(tree, &node->links);
  return &node->links;
}

ResourceNodeBase *first_main_roster_node(ResourceTree &tree) {
  auto *root = tree.sentinel.left;
  return root ? menus::bff_minimum_0045b2b0(root) : &tree.sentinel;
}

ResourceNodeBase *remove_main_roster_node(ResourceTree &tree,
                                          ResourceNodeBase *node) {
  if (!tree.count)
    return &tree.sentinel;
  auto *next = node->right;
  if (next) {
    next = menus::bff_minimum_004712e0(next);
  } else {
    auto *walk = node;
    next = walk->parent;
    while (walk == next->right) {
      walk = next;
      next = next->parent;
    }
  }
  --tree.count;
  tree.sentinel.remove_10012af0(node);
  auto &links = static_cast<volatile ResourceNodeBase &>(*node);
  links.left = nullptr;
  links.right = nullptr;
  links.parent = nullptr;
  free_main_roster_node(node);
  return next;
}

void erase_main_roster_branch(ResourceTree &tree, ResourceNodeBase *node);

void free_main_roster_branch_node(ResourceTree &tree, ResourceNodeBase *node) {
  if (auto *left = node->left)
    erase_main_roster_branch(tree, left);
  auto *right = node->right;
  node->left = nullptr;
  if (right)
    erase_main_roster_branch(tree, right);
  node->right = nullptr;
  free_main_roster_node(node);
}

void erase_main_roster_branch(ResourceTree &tree, ResourceNodeBase *node) {
  free_main_roster_branch_node(tree, node);
  --tree.count;
}

void finish_main_roster_tree(ResourceTree &tree) {
  auto &live_tree = static_cast<volatile ResourceTree &>(tree);
  if (auto *root = live_tree.sentinel.left) {
    free_main_roster_branch_node(tree, root);
    const auto count = live_tree.count - 1;
    live_tree.sentinel.left = nullptr;
    live_tree.count = count;
  }
  live_tree.sentinel.left = nullptr;
  live_tree.count = 0;
}
} // namespace

__declspec(noinline) ProfileCar *__cdecl
series_car_0056c9f0(std::int32_t index) {
  return valid_main_roster_index(index) ? main_roster_row(index).car : nullptr;
}

namespace {
__declspec(noinline) void __cdecl
sort_main_roster_body(MainRosterSortFrame *frame) {
  auto &string_key = main_roster_cell<MainRosterStringKey volatile,
                                      main_roster_string_offset>();
  auto &numeric_key = main_roster_cell<MainRosterNumericKey volatile,
                                       main_roster_numeric_offset>();
  string_key = reinterpret_cast<MainRosterStringKey>(frame->key_home);
  numeric_key = nullptr;
  auto &tree = frame->tree;
  tree.count = 0;
  menus::initialize_node_base_0045b1f0(&tree.sentinel);
  tree.sentinel.parent = &tree.sentinel;
  std::int32_t index = 0;
  frame->key_home = 0;
  for (; index < series_car_count_0056c940(3);) {
    auto *car = series_car_0056c9f0(index);
    frame->candidate.row.flag = main_roster_flag_0056c980(index);
    frame->candidate.row.car = car;
    frame->insert_result = insert_main_roster_node(tree, frame->candidate);
    frame->key_home = ++index;
  }

  const bool forward = *reinterpret_cast<const volatile std::uint8_t *>(
                           &frame->cursor_home) != 0;
  auto *first = first_main_roster_node(tree);
  // 56CCBF calls the end iterator with &tree.sentinel rather than &tree.
  // In the forward/no-root path it publishes the sentinel parent FIELD's
  // address; do not normalize this to the true sentinel. Keep its natural
  // payload reads and successor behavior, including any fault.
  if (forward && first == &tree.sentinel)
    first = reinterpret_cast<ResourceNodeBase *>(&tree.sentinel.parent);
  frame->cursor_home = reinterpret_cast<std::uintptr_t>(first);
  const auto output = [&](std::uint32_t position) {
    const auto cursor = frame->cursor_home;
    copy_main_roster_payload(&main_roster_row(position),
                             reinterpret_cast<const void *>(cursor + 0x10));
    frame->cursor_home =
        reinterpret_cast<std::uintptr_t>(menus::bff_successor_0045b280(
            reinterpret_cast<ResourceNodeBase *>(frame->cursor_home)));
  };
  if (forward) {
    for (std::int32_t pos = 0; pos < series_car_count_0056c940(3); ++pos)
      output(pos);
  } else {
    for (auto pos =
             static_cast<std::uint32_t>(series_car_count_0056c940(3)) - 1u;
         pos < 0x80000000u; --pos)
      output(pos);
  }
  while (static_cast<std::int32_t>(tree.count) > 0) {
    auto *const node = first_main_roster_node(tree);
    frame->cursor_home = reinterpret_cast<std::uintptr_t>(node);
    frame->key_home =
        reinterpret_cast<std::uintptr_t>(remove_main_roster_node(tree, node));
  }
  string_key = nullptr;
  numeric_key = nullptr;
  finish_main_roster_tree(tree);
}
} // namespace

// Main 0056CA90.
std::int32_t __cdecl
sort_series_cars_0056ca90(MainRosterStringKey key, std::int32_t forward) {
  if (main_roster_entries() != nullptr) {
    MainRosterSortFrame frame{};
    frame.key_home = reinterpret_cast<std::uintptr_t>(key);
    frame.cursor_home = static_cast<std::uint32_t>(forward);
    sort_main_roster_body(&frame);
  }
  return 1;
}

#pragma runtime_checks("", restore)
} // namespace core
#endif
} // namespace nr2003
