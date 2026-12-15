#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "background_double_initialize.h"
#include "background_double_pool_return.h"
#include "background_state_acquire.h"
#include "background_state_release.h"
#include "embedded_car_interface.h"
#include "game_server_track_initialize.h"
#include "menus/resource_balance.h"
#include "network/context_protected.h"
#include "recorded_model_activation.h"
#include "runtime/rts.h"
#include "session_model_geometry.h"
#include "task_scheduler.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::core {
std::uint32_t *__fastcall allocate_background_double_cell_0040c090(
    network::ProtectedPool *);
void *__stdcall read_protected_words_0040e980(void *, const void *,
                                             const void *, std::uint32_t);
} // namespace nr2003::core

extern "C" std::int32_t __cdecl server_bgcar_alloc_005cf7f4(void **,
                                                            std::uint32_t);

// Server 005928C0: return the expanded-damage packet payload inside a car.
extern "C" void *__cdecl server_bgcar_server_packet_005928c0(void *car) {
  return static_cast<std::uint8_t *>(car) + 0x1493;
}

namespace nr2003::server {

struct StartupInterface86ae78;

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const void *const persistent_object_table_006e87e4[3];
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
extern const char node_allocation_name_0073373c[];
extern core::TaskScheduler task_scheduler_00f711c4;
extern StartupInterface86ae78 *volatile startup_slot_00bdfebc;

const std::uint8_t *__cdecl background_configuration_0055a190();
std::uint32_t __cdecl selected_model_index_0055a610();
std::int32_t __cdecl register_exit_006c4a50(void(__cdecl *)());
void __cdecl pure_call_006c45d0();
std::uint64_t __cdecl rdtsc_005cf80c();

void **__fastcall clear_replay_voice_holder_004ecbd0(void **);
void __fastcall release_replay_voice_holder_004ecc70(void **);
void __stdcall destroy_object_array_00401f80(void *, std::uint32_t,
                                             std::uint32_t, void *);
void *__fastcall allocate_texture_node_0045baa0(void *, void *, std::uint32_t,
                                                std::int32_t, const char *);

std::uint32_t __fastcall initialize_protected_pool_004f6590(
    network::ProtectedPool *, void *, void *, std::int32_t, std::int32_t);
std::uint32_t *__fastcall allocate_protected_cell_004f6410(
    network::ProtectedPool *);
std::uint32_t __fastcall free_protected_cell_004f64b0(network::ProtectedPool *,
                                                      void *, std::uint32_t *);
void *__fastcall xor_bytes_00425e80(void *, void *, void *, const void *,
                                    const void *, std::uint32_t);

void __cdecl begin_controller_event_00501380(std::uint16_t);
void *__cdecl reserve_controller_event_00501530(std::int32_t);
void __cdecl commit_controller_event_00501550();

std::uint32_t __cdecl track_settings_mode_0055a280();
std::uint32_t __cdecl car_context_004233a0();
bool __cdecl in_server_005f83a0();
void __cdecl queue_expanded_damage_005ac8e0(const void *);
void __cdecl notify_render_damage_005928d0(void *, std::uint32_t);
::PersistentObject *__cdecl create_bgcar_descriptor_005be8f0();
void __cdecl cpp_initializer_005be9c0();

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

template <class T = Word>
const volatile T &field(const void *object, std::size_t offset = 0) {
  const auto *bytes = static_cast<const std::uint8_t *>(object);
  return reinterpret_cast<const volatile PackedField<T> *>(bytes + offset)
      ->value;
}

std::uint8_t *server_cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

ProtectedPool *bgcar_float_pool() {
  return reinterpret_cast<ProtectedPool *>(server_cell(0x00f6db6c));
}

ProtectedPool *bgcar_double_pool() {
  return reinterpret_cast<ProtectedPool *>(server_cell(0x00f6e178));
}

// Server 0040C050: fill output bytes from RDTSC cycle samples.
void fill_cycles_0040c050(void *output, std::uint32_t count) {
  auto *cursor = static_cast<std::uint8_t *>(output);
  std::uint32_t remaining = count;
  while (remaining >= 4u) {
    field<Word>(cursor) = static_cast<Word>(rdtsc_005cf80c());
    cursor += 4;
    remaining -= 4u;
  }
  while (remaining > 0u) {
    *cursor++ = static_cast<std::uint8_t>(rdtsc_005cf80c());
    --remaining;
  }
}

void ensure_float_pool_ready(void *record) {
  auto &ready = field<std::uint8_t>(server_cell(0x00f7119a));
  if (ready == 0) {
    initialize_protected_pool_004f6590(bgcar_float_pool(), nullptr,
                                       server_cell(0x00f6f988), 0x1800, 5);
    ready = 1;
    refill_key_004f63d0(record, nullptr, server_cell(0x00f71188), 4);
  }
}

Word *load_cell(void *record, std::size_t offset = 0) {
#ifndef _WIN32
  return nr::platform::u32_to_ptr<Word>(field<Word>(record, offset));
#else
  return field<Word *>(record, offset);
#endif
}

void store_cell(void *record, std::size_t offset, Word *cell) {
#ifndef _WIN32
  field<Word>(record, offset) = nr::platform::ptr_to_u32(cell);
#else
  field<Word *>(record, offset) = cell;
#endif
}

void destroy_bgcar_float_record(std::uint8_t *record) {
  auto *const pool = bgcar_float_pool();
  free_protected_cell_004f64b0(pool, nullptr, load_cell(record, 8));
  free_protected_cell_004f64b0(pool, nullptr, load_cell(record, 0));
  free_protected_cell_004f64b0(pool, nullptr, load_cell(record, 4));
  destroy_protected_lock_005f5390(record + 0x0c);
}

// Server 005C0280: construct embedded protected float/double fields at +0x14.
void *construct_bgcar_embedded_005c0280(void *embedded) {
  auto *const bytes = static_cast<std::uint8_t *>(embedded);
  auto *const float_pool = bgcar_float_pool();
  auto *const float_mask = server_cell(0x00f71188);

  // Float 1 at embedded + 0x4a4.
  auto *const first_float = bytes + 0x4a4;
  ensure_float_pool_ready(first_float);
  store_cell(first_float, 8, allocate_protected_cell_004f6410(float_pool));
  store_cell(first_float, 0, allocate_protected_cell_004f6410(float_pool));
  store_cell(first_float, 4, allocate_protected_cell_004f6410(float_pool));
  refill_key_004f63d0(first_float, nullptr, load_cell(first_float, 8), 4);
  field<Word>(load_cell(first_float, 0)) =
      field<Word>(load_cell(first_float, 8));
  xor_bytes_00425e80(first_float, nullptr, load_cell(first_float, 4),
                     load_cell(first_float, 0), float_mask, 4);
  initialize_protected_lock_005f5380(first_float + 0x0c, 0x20u);

  // Float 2 at embedded + 0x4d4.
  auto *const second_float = bytes + 0x4d4;
  ensure_float_pool_ready(second_float);
  store_cell(second_float, 8, allocate_protected_cell_004f6410(float_pool));
  store_cell(second_float, 0, allocate_protected_cell_004f6410(float_pool));
  store_cell(second_float, 4, allocate_protected_cell_004f6410(float_pool));
  field<Word>(load_cell(second_float, 8)) =
      static_cast<Word>(rdtsc_005cf80c());
  field<Word>(load_cell(second_float, 0)) =
      field<Word>(load_cell(second_float, 8));
  xor_bytes_00425e80(second_float, nullptr, load_cell(second_float, 4),
                     load_cell(second_float, 0), float_mask, 4);
  initialize_protected_lock_005f5380(second_float + 0x0c, 0x20u);

  // Double at embedded + 0x50c.
  auto *const double_rec = bytes + 0x50c;
  auto *const double_pool = bgcar_double_pool();
  auto *const double_mask = server_cell(0x00f71190);
  auto &double_ready = field<std::uint8_t>(server_cell(0x00f7119b));
  if (double_ready == 0) {
    core::initialize_background_double_pool_0040c1f0(
        double_pool, nullptr, server_cell(0x00f6e188), 0x1800u, 5u);
    double_ready = 1;
    fill_cycles_0040c050(double_mask, 8u);
  }
  store_cell(double_rec, 8,
      core::allocate_background_double_cell_0040c090(double_pool));
  store_cell(double_rec, 0,
      core::allocate_background_double_cell_0040c090(double_pool));
  store_cell(double_rec, 4,
      core::allocate_background_double_cell_0040c090(double_pool));
  fill_cycles_0040c050(load_cell(double_rec, 8), 8u);
  auto *const double_key = load_cell(double_rec, 8);
  auto *const double_encoded = load_cell(double_rec, 0);
  field<Word>(double_encoded, 0) = field<Word>(double_key, 0);
  field<Word>(double_encoded, 4) = field<Word>(double_key, 4);
  core::read_protected_words_0040e980(load_cell(double_rec, 4),
                                      double_encoded, double_mask, 8u);
  initialize_protected_lock_005f5380(double_rec + 0x0c, 0x20u);

  return embedded;
}

// Server 005C04F0: tear down embedded protected fields in reverse order.
void destroy_bgcar_embedded_005c04f0(void *embedded) {
  auto *const bytes = static_cast<std::uint8_t *>(embedded);
  auto *const double_rec = bytes + 0x50c;
  auto *const double_pool = bgcar_double_pool();
  core::return_background_double_cell_0040c120(double_pool, nullptr,
                                               load_cell(double_rec, 8));
  core::return_background_double_cell_0040c120(double_pool, nullptr,
                                               load_cell(double_rec, 0));
  core::return_background_double_cell_0040c120(double_pool, nullptr,
                                               load_cell(double_rec, 4));
  destroy_protected_lock_005f5390(double_rec + 0x0c);

  destroy_bgcar_float_record(bytes + 0x4d4);
  destroy_bgcar_float_record(bytes + 0x4a4);
}

// Server 00432CF0: look up a car configuration pointer by (context, kind).
void *map_car_configuration_00432cf0(const void *key) {
  const auto context = field<Word>(key, 0);
  const auto kind = field<Word>(key, 8);
  return reinterpret_cast<void *>(
      car_configuration_map_00724ab8[context + kind * 6u]);
}

// Server 00573E80: look up active driver entry (stride 0xce, payload at +7).
void *lookup_server_driver_00573e80(Word index) {
  auto *const row = server_cell(0x00c717a0) + index * 0xceu;
  if (row[0] != 0 || row[1] != 0)
    return row + 7;
  return nullptr;
}

// Server 005A0F40 / 005A0F50: auxiliary row position and motion accessors.
void *bgcar_aux_position_005a0f40(void *row) {
  if ((field<std::uint8_t>(row, 0x324) & 2u) != 0)
    return static_cast<std::uint8_t *>(row) + 4;
  return nullptr;
}

void *bgcar_aux_motion_005a0f50(void *row) {
  if ((field<std::uint8_t>(row, 0x324) & 4u) != 0)
    return static_cast<std::uint8_t *>(row) + 0xb4;
  return nullptr;
}

// Server 00562990: initialize BGCar geometry and recorded banks.
void __fastcall bgcar_geometry_00562990(void *car) {
  auto *const bytes = static_cast<std::uint8_t *>(car);
  auto *const driver =
      static_cast<std::uint8_t *>(lookup_server_driver_00573e80(field(car, 0x5b2)));
  auto *const config_key = bytes + 0x58e;
  field(car, 0x58e) = car_context_004233a0();
  field(car, 0x592) = field(driver, 0x90);
  field(car, 0x596) = field(driver, 0x94);

  auto *const config = map_car_configuration_00432cf0(config_key);
  field<void *>(car, 0x58a) = config;
  field(car, 0x582) = field(config, 0x1bc);
  field(car, 0x586) = field(config, 0x1c0);

  auto *const live_config = field<void *>(car, 0x58a);
  reinterpret_cast<EmbeddedCarGeometry *>(bytes + 0x0c)
      ->initialize_0051a240(nr::platform::ptr_to_u32(car), field(live_config, 0),
                            field(live_config, 0x98));
  configure_selected_recorded_banks_005506d0(car, config_key);

  for (unsigned i = 0; i < 4u; ++i) {
    field(car, 0x120b + i * 4u) = 0u;
    field(car, 0x11fb + i * 4u) = 0u;
  }
  for (unsigned i = 0; i < 4u; ++i) {
    field(car, 0x121b + i * 4u) = 0x3f800000u;
    field(car, 0x122b + i * 4u) = 0u;
  }
}

// Server 005665B0 / 005665C0: distinct vtable slots returning damage packet.
void *__fastcall bgcar_packet1_005665b0(void *car) {
  return server_bgcar_server_packet_005928c0(car);
}

void *__fastcall bgcar_packet2_005665c0(void *car) {
  return server_bgcar_server_packet_005928c0(car);
}

// Server 005665D0: publish render damage for this BGCar.
void __fastcall bgcar_pub_005665d0(void *car) {
  notify_render_damage_005928d0(car, 1u);
}

// Server 00566560: no-op secondary slot.
void __fastcall bgcar_no_op_00566560(void *) {}

// Server 00566570 / 00566590: auxiliary row lookup in bank 00C07818 (stride 0x32c).
void *__fastcall bgcar_position_00566570(void *car) {
  auto *const row = server_cell(0x00c07818) + field(car, 0x5b2) * 0x32cu;
  return bgcar_aux_position_005a0f40(row);
}

void *__fastcall bgcar_motion_00566590(void *car) {
  auto *const row = server_cell(0x00c07818) + field(car, 0x5b2) * 0x32cu;
  return bgcar_aux_motion_005a0f50(row);
}

// Server 006F4DC8: recorded BGCar secondary vtable.
const void *const bgcar_recorded_table_006f4dc8[9] = {
    reinterpret_cast<const void *>(&bgcar_geometry_00562990),
    reinterpret_cast<const void *>(&bgcar_packet1_005665b0),
    reinterpret_cast<const void *>(&bgcar_packet2_005665c0),
    reinterpret_cast<const void *>(&bgcar_pub_005665d0),
    reinterpret_cast<const void *>(&bgcar_no_op_00566560),
    reinterpret_cast<const void *>(&embedded_car_false_004f5da0),
    reinterpret_cast<const void *>(&embedded_car_zero_004f5db0),
    reinterpret_cast<const void *>(&bgcar_position_00566570),
    reinterpret_cast<const void *>(&bgcar_motion_00566590),
};

// Server 006F4DEC: intermediate BGCar secondary vtable.
const void *const bgcar_intermediate_table_006f4dec[9] = {
    reinterpret_cast<const void *>(&pure_call_006c45d0),
    reinterpret_cast<const void *>(&pure_call_006c45d0),
    reinterpret_cast<const void *>(&pure_call_006c45d0),
    reinterpret_cast<const void *>(&pure_call_006c45d0),
    reinterpret_cast<const void *>(&bgcar_no_op_00566560),
    reinterpret_cast<const void *>(&embedded_car_false_004f5da0),
    reinterpret_cast<const void *>(&embedded_car_zero_004f5db0),
    reinterpret_cast<const void *>(&pure_call_006c45d0),
    reinterpret_cast<const void *>(&pure_call_006c45d0),
};

struct BgCarTreeNode {
  menus::ResourceNodeBase links;
  void *descriptor;
};
NR_ASSERT_LAYOUT_32((offsetof(BgCarTreeNode, descriptor) == 0x10 &&
              sizeof(BgCarTreeNode) == 0x14), "");

// Server 0059CF90: guard and return second-tree node pool at 00FA8C00.
void *get_bgcar_tree_pool_0059cf90() {
  auto &guard = field<std::uint8_t>(server_cell(0x00fa8c35));
  const auto previous = guard;
  if ((previous & 1u) == 0) {
    guard = static_cast<std::uint8_t>(previous | 1u);
    register_exit_006c4a50(second_service_pool_exit_0059cfc0);
  }
  return server_cell(0x00fa8c00);
}

// Server 0059CC70: insert and rebalance a descriptor key in the second tree.
menus::ResourceNodeBase *insert_bgcar_key_0059cc70(menus::ResourceTree &tree,
                                                   void *descriptor) {
  auto *const pool = static_cast<std::uint8_t *>(get_bgcar_tree_pool_0059cf90());
  auto *const node = static_cast<BgCarTreeNode *>(allocate_texture_node_0045baa0(
      pool + 0x14, nullptr, sizeof(BgCarTreeNode), 1,
      node_allocation_name_0073373c));
  if (!node)
    return &tree.sentinel;

  menus::initialize_node_base_0045b1f0(&node->links);
  node->descriptor = descriptor;

  auto *parent = &tree.sentinel;
  auto *link = &parent->left;
  while (*link) {
    parent = *link;
    const auto key = reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<BgCarTreeNode *>(parent)->descriptor);
    link = reinterpret_cast<std::uintptr_t>(descriptor) < key ? &parent->left
                                                              : &parent->right;
  }
  node->links.parent = parent;
  *link = &node->links;
  node->links.color = 1;
  menus::rebalance_resource_node(tree, &node->links);
  return &node->links;
}

