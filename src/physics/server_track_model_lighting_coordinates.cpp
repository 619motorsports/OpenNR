#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "graphics/server_renderer_vertex_channels.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#include <cstring>

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char self_lighting_registration_name_00753770[] = "SelfLightingDescriptor";
char texture_coords_registration_name_00753788[] = "TextureCoordsDescriptor";
char self_lighting_class_text_00753fd8[] = "SelfLightingDescriptor";
char texture_coords_class_text_00754024[] = "TextureCoordsDescriptor";
char diffuse_true_00753a68[] = "true";
char diffuse_false_00753a70[] = "false";
char diffuse_format_00753a78[] =
    "%sdiffuse light set, r, g, b = %s, %f, %f, %f\n";
char specular_true_00753aa8[] = "true";
char specular_false_00753ab0[] = "false";
char specular_format_00753ab8[] =
    "%sspecular light set, r, g, b = %s, %f, %f, %f\n";
char ambient_true_00753ae8[] = "true";
char ambient_false_00753af0[] = "false";
char ambient_format_00753af8[] =
    "%sambient light set, r, g, b = %s, %f, %f, %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;
using ArchiveSlot = Word(__fastcall *)(void *, void *, Archive *);
using NameSlot = const char *(__fastcall *)(void *);
using DeleteSlot = void *(__fastcall *)(void *, void *, Word);
using DescribeSlot = void(__fastcall *)(void *, void *, void *);
using QuerySlot = Word(__fastcall *)(void *, void *, void *);
using CloneSlot = void *(__fastcall *)(void *, void *, void *);
struct PrimaryMethods {
  ArchiveSlot archive;
  NameSlot name;
  DeleteSlot destroy;
  DescribeSlot describe;
  QuerySlot query;
  CloneSlot clone;
};
struct TextureCoordsMethods {
  PrimaryMethods primary;
  DeleteSlot secondary_destroy;
};
NR_ASSERT_LAYOUT_32((sizeof(PrimaryMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(TextureCoordsMethods) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureCoordsMethods, secondary_destroy) == 0x18), "");
extern const PrimaryMethods self_lighting_table_006f76d4;
extern const TextureCoordsMethods texture_coords_table_006f7740;

inline std::uint64_t read_raw_double_bits(const void *ptr) {
  std::uint64_t bits = 0;
  std::memcpy(&bits, ptr, sizeof(bits));
  return bits;
}

__declspec(noinline) void *__fastcall initialize_lighting_fields(void *object) {
  auto *bytes = static_cast<volatile unsigned char *>(object);
  for (unsigned i = 0x3c; i != 0x3f; ++i)
    bytes[i] = 0;
  for (unsigned i = 0x3f; i != 0x87; i += 8)
    word(object, i) = 0;
  word(object, 0x87) = 0;
  for (unsigned i = 0x43; i != 0x8b; i += 8)
    word(object, i) = 0x3ff00000;
  *static_cast<const PrimaryMethods *volatile *>(object) =
      &self_lighting_table_006f76d4;
  return object;
}

PersistentLoadingInfo **register_descriptor(Word address, char *name,
                                            void *(__cdecl *factory)()) {
  auto &record = *reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (address - 0x00760000u));
  record.name = name;
  record.factory = factory;
  auto *head = nr2003::core::LoadingHeadAccess::getHead();
  auto *cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record.next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(&record);
  return head;
}
} // namespace

// 005D9830.
void *__fastcall construct_self_lighting_005d9830(void *object) {
  construct_grouping_node_005d88b0(object);
  return initialize_lighting_fields(object);
}

// 005DAB40.
void *__fastcall construct_texture_coords_005dab40(void *object) {
  initialize_renderer_object_005d8710(object);
  void *const channels = add(object, 0x0c);
  initialize_vertex_channels_005d9b90(channels);
  *static_cast<const DeleteSlot **>(channels) =
      &texture_coords_table_006f7740.secondary_destroy;
  word(object, 0x70) = 0;
  *static_cast<const PrimaryMethods **>(object) =
      &texture_coords_table_006f7740.primary;
  return object;
}

