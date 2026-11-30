#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "background_state_acquire.h"
#include "embedded_car_interface.h"
#include "game_main.h"
#include "game_server_track_extended.h"
#include "menus/resource_balance.h"
#include "network/context_protected.h"
#include "network/context_protocol.h"
#include "protected_integer_lifecycle_internal.h"
#include "runtime/rts.h"
#include "short_model_reset.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <intrin.h>

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const void *const persistent_object_table_006e87e4[3];
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t track_range_directory_00bdae08[];
extern void *selected_model_0075fba8;
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
const std::uint8_t *__cdecl background_configuration_0055a190();

struct StartupTrackRules;
StartupTrackRules *__cdecl race_interface_005385f0();
std::int32_t __cdecl race_mode_005094c0();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
bool __cdecl is_socket_context_005c2800(const void *);
std::int32_t __cdecl context_index_005c2920(const std::uint8_t *);

std::uint32_t __fastcall prepare_embedded_car_004f5ca0(void *car);
void __fastcall update_embedded_car_004f5d10(void *car);
std::uint32_t __cdecl selected_model_index_0055a610();
void __fastcall reset_embedded_car_0052d420(void *, void *, std::uint32_t);

struct ProtectedRecord {
  std::uint8_t *__thiscall construct_float_record_004f5e30();
  std::uint8_t *__thiscall construct_double_record_004f6070();
  void __thiscall initialize_float_pool_004f62e0();
};

// Server 00F6DB6C is shared by the session and car float records.
network::ProtectedPool *float_pool() {
  return reinterpret_cast<network::ProtectedPool *>(server_zero_state_00760000 +
                                                    0x80db6c);
}

namespace {
using Word = std::uint32_t;
using network::ProtectedPool;

#pragma pack(push, 1)
template <class T> struct PackedField {
  T value;
};
#pragma pack(pop)

template <class T = Word>
volatile T &field(void *object, std::size_t offset = 0) {
  auto *bytes = static_cast<std::uint8_t *>(object);
  return reinterpret_cast<volatile PackedField<T> *>(bytes + offset)->value;
}

std::uint8_t *server_cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

ProtectedPool *double_pool() {
  return reinterpret_cast<ProtectedPool *>(server_cell(0x00f6e178));
}

// Both native constructors reload the bucket base immediately after each
// lock increment, unlike the out-of-line 004F6410 allocator.
Word *allocate_inline_record_cells(void *record, ProtectedPool *pool) {
  using core::integer_lifecycle_detail::allocate_cell;
  field<Word *>(record, 8) = allocate_cell(pool, field<std::int32_t>(pool, 4));
  field<Word *>(record, 0) = allocate_cell(pool, field<std::int32_t>(pool, 4));
  auto *const check = allocate_cell(pool, field<std::int32_t>(pool, 4));
  auto *const key = field<Word *>(record, 8);
  field<Word *>(record, 4) = check;
  return key;
}

void allocate_record_cells(void *record, ProtectedPool *pool) {
  field<Word *>(record, 8) = network::allocate_protected_cell_004f6900(pool);
  field<Word *>(record, 0) = network::allocate_protected_cell_004f6900(pool);
  field<Word *>(record, 4) = network::allocate_protected_cell_004f6900(pool);
}

void initialize_record_lock(std::uint8_t *record) {
  // Server 005F5380 takes (lock, 0x20) but forwards only the lock to Win32.
  initialize_protected_lock_005f5380(record + 0xc, 0x20u);
}

void destroy_record_lock(std::uint8_t *record) {
  // Server 005F5390.
  destroy_protected_lock_005f5390(record + 0xc);
}

} // namespace