// Server 0059B8F0: ensure descriptor is present in the service's second tree.
bool ensure_bgcar_key_0059b8f0(core::BackgroundStateServicePrefix *service,
                               void *descriptor) {
  auto &tree = *reinterpret_cast<menus::ResourceTree *>(
      reinterpret_cast<std::uint8_t *>(service) + 0x23);
  const auto requested = reinterpret_cast<std::uintptr_t>(descriptor);
  menus::ResourceNodeBase *candidate = nullptr;
  for (auto *node = tree.sentinel.left; node;) {
    const auto key = reinterpret_cast<std::uintptr_t>(
        reinterpret_cast<BgCarTreeNode *>(node)->descriptor);
    if (key < requested) {
      node = node->right;
    } else {
      candidate = node;
      node = node->left;
    }
  }
  if (candidate &&
      reinterpret_cast<std::uintptr_t>(
          reinterpret_cast<BgCarTreeNode *>(candidate)->descriptor) <=
          requested) {
    return true;
  }
  return insert_bgcar_key_0059cc70(tree, descriptor) != &tree.sentinel;
}

// Server 00751F8C / 0075200C: distinct address-taken class name copies.
char bgcar_loading_name_00751f8c[] = "BGCarDescriptor";
char bgcar_class_name_0075200c[] = "BGCarDescriptor";