// 005D7BE0.
void *__cdecl create_self_lighting_005d7be0() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x8b) == 0 || !allocation)
    return nullptr;
  void *const object = construct_self_lighting_005d9830(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D7C60.
void *__cdecl create_texture_coords_005d7c60() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x74) == 0 || !allocation)
    return nullptr;
  void *const object = construct_texture_coords_005dab40(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

__declspec(noinline) void __fastcall
dispose_self_lighting_005d98a0(void *object) {
  auto *child = reinterpret_cast<PersistentObject *>(word(object, 0x87));
  *static_cast<const PrimaryMethods *volatile *>(object) =
      &self_lighting_table_006f76d4;
  PersistentObject::release(child);
  word(object, 0x87) = 0;
  dispose_grouping_node_005d88d0(object);
}

__declspec(noinline) void __fastcall
dispose_texture_coords_005dab70(void *object) {
  *static_cast<const PrimaryMethods *volatile *>(object) =
      &texture_coords_table_006f7740.primary;
  word(object, 0x70) = 0;
  auto *channels = add(object, 0x0c);
  *static_cast<const DeleteSlot *volatile *>(channels) =
      &texture_coords_table_006f7740.secondary_destroy;
  dispose_vertex_channels_005d9bf0(channels);
  dispose_renderer_object_005d8730(object);
}

const char *__fastcall self_lighting_class_005e3840(void *) {
  return self_lighting_class_text_00753fd8;
}
const char *__fastcall texture_coords_class_005e3960(void *) {
  return texture_coords_class_text_00754024;
}
void *__fastcall destroy_self_lighting_005e3850(void *object, void *,
                                                volatile Word flags) {
  dispose_self_lighting_005d98a0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}
void *__fastcall destroy_texture_coords_005e3970(void *object, void *,
                                                 volatile Word flags) {
  dispose_texture_coords_005dab70(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// 005E4550.
void *__fastcall adjust_destroy_texture_coords_005e4550(void *embedded,
                                                        void *edx, Word flags) {
  return destroy_texture_coords_005e3970(
      static_cast<unsigned char *>(embedded) - 0x0c, edx, flags);
}

// 005D98D0.
std::uint8_t __fastcall copy_self_lighting_005d98d0(void *source, void *edx,
                                                    void *dest, void *context) {
  if (!copy_grouping_node_data_005d88e0(source, edx, dest, context))
    return 0;
  std::memcpy(static_cast<unsigned char *>(dest) + 0x3c,
              static_cast<const unsigned char *>(source) + 0x3c, 0x87 - 0x3c);
  if (void *const child = pointer(word(source, 0x87))) {
    using CloneFn = void *(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(child);
    void *const cloned = reinterpret_cast<CloneFn>(table[5])(child, table, context);
    word(dest, 0x87) = reinterpret_cast<std::uintptr_t>(cloned);
    if (!cloned)
      return 0;
  }
  return 1;
}

// 005DABA0.
bool __fastcall copy_texture_coords_005daba0(void *source, void *edx,
                                             void *dest, void *context) {
  if (!copy_renderer_object_data_005d8800(source, edx, dest, context))
    return false;
  const Word count = word(source, 0x70);
  word(dest, 0x70) = count;
  return copy_vertex_channels_005d9dd0(add(source, 0x0c), nullptr,
                                       add(dest, 0x0c), context, count);
}

// 005D99A0.
void __fastcall describe_self_lighting_005d99a0(void *object, void *edx,
                                                void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const indent = static_cast<unsigned char *>(context) + 4;
  const auto *const bytes = static_cast<const unsigned char *>(object);

  renderer_diagnostic_006c70b5(
      diffuse_format_00753a78, indent,
      bytes[0x3c] ? diffuse_true_00753a68 : diffuse_false_00753a70,
      read_raw_double_bits(add(object, 0x3f)),
      read_raw_double_bits(add(object, 0x47)),
      read_raw_double_bits(add(object, 0x4f)));
  renderer_diagnostic_006c70b5(
      specular_format_00753ab8, indent,
      bytes[0x3d] ? specular_true_00753aa8 : specular_false_00753ab0,
      read_raw_double_bits(add(object, 0x57)),
      read_raw_double_bits(add(object, 0x5f)),
      read_raw_double_bits(add(object, 0x67)));
  renderer_diagnostic_006c70b5(
      ambient_format_00753af8, indent,
      bytes[0x3e] ? ambient_true_00753ae8 : ambient_false_00753af0,
      read_raw_double_bits(add(object, 0x6f)),
      read_raw_double_bits(add(object, 0x77)),
      read_raw_double_bits(add(object, 0x7f)));

  if (void *const child = pointer(word(object, 0x87))) {
    using DescribeFn = void(__fastcall *)(void *, void *, void *);
    auto *const table = *reinterpret_cast<void ***>(child);
    reinterpret_cast<DescribeFn>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// 005D9A90.
Word __fastcall query_self_lighting_005d9a90(void *object, void *edx,
                                             void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  if (void *const child = pointer(word(object, 0x87))) {
    auto *const child_table = *reinterpret_cast<void ***>(child);
    return reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor);
  }
  return 0;
}

// 005D9AC0.
void *__fastcall clone_self_lighting_005d9ac0(void *object, void *edx,
                                              void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_self_lighting_005d7be0();
  if (!copy)
    return nullptr;
  if (!copy_self_lighting_005d98d0(object, nullptr, copy, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

// 005DABE0.
void *__fastcall clone_texture_coords_005dabe0(void *object, void *edx,
                                               void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_texture_coords_005d7c60();
  if (!copy)
    return nullptr;
  if (!copy_texture_coords_005daba0(object, nullptr, copy, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

__declspec(noinline) Word __fastcall
archive_self_lighting_005e0580(void *object, void *edx,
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
  for (unsigned i = 0x3c; i != 0x3f; ++i) {
    if (!archive->transferBytes(add(object, i), 1))
      return 0;
  }
  for (unsigned i = 0x3f; i != 0x87; i += 8) {
    if (!archive->transferBytes(add(object, i), 8))
      return 0;
  }
  return archive->transferPersistentObject(
             static_cast<PersistentObject **>(add(object, 0x87))) != 0;
}

__declspec(noinline) Word __fastcall
archive_texture_coords_005e09e0(void *object, void *edx,
                                Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (archive_renderer_object_005dfe10(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (word(archive, 5) == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  if (!archive->transferBytes(add(object, 0x70), 4))
    return 0;
  const auto count = word(object, 0x70);
  if (count > 0x4098u)
    return 0;
  // Stock EDX is residual from the count transfer; Channels does not
  // consume incoming EDX. Use the incoming named register argument as-is.
  return archive_vertex_channels_005e0750(add(object, 0x0c), edx, archive,
                                          count) == 1;
}

namespace {
const PrimaryMethods self_lighting_table_006f76d4{
    archive_self_lighting_005e0580, self_lighting_class_005e3840,
    destroy_self_lighting_005e3850, describe_self_lighting_005d99a0,
    query_self_lighting_005d9a90,   clone_self_lighting_005d9ac0,
};
const TextureCoordsMethods texture_coords_table_006f7740{
    {archive_texture_coords_005e09e0, texture_coords_class_005e3960,
     destroy_texture_coords_005e3970, describe_renderer_object_005d87d0,
     query_renderer_object_005d87f0, clone_texture_coords_005dabe0},
    adjust_destroy_texture_coords_005e4550,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_self_lighting_005d7c30() {
  return register_descriptor(0x00f6d3cc,
                             self_lighting_registration_name_00753770,
                             create_self_lighting_005d7be0);
}
__declspec(noinline) PersistentLoadingInfo **__cdecl
register_texture_coords_005d7ca0() {
  return register_descriptor(0x00f6d3e4,
                             texture_coords_registration_name_00753788,
                             create_texture_coords_005d7c60);
}

// 005D7C20.
void __cdecl cpp_initializer_005d7c20() {
  register_self_lighting_005d7c30();
}

// 005D7C90.
void __cdecl cpp_initializer_005d7c90() {
  register_texture_coords_005d7ca0();
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
