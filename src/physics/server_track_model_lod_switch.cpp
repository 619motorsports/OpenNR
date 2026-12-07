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

char lod_registration_name_00753700[20] = "LodSwitchDescriptor";
char lod_descriptor_name_00753f68[20] = "LodSwitchDescriptor";
char lod_position_format_007539c0[24] = "%sx, y, z = %f, %f, %f\n";
char lod_distance_format_007539d8[13] = "%sdist = %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;

struct LodMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(LodMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(LodMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(LodMethods, name) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(LodMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(LodMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(LodMethods, query) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(LodMethods, clone) == 0x14), "");
extern const LodMethods lod_descriptor_table_006f7654;

#pragma pack(push, 1)
struct LodFields {
  const LodMethods *table;
  unsigned char inherited[0x38];
  std::int32_t count;
  void *samples;
  PersistentObject **children;
  Word position_x[2];
  Word position_y[2];
  Word position_z[2];
  unsigned char option;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(LodFields) == 0x61), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, count) == 0x3c), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, samples) == 0x40), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, children) == 0x44), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, position_x) == 0x48), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, position_y) == 0x50), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, position_z) == 0x58), "");
NR_ASSERT_LAYOUT_32((offsetof(LodFields, option) == 0x60), "");

inline std::uint64_t read_raw_double_bits(const void *ptr) {
  std::uint64_t bits = 0;
  std::memcpy(&bits, ptr, sizeof(bits));
  return bits;
}
} // namespace

// 005D8AE0.
void *__fastcall construct_model_lod_005d8ae0(void *object) {
  construct_grouping_node_005d88b0(object);
  auto *const lod = static_cast<LodFields *>(object);
  lod->table = &lod_descriptor_table_006f7654;
  std::memset(static_cast<unsigned char *>(object) + 0x3c, 0,
              sizeof(LodFields) - 0x3c);
  return object;
}

