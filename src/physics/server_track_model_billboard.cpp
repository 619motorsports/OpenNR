#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char billboard_registration_name_0075375c[20] = "BillboardDescriptor";
char billboard_descriptor_class_00753fc4[20] = "BillboardDescriptor";
char billboard_translation_format_00753a24[34] =
    "%stranslate x, y, z = %f, %f, %f\n";
char billboard_axis_format_00753a48[29] = "%saxis x, y, z = %f, %f, %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

struct BillboardMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(BillboardMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(BillboardMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(BillboardMethods, name) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(BillboardMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(BillboardMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(BillboardMethods, query) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(BillboardMethods, clone) == 0x14), "");
extern const BillboardMethods billboard_descriptor_table_006f76bc;

inline std::uint64_t read_raw_double_bits(const void *ptr) {
  std::uint64_t bits = 0;
  std::memcpy(&bits, ptr, sizeof(bits));
  return bits;
}
} // namespace

// 005D9620.
void *__fastcall construct_model_billboard_005d9620(void *object) {
  construct_grouping_node_005d88b0(object);
  *static_cast<const BillboardMethods **>(object) =
      &billboard_descriptor_table_006f76bc;
  std::memset(static_cast<unsigned char *>(object) + 0x3c, 0, 0x34);
  return object;
}

// 005D7B70.
void *__cdecl create_model_billboard_005d7b70() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x70) == 0 || !allocation)
    return nullptr;
  void *const object = construct_model_billboard_005d9620(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

__declspec(noinline) void __fastcall
dispose_model_billboard_005d9660(void *object) {
  auto *const child = reinterpret_cast<PersistentObject *>(word(object, 0x6c));
  *static_cast<const BillboardMethods *volatile *>(object) =
      &billboard_descriptor_table_006f76bc;
  PersistentObject::release(child);
  word(object, 0x6c) = 0;
  dispose_grouping_node_005d88d0(object);
}

const char *__fastcall model_billboard_class_005e3800(void *) {
  return billboard_descriptor_class_00753fc4;
}

void *__fastcall delete_model_billboard_005e3810(void *object, void *,
                                                 volatile Word flags) {
  dispose_model_billboard_005d9660(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// 005D9690.
std::uint8_t __fastcall copy_model_billboard_005d9690(void *source, void *edx,
                                                      void *dest,
                                                      void *context) {
  if (!copy_grouping_node_data_005d88e0(source, edx, dest, context))
    return 0;
  std::memcpy(static_cast<unsigned char *>(dest) + 0x3c,
              static_cast<const unsigned char *>(source) + 0x3c, 0x30);
  if (void *const child = pointer(word(source, 0x6c))) {
    using CloneFn = void *(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(child);
    void *const cloned = reinterpret_cast<CloneFn>(table[5])(child, table, context);
    word(dest, 0x6c) = reinterpret_cast<std::uintptr_t>(cloned);
    if (!cloned)
      return 0;
  }
  return 1;
}

// 005D9720.
void __fastcall describe_model_billboard_005d9720(void *object, void *edx,
                                                  void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const indent = static_cast<unsigned char *>(context) + 4;
  renderer_diagnostic_006c70b5(
      billboard_translation_format_00753a24, indent,
      read_raw_double_bits(add(object, 0x3c)),
      read_raw_double_bits(add(object, 0x44)),
      read_raw_double_bits(add(object, 0x4c)));
  renderer_diagnostic_006c70b5(
      billboard_axis_format_00753a48, indent,
      read_raw_double_bits(add(object, 0x54)),
      read_raw_double_bits(add(object, 0x5c)),
      read_raw_double_bits(add(object, 0x64)));
  if (void *const child = pointer(word(object, 0x6c))) {
    using DescribeFn = void(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(child);
    reinterpret_cast<DescribeFn>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// 005D97B0.
Word __fastcall query_model_billboard_005d97b0(void *object, void *edx,
                                               void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  if (void *const child = pointer(word(object, 0x6c))) {
    auto *const child_table = *reinterpret_cast<void ***>(child);
    return reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor);
  }
  return 0;
}

// 005D97E0.
void *__fastcall clone_model_billboard_005d97e0(void *object, void *edx,
                                                void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_model_billboard_005d7b70();
  if (!copy)
    return nullptr;
  if (!copy_model_billboard_005d9690(object, nullptr, copy, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

__declspec(noinline) Word __fastcall
archive_model_billboard_005e0490(void *object, void *edx,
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
  for (Word offset = 0x3c; offset != 0x6c; offset += 8) {
    if (!archive->transferBytes(add(object, offset), 8))
      return 0;
  }
  return archive->transferPersistentObject(
             static_cast<PersistentObject **>(add(object, 0x6c))) != 0;
}

namespace {
const BillboardMethods billboard_descriptor_table_006f76bc{
    archive_model_billboard_005e0490, model_billboard_class_005e3800,
    delete_model_billboard_005e3810,  describe_model_billboard_005d9720,
    query_model_billboard_005d97b0,   clone_model_billboard_005d97e0,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_billboard_005d7bb0() {
  using nr::physics::ModelDescriptorRegistration;
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f5d8f0u - 0x00760000u));
  record->name = billboard_registration_name_0075375c;
  record->factory = create_model_billboard_005d7b70;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// 005D7BA0.
void __cdecl cpp_initializer_005d7ba0() {
  register_model_billboard_005d7bb0();
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