// Server 004F62E0 ignores ECX. Its cold path never clears the descriptor first.
__declspec(noinline) void __thiscall ProtectedRecord::
    initialize_float_pool_004f62e0() {
  auto &ready = field<std::uint8_t>(server_cell(0x00f7119a));
  if (ready)
    return;

  auto *const pool = static_cast<volatile ProtectedPool *>(float_pool());
  auto *const storage = server_cell(0x00f6f988);
  pool->cell_width = 4;
  pool->buckets = reinterpret_cast<network::ProtectedPoolBucket *>(storage);
  pool->bucket_count = 5;
  Word index = 0;
  Word offset = 0;
  do {
    ++index;
    field(pool->buckets, offset) = 0xffffffffu;
    field(pool->buckets, offset + 8) = 0;
    field(pool->buckets, offset + 4) = 0;
    const auto count = pool->bucket_count;
    offset += 12;
    if (static_cast<std::int32_t>(index) >= count)
      break;
  } while (true);

  const auto width = pool->cell_width;
  Word cursor = reinterpret_cast<Word>(storage) + 0x3c;
  const Word end =
      cursor + static_cast<Word>(0x17c4 / width) * static_cast<Word>(width);
  index = 0;
  while (cursor < end) {
    offset = index * 12;
    const Word next = field(pool->buckets, offset + 8);
    field(reinterpret_cast<void *>(cursor)) = next;
    field(pool->buckets, offset + 8) = cursor;
    auto &count = field(pool->buckets, offset + 4);
    count = count + 1u;
    const auto step = static_cast<Word>(pool->cell_width);
    const auto buckets = static_cast<Word>(pool->bucket_count);
    cursor += step;
    if (++index == buckets)
      index = 0;
  }
  ready = 1;
  field(server_cell(0x00f71188)) = static_cast<Word>(rdtsc_005cf80c());
}

// Server 004F5E30 uses inline allocation and direct calls to 005CF80C.
__declspec(noinline)
std::uint8_t *__thiscall ProtectedRecord::construct_float_record_004f5e30() {
  auto *const record = reinterpret_cast<std::uint8_t *>(this);
  auto *const pool = float_pool();
  auto &ready = field<std::uint8_t>(server_cell(0x00f7119a));
  auto *const mask_address = server_cell(0x00f71188);
  if (!ready) {
    network::initialize_protected_pool_004f6a80(
        pool, nullptr, server_cell(0x00f6f988), 0x1800, 5);
    ready = 1;
    field(mask_address) = static_cast<Word>(rdtsc_005cf80c());
  }
  auto *const key = allocate_inline_record_cells(record, pool);
  field(key) = static_cast<Word>(rdtsc_005cf80c());
  auto *const seeded_key = field<Word *>(record, 8);
  auto *encoded = field<Word *>(record, 0);
  field(encoded) = field(seeded_key);
  encoded = field<Word *>(record, 0);
  const Word mask = field(mask_address);
  auto *const check = field<Word *>(record, 4);
  field(check) = field(encoded) ^ mask;
  initialize_record_lock(record);
  return record;
}

// Server 005A3474 / 005A34E0 / 005A354C / 005BEB0E use this sequence.
void construct_float_record_with_refill(std::uint8_t *record) {
  reinterpret_cast<ProtectedRecord *>(record)->initialize_float_pool_004f62e0();
  allocate_record_cells(record, float_pool());
  refill_key_004f63d0(record, nullptr, field<Word *>(record, 8), 4);
  auto *const key = field<Word *>(record, 8);
  auto *encoded = field<Word *>(record, 0);
  field(encoded) = field(key);
  encoded = field<Word *>(record, 0);
  auto *const check = field<Word *>(record, 4);
  network::xor_bytes_00425e80(record, nullptr, check, encoded,
                              server_cell(0x00f71188), 4);
  initialize_record_lock(record);
}

// Server 0054F390 inlines all three pool returns with a 0x600 scan limit.
void destroy_float_record_0054f390(std::uint8_t *record) {
  auto *const pool = float_pool();
  using core::integer_lifecycle_detail::free_cell;
  auto count = field<std::int32_t>(pool, 4);
  auto *cell = field<Word *>(record, 8);
  free_cell(pool, cell, 0x600, count);
  for (unsigned offset : {0u, 4u}) {
    cell = field<Word *>(record, offset);
    count = field<std::int32_t>(pool, 4);
    free_cell(pool, cell, 0x600, count);
  }
  destroy_record_lock(record);
}

