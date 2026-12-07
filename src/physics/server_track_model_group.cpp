#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char group_registration_name_007536f0[16] = "GroupDescriptor";
char group_descriptor_name_00753f58[16] = "GroupDescriptor";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;

struct GroupMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(GroupMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupMethods, name) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupMethods, query) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupMethods, clone) == 0x14), "");
extern const GroupMethods group_descriptor_table_006f763c;

struct GroupFields {
  const GroupMethods *table;
  unsigned char inherited[0x38];
  std::int32_t child_count;
  PersistentObject **children;
};
NR_ASSERT_LAYOUT_32((sizeof(GroupFields) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupFields, child_count) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(GroupFields, children) == 0x40), "");
} // namespace

// 005D8860. _memAlloc overwrites the original incoming count home.
__declspec(noinline) Word __cdecl
allocate_model_child_array_005d8860(volatile Word count_home) {
  const Word bytes = count_home << 2u;
  const auto status = _memAlloc(
      reinterpret_cast<void **>(const_cast<Word *>(&count_home)), bytes);
  const Word allocation = count_home;
  return status != 0 ? allocation : 0;
}

// 005D8910.
void *__fastcall construct_model_group_005d8910(void *object) {
  construct_grouping_node_005d88b0(object);
  auto *const group = static_cast<GroupFields *>(object);
  group->table = &group_descriptor_table_006f763c;
  group->child_count = 0;
  group->children = nullptr;
  return object;
}

// 005D7940.
void *__cdecl create_model_group_005d7940() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(GroupFields)) == 0 || !allocation)
    return nullptr;
  void *const object = construct_model_group_005d8910(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D8930.
std::uint8_t __fastcall copy_model_group_005d8930(void *source, void *edx,
                                                  void *dest, void *context) {
  if (!copy_grouping_node_data_005d88e0(source, edx, dest, context))
    return 0;
  auto *const src = static_cast<GroupFields *>(source);
  auto *const dst = static_cast<GroupFields *>(dest);
  dst->child_count = src->child_count;
  dst->children = reinterpret_cast<PersistentObject **>(
      allocate_model_child_array_005d8860(static_cast<Word>(src->child_count)));
  if (!dst->children)
    return 0;
  using CloneFn = void *(__fastcall *)(void *, void *, void *);
  for (std::int32_t i = 0; i < src->child_count; ++i) {
    void *const child = src->children[i];
    auto *const table = *reinterpret_cast<void ***>(child);
    void *const cloned = reinterpret_cast<CloneFn>(table[5])(child, table, context);
    dst->children[i] = static_cast<PersistentObject *>(cloned);
    if (!dst->children[i])
      return 0;
  }
  return 1;
}

// 005D89B0. The initial array is a gate, not the array used across callbacks.
__declspec(noinline) void __fastcall
dispose_model_group_005d89b0(void *object) {
  auto *const group = static_cast<volatile GroupFields *>(object);
  auto *const initial_children = group->children;
  group->table = &group_descriptor_table_006f763c;
  if (initial_children != nullptr) {
    for (std::int32_t index = 0; index < group->child_count; ++index)
      PersistentObject::release(group->children[index]);
  }
  if (auto *const children = group->children)
    _memFree(children);
  group->children = nullptr;
  group->child_count = 0;
  dispose_grouping_node_005d88d0(object);
}

// 005DFF40. Use our own incoming argument home and keep the captured archive.
__declspec(noinline) Word __fastcall
archive_model_children_005dff40(void *object, void *edx,
                                Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version = reinterpret_cast<volatile Word *>(&archive_home);
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  if (word(archive, 5) == 0 && *version != 1)
    return 0;

  auto *const group = static_cast<volatile GroupFields *>(object);
  if (!archive->transferBytes(const_cast<std::int32_t *>(&group->child_count),
                              4))
    return 0;
  auto *const array_home = const_cast<PersistentObject ***>(&group->children);
  if (!archive->transferPointerButNotData(reinterpret_cast<void **>(array_home),
                                          static_cast<Word>(group->child_count)
                                              << 2u))
    return 0;
  if (group->children != nullptr) {
    for (std::int32_t index = 0; index < group->child_count; ++index) {
      if (!archive->transferPersistentObject(group->children + index))
        return 0;
    }
  }
  return 1;
}

const char *__fastcall model_group_class_005e36c0(void *) {
  return group_descriptor_name_00753f58;
}

void *__fastcall delete_model_group_005e36d0(void *object, void *,
                                             volatile Word flags) {
  dispose_model_group_005d89b0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// 005D8A10. Begin/end share the overwritten home; children use the original
// context.
__declspec(noinline) void __fastcall
describe_model_group_005d8a10(void *object, void *edx, void *context_home) {
  void *const context = context_home;
  auto *const scope = &context_home;
  begin_renderer_description_005d86a0(scope, edx, context, object);
  auto *const group = static_cast<const volatile GroupFields *>(object);
  using Describe = void(__fastcall *)(void *, void *, void *);
  for (std::int32_t index = 0; index < group->child_count; ++index) {
    auto *const child = group->children[index];
    auto *const table = *reinterpret_cast<void **volatile *>(child);
    reinterpret_cast<Describe>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(scope);
}

// 005D8A50.
Word __fastcall query_model_group_005d8a50(void *object, void *edx,
                                           void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  auto *const group = static_cast<GroupFields *>(object);
  for (std::int32_t i = 0; i < group->child_count; ++i) {
    void *const child = group->children[i];
    auto *const child_table = *reinterpret_cast<void ***>(child);
    if (const Word hit = reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor))
      return hit;
  }
  return 0;
}

// 005D8A90.
void *__fastcall clone_model_group_005d8a90(void *object, void *edx,
                                            void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_model_group_005d7940();
  if (!copy)
    return nullptr;
  if (!copy_model_group_005d8930(object, nullptr, copy, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

namespace {
const GroupMethods group_descriptor_table_006f763c{
    archive_model_children_005dff40, model_group_class_005e36c0,
    delete_model_group_005e36d0,     describe_model_group_005d8a10,
    query_model_group_005d8a50,      clone_model_group_005d8a90,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_group_005d7980() {
  using nr::physics::ModelDescriptorRegistration;
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d390u - 0x00760000u));
  record->name = group_registration_name_007536f0;
  record->factory = create_model_group_005d7940;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// 005D7970.
void __cdecl cpp_initializer_005d7970() {
  register_model_group_005d7980();
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
