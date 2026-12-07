#include "../platform/msvc_alias.h"
#include "car_resources.h"
#include "crt_startup.h"

#include "series_flag.h"
#include "series_selection.h"

#include <algorithm>
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
// Use the named RTS thunk at Server 005CF7DC rather than an IAT operand.
void __cdecl _memFree(void *);
#endif

namespace nr2003 {
namespace {

struct [[gnu::packed, gnu::may_alias]] ProfileDword {
  std::uint32_t value;
};

NR_ASSERT_LAYOUT_32((offsetof(core::ProfileCar, available) == 0x28), "");
NR_ASSERT_LAYOUT_32((offsetof(core::ProfileCar, text_d9) == 0xD9 &&
              sizeof(core::ProfileCar::text_d9) == sizeof(ProfileDword)), "");
NR_ASSERT_LAYOUT_32((offsetof(core::ProfileCar, value_dd) == 0xDD &&
              offsetof(core::ProfileCar, value_119) == 0x119), "");
NR_ASSERT_LAYOUT_32((offsetof(core::ProfileCar, resource_19d) == 0x19D &&
              offsetof(core::ProfileCar, resource_1a1) == 0x1A1 &&
              offsetof(core::ProfileCar, byte_1a9) == 0x1A9 &&
              offsetof(core::ProfileCar, byte_1aa) == 0x1AA), "");

// Both stock 00444370 bodies use the same ordered stores, including on
// the unaligned second record, before calling the image's metadata reset.
template <auto Reset> void initialize_profile_car(core::ProfileCar &car) {
  auto &record = static_cast<volatile core::ProfileCar &>(car);
  record.loaded_mask = 0;
  record.category = 0;
  record.available = 0;
  record.value_dd = -1;
  reinterpret_cast<volatile ProfileDword *>(car.text_d9)->value = 0;
  record.value_119 = 0;
  record.allocation_199 = nullptr;
  record.resource_19d = nullptr;
  record.resource_1a1 = nullptr;
  record.resource_1a5 = nullptr;
  record.byte_1a9 = 0;
  record.byte_1aa = 1;
  __stosd(reinterpret_cast<unsigned long *>(car.filename), 0,
          sizeof(car.filename) / sizeof(unsigned long));
  (car.*Reset)();
}

template <class T, std::uint32_t Address, std::uint32_t Base, std::size_t Size>
T &image_cell(std::uint8_t (&arena)[Size]) {
  NR_ASSERT_LAYOUT_32((Address >= Base && Address - Base + sizeof(T) <= Size), "");
  return *reinterpret_cast<T *>(arena + (Address - Base));
}

template <auto Clear, std::uint8_t Bit>
void finish_editor_car(core::ProfileCar &car, volatile std::uint8_t &guard) {
  const auto flags = guard;
  if (!(flags & Bit)) {
    guard = static_cast<std::uint8_t>(flags | Bit);
    (car.*Clear)(0x3F);
  }
}

// Main 0056C870..0056C902 and Server 0056C380..0056C412 differ only in
// addresses.
template <auto Clear, class Free>
void clear_cars(core::SeriesState &state, Free free_memory) {
  auto &live = static_cast<volatile core::SeriesState &>(state);
  const auto count = [&] {
    return reinterpret_cast<const volatile std::int32_t *>(
        live.car_count_address);
  };
  auto *current_count = count();
  live.extra_cars = 0;
  for (std::int32_t index = 0; index < *current_count; ++index) {
    const auto *entries =
        reinterpret_cast<const core::CarEntry *>(live.car_entries_address);
    if (auto *car = entries[index].car) {
      (car->*Clear)(0x3F);
      free_memory(car);
    }
    current_count = count();
  }
  if (const auto entries = live.car_entries_address) {
    free_memory(reinterpret_cast<void *>(entries));
  }
  state.car_counts[0] = 0;
  state.car_counts[1] = 0;
  state.car_entries_address = 0;
  state.car_counts[2] = 0;
  state.car_capacity = 0;
  std::fill_n(state.class_counts, 32, 0);
  state.car_counts[3] = 0;
}

} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);