// Server 004F6070. The double record has its own pool, guard and two-word mask.
__declspec(noinline)
std::uint8_t *__thiscall ProtectedRecord::construct_double_record_004f6070() {
  auto *const record = reinterpret_cast<std::uint8_t *>(this);
  auto *const pool = double_pool();
  auto *const mask = server_cell(0x00f71190);
  auto &ready = field<std::uint8_t>(server_cell(0x00f7119b));
  if (!ready) {
    core::initialize_background_double_pool_0040c1f0(
        pool, nullptr, server_cell(0x00f6e188), 0x1800, 5);
    ready = 1;
    field(mask, 0) = static_cast<Word>(rdtsc_005cf80c());
    field(mask, 4) = static_cast<Word>(rdtsc_005cf80c());
  }
  auto *const key = allocate_inline_record_cells(record, pool);
  field(key, 0) = static_cast<Word>(rdtsc_005cf80c());
  field(key, 4) = static_cast<Word>(rdtsc_005cf80c());
  auto *const seeded_key = field<Word *>(record, 8);
  auto *plain = field<Word *>(record, 0);
  field(plain, 0) = field(seeded_key, 0);
  field(plain, 4) = field(seeded_key, 4);

  plain = field<Word *>(record, 0);
  auto *const encoded = field<Word *>(record, 4);
  const Word low = field(plain, 0);
  field(encoded, 0) = low ^ field(mask, 0);
  const Word high = field(plain, 4);
  field(encoded, 4) = high ^ field(mask, 4);
  initialize_record_lock(record);
  return record;
}

namespace {

// These two copies advance one word at a time, even if the ranges overlap.
void copy_words(void *destination, void *source, std::size_t size) {
  for (std::size_t offset = 0; offset != size; offset += sizeof(Word))
    field(destination, offset) = field(source, offset);
}

std::uint8_t *model_damage(Word index) {
  return reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      index * 0x2214u + 0x1327u);
}

// Server 004F5DC0 / 00567120.
void *__fastcall embedded_car_damage_004f5dc0(void *car) {
  return model_damage(field(car, 0x5b2));
}
} // namespace

// Server 00567140 returns the copied row, not the live damage.
std::uint8_t *__cdecl snapshot_model_damage_00567140(std::int32_t slot) {
  const auto index = static_cast<Word>(slot);
  auto *const copy = server_cell(0x00c52570) + index * 0x68u;
  copy_words(copy, model_damage(index), 0x68);
  return copy;
}

// Server 00567170 commits the copy before sending the socket mark.
Word __cdecl restore_model_damage_00567170(std::int32_t slot) {
  const auto index = static_cast<Word>(slot);
  auto *const damage = model_damage(index);
  auto *const model = damage - 0x1327;
  copy_words(damage, server_cell(0x00c52570) + index * 0x68u, 0x68);
  field(model, 0x1323) = interrupt_count_005f77e0();
  field(model, 0x131b) = 0;
  field(model, 0x131f) = 0;
  if (is_socket_context_005c2800(field<void *>(model, 0x138f))) {
    const Word context =
        context_index_005c2920(field<std::uint8_t *>(model, 0x138f));
    const Word bit = 1u << (context & 31u);
    auto &bits = field(model, 0x131b + (context >> 5u) * 4u);
    bits = bits | bit;
    return bit;
  }
  return 0;
}

