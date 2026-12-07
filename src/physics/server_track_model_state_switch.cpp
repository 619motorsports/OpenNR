#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma runtime_checks("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);

alignas(4) char state_switch_registration_name_00753714[22] =
    "StateSwitchDescriptor";
alignas(4) char state_switch_class_name_00753f7c[22] = "StateSwitchDescriptor";
alignas(4) char state_switch_weather_00753ee4[8] = "weather";
alignas(4) char state_switch_weekend_00753eec[8] = "weekend";
alignas(4) char state_switch_day_night_00753ef4[10] = "day_night";

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::word;

struct StateSwitchMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(StateSwitchMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(StateSwitchMethods, archive) == 0x00 &&
              offsetof(StateSwitchMethods, name) == 0x04 &&
              offsetof(StateSwitchMethods, destroy) == 0x08 &&
              offsetof(StateSwitchMethods, describe) == 0x0c &&
              offsetof(StateSwitchMethods, query) == 0x10 &&
              offsetof(StateSwitchMethods, clone) == 0x14), "");
extern const StateSwitchMethods state_switch_table_006f766c;

struct StatePair {
  Word values[2];
};
#pragma pack(push, 1)
struct StateSwitchFields {
  const StateSwitchMethods *table;
  Byte inherited[0x38];
  Byte selected_only;
  char *name;
  std::int32_t child_count;
  Word period[2];
  StatePair *pairs;
  PersistentObject **children;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(StatePair) == 8 && sizeof(StateSwitchFields) == 0x55), "");
NR_ASSERT_LAYOUT_32((offsetof(StateSwitchFields, table) == 0x00 &&
              offsetof(StateSwitchFields, selected_only) == 0x3c &&
              offsetof(StateSwitchFields, name) == 0x3d &&
              offsetof(StateSwitchFields, child_count) == 0x41 &&
              offsetof(StateSwitchFields, period) == 0x45 &&
              offsetof(StateSwitchFields, pairs) == 0x4d &&
              offsetof(StateSwitchFields, children) == 0x51), "");

} // namespace

// 005D8DC0.
void *__fastcall construct_model_state_switch_005d8dc0(void *object) {
  construct_grouping_node_005d88b0(object);
  auto *const fields = static_cast<StateSwitchFields *>(object);
  fields->table = &state_switch_table_006f766c;
  std::memset(static_cast<unsigned char *>(object) + 0x3c, 0,
              sizeof(StateSwitchFields) - 0x3c);
  return object;
}