// Server 005BEA10: serialize BGCarDescriptor and register in second key tree.
std::uint32_t __fastcall archive_bgcar_descriptor_005bea10(void *object, void *,
                                                           Archive *archive) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  field(object, 0x0c) = 0u;
  field(object, 0x10) = 0u;
  field(object, 0x5b6) = 0u;
  if (static_cast<int>(archive->transferBytes(bytes + 8, 0x15b8u)) == 0)
    return 0u;
  return ensure_bgcar_key_0059b8f0(acquire_background_state_service_0059b2b0(),
                                   object)
             ? 1u
             : 0u;
}

// Server 005C01F0: return BGCarDescriptor class name.
const char *__fastcall bgcar_descriptor_class_005c01f0(void *) {
  return bgcar_class_name_0075200c;
}

// Server 005C0200: BGCarDescriptor scalar deleting destructor.
void *__fastcall delete_bgcar_descriptor_005c0200(void *object, void *,
                                                  std::uint32_t flags) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  release_replay_voice_holder_004ecc70(
      reinterpret_cast<void **>(bytes + 0x13b7));
  for (std::size_t offset = 0x11d3; offset > 0x11c3;) {
    offset -= 4;
    release_replay_voice_holder_004ecc70(
        reinterpret_cast<void **>(bytes + offset));
  }
  for (std::size_t offset = 0x11be; offset > 0x11ae;) {
    offset -= 4;
    release_replay_voice_holder_004ecc70(
        reinterpret_cast<void **>(bytes + offset));
  }
  destroy_object_array_00401f80(
      bytes + 0x118e, 4u, 4u,
      reinterpret_cast<void *>(&release_replay_voice_holder_004ecc70));
  destroy_bgcar_embedded_005c04f0(bytes + 0x14);
  field<const void *>(object, 0) = persistent_object_table_006e87e4;
  if ((flags & 1u) != 0)
    ::_memFree(object);
  return object;
}