namespace {

// Server 004F5DD0 and 004F5DE0 read the slot from the embedded car.
void *__fastcall snapshot_embedded_car_damage_004f5dd0(void *car) {
  return snapshot_model_damage_00567140(
      static_cast<std::int32_t>(field(car, 0x5b2)));
}

Word __fastcall restore_embedded_car_damage_004f5de0(void *car) {
  return restore_model_damage_00567170(
      static_cast<std::int32_t>(field(car, 0x5b2)));
}
bool __fastcall embedded_car_false_004f5da0(void *) { return false; }
float __fastcall embedded_car_zero_004f5db0(void *) { return 0.0f; } // 006E9454

std::uint8_t *auxiliary_record(void *car) {
  return server_cell(0x00b31e90) + field(car, 0x5b2) * 0x32cu;
}

// Server 004F5DF0 / 005A0F40 and 004F5E10 / 005A0F50.
void *__fastcall embedded_car_position_004f5df0(void *car) {
  auto *const record = auxiliary_record(car);
  return (field<std::uint8_t>(record, 0x324) & 2u) ? record + 4 : nullptr;
}
void *__fastcall embedded_car_motion_004f5e10(void *car) {
  auto *const record = auxiliary_record(car);
  return (field<std::uint8_t>(record, 0x324) & 4u) ? record + 0xb4 : nullptr;
}

// Server 004FFA60 / 00535C90. The selected model uses the special segment.
void *pit_lane_record_004ffa60(std::int32_t lane) {
  auto *const directory = track_range_directory_00bdae08;
  Word segment;
  if (lane == 0x7fffffff) {
    segment = field(directory, 8);
  } else {
    segment = 0;
    auto *entry = directory + 0xc;
    while (field<std::int32_t>(entry, 4) <= lane) {
      lane =
          static_cast<std::int32_t>(static_cast<Word>(lane) - field(entry, 4));
      ++segment;
      entry += 0x394;
    }
  }
  return server_cell(0x00b6e4f0) + segment * 0x40u;
}

void *__fastcall select_embedded_car_lane_0052e330(void *car) {
  auto *const selected = static_cast<void *volatile &>(selected_model_0075fba8);
  auto lane = field<std::int32_t>(car, 0x1397);
  if (car == selected)
    lane = 0x7fffffff;
  else if (race_mode_005094c0() == 5 ||
           (race_mode_005094c0() == 7 && field<std::int32_t>(car, 0x139b) < 0))
    lane = 0;
  auto *const record = pit_lane_record_004ffa60(lane);
  field<void *>(car, 0x21e8) = record;
  return record;
}

// Server 0059F580 is a return-only virtual method with one stack argument.
void __fastcall embedded_car_ignore_lane_0059f580(void *, void *,
                                                  std::int32_t) {}

// Server 0059F590 replaces the receiver and forwards the lane to race slot
// +0x28.
void __fastcall notify_embedded_car_lane_0059f590(void *, void *,
                                                  std::int32_t lane) {
  auto *const race = race_interface_005385f0();
  auto *const table = field<void *>(race);
  using Notify = void(__thiscall *)(StartupTrackRules *, std::int32_t);
  field<Notify>(table, 0x28)(race, lane);
}

using AuxiliaryLane = decltype(&embedded_car_ignore_lane_0059f580);

// Server 0059F570 and 005665E0 are return-only client methods.
void __fastcall ignore_client_lane_0059f570(void *, void *, std::int32_t) {}
void __fastcall ignore_client_reset_005665e0(void *, void *, std::int32_t) {}

const AuxiliaryLane auxiliary_server_table_006f2dec[]{
    embedded_car_ignore_lane_0059f580, notify_embedded_car_lane_0059f590};
const AuxiliaryLane auxiliary_client_table_006f4e18[]{
    ignore_client_lane_0059f570, ignore_client_reset_005665e0};

struct EmbeddedCarTable {
  decltype(&prepare_embedded_car_004f5ca0) prepare;
  decltype(&embedded_car_damage_004f5dc0) damage;
  decltype(&snapshot_embedded_car_damage_004f5dd0) snapshot_damage;
  decltype(&restore_embedded_car_damage_004f5de0) restore_damage;
  decltype(&update_embedded_car_004f5d10) update;
  decltype(&embedded_car_false_004f5da0) query_flag;
  decltype(&embedded_car_zero_004f5db0) query_scalar;
  decltype(&embedded_car_position_004f5df0) position;
  decltype(&embedded_car_motion_004f5e10) motion;
  decltype(&select_embedded_car_lane_0052e330) select_lane;
};
static_assert(sizeof(EmbeddedCarTable) == 0x28);
} // namespace

// Server 004F5450 / 00562960.
void __cdecl auxiliary_server_startup_004f5450() {
  core::publish_auxiliary_rows(server_cell(0x00b31e90),
                               auxiliary_server_table_006f2dec);
}