// 005D79B0.
void *__cdecl create_model_lod_005d79b0() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(LodFields)) == 0 || !allocation)
    return nullptr;
  void *const object = construct_model_lod_005d8ae0(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D8B20.
Word __fastcall allocate_model_lod_samples_005d8b20(void *, void *,
                                                    Word count) {
  void *allocation = nullptr;
  return _memAlloc(&allocation, count * 8u) != 0
             ? reinterpret_cast<std::uintptr_t>(allocation)
             : 0;
}

__declspec(noinline) void __fastcall dispose_model_lod_005d8b50(void *object) {
  auto *const lod = static_cast<volatile LodFields *>(object);
  auto *const samples = lod->samples;
  lod->table = &lod_descriptor_table_006f7654;
  if (samples)
    _memFree(samples);
  auto *const initial_children = lod->children;
  lod->samples = nullptr;
  if (initial_children) {
    for (std::int32_t index = 0; index < lod->count; ++index)
      PersistentObject::release(lod->children[index]);
  }
  if (auto *const children = lod->children)
    _memFree(children);
  lod->children = nullptr;
  lod->count = 0;
  dispose_grouping_node_005d88d0(object);
}

// 005D8BC0.
std::uint8_t __fastcall copy_model_lod_005d8bc0(void *source, void *edx,
                                                void *dest, void *context) {
  if (!copy_grouping_node_data_005d88e0(source, edx, dest, context))
    return 0;
  auto *const src = static_cast<const LodFields *>(source);
  auto *const dst = static_cast<LodFields *>(dest);
  dst->count = src->count;
  std::memcpy(dst->position_x, src->position_x, sizeof(dst->position_x));
  std::memcpy(dst->position_y, src->position_y, sizeof(dst->position_y));
  std::memcpy(dst->position_z, src->position_z, sizeof(dst->position_z));
  dst->option = src->option;

  dst->samples = reinterpret_cast<void *>(allocate_model_lod_samples_005d8b20(
      source, nullptr, static_cast<Word>(src->count)));
  dst->children = reinterpret_cast<PersistentObject **>(
      allocate_model_child_array_005d8860(static_cast<Word>(src->count)));
  if (!dst->samples || !dst->children)
    return 0;

  using CloneFn = void *(__fastcall *)(void *, void *, void *);
  for (std::int32_t i = 0; i < src->count; ++i) {
    std::memcpy(static_cast<unsigned char *>(dst->samples) + i * 8,
                static_cast<const unsigned char *>(src->samples) + i * 8, 8);
    void *const child = src->children[i];
    auto *const table = *reinterpret_cast<void ***>(child);
    void *const cloned = reinterpret_cast<CloneFn>(table[5])(child, table, context);
    dst->children[i] = static_cast<PersistentObject *>(cloned);
    if (!dst->children[i])
      return 0;
  }
  return 1;
}

// 005D8CA0.
void __fastcall describe_model_lod_005d8ca0(void *object, void *edx,
                                            void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const lod = static_cast<const LodFields *>(object);
  auto *const indent = static_cast<unsigned char *>(context) + 4;
  renderer_diagnostic_006c70b5(
      lod_position_format_007539c0, indent,
      read_raw_double_bits(lod->position_x),
      read_raw_double_bits(lod->position_y),
      read_raw_double_bits(lod->position_z));
  using DescribeFn = void(__fastcall *)(void *, void *, void *);
  for (std::int32_t i = 0; i < lod->count; ++i) {
    renderer_diagnostic_006c70b5(
        lod_distance_format_007539d8, indent,
        read_raw_double_bits(static_cast<const unsigned char *>(lod->samples) +
                             i * 8));
    void *const child = lod->children[i];
    auto *const table = *reinterpret_cast<void ***>(child);
    reinterpret_cast<DescribeFn>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// 005D8D30.
Word __fastcall query_model_lod_005d8d30(void *object, void *edx,
                                         void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  auto *const lod = static_cast<const LodFields *>(object);
  for (std::int32_t i = 0; i < lod->count; ++i) {
    void *const child = lod->children[i];
    auto *const child_table = *reinterpret_cast<void ***>(child);
    if (const Word hit = reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor))
      return hit;
  }
  return 0;
}

// 005D8D70.
void *__fastcall clone_model_lod_005d8d70(void *object, void *edx,
                                          void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_model_lod_005d79b0();
  if (!copy)
    return nullptr;
  if (!copy_model_lod_005d8bc0(object, nullptr, copy, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

__declspec(noinline) Word __fastcall
archive_model_samples_005e0000(void *object, void *edx, Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version =
      reinterpret_cast<volatile std::int32_t *>(&archive_home);
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  *version = 2;
  if (!archive->transferBytes(const_cast<std::int32_t *>(version), 4))
    return 0;
  if (word(archive, 5) == 0 && *version > 2)
    return 0;

  auto *const lod = static_cast<volatile LodFields *>(object);
  if (!archive->transferBytes(const_cast<std::int32_t *>(&lod->count), 4) ||
      !archive->transferBytes(const_cast<Word *>(lod->position_x), 8) ||
      !archive->transferBytes(const_cast<Word *>(lod->position_y), 8) ||
      !archive->transferBytes(const_cast<Word *>(lod->position_z), 8))
    return 0;
  if (*version > 1 &&
      !archive->transferBytes(const_cast<unsigned char *>(&lod->option), 1))
    return 0;
  if (!archive->transferPointer(const_cast<void **>(&lod->samples),
                                static_cast<Word>(lod->count) << 3u))
    return 0;
  auto *const children_home = const_cast<PersistentObject ***>(&lod->children);
  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(children_home),
          static_cast<Word>(lod->count) << 2u))
    return 0;
  if (lod->children) {
    for (std::int32_t index = 0; index < lod->count; ++index) {
      if (!archive->transferPersistentObject(lod->children + index))
        return 0;
    }
  }
  return 1;
}

const char *__fastcall model_lod_class_005e3700(void *) {
  return lod_descriptor_name_00753f68;
}

void *__fastcall delete_model_lod_005e3710(void *object, void *,
                                           volatile Word flags) {
  dispose_model_lod_005d8b50(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

namespace {
const LodMethods lod_descriptor_table_006f7654{
    archive_model_samples_005e0000, model_lod_class_005e3700,
    delete_model_lod_005e3710,      describe_model_lod_005d8ca0,
    query_model_lod_005d8d30,       clone_model_lod_005d8d70,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_lod_005d79f0() {
  using nr::physics::ModelDescriptorRegistration;
  constexpr auto offset = 0x00f5d944u - 0x00760000u;
  NR_ASSERT_LAYOUT_32((offset + sizeof(ModelDescriptorRegistration) <=
                sizeof(server_zero_state_00760000)), "");
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + offset);
  record->name = lod_registration_name_00753700;
  record->factory = create_model_lod_005d79b0;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// 005D79E0.
void __cdecl cpp_initializer_005d79e0() {
  register_model_lod_005d79f0();
}

} // namespace nr2003::server

#pragma runtime_checks("", restore)