namespace {
constexpr auto profile_car_first = 0x00896988u - 0x00760000u;
constexpr auto profile_car_second =
    profile_car_first + sizeof(core::ProfileCar);
NR_ASSERT_LAYOUT_32((0x00760000u + profile_car_second == 0x00896B33u), "");
NR_ASSERT_LAYOUT_32((profile_car_second + sizeof(core::ProfileCar) <=
              sizeof(server_zero_state_00760000)), "");

void __cdecl finish_profile_cars_00444400() {
  reinterpret_cast<core::ProfileCar *>(server_zero_state_00760000 +
                                       profile_car_second)
      ->clear_004fdf30(0x3F);
  reinterpret_cast<core::ProfileCar *>(server_zero_state_00760000 +
                                       profile_car_first)
      ->clear_004fdf30(0x3F);
}

constexpr auto editor_primary_car_address = 0x008CD890u;
constexpr auto editor_secondary_car_address = 0x008CD670u;
constexpr auto editor_car_guard_address = 0x008CD0A0u;

template <std::uint32_t Address, class T = core::ProfileCar>
T &editor_car_cell() {
  return image_cell<T, Address, 0x00760000u>(server_zero_state_00760000);
}

void __cdecl finish_editor_primary_car_00497ba0() {
  finish_editor_car<&core::ProfileCar::clear_004fdf30, 0x02>(
      editor_car_cell<editor_primary_car_address>(),
      editor_car_cell<editor_car_guard_address, volatile std::uint8_t>());
}

void __cdecl finish_editor_secondary_car_00497c50() {
  finish_editor_car<&core::ProfileCar::clear_004fdf30, 0x04>(
      editor_car_cell<editor_secondary_car_address>(),
      editor_car_cell<editor_car_guard_address, volatile std::uint8_t>());
}
} // namespace

void __cdecl cpp_initializer_00444360() {
  initialize_profile_car<&core::ProfileCar::reset_metadata_004fea10>(
      *reinterpret_cast<core::ProfileCar *>(server_zero_state_00760000 +
                                            profile_car_first));
  initialize_profile_car<&core::ProfileCar::reset_metadata_004fea10>(
      *reinterpret_cast<core::ProfileCar *>(server_zero_state_00760000 +
                                            profile_car_second));
  register_exit_006c4a50(finish_profile_cars_00444400);
}

// Server 00497B30 initializes the primary; 00497B90 registers its exit.
void __cdecl initialize_editor_primary_car_00497b20() {
  initialize_profile_car<&core::ProfileCar::reset_metadata_004fea10>(
      editor_car_cell<editor_primary_car_address>());
  register_exit_006c4a50(finish_editor_primary_car_00497ba0);
}

// Server 00497BE0 initializes the secondary; 00497C40 registers its exit.
void __cdecl initialize_editor_secondary_car_00497bd0() {
  initialize_profile_car<&core::ProfileCar::reset_metadata_004fea10>(
      editor_car_cell<editor_secondary_car_address>());
  register_exit_006c4a50(finish_editor_secondary_car_00497c50);
}

constexpr std::uint32_t series_state_address = 0x00c5b350;
NR_ASSERT_LAYOUT_32((series_state_address +
                  offsetof(core::SeriesState, car_count_address) ==
              0x00c5ba94), "");
NR_ASSERT_LAYOUT_32((series_state_address +
                  offsetof(core::SeriesState, car_entries_address) ==
              0x00c5b358), "");
NR_ASSERT_LAYOUT_32((series_state_address + offsetof(core::SeriesState, extra_cars) ==
              0x00c5bb64), "");