void __cdecl auxiliary_client_startup_00562960() {
  core::publish_auxiliary_rows(server_cell(0x00c07818),
                               auxiliary_client_table_006f4e18);
}

// Server 0051A240. The incoming stack words remain live through the stores.
#pragma runtime_checks("", off)
#pragma intrinsic(_AddressOfReturnAddress, __movsd)
__declspec(noinline)
Word __thiscall EmbeddedCarGeometry::initialize_0051a240(Word, Word, Word) {
  const auto *const arguments =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const auto receiver = reinterpret_cast<Word>(this);
  field(this, 0x56e) = arguments[0];
  const Word template_index = arguments[1];
  field(this, 0x566) = template_index;

  const Word map_offset = template_index * 4u;
  Word map = field(car_template_head_00726280);
  field(this, 0x56a) = field(reinterpret_cast<void *>(map + map_offset));
  map = field(car_template_head_00726280);
  const Word row = field(reinterpret_cast<void *>(map + map_offset));
  // 0051A282 uses the clear DF from the calling convention, even on overlap.
  __movsd(reinterpret_cast<unsigned long *>(receiver + 0x444u),
          reinterpret_cast<const unsigned long *>(row + 0x44u), 10);

  // 00557870 only forms the word address; each load reads the live owner.
  const auto config = reinterpret_cast<Word>(server_cell(0x00c023c0));
  for (Word i = 0; static_cast<std::int32_t>(i) <
                   static_cast<std::int32_t>(field(this, 0x444) + 2u);
       ++i) {
    const Word value =
        field(reinterpret_cast<void *>(config + (0x66u + i) * 4u));
    field(reinterpret_cast<void *>(receiver + 0x448u + i * 4u)) = value;
  }

  const Word final = field(reinterpret_cast<void *>(config + 0x6eu * 4u));
  const Word setup = arguments[2];
  field(this, 0x468) = final;
  field(this, 0x46c) = setup;
  return final;
}
#pragma runtime_checks("", restore)

// Server 004F5CA0 / 0051A240. Keep the live table reads in native order.
std::uint32_t __fastcall prepare_embedded_car_004f5ca0(void *car) {
  auto *const bytes = static_cast<std::uint8_t *>(car);
  const auto flags = reinterpret_cast<const volatile PackedField<Word> *>(
                         background_configuration_0055a190() + 0x4c)
                         ->value;
  const auto context = field(server_cell(0x00870b44));
  const auto kind = field(car, 0x121a);
  field(car, 0x58e) = flags & 0x02000000u ? 0 : context;
  field(car, 0x592) = field(car, 0x1216);
  field(car, 0x596) = kind;
  const auto map_index = field(car, 0x58e) + field(car, 0x596) * 6u;
  auto *const config = reinterpret_cast<void *>(
      field(car_configuration_map_00724ab8, map_index * 4u));
  field<void *>(car, 0x58a) = config;
  field(car, 0x582) = field(config, 0x1bc);
  field(car, 0x586) = field(config, 0x1c0);

  auto *const live_config = field<void *>(car, 0x58a);
  const auto setup = field(live_config, 0x98);
  const auto id = field(live_config);
  auto *const model = bytes + 0xc;
  field<void *>(model, 0x56e) = car;
  field(model, 0x566) = id;
  const auto &templates =
      *reinterpret_cast<const std::uint8_t *const *volatile *>(
          car_template_head_00726280);
  field<const std::uint8_t *>(model, 0x56a) = templates[id];
  std::memcpy(model + 0x444, templates[id] + 0x44, 0x28);
  auto *const parameters = server_cell(0x00c023c0);
  for (unsigned i = 0; static_cast<std::int32_t>(i) <
                       static_cast<std::int32_t>(field(model, 0x444) + 2u);
       ++i)
    field(model, 0x448 + i * 4u) = field(parameters, (0x66 + i) * 4u);
  const auto final = field(parameters, 0x6e * 4u);
  field(model, 0x468) = final;
  field(model, 0x46c) = setup;
  return final;
}