// Server 006F6660: BGCarDescriptor primary vtable.
const void *const bgcar_primary_table_006f6660[3] = {
    reinterpret_cast<const void *>(&archive_bgcar_descriptor_005bea10),
    reinterpret_cast<const void *>(&bgcar_descriptor_class_005c01f0),
    reinterpret_cast<const void *>(&delete_bgcar_descriptor_005c0200),
};

struct BgCarLoadingInfoAccess : ::PersistentLoadingInfo {
  using ::PersistentLoadingInfo::getHead;
};

// Server 005BE9D0: register BGCarDescriptor in PersistentLoadingInfo list.
void register_bgcar_descriptor_005be9d0() {
  auto *const record = server_cell(0x00ee00c8);
  field<const char *>(record, 4) = bgcar_loading_name_00751f8c;
  field<::PersistentObject *(__cdecl *)()>(record, 8) =
      &create_bgcar_descriptor_005be8f0;
  auto **const head = BgCarLoadingInfoAccess::getHead();
  field<::PersistentLoadingInfo *>(record, 0) = *head;
  *head = reinterpret_cast<::PersistentLoadingInfo *>(record);
}

// Server 00501360: check whether controller event recording is active.
bool controller_recording_active_00501360() {
  return field<std::uint8_t>(server_cell(0x00b8e1cc)) != 0 &&
         field<std::int32_t>(server_cell(0x00b8d5fa)) >= 2;
}