// 005D7A20.
void *__cdecl create_model_state_switch_005d7a20() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(StateSwitchFields)) == 0 || !allocation)
    return nullptr;
  void *const object = construct_model_state_switch_005d8dc0(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D8EF0.
Word __fastcall allocate_state_switch_pairs_005d8ef0(void *, void *,
                                                     Word count) {
  void *allocation = nullptr;
  return _memAlloc(&allocation, count * 8u) != 0
             ? reinterpret_cast<std::uintptr_t>(allocation)
             : 0;
}

// 005D8DF0.
Byte __fastcall copy_model_state_switch_005d8df0(void *source, void *edx,
                                                 void *dest, void *context) {
  if (!copy_grouping_node_data_005d88e0(source, edx, dest, context))
    return 0;
  auto *const src = static_cast<const StateSwitchFields *>(source);
  auto *const dst = static_cast<StateSwitchFields *>(dest);
  dst->selected_only = src->selected_only;
  dst->child_count = src->child_count;
  dst->period[0] = src->period[0];
  dst->period[1] = src->period[1];

  const std::size_t name_bytes = std::strlen(src->name) + 1;
  void *name_alloc = nullptr;
  dst->name = _memAlloc(&name_alloc, static_cast<Word>(name_bytes)) != 0
                  ? static_cast<char *>(name_alloc)
                  : nullptr;
  dst->pairs = reinterpret_cast<StatePair *>(allocate_state_switch_pairs_005d8ef0(
      source, nullptr, static_cast<Word>(src->child_count)));
  dst->children = reinterpret_cast<PersistentObject **>(
      allocate_model_child_array_005d8860(static_cast<Word>(src->child_count)));
  if (!dst->name || !dst->pairs || !dst->children)
    return 0;

  std::memcpy(dst->name, src->name, name_bytes);
  using CloneFn = void *(__fastcall *)(void *, void *, void *);
  for (std::int32_t i = 0; i < src->child_count; ++i) {
    dst->pairs[i] = src->pairs[i];
    void *const child = src->children[i];
    auto *const table = *reinterpret_cast<void ***>(child);
    void *const cloned = reinterpret_cast<CloneFn>(table[5])(child, table, context);
    dst->children[i] = static_cast<PersistentObject *>(cloned);
    if (!dst->children[i])
      return 0;
  }
  return 1;
}

void __fastcall dispose_model_state_switch_005d8f80(void *object) {
  auto *const fields = static_cast<volatile StateSwitchFields *>(object);
  auto *const name = fields->name;
  fields->table = &state_switch_table_006f766c;
  if (name)
    _memFree(name);
  auto *const pairs = fields->pairs;
  fields->name = nullptr;
  if (pairs)
    _memFree(pairs);
  auto *const initial_children = fields->children;
  fields->pairs = nullptr;
  if (initial_children) {
    for (std::int32_t i = 0; i < fields->child_count; ++i)
      PersistentObject::release(fields->children[i]);
  }
  if (auto *const children = fields->children)
    _memFree(children);
  fields->children = nullptr;
  fields->child_count = 0;
  dispose_grouping_node_005d88d0(object);
}

const char *__fastcall model_state_switch_class_005e3740(void *) {
  return state_switch_class_name_00753f7c;
}

void *__fastcall delete_model_state_switch_005e3750(void *object, void *,
                                                    volatile Word flags) {
  dispose_model_state_switch_005d8f80(object);
  if ((reinterpret_cast<const volatile Byte &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// 005D9000.
void __fastcall describe_model_state_switch_005d9000(void *object, void *edx,
                                                     void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const fields = static_cast<const StateSwitchFields *>(object);
  using DescribeFn = void(__fastcall *)(void *, void *, void *);
  for (std::int32_t i = 0; i < fields->child_count; ++i) {
    void *const child = fields->children[i];
    auto *const table = *reinterpret_cast<void ***>(child);
    reinterpret_cast<DescribeFn>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// 005D9040.
Word __fastcall query_model_state_switch_005d9040(void *object, void *edx,
                                                  void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  auto *const fields = static_cast<const StateSwitchFields *>(object);
  for (std::int32_t i = 0; i < fields->child_count; ++i) {
    void *const child = fields->children[i];
    auto *const child_table = *reinterpret_cast<void ***>(child);
    if (const Word hit = reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor))
      return hit;
  }
  return 0;
}

// 005D9080.
void *__fastcall clone_model_state_switch_005d9080(void *object, void *edx,
                                                   void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_model_state_switch_005d7a20();
  if (!copy)
    return nullptr;
  if (!copy_model_state_switch_005d8df0(object, nullptr, copy, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

namespace {
__declspec(noinline) Word __cdecl
archive_state_switch_fields(void *object, Archive *archive,
                            volatile Word *version, volatile Byte *scope_home) {
  auto *const fields = static_cast<volatile StateSwitchFields *>(object);
  *version = 2;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  if (!word(archive, 5) && static_cast<std::int32_t>(*version) < 1)
    return 0;
  if (!archive->transferString(const_cast<char **>(&fields->name)))
    return 0;
  if (word(archive, 5) || static_cast<std::int32_t>(*version) >= 2) {
    if (!archive->transferBytes(const_cast<Byte *>(&fields->selected_only), 1))
      return 0;
  }
  if (!word(archive, 5) &&
      (!compare_strings_006c6040(fields->name, state_switch_weather_00753ee4) ||
       !compare_strings_006c6040(fields->name, state_switch_weekend_00753eec) ||
       !compare_strings_006c6040(fields->name,
                                 state_switch_day_night_00753ef4)))
    fields->selected_only = 1;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&fields->child_count),
                              4))
    return 0;
  if (!archive->transferBytes(const_cast<Word *>(&fields->period[0]), 8))
    return 0;
  if (!archive->transferPointer(
          reinterpret_cast<void **>(const_cast<StatePair **>(&fields->pairs)),
          static_cast<Word>(fields->child_count) * 8u + 8u))
    return 0;
  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(
              const_cast<PersistentObject ***>(&fields->children)),
          static_cast<Word>(fields->child_count) * 4u))
    return 0;
  if (fields->children) {
    const auto selected_only = fields->selected_only;
    auto &scope = *static_cast<volatile Byte *>(add(archive, 0x0a));
    *scope_home = scope;
    if (selected_only)
      scope = 0;
    for (std::int32_t i = 0; i < fields->child_count; ++i) {
      if (!archive->transferPersistentObject(fields->children + i))
        return 0;
    }
    if (fields->selected_only)
      scope = *scope_home;
  }
  return 1;
}
} // namespace

// 005E0150.
Word __fastcall archive_model_state_switch_005e0150(void *object, void *edx,
                                                    Archive *archive) {
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  volatile Word version = 0;
  volatile Byte scope_home = 0;
  return archive_state_switch_fields(object, archive, &version, &scope_home);
}

namespace {
const StateSwitchMethods state_switch_table_006f766c{
    archive_model_state_switch_005e0150, model_state_switch_class_005e3740,
    delete_model_state_switch_005e3750,  describe_model_state_switch_005d9000,
    query_model_state_switch_005d9040,   clone_model_state_switch_005d9080,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_state_switch_005d7a60() {
  using nr::physics::ModelDescriptorRegistration;
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d3a8u - 0x00760000u));
  record->name = state_switch_registration_name_00753714;
  record->factory = create_model_state_switch_005d7a20;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// 005D7A50.
void __cdecl cpp_initializer_005d7a50() {
  register_model_state_switch_005d7a60();
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