// Server 004F5D10. The sample copy at 005F5B30 is forward.
void __fastcall update_embedded_car_004f5d10(void *car) {
  if (field<std::uint8_t>(car, 0x59b)) {
    auto *const samples = server_cell(0x00b31f5c) + field(car, 0x5b2) * 0x32cu;
    if (field(field<void *>(car, 0x13a7), 8) == 1 &&
        field(samples, 0x19c) == 0) {
      copy_words(samples, samples + 0x98, 0x98);
      copy_words(samples + 0x130, samples + 0x13c, 12);
      copy_words(samples + 0x148, samples + 0x154, 12);
    }
    reset_embedded_car_0052d420(car, nullptr, 0);
    return;
  }
  const auto index = field(car, 0x5b2);
  if (index == selected_model_index_0055a610() && field(car, 4)) {
    std::uint8_t packet[0x40];
    build_embedded_car_packet_005a1b50(packet);
    receive_embedded_car_packet_005a1250(car, nullptr, packet);
  }
}

extern const EmbeddedCarTable svcar_embedded_table_006f2dc4{
    prepare_embedded_car_004f5ca0,
    embedded_car_damage_004f5dc0,
    snapshot_embedded_car_damage_004f5dd0,
    restore_embedded_car_damage_004f5de0,
    update_embedded_car_004f5d10,
    embedded_car_false_004f5da0,
    embedded_car_zero_004f5db0,
    embedded_car_position_004f5df0,
    embedded_car_motion_004f5e10,
    select_embedded_car_lane_0052e330,
};

namespace {
struct CarTreeNode {
  menus::ResourceNodeBase links;
  void *snapshot;
};
static_assert(offsetof(CarTreeNode, snapshot) == 0x10 &&
              sizeof(CarTreeNode) == 0x14);

// Native exit callback 0059CFD0 contains only RET.
void __cdecl first_car_tree_pool_exit_0059cfd0() {}

// Server 0059CA50 and its 0059CF60 pool guard. The allocator at 0045BAA0
// ignores its receiver, count and label. It calls the Server _memAlloc thunk.
menus::ResourceNodeBase *insert_car_tree_0059ca50(menus::ResourceTree &tree,
                                                  void *snapshot) {
  auto &guard = field<std::uint8_t>(server_cell(0x00fa8c36));
  const auto previous = guard;
  if (!(previous & 1u)) {
    guard = previous | 1u;
    register_exit_006c4a50(first_car_tree_pool_exit_0059cfd0);
  }
  void *allocation = nullptr;
  if (static_cast<int>(::_memAlloc(&allocation, sizeof(CarTreeNode))) == 0 ||
      !allocation)
    return &tree.sentinel;
  auto *const node = static_cast<CarTreeNode *>(allocation);
  menus::initialize_node_base_0045b1f0(&node->links);
  node->snapshot = snapshot;

  auto *parent = &tree.sentinel;
  auto *link = &parent->left;
  while (*link) {
    parent = *link;
    const auto key = reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<CarTreeNode *>(parent)->snapshot);
    link = reinterpret_cast<std::uintptr_t>(snapshot) < key ? &parent->left
                                                            : &parent->right;
  }
  node->links.parent = parent;
  *link = &node->links;
  node->links.color = 1;
  menus::rebalance_resource_node(tree, &node->links);
  return &node->links;
}

// Server 0059B880. The tree stores the pointer itself, not a lane ID. It
// does not add a reference. Service clear at 0059B5F0 releases each entry.
bool publish_svcar_descriptor_0059b880(
    core::BackgroundStateServicePrefix *service, void *snapshot) {
  auto &tree = *reinterpret_cast<menus::ResourceTree *>(
      reinterpret_cast<std::uint8_t *>(service) + 0xf);
  const auto requested = reinterpret_cast<std::uintptr_t>(snapshot);
  menus::ResourceNodeBase *candidate = nullptr;
  for (auto *node = tree.sentinel.left; node;) {
    const auto key = reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<CarTreeNode *>(node)->snapshot);
    if (key < requested) {
      node = node->right;
    } else {
      candidate = node;
      node = node->left;
    }
  }
  if (candidate &&
      reinterpret_cast<std::uintptr_t>(
          reinterpret_cast<CarTreeNode *>(candidate)->snapshot) <= requested)
    return true;
  return insert_car_tree_0059ca50(tree, snapshot) != &tree.sentinel;
}
} // namespace