// Server 0055A1B0 / 0055A210 / 00566D90: query selected session slot mode.
std::int32_t selected_session_mode_00566d90() {
  const auto index = field<std::int32_t>(server_cell(0x00c05848));
  const auto *slot =
      index != -1 ? reinterpret_cast<const std::int16_t *>(
                        server_cell(0x00c05a05) + index * 8)
                  : nullptr;
  return static_cast<std::int32_t>(*slot);
}

} // namespace

// Server 005BE8F0: allocate and construct a BGCarDescriptor.
::PersistentObject *__cdecl create_bgcar_descriptor_005be8f0() {
  void *memory = nullptr;
  if (server_bgcar_alloc_005cf7f4(&memory, 0x15c0u) == 0 || !memory)
    return nullptr;

  auto *const bytes = static_cast<std::uint8_t *>(memory);
  field<const void *>(memory, 0) = persistent_object_table_006e87e4;
  field(memory, 4) = 0u;
  field(memory, 0x10) = 0u;
  field(memory, 0x0c) = 0u;
  construct_bgcar_embedded_005c0280(bytes + 0x14);
  field<const void *>(memory, 8) = bgcar_intermediate_table_006f4dec;

  for (unsigned i = 0; i < 4u; ++i)
    clear_replay_voice_holder_004ecbd0(
        reinterpret_cast<void **>(bytes + 0x118e + i * 4u));
  for (unsigned i = 0; i < 4u; ++i)
    clear_replay_voice_holder_004ecbd0(
        reinterpret_cast<void **>(bytes + 0x11ae + i * 4u));
  for (unsigned i = 0; i < 4u; ++i)
    clear_replay_voice_holder_004ecbd0(
        reinterpret_cast<void **>(bytes + 0x11c3 + i * 4u));
  clear_replay_voice_holder_004ecbd0(reinterpret_cast<void **>(bytes + 0x13b7));

  field<const void *>(memory, 8) = bgcar_recorded_table_006f4dc8;
  field<const void *>(memory, 0) = bgcar_primary_table_006f6660;
  field(memory, 4) = field(memory, 4) + 1u;
  return static_cast<::PersistentObject *>(memory);
}