void __cdecl clear_cars_0056c380() {
  auto &state = *reinterpret_cast<core::SeriesState *>(
      server_zero_state_00760000 + (series_state_address - 0x00760000));
  clear_cars<&core::ProfileCar::clear_004fdf30>(state, [](void *memory) {
    ::_memFree(memory);
  }); // Server 005CF7DC, RTS import.
}

} // namespace server
#else
namespace core {

extern std::uint8_t main_zero_state_00761000[0x84f000];

namespace {
void __cdecl finish_profile_cars_00444400() {
  profile_car_00897ac3.clear_004fe420(0x3F);
  profile_car_00897918.clear_004fe420(0x3F);
}

// 004980E0 clears secondary then primary; 00498285..0049830B uses both records.
constexpr auto editor_primary_car_address = 0x008CE820u;
constexpr auto editor_secondary_car_address = 0x008CE600u;
constexpr auto editor_car_guard_address = 0x008CE030u;

template <std::uint32_t Address, class T = ProfileCar> T &editor_car_cell() {
  return image_cell<T, Address, 0x00761000u>(main_zero_state_00761000);
}

void __cdecl finish_editor_primary_car_00497c40() {
  finish_editor_car<&ProfileCar::clear_004fe420, 0x02>(
      editor_car_cell<editor_primary_car_address>(),
      editor_car_cell<editor_car_guard_address, volatile std::uint8_t>());
}

void __cdecl finish_editor_secondary_car_00497cf0() {
  finish_editor_car<&ProfileCar::clear_004fe420, 0x04>(
      editor_car_cell<editor_secondary_car_address>(),
      editor_car_cell<editor_car_guard_address, volatile std::uint8_t>());
}
} // namespace

void __cdecl cpp_initializer_00444360() {
  initialize_profile_car<&ProfileCar::reset_metadata_004fef00>(
      profile_car_00897918);
  initialize_profile_car<&ProfileCar::reset_metadata_004fef00>(
      profile_car_00897ac3);
  register_exit_006c4f40(finish_profile_cars_00444400);
}

// Main 00497BD0 initializes the primary; 00497C30 registers its exit.
void __cdecl initialize_editor_primary_car_00497bc0() {
  initialize_profile_car<&ProfileCar::reset_metadata_004fef00>(
      editor_car_cell<editor_primary_car_address>());
  register_exit_006c4f40(finish_editor_primary_car_00497c40);
}

// Main 00497C80 initializes the secondary; 00497CE0 registers its exit.
void __cdecl initialize_editor_secondary_car_00497c70() {
  initialize_profile_car<&ProfileCar::reset_metadata_004fef00>(
      editor_car_cell<editor_secondary_car_address>());
  register_exit_006c4f40(finish_editor_secondary_car_00497cf0);
}

void __cdecl clear_cars_0056c870() {
  clear_cars<&ProfileCar::clear_004fe420>(
      series_state, [](void *memory) { memory_free_005cfccc(memory); });
}

} // namespace core
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace server {
namespace {
constexpr auto opponent_roster_address = 0x008CD87Cu;
constexpr auto opponent_roster_allocator_address = 0x00FA0DE0u;
constexpr auto register_roster_exit = register_exit_006c4a50;
} // namespace
#else
namespace core {
namespace {
constexpr auto opponent_roster_address = 0x008CE80Cu;
constexpr auto opponent_roster_allocator_address = 0x00FA1D80u;
constexpr auto register_roster_exit = register_exit_006c4f40;
} // namespace
#endif

namespace {
struct OpponentRosterNode {
  std::uint8_t prefix[8];
  OpponentRosterNode *volatile left;
  OpponentRosterNode *volatile right;
};

struct OpponentRoster {
  std::uint32_t volatile count;
  OpponentRosterNode *volatile first;
  OpponentRosterNode *volatile *volatile first_link;
  OpponentRosterNode *volatile root;
  std::uint32_t volatile field_10;

  void __thiscall destroy_node(OpponentRosterNode *node);

  void destroy_child_subtrees(OpponentRosterNode *node) {
    if (auto *left = node->left) {
      destroy_node(left);
    }
    auto *right = node->right;
    node->left = nullptr;
    if (right) {
      destroy_node(right);
    }
    // The caller clears the right link at its own native store point.
  }
};

NR_ASSERT_LAYOUT_32((offsetof(OpponentRosterNode, left) == 0x08 &&
              offsetof(OpponentRosterNode, right) == 0x0C), "");
NR_ASSERT_LAYOUT_32((offsetof(OpponentRoster, count) == 0x00 &&
              offsetof(OpponentRoster, first) == 0x04 &&
              offsetof(OpponentRoster, first_link) == 0x08 &&
              offsetof(OpponentRoster, root) == 0x0C &&
              offsetof(OpponentRoster, field_10) == 0x10 &&
              sizeof(OpponentRoster) == 0x14), "");

// Main 0049CD60 / Server 0049CCC0 is the allocator's single-RET exit callback.
__declspec(noinline) void __cdecl finish_opponent_roster_allocator() {}

volatile std::uint8_t &opponent_roster_allocator_guard() {
  // Main 00FA1D99 / Server 00FA0DF9.
  return editor_car_cell<opponent_roster_allocator_address + 0x19u,
                         volatile std::uint8_t>();
}

bool register_roster_allocator_exit_if_clear(volatile std::uint8_t &guard,
                                             std::uint8_t flags) {
  if (flags & 1u) {
    return false;
  }
  guard = static_cast<std::uint8_t>(flags | 1u);
  register_roster_exit(finish_opponent_roster_allocator);
  return true;
}

// Main 0049CD20 / Server 0049CC80 returns the allocator's canonical address.
__declspec(noinline) std::uint8_t *__fastcall get_opponent_roster_allocator() {
  auto &guard = opponent_roster_allocator_guard();
  register_roster_allocator_exit_if_clear(guard, guard);
  return &editor_car_cell<opponent_roster_allocator_address, std::uint8_t>();
}

void free_opponent_roster_node(OpponentRosterNode *node) {
#if defined(NR2003_SERVER_FOREGROUND)
  ::_memFree(node);
#else
  memory_free_005cfccc(node);
#endif
}

// Main 0049C910 / Server 0049C870: thiscall with one stack argument.
__declspec(noinline) void __thiscall OpponentRoster::destroy_node(
    OpponentRosterNode *node) {
  if (!node) {
    return;
  }
  destroy_child_subtrees(node);
  auto &guard = opponent_roster_allocator_guard();
  const auto flags = guard;
  node->right = nullptr;
  if (register_roster_allocator_exit_if_clear(guard, flags)) {
    register_roster_allocator_exit_if_clear(guard, guard);
  }
  free_opponent_roster_node(node);
  count = count - 1u;
}

// Main 00497D70 / Server 00497CD0.
void __cdecl finish_opponent_roster() {
  auto &guard =
      editor_car_cell<editor_car_guard_address, volatile std::uint8_t>();
  const auto flags = guard;
  if (flags & 8u) {
    return;
  }
  auto &tree = editor_car_cell<opponent_roster_address, OpponentRoster>();
  auto *root = tree.root;
  guard = static_cast<std::uint8_t>(flags | 8u);
  if (root) {
    tree.destroy_child_subtrees(root);
    root->right = nullptr;
    get_opponent_roster_allocator();
    auto &allocator_guard = opponent_roster_allocator_guard();
    register_roster_allocator_exit_if_clear(allocator_guard, allocator_guard);
    free_opponent_roster_node(root);
  }
  tree.root = nullptr;
  tree.count = 0;
}
} // namespace

// Main 00497D30 / Server 00497C90 initializes the tree before
// Main 00497D60 / Server 00497CC0 registers its exit.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl initialize_opponent_roster_00497c80()
#else
void __cdecl initialize_opponent_roster_00497d20()
#endif
{
  auto &tree = editor_car_cell<opponent_roster_address, OpponentRoster>();
  tree.first_link = &tree.first;
  tree.count = 0;
  tree.first = nullptr;
  tree.root = nullptr;
  tree.field_10 = 0;
  register_roster_exit(finish_opponent_roster);
}

} // namespace core or server
} // namespace nr2003