// Server 005BEDA0. Refresh the prior cache before the archive sees either
// range.
std::uint32_t __fastcall archive_svcar_descriptor_005beda0(void *object, void *,
                                                           Archive *archive) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  auto *const cache = bytes + 0x19e6;
  if (auto *const prior = field<void *>(object, 0x1a7e))
    copy_words(cache, prior, 0x98);
  field(object, 0x0c) = 0;
  field(object, 0x10) = 0;
  if (archive->transferBytes(bytes + 8, 0x2214) == 0 ||
      archive->transferBytes(bytes + 0x221c, 1) == 0)
    return 0;
  field<void *>(object, 0x1a7e) = cache;
  return publish_svcar_descriptor_0059b880(
      acquire_background_state_service_0059b2b0(), object);
}

char svcar_descriptor_name_0075201c[] = "SVCarDescriptor";
const char *__fastcall svcar_descriptor_class_005c0e30(void *) {
  return svcar_descriptor_name_0075201c;
}

// Server 005C0E40. Return each record's cells before deleting its lock.
void *__fastcall delete_svcar_descriptor_005c0e40(void *object, void *,
                                                  std::uint32_t flags) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  for (unsigned offset : {0x528u, 0x520u, 0x524u})
    core::return_background_double_cell_0040c120(double_pool(), nullptr,
                                                 field<Word *>(object, offset));
  destroy_record_lock(bytes + 0x520);
  destroy_float_record_0054f390(bytes + 0x4e8);
  destroy_float_record_0054f390(bytes + 0x4b8);
  field<const void *>(object) = persistent_object_table_006e87e4;
  if (flags & 1u)
    ::_memFree(object);
  return object;
}

extern const void *const svcar_descriptor_table_006f666c[3]{
    reinterpret_cast<const void *>(archive_svcar_descriptor_005beda0),
    reinterpret_cast<const void *>(svcar_descriptor_class_005c0e30),
    reinterpret_cast<const void *>(delete_svcar_descriptor_005c0e40),
};

// Server 005BEAF0. Leave the bytes outside the original stores untouched.
void *__fastcall construct_svcar_descriptor_005beaf0(void *object) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  field(object, 4) = 0;
  field<const void *>(object) = persistent_object_table_006e87e4;
  field(object, 0x10) = 0;
  field(object, 0x0c) = 0;

  construct_float_record_with_refill(bytes + 0x4b8);
  reinterpret_cast<ProtectedRecord *>(bytes + 0x4e8)
      ->construct_float_record_004f5e30();
  reinterpret_cast<ProtectedRecord *>(bytes + 0x520)
      ->construct_double_record_004f6070();

  field(object, 0x1323) = 0xffffffffu;
  field(object, 0x1327) = 0xffffffffu;
  std::memset(bytes + 0x132f, 0, 0x68);
  field<const EmbeddedCarTable *>(object, 8) = &svcar_embedded_table_006f2dc4;
  field<std::uint8_t>(object, 0x221c) = 0;
  field<const void *>(object) = svcar_descriptor_table_006f666c;
  field<void *>(object, 0x1a7e) = nullptr;
  return object;
}

// Server 005BEA70. The factory's caller owns one reference.
void *__cdecl create_background_car_005bea70() {
  void *allocation;
  if (static_cast<int>(::_memAlloc(&allocation, 0x221d)) == 0 || !allocation)
    return nullptr;
  auto *const object = construct_svcar_descriptor_005beaf0(allocation);
  if (object)
    field(object, 4) = field(object, 4) + 1u;
  return object;
}