// Server 005BE9C0: CRT static initializer thunk for BGCarDescriptor.
void __cdecl cpp_initializer_005be9c0() {
  register_bgcar_descriptor_005be9d0();
}

// Server 004F5DA0: shared secondary-slot predicate returning false.
bool __fastcall embedded_car_false_004f5da0(void *) { return false; }

// Server 004F5DB0: shared secondary-slot scalar returning 0.0f.
float __fastcall embedded_car_zero_004f5db0(void *) {
  float value = 0.0f;
  std::memcpy(&value, &session_zero_006e9454, sizeof(value));
  return value;
}

// Server 0055A280: extract bit 25 from background configuration flags at +0x4c.
std::uint32_t __cdecl track_settings_mode_0055a280() {
  return (field<Word>(background_configuration_0055a190(), 0x4c) >> 25) & 1u;
}

// Server 004233A0: return active car context or 0 when track settings mode is set.
std::uint32_t __cdecl car_context_004233a0() {
  const auto mode = track_settings_mode_0055a280();
  const auto context = field<Word>(server_cell(0x00870b44));
  return (mode & 0xffu) != 0 ? 0u : context;
}

// Server 0051A240: populate EmbeddedCarGeometry from car template and track parameters.
std::uint32_t __thiscall EmbeddedCarGeometry::initialize_0051a240(
    std::uint32_t car, std::uint32_t template_index, std::uint32_t setup) {
  auto *const self = reinterpret_cast<std::uint8_t *>(this);
  field<Word>(self, 0x56e) = car;
  field<Word>(self, 0x566) = template_index;

  const auto *const *templates =
      *reinterpret_cast<const std::uint8_t *const *volatile *>(
          car_template_head_00726280);
  field<const std::uint8_t *>(self, 0x56a) = templates[template_index];

  templates = *reinterpret_cast<const std::uint8_t *const *volatile *>(
      car_template_head_00726280);
  std::memcpy(self + 0x444, templates[template_index] + 0x44, 0x28);

  const auto *const parameters =
      reinterpret_cast<const Word *>(server_cell(0x00c023c0));
  const auto count = field<std::int32_t>(self, 0x444) + 2;
  for (std::int32_t i = 0; i < count; ++i)
    field<Word>(self, 0x448 + static_cast<std::size_t>(i) * 4u) =
        parameters[0x66 + i];

  const auto final_value = parameters[0x6e];
  field<Word>(self, 0x468) = final_value;
  field<Word>(self, 0x46c) = setup;
  return final_value;
}

