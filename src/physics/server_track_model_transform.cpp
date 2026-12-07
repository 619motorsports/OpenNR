#include "../platform/msvc_alias.h"
#include "server_track_model_transform.h"
#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#include <cstring>

#pragma runtime_checks("", off)
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;

char transform_registration_name_00753748[20] = "TransformDescriptor";
char transform_descriptor_class_00753f94[20] = "TransformDescriptor";
char transform_position_format_007539e8[24] = "%sx, y, z = %f, %f, %f\n";
char transform_angles_format_00753a00[33] = "%spitch, yaw, roll = %f, %f, %f\n";

inline std::uint64_t read_raw_double_bits(const void *ptr) {
  std::uint64_t bits = 0;
  std::memcpy(&bits, ptr, sizeof(bits));
  return bits;
}
} // namespace

// 005D90D0.
void *__fastcall construct_model_transform_005d90d0(void *object) {
  construct_grouping_node_005d88b0(object);
  auto *const fields = static_cast<ModelTransformFields *>(object);
  fields->table = &transform_descriptor_table_006f7684;
  std::memset(fields->translation, 0, sizeof(fields->translation));
  std::memset(fields->yaw_pitch_roll, 0, sizeof(fields->yaw_pitch_roll));
  fields->child = nullptr;
  return object;
}

// 005D9110.
__declspec(noinline) void __fastcall
dispose_model_transform_005d9110(void *object) {
  auto *const fields = static_cast<volatile ModelTransformFields *>(object);
  auto *const child = fields->child;
  fields->table = &transform_descriptor_table_006f7684;
  PersistentObject::release(child);
  fields->child = nullptr;
  dispose_grouping_node_005d88d0(object);
}

// 005D7B00.
void *__cdecl create_model_transform_005d7b00() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(ModelTransformFields)) == 0 || !allocation)
    return nullptr;
  void *const object = construct_model_transform_005d90d0(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

__declspec(noinline) PersistentLoadingInfo **__cdecl
initialize_transform_registration_005d7b40() {
  using Record = nr::physics::ModelDescriptorRegistration;
  constexpr auto offset = 0x00f6d438u - 0x00760000u;
  static_assert(offset == 0x80d438u);
  NR_ASSERT_LAYOUT_32((offset + sizeof(Record) <= sizeof(server_zero_state_00760000)), "");
  auto *const record =
      reinterpret_cast<Record *>(server_zero_state_00760000 + offset);
  record->name = transform_registration_name_00753748;
  record->factory = create_model_transform_005d7b00;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// 005D7B30.
void __cdecl cpp_initializer_005d7b30() {
  initialize_transform_registration_005d7b40();
}

// 005D9140.
void *__fastcall share_model_transform_005d9140(void *source) {
  void *const copy = create_model_transform_005d7b00();
  auto *const src = static_cast<const ModelTransformFields *>(source);
  auto *const dst = static_cast<ModelTransformFields *>(copy);
  std::memcpy(dst->translation, src->translation, sizeof(dst->translation));
  std::memcpy(dst->yaw_pitch_roll, src->yaw_pitch_roll, sizeof(dst->yaw_pitch_roll));
  dst->child = src->child;
  if (src->child)
    word(src->child, 4) = word(src->child, 4) + 1u;
  return copy;
}

// 005D91B0.
std::uint32_t __fastcall copy_model_transform_005d91b0(void *source, void *edx,
                                                       void *dest,
                                                       void *context) {
  if (!copy_grouping_node_data_005d88e0(source, edx, dest, context))
    return 0;
  auto *const src = static_cast<const ModelTransformFields *>(source);
  auto *const dst = static_cast<ModelTransformFields *>(dest);
  std::memcpy(dst->translation, src->translation, sizeof(dst->translation));
  std::memcpy(dst->yaw_pitch_roll, src->yaw_pitch_roll, sizeof(dst->yaw_pitch_roll));
  if (src->child) {
    using CloneFn = void *(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(src->child);
    void *const cloned = reinterpret_cast<CloneFn>(table[5])(src->child, table, context);
    dst->child = static_cast<PersistentObject *>(cloned);
    if (!cloned)
      return 0;
  }
  return 1;
}

// 005D9240.
void __fastcall describe_model_transform_005d9240(void *object, void *edx,
                                                  void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const fields = static_cast<const ModelTransformFields *>(object);
  auto *const indent = static_cast<unsigned char *>(context) + 4;
  renderer_diagnostic_006c70b5(
      transform_position_format_007539e8, indent,
      read_raw_double_bits(fields->translation[0]),
      read_raw_double_bits(fields->translation[1]),
      read_raw_double_bits(fields->translation[2]));
  // Stock prints pitch (+0x5c), yaw (+0x54), roll (+0x64).
  renderer_diagnostic_006c70b5(
      transform_angles_format_00753a00, indent,
      read_raw_double_bits(fields->yaw_pitch_roll[1]),
      read_raw_double_bits(fields->yaw_pitch_roll[0]),
      read_raw_double_bits(fields->yaw_pitch_roll[2]));
  if (fields->child) {
    using DescribeFn = void(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(fields->child);
    reinterpret_cast<DescribeFn>(table[3])(fields->child, table, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// 005D92D0.
Word __fastcall query_model_transform_005d92d0(void *object, void *edx,
                                               void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  auto *const fields = static_cast<const ModelTransformFields *>(object);
  if (fields->child) {
    auto *const child_table = *reinterpret_cast<void ***>(fields->child);
    return reinterpret_cast<VisitFn>(child_table[4])(fields->child, child_table, visitor);
  }
  return 0;
}

// 005D9300.
void *__fastcall clone_model_transform_005d9300(void *object, void *edx,
                                                void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_model_transform_005d7b00();
  if (!copy)
    return nullptr;
  if ((copy_model_transform_005d91b0(object, nullptr, copy, context) & 0xffu) == 0) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

__declspec(noinline) Word __fastcall
archive_transform_descriptor_005e0300(void *object, void *edx,
                                      Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (word(archive, 5) == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  auto *const bytes = static_cast<unsigned char *>(object);
  for (Word offset = 0x3c; offset != 0x6c; offset += 8) {
    if (!archive->transferBytes(bytes + offset, 8))
      return 0;
  }
  return archive->transferPersistentObject(
             &static_cast<ModelTransformFields *>(object)->child) != 0;
}

const char *__fastcall model_transform_class_005e3780(void *) {
  return transform_descriptor_class_00753f94;
}

__declspec(noinline) void *__fastcall
delete_model_transform_005e3790(void *object, void *, volatile Word flags) {
  dispose_model_transform_005d9110(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

const ModelTransformMethods transform_descriptor_table_006f7684{
    archive_transform_descriptor_005e0300, model_transform_class_005e3780,
    delete_model_transform_005e3790,       describe_model_transform_005d9240,
    query_model_transform_005d92d0,        clone_model_transform_005d9300,
    share_model_transform_005d9140,
};

} // namespace nr2003::server
#pragma runtime_checks("", restore)