// Server 005BEAB0 tail-jumps to 005BEAC0. Register the factory for archive
// reads.
void __cdecl cpp_initializer_005beab0() {
  static char registration_name_00751f9c[] = "SVCarDescriptor";
  auto *const entry = server_cell(0x00ee0100);
  field<const char *>(entry, 4) = registration_name_00751f9c;
  field<decltype(&create_background_car_005bea70)>(entry, 8) =
      create_background_car_005bea70;
  auto *const head = core::LoadingHeadAccess::getHead();
  field<PersistentLoadingInfo *>(entry) = *head;
  *head = reinterpret_cast<PersistentLoadingInfo *>(entry);
}

namespace {
constexpr std::size_t rule_model_record_stride = 0x2214;
constexpr std::size_t rule_model_record_count = 48;

void release_rule_model_float(std::uint8_t *record, ProtectedPool *pool,
                              Word *key, std::int32_t count) {
  core::integer_lifecycle_detail::free_cell(pool, key, 0x600, count);
  network::free_protected_cell_004f69a0(pool, nullptr, field<Word *>(record));
  network::free_protected_cell_004f69a0(pool, nullptr,
                                        field<Word *>(record, 4));
  destroy_record_lock(record);
}
} // namespace

// Server 004F50E0. Publish the shared table only after initializing the row.
__declspec(noinline) void __cdecl construct_rule_model_records_004f50e0() {
  auto *const end = rule_model_records_00acbaa0 +
                    rule_model_record_count * rule_model_record_stride;
  for (auto *row = rule_model_records_00acbaa0; row != end;
       row += rule_model_record_stride) {
    field(row, 8) = 0;
    field(row, 4) = 0;
    construct_float_record_with_refill(row + 0x4b0);
    reinterpret_cast<ProtectedRecord *>(row + 0x4e0)
        ->construct_float_record_004f5e30();
    reinterpret_cast<ProtectedRecord *>(row + 0x518)
        ->construct_double_record_004f6070();

    field(row, 0x131b) = 0xffffffffu;
    field(row, 0x131f) = 0xffffffffu;
    for (std::size_t offset = 0; offset != 26 * sizeof(Word);
         offset += sizeof(Word))
      field(row, 0x1327 + offset) = 0;
    field<const EmbeddedCarTable *>(row) = &svcar_embedded_table_006f2dc4;
  }
}

// Server 004F51C0. Reverse row and member construction order.
void __cdecl destroy_rule_model_records_004f51c0() {
  auto *const doubles = double_pool();
  auto *const floats = float_pool();
  for (auto *row = rule_model_records_00acbaa0 +
                   rule_model_record_count * rule_model_record_stride;
       row != rule_model_records_00acbaa0;) {
    row -= rule_model_record_stride;
    core::return_background_double_cell_0040c120(doubles, nullptr,
                                                 field<Word *>(row, 0x520));
    core::return_background_double_cell_0040c120(doubles, nullptr,
                                                 field<Word *>(row, 0x518));
    core::return_background_double_cell_0040c120(doubles, nullptr,
                                                 field<Word *>(row, 0x51c));
    destroy_record_lock(row + 0x518);

    // The native inline key returns load their inputs in opposite order.
    auto *const upper_float = row + 0x4e0;
    const auto upper_count = field<std::int32_t>(floats, 4);
    auto *const upper_key = field<Word *>(upper_float, 8);
    release_rule_model_float(upper_float, floats, upper_key, upper_count);

    auto *const lower_float = row + 0x4b0;
    auto *const lower_key = field<Word *>(lower_float, 8);
    const auto lower_count = field<std::int32_t>(floats, 4);
    release_rule_model_float(lower_float, floats, lower_key, lower_count);
  }
}

// Server 004F51B0. Register cleanup after all rows are initialized.
__declspec(noinline) std::int32_t __cdecl register_rule_model_exit_004f51b0() {
  return register_exit_006c4a50(destroy_rule_model_records_004f51c0);
}

// Server 004F50D0, CRT row 1952.
void __cdecl initialize_rule_model_records_004f50d0() {
  construct_rule_model_records_004f50e0();
  register_rule_model_exit_004f51b0();
}
} // namespace nr2003::server