// Server 0056E870: resolve track initial geometry bank index.
std::uint32_t __thiscall TrackInitialGeometry::bank_0056e870(
    std::uint32_t index) {
  const auto mode = field<std::int32_t>(server_cell(0x00bdce50));
  std::uint32_t slot = index;
  if (mode < 0) {
    if (index <= 3u)
      slot = index ^ 1u;
  } else if (mode == 0) {
    if (index == 0u)
      slot = 1u;
    else if (index == 2u)
      slot = 3u;
  }
  return field<Word>(this, 0x4c + slot * 4u);
}

// Server 005506D0: configure the four recorded banks for the selected car.
void __cdecl configure_selected_recorded_banks_005506d0(void *car,
                                                        const void *) {
  if (field<Word>(car, 0x5b2) != selected_model_index_0055a610())
    return;
  auto *const banks = server_cell(0x00bf2a90);
  for (Word index = 0; index < 4u; ++index) {
    auto *const geometry = field<TrackInitialGeometry *>(car, 0x58a);
    const auto bank_id = geometry->bank_0056e870(index);
    configure_recorded_bank_0054bcd0(banks + index * 0xa39u, nullptr, index,
                                     bank_id);
  }
}

// Server 005F83A0: true when executing on the server scheduler thread.
bool __cdecl in_server_005f83a0() {
  const DWORD server_thread_id = task_scheduler_00f711c4.server.thread_id;
  return ::GetCurrentThreadId() == server_thread_id;
}

// Server 005AC8E0: queue a 16-byte expanded damage controller event.
void __cdecl queue_expanded_damage_005ac8e0(const void *payload) {
  begin_controller_event_00501380(0x0au);
  if (void *const dest = reserve_controller_event_00501530(0x10)) {
    std::memcpy(dest, payload, 0x10);
    commit_controller_event_00501550();
  }
}

// Server 005928D0: forward car damage updates to recording and render interface.
void __cdecl notify_render_damage_005928d0(void *car, std::uint32_t flag) {
  if (in_server_005f83a0() || (flag & 0xffu) == 0)
    return;
  auto *const damage = static_cast<std::uint8_t *>(car) + 0x1493;
  if (controller_recording_active_00501360())
    queue_expanded_damage_005ac8e0(damage);
  if (field<Word>(car, 0x5b2) != selected_model_index_0055a610())
    return;
  if (selected_session_mode_00566d90() == 2)
    return;
  auto *const iface = reinterpret_cast<void *>(startup_slot_00bdfebc);
  auto *const vtable = *reinterpret_cast<void *const *>(iface);
  using NotifyDamageFn = void(__thiscall *)(void *, void *);
  const auto notify = *reinterpret_cast<const NotifyDamageFn *>(
      static_cast<const std::uint8_t *>(vtable) + 0x34);
  notify(iface, damage);
}

} // namespace nr2003::server
