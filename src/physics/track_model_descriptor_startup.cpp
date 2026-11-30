#include "track_model_descriptor_startup.h"
#include "../core/task_thread.h"
#include "../graphics/renderer_clone_methods.h"
#include "../runtime/rts.h"
#include "../runtime/rts_startup.h"
#include "rts_persistent_fields.h"
#include "track_model_group.h"
#include "track_model_lod.h"
#include "track_model_resources.h"

#include <intrin.h>

#if !defined(NR2003_SERVER_FOREGROUND)

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
void *__cdecl create_background_car_005bef60();
} // namespace nr2003::core

namespace nr2003::menus {
void *__cdecl create_plain_vertices_005d81c0();
void *__cdecl create_triangle_strip_005d84c0();
void *__cdecl create_triangle_fan_005d8530();
void *__cdecl create_renderer_clone_node_005d85a0();
void *__cdecl create_renderer_clone_005d8690();
void *__cdecl create_texture_descriptor_005d8700();
void *__cdecl create_appearance_005d8770();
void *__cdecl create_shape_descriptor_005d87f0();
} // namespace nr2003::menus

namespace nr::physics {

void **__cdecl main_loading_info_head_005cfcea() {
  return reinterpret_cast<void **>(nr2003::core::LoadingHeadAccess::getHead());
}

namespace {
void **register_descriptor(ModelDescriptorRegistration &entry, const char *name,
                           RtsPersistentFactory factory) {
  entry.name = name;
  entry.factory = factory;
  auto *const head = main_loading_info_head_005cfcea();
  const auto previous = persistent_detail::word(head);
  entry.next = persistent_detail::pointer(previous);
  persistent_detail::word(head) = persistent_detail::address(&entry);
  return head;
}
} // namespace

void **__cdecl initialize_group_registration_005d7e70() {
  return register_descriptor(group_registration_00f6e320,
                             group_registration_name_00754688,
                             create_model_group_005d7e30);
}

void **__cdecl initialize_lod_registration_005d7ee0() {
  return register_descriptor(lod_registration_00f5e8d4,
                             lod_registration_name_00754698,
                             create_model_lod_005d7ea0);
}

// Main 005D7E60 and 005D7ED0: 5 bytes each. Return the genuine registration
// result.
void **__cdecl start_group_registration_005d7e60() {
  return initialize_group_registration_005d7e70();
}
void **__cdecl start_lod_registration_005d7ed0() {
  return initialize_lod_registration_005d7ee0();
}

// Each Main startup slot publishes its own 12-byte record.
#define REGISTER_DESCRIPTOR(entry, address, class_name, factory)               \
  void **__cdecl entry() {                                                     \
    auto *const storage =                                                      \
        nr2003::core::main_zero_state_00761000 + ((address) - 0x00761000);     \
    return register_descriptor(                                                \
        *reinterpret_cast<ModelDescriptorRegistration *>(storage), class_name, \
        factory);                                                              \
  }
REGISTER_DESCRIPTOR(register_svcar_005befa0, 0x00ee1090, "SVCarDescriptor",
                    nr2003::core::create_background_car_005bef60)
REGISTER_DESCRIPTOR(register_plain_vertices_005d8200, 0x00f6e38c,
                    "PlainVertexListDescriptor",
                    nr2003::menus::create_plain_vertices_005d81c0)
REGISTER_DESCRIPTOR(register_triangle_strip_005d84f0, 0x00f6e32c,
                    "TriStripDescriptor",
                    nr2003::menus::create_triangle_strip_005d84c0)
REGISTER_DESCRIPTOR(register_triangle_fan_005d8560, 0x00f5e8e0,
                    "TriFanDescriptor",
                    nr2003::menus::create_triangle_fan_005d8530)
REGISTER_DESCRIPTOR(register_triangle_list_005d85d0, 0x00f6e3b0,
                    "TriListDescriptor",
                    nr2003::menus::create_renderer_clone_node_005d85a0)
REGISTER_DESCRIPTOR(register_geometry_005d86c0, 0x00f6e380,
                    "GeometryDescriptor",
                    nr2003::menus::create_renderer_clone_005d8690)
REGISTER_DESCRIPTOR(register_texture_005d8730, 0x00f6e314, "TextureDescriptor",
                    nr2003::menus::create_texture_descriptor_005d8700)
REGISTER_DESCRIPTOR(register_appearance_005d87b0, 0x00f5e8c8,
                    "AppearanceDescriptor",
                    nr2003::menus::create_appearance_005d8770)
REGISTER_DESCRIPTOR(register_shape_005d8820, 0x00f6e368, "ShapeDescriptor",
                    nr2003::menus::create_shape_descriptor_005d87f0)
#undef REGISTER_DESCRIPTOR
} // namespace nr::physics
#else
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl pure_call_006c45d0();
} // namespace nr2003::server
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif

namespace {
namespace persistent_detail = nr::physics::persistent_detail;
using persistent_detail::add;
using persistent_detail::word;

using Word = std::uint32_t;
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto archive_raceline_base = archive_renderer_object_005dfe10;
constexpr auto copy_raceline_base = copy_renderer_object_data_005d8800;
constexpr auto describe_raceline_base = describe_renderer_object_005d87d0;
constexpr auto dispose_raceline_base = dispose_renderer_object_005d8730;
constexpr auto initialize_raceline_base = initialize_renderer_object_005d8710;
constexpr auto query_raceline_base = query_renderer_object_005d87f0;
#else
constexpr auto archive_raceline_base =
    nr2003::menus::archive_renderer_object_005e0300;
constexpr auto copy_raceline_base =
    nr2003::menus::copy_renderer_object_data_005d8cf0;
constexpr auto describe_raceline_base =
    nr2003::menus::describe_renderer_object_005d8cc0;
constexpr auto dispose_raceline_base =
    nr2003::menus::dispose_renderer_object_005d8c20;
constexpr auto initialize_raceline_base =
    nr2003::menus::initialize_renderer_object_005d8c00;
constexpr auto query_raceline_base =
    nr2003::menus::query_renderer_object_005d8ce0;
#endif

// Server keeps separate name cells at 0075433C (registry) and 007543F4
// (method).
const char raceline_registration_name[] = "TrackRaceLineDescriptor";
const char raceline_method_name[] = "TrackRaceLineDescriptor";
extern void *const raceline_methods[6];
using GraphLookup = void *(__fastcall *)(void *, void *, void *);
using RegisterCopy = void(__fastcall *)(void *, void *, void *, void *);

void *const volatile *methods(const void *object) {
  return *static_cast<void *const volatile *const volatile *>(object);
}

// Main 005E87C0 / Server 005E82D0. Release the texture before either column.
void dispose_raceline(void *object) {
  auto *texture = reinterpret_cast<PersistentObject *>(word(object, 0x10));
  word(object) = persistent_detail::address(raceline_methods);
  if (texture)
    PersistentObject::release(texture);
  for (Word offset = 0x1c; offset != 0x24; offset += 4) {
    if (auto *column = persistent_detail::pointer(word(object, offset))) {
      _memFree(column);
      word(object, offset) = 0;
    }
  }
  dispose_raceline_base(object);
}

// Main 005E9050 / Server 005E8B60.
void *__fastcall destroy_raceline(void *object, void *, volatile Word flags) {
  dispose_raceline(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E9040 / Server 005E8B50.
const char *__fastcall raceline_name(void *) { return raceline_method_name; }

// Main 005E8810 / Server 005E8320. Both column allocations use the same output
// home.
bool copy_raceline(void *source, void *edx, void *destination, void *graph) {
  if (!copy_raceline_base(source, edx, destination, graph))
    return false;
  word(destination, 0xc) = word(source, 0xc);
  word(destination, 0x14) = word(source, 0x14);
  word(destination, 0x18) = word(source, 0x18);
  word(destination, 0x24) = word(source, 0x24);
  word(destination, 0x28) = word(source, 0x28);
  Word texture_edx = word(source, 0x2c);
  word(destination, 0x2c) = texture_edx;
  word(destination, 0x30) = word(source, 0x30);

  bool copied = true;
  void *allocation;
  for (Word offset = 0x1c; offset != 0x24; offset += 4) {
    if (!word(source, offset))
      continue;
    const auto result = _memAlloc(&allocation, 8u * word(source, 0xc));
    auto *const column = result ? allocation : nullptr;
    word(destination, offset) = persistent_detail::address(column);
    if (!column) {
      copied = false;
      continue;
    }
    const Word bytes = 8u * word(source, 0xc);
    const auto dwords = bytes >> 2;
    // The texture slot inherits the first allocation output or the second byte
    // count.
    texture_edx = offset == 0x1c ? persistent_detail::address(column) : bytes;
    auto *const input = persistent_detail::pointer(word(source, offset));
    for (Word i = 0; i != dwords; ++i)
      word(column, 4u * i) = word(input, 4u * i);
  }
  auto *texture = persistent_detail::pointer(word(source, 0x10));
  if (!copied || !texture)
    return copied;
  auto *copy = reinterpret_cast<GraphLookup>(methods(texture)[5])(
      texture, reinterpret_cast<void *>(texture_edx), graph);
  word(destination, 0x10) = persistent_detail::address(copy);
  return copy != nullptr;
}

// Main 005E8930 / Server 005E8440. The derived format is version zero in read
// mode.
Word __fastcall archive_raceline(void *object, void *edx, Archive *archive) {
  if (archive_raceline_base(object, edx, archive) != 1)
    return 0;
  Word version = 0;
  if (!archive->transferBytes(&version, sizeof version) ||
      (!word(archive, 5) && version))
    return 0;
  if (!archive->transferBytes(add(object, 0xc), 4))
    return 0;
  auto *texture = reinterpret_cast<PersistentObject *>(word(object, 0x10));
  if (!archive->transferPersistentObject(&texture))
    return 0;
  word(object, 0x10) = persistent_detail::address(texture);
  if (!archive->transferBytes(add(object, 0x14), 8) ||
      !archive->transferBytes(add(object, 0x24), 8) ||
      !archive->transferBytes(add(object, 0x2c), 8))
    return 0;
  return archive->transferPointer(static_cast<void **>(add(object, 0x1c)),
                                  8u * word(object, 0xc)) &&
         archive->transferPointer(static_cast<void **>(add(object, 0x20)),
                                  8u * word(object, 0xc));
}
} // namespace

// Main 005E4E50/005E8780 / Server 005E4960/005E8290.
#if defined(NR2003_SERVER_FOREGROUND)
void *__cdecl create_track_raceline_descriptor_005e4960() {
#else
void *__cdecl create_track_raceline_descriptor_005e4e50() {
#endif
  void *object;
  if (!_memAlloc(&object, 0x34) || !object)
    return nullptr;
  initialize_raceline_base(object);
  word(object) = persistent_detail::address(raceline_methods);
  for (Word offset = 0xc; offset != 0x34; offset += 4)
    word(object, offset) = 0;
  word(object, 4) = word(object, 4) + 1u;
  return object;
}

namespace {
// Main 005E8A20 / Server 005E8530. A graph hit returns without making another
// object.
void *__fastcall clone_raceline(void *object, void *edx, void *graph) {
  if (auto *copy =
          reinterpret_cast<GraphLookup>(methods(graph)[3])(graph, edx, object))
    return copy;
#if defined(NR2003_SERVER_FOREGROUND)
  auto *copy = create_track_raceline_descriptor_005e4960();
#else
  auto *copy = create_track_raceline_descriptor_005e4e50();
#endif
  if (!copy)
    return nullptr;
  if (!copy_raceline(object, edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *table = methods(graph);
  reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void **>(table),
                                           object, copy);
  return copy;
}

// Main 006F8AE0 / Server 006F7AE0. Each image owns all six slots.
void *const raceline_methods[6]{
    reinterpret_cast<void *>(archive_raceline),
    reinterpret_cast<void *>(raceline_name),
    reinterpret_cast<void *>(destroy_raceline),
    reinterpret_cast<void *>(describe_raceline_base),
    reinterpret_cast<void *>(query_raceline_base),
    reinterpret_cast<void *>(clone_raceline),
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E49A0, called by CRT slot 3465 via 005E4990.
void __cdecl register_track_raceline_005e49a0() {
  auto *record = reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d4bc - 0x00760000));
  record->name = raceline_registration_name;
  record->factory = create_track_raceline_descriptor_005e4960;
  auto *head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = persistent_detail::pointer(word(head));
  word(head) = persistent_detail::address(record);
}

void __cdecl cpp_initializer_005e4990() { register_track_raceline_005e49a0(); }
}
#else
// Main 005E4E90.
void register_track_raceline_005e4e90() {
  auto *const storage =
      nr2003::core::main_zero_state_00761000 + (0x00f6e44c - 0x00761000);
  register_descriptor(*reinterpret_cast<ModelDescriptorRegistration *>(storage),
                      raceline_registration_name,
                      create_track_raceline_descriptor_005e4e50);
}
}

namespace nr2003::core {
// Main 005E4E80, CRT slot 3465.
void __cdecl cpp_initializer_005e4e80() {
  nr::physics::register_track_raceline_005e4e90();
}
} // namespace nr2003::core
#endif

// The layouts and leaf algorithms match, but each image owns its method table,
// class-name cells, registration record, and renderer base bindings.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;
using Word = std::uint32_t;
using GraphLookup = void *(__fastcall *)(void *, void *, void *);
using RegisterCopy = void(__fastcall *)(void *, void *, void *, void *);

constexpr Word count_offset = 0x0c;
constexpr Word texture_offset = 0x10;
constexpr Word scalar_offset = 0x14;
constexpr Word first_column = 0x1c;
constexpr Word last_column = 0x2c;
constexpr Word object_size = 0x30;

const char groove_registration_name[] = "TrackGrooveDescriptor";
const char groove_method_name[] = "TrackGrooveDescriptor";
extern void *const groove_methods[6];

void *const volatile *groove_dispatch(const void *object) {
  return *static_cast<void *const volatile *const volatile *>(object);
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto initialize_groove_base = initialize_renderer_object_005d8710;
constexpr auto dispose_groove_base = dispose_renderer_object_005d8730;
constexpr auto describe_groove_base = describe_renderer_object_005d87d0;

constexpr auto query_groove_base = query_renderer_object_005d87f0;

constexpr auto copy_groove_base = copy_renderer_object_data_005d8800;

constexpr auto archive_groove_base = archive_renderer_object_005dfe10;
#else
constexpr auto initialize_groove_base =
    nr2003::menus::initialize_renderer_object_005d8c00;
constexpr auto dispose_groove_base =
    nr2003::menus::dispose_renderer_object_005d8c20;
constexpr auto describe_groove_base =
    nr2003::menus::describe_renderer_object_005d8cc0;
constexpr auto query_groove_base =
    nr2003::menus::query_renderer_object_005d8ce0;
constexpr auto copy_groove_base =
    nr2003::menus::copy_renderer_object_data_005d8cf0;
constexpr auto archive_groove_base =
    nr2003::menus::archive_renderer_object_005e0300;
#endif

// Constructors Main 005E8370 / Server 005E7E80.
void *create_groove() {
  void *object;
  if (!_memAlloc(&object, object_size) || !object)
    return nullptr;
  initialize_groove_base(object);
  word(object) = address(groove_methods);
  for (Word offset = count_offset; offset != object_size; offset += 4)
    word(object, offset) = 0;
  word(object, 4) = word(object, 4) + 1u;
  return object;
}

// Destruction Main 005E83A0/005E9010 / Server 005E7EB0/005E8B20.
void *__fastcall destroy_groove(void *object, void *, Word flags) {
  auto *texture =
      reinterpret_cast<PersistentObject *>(word(object, texture_offset));
  word(object) = address(groove_methods);
  if (texture)
    PersistentObject::release(texture);
  for (Word offset = first_column; offset <= last_column; offset += 4) {
    if (auto *column = pointer(word(object, offset))) {
      _memFree(column);
      word(object, offset) = 0;
    }
  }
  dispose_groove_base(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

const char *__fastcall groove_name(void *) { return groove_method_name; }

// Copy Main 005E8430 / Server 005E7F40.
bool copy_groove(void *source, void *edx, void *destination, void *graph) {
  if (!copy_groove_base(source, edx, destination, graph))
    return false;
  word(destination, count_offset) = word(source, count_offset);
  Word texture_edx = word(source, scalar_offset);
  word(destination, scalar_offset) = texture_edx;
  word(destination, scalar_offset + 4) = word(source, scalar_offset + 4);

  bool copied = true;
  void *allocation;
  for (Word offset = first_column; offset <= last_column; offset += 4) {
    if (!word(source, offset))
      continue;
    auto *column = _memAlloc(&allocation, 8u * word(source, count_offset))
                       ? allocation
                       : nullptr;
    word(destination, offset) = address(column);
    if (!column) {
      copied = false;
      continue;
    }
    // Stock allocates the fifth column, but writes its contents into column
    // four.
    if (offset == last_column)
      column = pointer(word(destination, last_column - 4));
    texture_edx = 8u * word(source, count_offset);
    auto *input = pointer(word(source, offset));
    for (Word i = 0; i != texture_edx; i += 4)
      word(column, i) = word(input, i);
  }
  auto *texture = pointer(word(source, texture_offset));
  if (!copied || !texture)
    return copied;
  auto *texture_copy = reinterpret_cast<GraphLookup>(
      groove_dispatch(texture)[5])(texture, pointer(texture_edx), graph);
  word(destination, texture_offset) = address(texture_copy);
  return texture_copy != nullptr;
}

// Archive Main 005E8620 / Server 005E8130.
Word __fastcall archive_groove(void *object, void *edx, Archive *archive) {
  if (archive_groove_base(object, edx, archive) != 1)
    return 0;
  Word version = 0;
  if (!archive->transferBytes(&version, sizeof version) ||
      (!word(archive, 5) && version))
    return 0;
  if (!archive->transferBytes(add(object, count_offset), 4))
    return 0;
  auto *texture =
      reinterpret_cast<PersistentObject *>(word(object, texture_offset));
  if (!archive->transferPersistentObject(&texture))
    return 0;
  word(object, texture_offset) = address(texture);
  if (!archive->transferBytes(add(object, scalar_offset), 8))
    return 0;
  for (Word offset = first_column; offset <= last_column; offset += 4) {
    if (!archive->transferPointer(static_cast<void **>(add(object, offset)),
                                  8u * word(object, count_offset)))
      return 0;
  }
  return 1;
}

// Clone Main 005E8730 / Server 005E8240.
void *__fastcall clone_groove(void *object, void *edx, void *graph) {
  if (auto *cached = reinterpret_cast<GraphLookup>(groove_dispatch(graph)[3])(
          graph, edx, object))
    return cached;
#if defined(NR2003_SERVER_FOREGROUND)
  auto *copy = create_track_groove_descriptor_005e48f0();
#else
  auto *copy = create_track_groove_descriptor_005e4de0();
#endif
  if (!copy)
    return nullptr;
  if (!copy_groove(object, edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *table = groove_dispatch(graph);
  reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void **>(table),
                                           object, copy);
  return copy;
}

// Main 006F8AC8 / Server 006F7AC8. The preceding word is the prior class's
// clone slot, not RTTI.
void *const groove_methods[6]{
    reinterpret_cast<void *>(archive_groove),
    reinterpret_cast<void *>(groove_name),
    reinterpret_cast<void *>(destroy_groove),
    reinterpret_cast<void *>(describe_groove_base),
    reinterpret_cast<void *>(query_groove_base),
    reinterpret_cast<void *>(clone_groove),
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void *__cdecl create_track_groove_descriptor_005e48f0() {
  return create_groove();
}

// Server 005E4930, called by CRT slot 3464 via 005E4920.
void __cdecl register_track_groove_005e4930() {
  auto *record = reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d468 - 0x00760000));
  record->name = groove_registration_name;
  record->factory = create_track_groove_descriptor_005e48f0;
  auto *head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

void __cdecl cpp_initializer_005e4920() { register_track_groove_005e4930(); }
}
#else
void *__cdecl create_track_groove_descriptor_005e4de0() {
  return create_groove();
}

// Main 005E4E20.
void __cdecl register_track_groove_005e4e20() {
  auto *record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e3f8 - 0x00761000));
  register_descriptor(*record, groove_registration_name,
                      create_track_groove_descriptor_005e4de0);
}
}

namespace nr2003::core {
// Main CRT slot 3464.
void __cdecl cpp_initializer_005e4e10() {
  nr::physics::register_track_groove_005e4e20();
}
} // namespace nr2003::core
#endif

// TrackDetailDescriptor, CRT slot 3463 in both images.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto initialize_renderer_base = initialize_renderer_object_005d8710;
constexpr auto dispose_renderer_base = dispose_renderer_object_005d8730;
constexpr auto describe_renderer_base = describe_renderer_object_005d87d0;
constexpr auto query_renderer_base = query_renderer_object_005d87f0;
constexpr auto copy_renderer_base = copy_renderer_object_data_005d8800;
constexpr auto archive_renderer_base = archive_renderer_object_005dfe10;
#else
constexpr auto initialize_renderer_base =
    nr2003::menus::initialize_renderer_object_005d8c00;
constexpr auto dispose_renderer_base =
    nr2003::menus::dispose_renderer_object_005d8c20;
constexpr auto describe_renderer_base =
    nr2003::menus::describe_renderer_object_005d8cc0;
constexpr auto query_renderer_base =
    nr2003::menus::query_renderer_object_005d8ce0;
constexpr auto copy_renderer_base =
    nr2003::menus::copy_renderer_object_data_005d8cf0;
constexpr auto archive_renderer_base =
    nr2003::menus::archive_renderer_object_005e0300;
#endif

void *__fastcall lookup_descriptor_copy(void *, void *, void *);

template <auto factory, auto copy_data>
__forceinline void *clone_descriptor(void *object, void *edx, void *graph) {
  if (auto *const cached = lookup_descriptor_copy(graph, edx, object))
    return cached;
  auto *const copy = factory();
  if (!copy)
    return nullptr;
  if (!copy_data(object, edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const table = methods(graph);
  reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void **>(table),
                                           object, copy);
  return copy;
}

constexpr Word detail_appearance_offset = 0x0c;
constexpr Word detail_u_offset = 0x38;
constexpr Word detail_v_offset = 0x3c;
constexpr Word detail_object_size = 0x40;
constexpr Word detail_channel_size = 0x20;

// Registry: Main 007552A4 / Server 0075430C. Method: Main 007553A4 / Server
// 0075440C.
const struct {
  char registration[sizeof("TrackDetailDescriptor")];
  char method[sizeof("TrackDetailDescriptor")];
} detail_names{"TrackDetailDescriptor", "TrackDetailDescriptor"};
struct DescriptorMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, std::uint8_t);
  decltype(describe_renderer_base) describe;
  decltype(query_renderer_base) query;
  GraphLookup clone;
};
static_assert(sizeof(DescriptorMethods) == 24);

extern const DescriptorMethods detail_methods;

// Main 005E8A70 / Server 005E8580.
__declspec(noinline) void *__fastcall construct_detail(void *object) {
  initialize_renderer_base(object);
  word(object) = address(&detail_methods);
  for (Word offset = detail_appearance_offset; offset != detail_object_size;
       offset += 4)
    word(object, offset) = 0;
  return object;
}

// Main 005E8AB0 / Server 005E85C0.
__declspec(noinline) void __fastcall dispose_detail(void *object) {
  auto *appearance = reinterpret_cast<PersistentObject *>(
      word(object, detail_appearance_offset));
  word(object) = address(&detail_methods);
  if (appearance) {
    PersistentObject::release(appearance);
    word(object, detail_appearance_offset) = 0;
  }
  if (auto *u = pointer(word(object, detail_u_offset)))
    _memFree(u);
  if (auto *v = pointer(word(object, detail_v_offset)))
    _memFree(v);
  word(object, detail_u_offset) = 0;
  word(object, detail_v_offset) = 0;
  dispose_renderer_base(object);
}

// Main 005E9090 / Server 005E8BA0.
void *__fastcall destroy_detail(void *object, void *, std::uint8_t flags) {
  dispose_detail(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E9080 / Server 005E8B90.
const char *__fastcall detail_name(void *) { return detail_names.method; }

bool copy_detail_channel(void *source, void *destination, Word offset,
                         void *&allocation) {
  auto *const channel =
      _memAlloc(&allocation, detail_channel_size) ? allocation : nullptr;
  word(destination, offset) = address(channel);
  if (!channel)
    return false;

  // The pointer used for copying is loaded after the allocation, not the
  // presence test.
  auto *const input = pointer(word(source, offset));
  for (Word byte = 0; byte != detail_channel_size; byte += 4)
    word(channel, byte) = word(input, byte);
  return true;
}

// Main 005E8B10 / Server 005E8620. The result is in AL; the callee pops
// destination and graph.
__declspec(noinline) bool __fastcall
copy_detail(void *source, void *edx, void *destination, void *graph) {
  bool copied = copy_renderer_base(source, edx, destination, graph);
  if (!copied)
    return false;
  for (Word offset = 0x10; offset != detail_u_offset; offset += 4)
    word(destination, offset) = word(source, offset);

  void *allocation;
  if (word(source, detail_u_offset))
    copied =
        copy_detail_channel(source, destination, detail_u_offset, allocation);
  if (word(source, detail_v_offset) && copied)
    copied =
        copy_detail_channel(source, destination, detail_v_offset, allocation);

  auto *const appearance = pointer(word(source, detail_appearance_offset));
  if (!appearance || !copied)
    return copied;
  auto *const table = methods(appearance);
  auto *const clone = reinterpret_cast<GraphLookup>(table[5])(
      appearance, const_cast<void **>(table), graph);
  word(destination, detail_appearance_offset) = address(clone);
  return clone != nullptr;
}

// Main 005E8C30 / Server 005E8740.
__declspec(noinline) Word __fastcall archive_detail(void *object, void *edx,
                                                    Archive *) {
  auto *const archive_home =
      static_cast<Archive **>(_AddressOfReturnAddress()) + 1;
  auto *const archive = *static_cast<Archive *const volatile *>(archive_home);
  if (archive_renderer_base(object, edx, archive) != 1)
    return 0;
  auto *const version = reinterpret_cast<Word *>(archive_home);
  *version = 0;
  if (!archive->transferBytes(version, sizeof *version) ||
      (!word(archive, 5) && *version))
    return 0;

  auto *appearance = reinterpret_cast<PersistentObject *>(
      word(object, detail_appearance_offset));
  if (!archive->transferPersistentObject(&appearance))
    return 0;
  word(object, detail_appearance_offset) = address(appearance);
  if (!archive->transferBytes(add(object, 0x10), 8) ||
      !archive->transferBytes(add(object, 0x18), 8) ||
      !archive->transferBytes(add(object, 0x28), 8) ||
      !archive->transferBytes(add(object, 0x20), 8) ||
      !archive->transferBytes(add(object, 0x30), 8))
    return 0;
  if (!archive->transferPointer(
          static_cast<void **>(add(object, detail_u_offset)),
          detail_channel_size))
    return 0;
  return archive->transferPointer(
             static_cast<void **>(add(object, detail_v_offset)),
             detail_channel_size) != 0;
}
} // namespace

// Main 005E4D70 / Server 005E4880.
#if defined(NR2003_SERVER_FOREGROUND)
void *__cdecl create_track_detail_descriptor_005e4880() {
#else
void *__cdecl create_track_detail_descriptor_005e4d70() {
#endif
  void *storage;
  if (!_memAlloc(&storage, detail_object_size) || !storage)
    return nullptr;
  auto *const object = construct_detail(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto detail_factory = create_track_detail_descriptor_005e4880;
#else
constexpr auto detail_factory = create_track_detail_descriptor_005e4d70;
#endif

// Main 005E8D30 / Server 005E8840.
void *__fastcall clone_detail(void *object, void *edx, void *graph) {
  return clone_descriptor<detail_factory, copy_detail>(object, edx, graph);
}

#pragma section(".rdata$track_descriptor", read)
// Main 006F8AF8 / Server 006F7AF8.
__declspec(allocate(
    ".rdata$track_descriptor")) constexpr DescriptorMethods detail_methods{
    archive_detail,         detail_name,         destroy_detail,
    describe_renderer_base, query_renderer_base, clone_detail,
};
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E48C0.
void __cdecl register_track_detail_005e48c0() {
  auto *record = reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d480 - 0x00760000));
  record->name = detail_names.registration;
  record->factory = detail_factory;
  auto *head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

void __cdecl cpp_initializer_005e48b0() { register_track_detail_005e48c0(); }
}
#else
// Main 005E4DB0.
void __cdecl register_track_detail_005e4db0() {
  auto *record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e410 - 0x00761000));
  register_descriptor(*record, detail_names.registration, detail_factory);
}
}

namespace nr2003::core {
void __cdecl cpp_initializer_005e4da0() {
  nr::physics::register_track_detail_005e4db0();
}
} // namespace nr2003::core
#endif

// TSOReferenceDescriptor, CRT slot 3462 in both images.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
constexpr Word tso_block_offset = 0x3c;
constexpr Word tso_scalar_offset = 0x40;
constexpr Word tso_rows_offset = 0x44;
constexpr Word tso_count_offset = 0x48;
constexpr Word tso_string_offset = 0x4c;
constexpr Word tso_child_offset = 0x50;
constexpr Word tso_object_size = 0x54;
constexpr Word tso_label_size = 32;
constexpr Word tso_row_size = 40;
constexpr Word tso_block_size = 44;

// Registry: Main 0075528C / Server 007542F4. Method: Main 0075535C / Server
// 007543C4.
const struct {
  char registration[sizeof("TSOReferenceDescriptor")];
  char method[sizeof("TSOReferenceDescriptor")];
} tso_reference_names{"TSOReferenceDescriptor", "TSOReferenceDescriptor"};
extern const DescriptorMethods tso_reference_methods;

// Main 005E7D70 / Server 005E7880. The constructor leaves +0x40 untouched.
void *__fastcall construct_tso_reference(void *object) {
  initialize_renderer_base(object);
  word(object) = address(&tso_reference_methods);
  for (Word offset = 0x0c; offset != tso_scalar_offset; offset += 4)
    word(object, offset) = 0;
  for (Word offset = tso_rows_offset; offset != tso_object_size; offset += 4)
    word(object, offset) = 0;
  return object;
}

// Main 005E7DC0 / Server 005E78D0.
void __fastcall dispose_tso_reference(void *object) {
  auto *const child =
      reinterpret_cast<PersistentObject *>(word(object, tso_child_offset));
  word(object) = address(&tso_reference_methods);
  PersistentObject::release(child);
  auto *const rows = pointer(word(object, tso_rows_offset));
  word(object, tso_child_offset) = 0;
  if (rows) {
    _memFree(rows);
    word(object, tso_rows_offset) = 0;
  }
  if (auto *block = pointer(word(object, tso_block_offset))) {
    _memFree(block);
    word(object, tso_block_offset) = 0;
  }
  if (auto *string = pointer(word(object, tso_string_offset))) {
    _memFree(string);
    word(object, tso_string_offset) = 0;
  }
  dispose_renderer_base(object);
}

// Main 005E8FD0 / Server 005E8AE0.
void *__fastcall destroy_tso_reference(void *object, void *,
                                       std::uint8_t flags) {
  dispose_tso_reference(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E8FC0 / Server 005E8AD0.
const char *__fastcall tso_reference_name(void *) {
  return tso_reference_names.method;
}

// Graph lookup takes the table in EAX and leaves EDX inherited.
__declspec(naked) void *__fastcall lookup_descriptor_copy(void *, void *,
                                                          void *) {
  __asm {
        mov eax, [ecx]
        jmp dword ptr [eax+0ch]
  }
}

// The TSOReference child slot likewise dispatches through EAX.
__declspec(naked) void *__fastcall clone_tso_reference_child(void *, void *,
                                                             void *) {
  __asm {
        mov eax, [ecx]
        jmp dword ptr [eax+14h]
  }
}

// Main 005E7FE0 / Server 005E7AF0. EDX survives this helper except across
// _memAlloc; copy can carry the allocator's actual EDX on to the child.
template <bool track_child_edx>
Word allocate_tso_reference_rows(void *object, Word live_edx = 0) {
  const Word count = word(object, tso_count_offset);
  void *rows = nullptr;
  if (static_cast<std::int32_t>(count) > 0) {
    const Word byte_count = tso_row_size * count;
    void *allocation;
    if constexpr (track_child_edx) {
      int allocated;
      __asm {
                mov edx, live_edx
                push byte_count
                lea eax, allocation
                push eax
                call _memAlloc
                add esp, 8
                mov allocated, eax
                mov live_edx, edx
      }
      if (allocated) rows = allocation;
    } else if (_memAlloc(&allocation, byte_count)) {
      rows = allocation;
    }
  }
  word(object, tso_rows_offset) = address(rows);
  return live_edx;
}

// Main 005E8020 / Server 005E7B30.
char *allocate_tso_reference_block(void *object) {
  void *allocation;
  auto *const block = _memAlloc(&allocation, tso_block_size)
                          ? static_cast<char *>(allocation)
                          : nullptr;
  word(object, tso_block_offset) = address(block);
  return block;
}

// Main 005E7E20 / Server 005E7930. Only base/child failure makes this copy
// fail.
__declspec(noinline) bool __fastcall copy_tso_reference(void *source, void *edx,
                                                        void *, void *graph) {
  // Save the receiver before using its original argument home as scratch.
  auto *const destination_home =
      static_cast<void **>(_AddressOfReturnAddress()) + 1;
  auto *const destination =
      *static_cast<void *const volatile *>(destination_home);
  const bool copied = copy_renderer_base(source, edx, destination, graph);
  *reinterpret_cast<volatile std::uint8_t *>(destination_home) = copied;
  if (!copied)
    return copied;
  word(destination, tso_scalar_offset) = word(source, tso_scalar_offset);
  for (Word offset = 0x0c; offset != tso_block_offset; offset += 4)
    word(destination, offset) = word(source, offset);

  if (word(source, tso_block_offset)) {
    if (auto *const block = allocate_tso_reference_block(destination)) {
      auto *const input =
          static_cast<const char *>(pointer(word(source, tso_block_offset)));
      nr2003::core::copy_n_006c4b00(block, input, tso_label_size);
      for (Word offset = tso_label_size; offset != tso_block_size;
           offset += 4) {
        auto *const source_block = pointer(word(source, tso_block_offset));
        auto *const destination_block =
            pointer(word(destination, tso_block_offset));
        word(destination_block, offset) = word(source_block, offset);
      }
    }
  } else {
    word(destination, tso_block_offset) = 0;
  }

  Word child_edx = word(source, tso_count_offset);
  word(destination, tso_count_offset) = child_edx;
  if (word(source, tso_count_offset) && word(source, tso_rows_offset)) {
    child_edx = allocate_tso_reference_rows<true>(destination, child_edx);
    if (word(destination, tso_rows_offset)) {
      Word row = 0;
      for (std::int32_t index = 0;
           index < static_cast<std::int32_t>(word(source, tso_count_offset));
           ++index, row += tso_row_size) {
        auto *const input = add(pointer(word(source, tso_rows_offset)), row);
        auto *const output =
            add(pointer(word(destination, tso_rows_offset)), row);
        nr2003::core::copy_n_006c4b00(static_cast<char *>(output),
                                      static_cast<const char *>(input),
                                      tso_label_size);
        for (Word offset = tso_label_size; offset != tso_row_size;
             offset += 4) {
          child_edx = word(source, tso_rows_offset);
          auto *const destination_rows =
              pointer(word(destination, tso_rows_offset));
          word(destination_rows, row + offset) =
              word(pointer(child_edx), row + offset);
        }
      }
    }
  }

  if (auto *input = static_cast<const volatile char *>(
          pointer(word(source, tso_string_offset)))) {
    auto *end = input;
    while (*end++) {
    }
    const auto allocated =
        _memAlloc(destination_home, static_cast<Word>(end - input));
    auto *const allocation =
        *static_cast<void *const volatile *>(destination_home);
    auto *const output = allocated ? static_cast<char *>(allocation) : nullptr;
    word(destination, tso_string_offset) = address(output);
    input = static_cast<const volatile char *>(
        pointer(word(source, tso_string_offset)));
    // Stock does not test the allocation result before copying through NUL.
    auto *target = static_cast<volatile char *>(output);
    char byte;
    do {
      byte = *input++;
      *target++ = byte;
    } while (byte);
    child_edx = address(const_cast<const char *>(input));
  } else {
    word(destination, tso_string_offset) = 0;
  }

  if (auto *const child = pointer(word(source, tso_child_offset))) {
    auto *const clone =
        clone_tso_reference_child(child, pointer(child_edx), graph);
    word(destination, tso_child_offset) = address(clone);
    if (!clone)
      return false;
  }
  return copied;
}

// Main 005E8050 / Server 005E7B60. Archive returns a full success enum in EAX.
__declspec(noinline) Word __fastcall
archive_tso_reference(void *object, void *edx, Archive *) {
  auto *const archive_home =
      static_cast<Archive **>(_AddressOfReturnAddress()) + 1;
  auto *const archive = *static_cast<Archive *const volatile *>(archive_home);
  if (archive_renderer_base(object, edx, archive) != 1)
    return 0;
  std::int32_t version = 6;
  if (!archive->transferBytes(&version, sizeof version))
    return 0;
  for (Word offset = 0x0c; offset <= 0x34; offset += 8) {
    if (!archive->transferBytes(add(object, offset), 8))
      return 0;
  }
  if (!archive->transferPersistentObject(
          static_cast<PersistentObject **>(add(object, tso_child_offset))))
    return 0;

  const bool reading = word(archive, 5) == 0;
  if (reading && version == 1) {
    word(object, tso_scalar_offset) = 0;
    word(object, tso_block_offset) = 0;
    word(object, tso_count_offset) = 0;
    word(object, tso_rows_offset) = 0;
  } else {
    const bool transfer_rows = !reading || version != 2;
    if (!transfer_rows) {
      word(object, tso_scalar_offset) = 0;
      word(object, tso_count_offset) = 0;
      word(object, tso_rows_offset) = 0;
    } else if (reading && version == 3) {
      word(object, tso_scalar_offset) = 0;
    } else if (!archive->transferBytes(add(object, tso_scalar_offset), 4)) {
      return 0;
    }

    auto *const no_block =
        reinterpret_cast<volatile std::uint8_t *>(archive_home);
    if (word(archive, 5))
      *no_block = word(object, tso_block_offset) == 0;
    if (!archive->transferBytes(const_cast<std::uint8_t *>(no_block), 1))
      return 0;
    if (!word(archive, 5)) {
      if (*no_block)
        word(object, tso_block_offset) = 0;
      else
        allocate_tso_reference_block(object);
    }

    if (version < 5 && !word(archive, 5) && !word(object, tso_block_offset)) {
      char discarded_label[tso_label_size];
      Word first_scalar;
      Word second_scalar;
      if (!archive->transferBytes(discarded_label, tso_label_size) ||
          !archive->transferBytes(&first_scalar, 4) ||
          !archive->transferBytes(&second_scalar, 4) ||
          !archive->transferBytes(&first_scalar, 4))
        return 0;
    } else if (auto *block = pointer(word(object, tso_block_offset))) {
      if (!archive->transferBytes(block, tso_label_size))
        return 0;
      for (Word offset = tso_label_size; offset != tso_block_size;
           offset += 4) {
        block = pointer(word(object, tso_block_offset));
        if (!archive->transferBytes(add(block, offset), 4))
          return 0;
      }
    }

    if (transfer_rows) {
      if (!archive->transferBytes(add(object, tso_count_offset), 4))
        return 0;
      if (!word(archive, 5))
        allocate_tso_reference_rows<false>(object);
      if (auto *const rows = pointer(word(object, tso_rows_offset))) {
        if (!archive->transferBytes(rows, tso_row_size *
                                              word(object, tso_count_offset)))
          return 0;
      }
    }
  }

  if (!word(archive, 5) && version < 6) {
    word(object, tso_string_offset) = 0;
    return 1;
  }
  return archive->transferString(
             static_cast<char **>(add(object, tso_string_offset))) != 0;
}

// Main 005E4D00 / Server 005E4810.
#if defined(NR2003_SERVER_FOREGROUND)
void *__cdecl create_tso_reference_descriptor_005e4810() {
#else
void *__cdecl create_tso_reference_descriptor_005e4d00() {
#endif
  void *storage;
  if (!_memAlloc(&storage, tso_object_size) || !storage)
    return nullptr;
  auto *const object = construct_tso_reference(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto tso_reference_factory = create_tso_reference_descriptor_005e4810;
#else
constexpr auto tso_reference_factory = create_tso_reference_descriptor_005e4d00;
#endif

// Main 005E8320 / Server 005E7E30.
void *__fastcall clone_tso_reference(void *object, void *edx, void *graph) {
  return clone_descriptor<tso_reference_factory, copy_tso_reference>(
      object, edx, graph);
}

// Main 006F8AB0 / Server 006F7AB0.
__declspec(allocate(".rdata$track_descriptor")) constexpr DescriptorMethods
    tso_reference_methods{
        archive_tso_reference,  tso_reference_name,  destroy_tso_reference,
        describe_renderer_base, query_renderer_base, clone_tso_reference,
    };
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E4850.
void __cdecl register_tso_reference_descriptor_005e4850() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d498 - 0x00760000));
  record->name = tso_reference_names.registration;
  record->factory = tso_reference_factory;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

void __cdecl cpp_initializer_005e4840() {
  register_tso_reference_descriptor_005e4850();
}
}
#else
// Main 005E4D40.
void __cdecl register_tso_reference_descriptor_005e4d40() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e428 - 0x00761000));
  register_descriptor(*record, tso_reference_names.registration,
                      tso_reference_factory);
}
}

namespace nr2003::core {
void __cdecl cpp_initializer_005e4d30() {
  nr::physics::register_tso_reference_descriptor_005e4d40();
}
} // namespace nr2003::core
#endif

// TSODescriptor, CRT slot 3461 in both images.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
constexpr Word tso_primary_offset = 0x0c;
constexpr Word tso_secondary_offset = 0x10;
constexpr Word tso_flag_offset = 0x14;
constexpr Word tso_model_offset = 0x15;
constexpr Word tso_descriptor_size = 0x19;

// Registry: Main 0075527C / Server 007542E4. Method: Main 0075534C / Server
// 007543B4.
const struct {
  char registration[sizeof("TSODescriptor")];
  char method[sizeof("TSODescriptor")];
} tso_descriptor_names{"TSODescriptor", "TSODescriptor"};
extern const DescriptorMethods tso_descriptor_methods;

volatile std::uint8_t &tso_descriptor_flag(const void *object) {
  return *static_cast<volatile std::uint8_t *>(add(object, tso_flag_offset));
}

// Main 005E7A70 / Server 005E7580.
void *__fastcall construct_tso_descriptor(void *object) {
  initialize_renderer_base(object);
  word(object) = address(&tso_descriptor_methods);
  word(object, tso_primary_offset) = 0;
  word(object, tso_secondary_offset) = 0;
  tso_descriptor_flag(object) = 0;
  word(object, tso_model_offset) = 0;
  return object;
}

// Main 005E7A90 / Server 005E75A0.
void __fastcall dispose_tso_descriptor(void *object) {
  auto *const primary = pointer(word(object, tso_primary_offset));
  word(object) = address(&tso_descriptor_methods);
  if (primary)
    _memFree(primary);
  if (auto *const secondary = pointer(word(object, tso_secondary_offset)))
    _memFree(secondary);
  PersistentObject::release(
      reinterpret_cast<PersistentObject *>(word(object, tso_model_offset)));
  word(object, tso_primary_offset) = 0;
  word(object, tso_secondary_offset) = 0;
  word(object, tso_model_offset) = 0;
  dispose_renderer_base(object);
}

// Main 005E8F90 / Server 005E8AA0.
void *__fastcall destroy_tso_descriptor(void *object, void *,
                                        std::uint8_t flags) {
  dispose_tso_descriptor(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E8F80 / Server 005E8A90.
const char *__fastcall tso_descriptor_name(void *) {
  return tso_descriptor_names.method;
}

bool copy_tso_descriptor_string(void *source, void *destination, Word offset,
                                const volatile char *input,
                                void **allocation_home) {
  auto *end = input;
  while (*end++) {
  }
  const auto allocated =
      _memAlloc(allocation_home, static_cast<Word>(end - input));
  auto *const allocation =
      *static_cast<void *const volatile *>(allocation_home);
  auto *const output = allocated ? static_cast<char *>(allocation) : nullptr;
  word(destination, offset) = address(output);
  if (!output)
    return false;

  input = static_cast<const volatile char *>(pointer(word(source, offset)));
  auto *target = static_cast<volatile char *>(output);
  char value;
  do {
    value = *input++;
    *target++ = value;
  } while (value);
  return true;
}

// Main 005E7AF0 / Server 005E7600. The base and copy results are in AL.
__declspec(noinline) bool __fastcall
copy_tso_descriptor(void *source, void *edx, void *, void *graph) {
  // Both string allocations reuse the incoming destination DWORD.
  auto *const destination_home =
      static_cast<void **>(_AddressOfReturnAddress()) + 1;
  auto *const destination =
      *static_cast<void *const volatile *>(destination_home);
  bool copied = copy_renderer_base(source, edx, destination, graph);
  if (!copied)
    return false;
  tso_descriptor_flag(destination) = tso_descriptor_flag(source);

  if (auto *const primary = static_cast<const volatile char *>(
          pointer(word(source, tso_primary_offset))))
    copied = copy_tso_descriptor_string(source, destination, tso_primary_offset,
                                        primary, destination_home);
  auto *const secondary = static_cast<const volatile char *>(
      pointer(word(source, tso_secondary_offset)));
  if (secondary && copied)
    copied = copy_tso_descriptor_string(
        source, destination, tso_secondary_offset, secondary, destination_home);

  auto *const model = pointer(word(source, tso_model_offset));
  if (!model || !copied)
    return copied;
  auto *const table = methods(model);
  auto *const clone = reinterpret_cast<GraphLookup>(table[5])(
      model, const_cast<void **>(table), graph);
  word(destination, tso_model_offset) = address(clone);
  return clone != nullptr;
}

// Main 005E7BD0 / Server 005E76E0.
__declspec(noinline) Word __fastcall
archive_tso_descriptor(void *object, void *edx, Archive *) {
  auto *const archive_home =
      static_cast<Archive **>(_AddressOfReturnAddress()) + 1;
  auto *const archive = *static_cast<Archive *const volatile *>(archive_home);
  if (archive_renderer_base(object, edx, archive) != 1)
    return 0;
  auto *const version = reinterpret_cast<volatile std::int32_t *>(archive_home);
  *version = 3;
  auto *const primary = static_cast<char **>(add(object, tso_primary_offset));
  if (!archive->transferBytes(const_cast<std::int32_t *>(version),
                              sizeof *version) ||
      !archive->transferString(primary))
    return 0;
  if (!word(archive, 5) && *version < 2) {
    word(object, tso_secondary_offset) = 0;
  } else if (!archive->transferString(
                 static_cast<char **>(add(object, tso_secondary_offset)))) {
    return 0;
  }
  if (!word(archive, 5) && *version < 3) {
    tso_descriptor_flag(object) = 0;
  } else if (!archive->transferBytes(add(object, tso_flag_offset), 1)) {
    return 0;
  }
  if (word(archive, 5))
    return 1;

  using Callback = eFailedLoadReturnFlags(__cdecl *)(int);
  Callback callback = nullptr;
  fileGetFailedLoadCallback(&callback);
  auto *const callback_home = static_cast<const volatile Callback *>(&callback);
  const auto load = [&] {
    auto *const filename =
        static_cast<const char *>(pointer(word(object, tso_primary_offset)));
    auto *const output =
        static_cast<PersistentObject **>(add(object, tso_model_offset));
#if defined(NR2003_SERVER_FOREGROUND)
    return load_track_archive_005d31e0(filename, output) == 1;
#else
    return load_model_persistent_005d36d0(filename, output) == 1;
#endif
  };
  if (!tso_descriptor_flag(object) || !*callback_home)
    return load();

  filePushDir();
  bool loaded = false;
  for (Word index = 0;; ++index) {
    const int action = (*callback_home)(static_cast<int>(index));
    if (action == 2 && load()) {
      loaded = true;
      break;
    }
    if (action == 0)
      break;
  }
  filePopDir();
  return loaded;
}

// Main 005E4C90 / Server 005E47A0.
void *__cdecl create_tso_descriptor() {
  void *storage;
  if (!_memAlloc(&storage, tso_descriptor_size) || !storage)
    return nullptr;
  auto *const object = construct_tso_descriptor(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// Main 005E7D20 / Server 005E7830.
void *__fastcall clone_tso_descriptor(void *object, void *edx, void *graph) {
  return clone_descriptor<create_tso_descriptor, copy_tso_descriptor>(
      object, edx, graph);
}

// Main 006F8A98 / Server 006F7A98.
__declspec(allocate(".rdata$track_descriptor")) constexpr DescriptorMethods
    tso_descriptor_methods{
        archive_tso_descriptor, tso_descriptor_name, destroy_tso_descriptor,
        describe_renderer_base, query_renderer_base, clone_tso_descriptor,
    };
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E47E0.
void __cdecl register_tso_descriptor_005e47e0() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d45c - 0x00760000));
  record->name = tso_descriptor_names.registration;
  record->factory = create_tso_descriptor;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

void __cdecl cpp_initializer_005e47d0() { register_tso_descriptor_005e47e0(); }
}
#else
// Main 005E4CD0.
void __cdecl register_tso_descriptor_005e4cd0() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e3ec - 0x00761000));
  register_descriptor(*record, tso_descriptor_names.registration,
                      create_tso_descriptor);
}
}

namespace nr2003::core {
void __cdecl cpp_initializer_005e4cc0() {
  nr::physics::register_tso_descriptor_005e4cd0();
}
} // namespace nr2003::core
#endif

// X_SectionDescriptor, CRT slot 3458 in both images.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
// Registry: Main 00755240 / Server 007542A8. Method: Main 00755310 /
// Server 00754378. Both addresses must identify distinct cells.
const struct {
  char registration[sizeof("X_SectionDescriptor")];
  char method[sizeof("X_SectionDescriptor")];
} x_section_names{"X_SectionDescriptor", "X_SectionDescriptor"};

struct XSectionMethods {
  DescriptorMethods descriptor;
  void *(__fastcall *identity)(void *);
  Word(__fastcall *zero_first)(void *);
  Word(__fastcall *zero_second)(void *);
};
using PureCall = void(__cdecl *)();
struct XSectionNodeMethods {
  decltype(archive_renderer_base) archive;
  const char *(__fastcall *name)(void *);
  decltype(DescriptorMethods::destroy) destroy;
  decltype(describe_renderer_base) describe;
  decltype(query_renderer_base) query;
  PureCall pure[4];
};
static_assert(sizeof(XSectionMethods) == 0x24);
static_assert(sizeof(XSectionNodeMethods) == 0x24);

extern const XSectionMethods x_section_methods;
extern const XSectionNodeMethods x_section_node_methods;

volatile std::uint8_t &section_byte(const void *object, Word offset) {
  return *static_cast<volatile std::uint8_t *>(add(object, offset));
}

#pragma pack(push, 1)
struct SectionHalfword {
  volatile std::uint16_t value;
};
#pragma pack(pop)
static_assert(sizeof(SectionHalfword) == 2 && alignof(SectionHalfword) == 1);

volatile std::uint16_t &section_halfword(const void *object, Word offset) {
  return static_cast<SectionHalfword *>(add(object, offset))->value;
}

// Main 005E62B0 / Server 005E5DC0. The packed payload is left untouched
// except for the single byte at +0x14.
__declspec(noinline) void *__fastcall construct_x_section(void *object) {
  initialize_renderer_base(object);
  section_byte(object, 0x14) = 0;
  word(object) = address(&x_section_methods);
  return object;
}

// Main 005E62D0 / Server 005E5DE0.
__declspec(noinline) void __fastcall dispose_x_section(void *object) {
  word(object) = address(&x_section_node_methods);
  dispose_renderer_base(object);
}

// Main 005E8E40 / Server 005E8950.
void *__fastcall destroy_x_section(void *object, void *, std::uint8_t flags) {
  dispose_x_section(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E8E70 / Server 005E8980. This delete does not test for null.
void *__fastcall destroy_x_section_node(void *object, void *,
                                        std::uint8_t flags) {
  word(object) = address(&x_section_node_methods);
  dispose_renderer_base(object);
  if (flags & 1u)
    _memFree(object);
  return object;
}

// Main 005E6280 / Server 005E5D90. Copy results are in AL; both stack
// arguments belong to the callee.
__declspec(noinline) bool __fastcall
copy_x_section_node(void *source, void *edx, void *destination, void *graph) {
  const bool copied = copy_renderer_base(source, edx, destination, graph);
  if (copied) {
    word(destination, 0x0c) = word(source, 0x0c);
    word(destination, 0x10) = word(source, 0x10);
  }
  return copied;
}

void copy_x_section_row(void *destination, const void *source, Word offset) {
  word(destination, offset) = word(source, offset);
  word(destination, offset + 4) = word(source, offset + 4);
  section_halfword(destination, offset + 8) =
      section_halfword(source, offset + 8);
  section_byte(destination, offset + 10) = section_byte(source, offset + 10);
}

// Main 005E62E0 / Server 005E5DF0.
__declspec(noinline) bool __fastcall
copy_x_section(void *source, void *edx, void *destination, void *graph) {
  const bool copied = copy_x_section_node(source, edx, destination, graph);
  if (!copied)
    return copied;
  for (Word offset = 0x15; offset != 0x35; offset += 4)
    word(destination, offset) = word(source, offset);
  section_byte(destination, 0x14) = section_byte(source, 0x14);
  copy_x_section_row(destination, source, 0x35);
  copy_x_section_row(destination, source, 0x40);
  return copied;
}

// Main 006C79D2 / Server 006C74E2. All exponent bits set is not enough:
// infinity has no fraction bits. Read the high word before the low word.
bool section_binary64_nan(const void *value) {
  const Word high = word(value, 4);
  const Word low = word(value);
  return (high & 0x7ff00000u) == 0x7ff00000u && ((high & 0x000fffffu) || low);
}

// Main 006EE688 / 006F8A40 / 006F8A48; Server 006ED688 / 006F7A40 /
// 006F7A48. The angle bound uses the original binary64 bits.
const double section_linear_bound = 1000.0;
const std::uint64_t section_angle_bound = 0x3ff0c152382d683full;
const double section_double_bound = 20000.0;

// FNSTSW mask from each native FCOMP: accept less/equal (and unordered at
// this stage); the preceding NaN test rejects unordered input separately.
constexpr unsigned short section_range_mask = 0x4100;

template <bool angle>
__forceinline bool archive_x_section_float(Archive *archive, void *field,
                                           bool legacy,
                                           std::uint64_t &scratch) {
  if (legacy) {
    if (!archive->transferBytes(&scratch, 8))
      return false;
    auto *const input = &scratch;
    __asm {
      mov eax, input
      mov edx, field
      fld qword ptr [eax]
      fstp dword ptr [edx]
    }
  } else if (!archive->transferBytes(field, 4)) {
    return false;
  }

  // Reload the narrowed or transferred float and widen it with x87 before
  // classifying. An integer test of the original float would skip x87's
  // signaling-NaN and denormal behavior.
  alignas(8) std::uint64_t widened;
  __asm {
    mov eax, field
    fld dword ptr [eax]
    fstp qword ptr [widened]
  }
  if (section_binary64_nan(&widened)) return false;

  unsigned short status;
  if constexpr (angle) {
    __asm {
      mov eax, field
      fld dword ptr [eax]
      fabs
      fcomp qword ptr [section_angle_bound]
      fnstsw ax
      mov status, ax
    }
  } else {
    __asm {
      mov eax, field
      fld dword ptr [eax]
      fabs
      fcomp qword ptr [section_linear_bound]
      fnstsw ax
      mov status, ax
    }
  }
  return (status & section_range_mask) != 0;
}

__forceinline bool archive_x_section_double(Archive *archive, void *field) {
  if (!archive->transferBytes(field, 8) || section_binary64_nan(field))
    return false;
  unsigned short status;
  __asm {
    mov eax, field
    fld qword ptr [eax]
    fcomp qword ptr [section_double_bound]
    fnstsw ax
    mov status, ax
  }
  return (status & section_range_mask) != 0;
}

void clear_x_section_row(void *object, Word offset) {
  section_byte(object, offset) = 0;
  word(object, offset + 3) = 0;
  word(object, offset + 7) = 0;
  section_byte(object, offset + 1) = 0;
  section_byte(object, offset + 2) = 0;
}

bool archive_x_section_row(Archive *archive, void *object, Word offset) {
  if (!archive->transferBytes(add(object, offset), 1))
    return false;
  if (section_byte(object, offset) != 0 &&
      (!archive->transferBytes(add(object, offset + 3), 4) ||
       !archive->transferBytes(add(object, offset + 7), 4)))
    return false;
  // Re-read the flag after the two DWORD transfers.
  if (section_byte(object, offset) == 2 &&
      (!archive->transferBytes(add(object, offset + 1), 1) ||
       !archive->transferBytes(add(object, offset + 2), 1)))
    return false;
  return true;
}

// Main 005E6370 / Server 005E5E80. Packed mode is read at its native decision
// points, not cached across archive transfers.
Word __fastcall archive_x_section(void *object, void *edx, Archive *archive) {
  if (archive_renderer_base(object, edx, archive) != 1)
    return 0;
  volatile std::int32_t version = 3;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&version), 4))
    return 0;
  const Word initial_mode = word(archive, 5);
  const auto initial_version = version;
  if (!initial_mode && initial_version > 3)
    return 0;

  // The four pre-v3 float transfers use the same aligned binary64 home.
  alignas(8) std::uint64_t scratch;
  if (!archive_x_section_float<false>(archive, add(object, 0x0c),
                                      !initial_mode && initial_version < 3,
                                      scratch) ||
      !archive_x_section_double(archive, add(object, 0x15)) ||
      !archive_x_section_float<true>(archive, add(object, 0x1d),
                                     !word(archive, 5) && version < 3,
                                     scratch) ||
      !archive_x_section_float<false>(archive, add(object, 0x10),
                                      !word(archive, 5) && version < 3,
                                      scratch) ||
      !archive_x_section_double(archive, add(object, 0x25)) ||
      !archive_x_section_float<true>(archive, add(object, 0x2d),
                                     !word(archive, 5) && version < 3, scratch))
    return 0;

  if (!word(archive, 5) && version < 2) {
    section_byte(object, 0x14) = 0;
  } else if (!archive->transferBytes(add(object, 0x14), 1)) {
    return 0;
  }
  if (!word(archive, 5)) {
    clear_x_section_row(object, 0x35);
    clear_x_section_row(object, 0x40);
  }
  if (version >= 3 && (!archive_x_section_row(archive, object, 0x35) ||
                       !archive_x_section_row(archive, object, 0x40)))
    return 0;
  return 1;
}

// Main 005E4B30 / Server 005E4640.
__declspec(noinline) void *__cdecl create_x_section() {
  void *storage;
  if (!_memAlloc(&storage, 0x4b) || !storage)
    return nullptr;
  auto *const object = construct_x_section(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// Main 005E6820 / Server 005E6330. Graph lookup uses EAX for its table;
// publication uses EDX. Failed copy releases the new acquisition.
void *__fastcall clone_x_section(void *object, void *edx, void *graph) {
  return clone_descriptor<create_x_section, copy_x_section>(object, edx, graph);
}

// Main 005E8E00 / Server 005E8910.
const char *__fastcall x_section_name(void *) { return x_section_names.method; }

// Main 005E8E10 / Server 005E8920.
void *__fastcall x_section_identity(void *object) { return object; }

// Main 005E8E20 and 005E8E30 / Server 005E8930 and 005E8940.
Word __fastcall x_section_zero_first(void *) { return 0; }
Word __fastcall x_section_zero_second(void *) { return 0; }

// NodeDescriptor name cells: Main 00754EB4 / Server 00753F1C.
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto x_section_node_name = renderer_object_name_005e3600;
constexpr auto x_section_node_pure = pure_call_006c45d0;
#else
constexpr auto x_section_node_name =
    nr2003::menus::renderer_object_name_005e3af0;
constexpr auto x_section_node_pure = nr2003::menus::pure_call_006c4ac0;
#endif

// Main 006F89F8 / Server 006F79F8.
__declspec(allocate(
    ".rdata$track_descriptor")) constexpr XSectionMethods x_section_methods{
    {archive_x_section, x_section_name, destroy_x_section,
     describe_renderer_base, query_renderer_base, clone_x_section},
    x_section_identity,
    x_section_zero_first,
    x_section_zero_second,
};

// Main 006F8A1C / Server 006F7A1C.
__declspec(allocate(".rdata$track_descriptor")) constexpr XSectionNodeMethods
    x_section_node_methods{
        archive_renderer_base,
        x_section_node_name,
        destroy_x_section_node,
        describe_renderer_base,
        query_renderer_base,
        {x_section_node_pure, x_section_node_pure, x_section_node_pure,
         x_section_node_pure},
    };
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E4680, registration record 00F6D48C.
__declspec(noinline) void __cdecl register_x_section_005e4680() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d48c - 0x00760000));
  record->name = x_section_names.registration;
  record->factory = create_x_section;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
}

// Server 005E4670.
void __cdecl cpp_initializer_005e4670() { register_x_section_005e4680(); }
} // namespace nr2003::server
#else
// Main 005E4B70, registration record 00F6E41C.
__declspec(noinline) void __cdecl register_x_section_005e4b70() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e41c - 0x00761000));
  register_descriptor(*record, x_section_names.registration, create_x_section);
}
} // namespace nr::physics

namespace nr2003::core {
// Main 005E4B60.
void __cdecl cpp_initializer_005e4b60() {
  nr::physics::register_x_section_005e4b70();
}
} // namespace nr2003::core
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
// Main 005E0F60 / Server 005E0A70. The two endpoints have different widths.
const float section_scale_lower = 0x1.fff2e4p-1f;        // 006F3FEC / 006F2FEC
const double section_scale_upper = 0x1.00068db8bac71p+0; // 006F8990 / 006F7990

__forceinline bool section_scale_is_unit(const void *scale_home) {
  std::uint8_t copy;
  __asm {
    xor edx, edx
    mov ecx, scale_home
    fld dword ptr [ecx]
    fcomp dword ptr [section_scale_lower]
    fnstsw ax
    and eax, 4100h
    jne scale_window_done
    fld dword ptr [ecx]
    fcomp qword ptr [section_scale_upper]
    fnstsw ax
    test ah, 5
    setnp dl
  scale_window_done:
    mov copy, dl
  }
  return copy != 0;
}

template <Word Source, Word Output>
__forceinline void scale_section_channel(void *object, const void *scale_home,
                                         void *&allocation) {
  constexpr Word count = 0x70;
  if (!word(object, Source))
    return;
  const auto status = _memAlloc(&allocation, word(object, count) << 3);
  const auto actual = *static_cast<void *volatile *>(&allocation);
  const Word output = status ? persistent_detail::address(actual) : 0;
  word(object, Output) = output;
  if (!output)
    return;

  if (section_scale_is_unit(scale_home)) {
    const Word bytes = word(object, count) << 3;
    const auto *source =
        reinterpret_cast<const unsigned long *>(word(object, Source));
    __movsd(reinterpret_cast<unsigned long *>(output), source, bytes >> 2);
    return;
  }
  if (!word(object, count))
    return;
  Word index = 0;
  do {
    const Word source = word(object, Source);
    const Word destination = word(object, Output);
    __asm {
      mov eax, scale_home
      fld dword ptr [eax]
      mov ecx, source
      mov edx, destination
      mov eax, index
      fmul qword ptr [ecx + eax*8]
      inc eax
      fstp qword ptr [edx + eax*8 - 8]
      mov index, eax
    }
  } while (index < word(object, count));
}

__declspec(noinline) Word __fastcall scale_section_geometry(void *object,
                                                            void *, Word) {
  if (word(object, 0x40) || word(object, 0x44) || word(object, 0x48) ||
      word(object, 0x4c))
    return 0;
  const void *scale_home = add(_AddressOfReturnAddress(), sizeof(Word));
  void *allocation = object; // The allocator reuses the saved ECX slot.
  scale_section_channel<0x10, 0x40>(object, scale_home, allocation);
  scale_section_channel<0x14, 0x44>(object, scale_home, allocation);
  scale_section_channel<0x18, 0x48>(object, scale_home, allocation);
  scale_section_channel<0x1c, 0x4c>(object, scale_home, allocation);
  return 1;
}

// The appearance archive reads this cell during its transfer. Clear it even on
// failure.
__declspec(noinline) Word __cdecl archive_section_appearance(Archive *archive,
                                                             void *field) {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const state = server_zero_state_00760000;
  constexpr Word callback = 0x00f6d450 - 0x00760000;
  constexpr Word source = 0x00f6d4d4 - 0x00760000;
#else
  auto *const state = nr2003::core::main_zero_state_00761000;
  constexpr Word callback = 0x00f6e3e0 - 0x00761000;
  constexpr Word source = 0x00f6e464 - 0x00761000;
#endif
  word(state, callback) = word(state, source);
  const auto status = archive->transferPersistentObject(
      static_cast<PersistentObject **>(field));
  word(state, callback) = 0;
  return status;
}

// F/W children take the graph in EAX and on the stack, and the table in EDX.
__declspec(naked) void *__fastcall clone_section_child(void *, void *, void *) {
  __asm {
    mov eax, [esp + 4]
    mov edx, [ecx]
    jmp dword ptr [edx + 14h]
  }
}

__forceinline void copy_section_dwords(void *destination, const void *source,
                                       Word offset, Word count) {
  __movsd(static_cast<unsigned long *>(add(destination, offset)),
          static_cast<const unsigned long *>(add(source, offset)), count);
}

} // namespace
} // namespace

// F_SectionDescriptor, CRT slot 3459 in both images.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
const struct {
  char registration[sizeof("F_SectionDescriptor")];
  char method[sizeof("F_SectionDescriptor")];
} fixed_section_names{"F_SectionDescriptor", "F_SectionDescriptor"};

struct FixedSectionMethods {
  DescriptorMethods descriptor;
  Word(__fastcall *zero_first)(void *);
  void *(__fastcall *identity)(void *);
  Word(__fastcall *zero_second)(void *);
};
static_assert(sizeof(FixedSectionMethods) == 0x24);
extern const FixedSectionMethods fixed_section_methods;

// Main 005E6870 / Server 005E6380. Do not clear the uninitialized tail.
__declspec(noinline) void *__fastcall construct_fixed_section(void *object) {
  initialize_renderer_base(object);
  word(object) = address(&fixed_section_methods);
  section_byte(object, 0x14) = 0;
  word(object, 0x15) = 0;
  word(object, 0x19) = 0;
  word(object, 0x1d) = 0;
  word(object, 0x21) = 0;
  word(object, 0x25) = 0x01010101u;
  section_halfword(object, 0x29) = 0x0101u;
  return object;
}

// Main 005E68A0 / Server 005E63B0. Read the first child before changing the
// table, and read the second one only after the first release returns.
__declspec(noinline) void __fastcall dispose_fixed_section(void *object) {
  auto *const first = reinterpret_cast<PersistentObject *>(word(object, 0x1d));
  word(object) = address(&fixed_section_methods);
  PersistentObject::release(first);
  PersistentObject::release(
      reinterpret_cast<PersistentObject *>(word(object, 0x21)));
  word(object) = address(&x_section_node_methods);
  dispose_renderer_base(object);
}

// Main 005E8EE0 / Server 005E89F0.
__declspec(noinline) void *__fastcall
destroy_fixed_section(void *object, void *, std::uint8_t) {
  auto *const flags =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()) + 4;
  dispose_fixed_section(object);
  if ((*flags & 1u) && object)
    _memFree(object);
  return object;
}

// Main 005E68D0 / Server 005E63E0. Keep the inherited EDX, the AL result
// home, and the distinct EAX/EDX inputs at the two child dispatch sites.
__declspec(noinline) bool __fastcall copy_fixed_section(void *source, void *edx,
                                                        void *, void *) {
  auto *const return_home = _AddressOfReturnAddress();
  auto *const destination_home = add(return_home, 4);
  auto *const destination = pointer(word(destination_home));
  auto *const graph_home = add(return_home, 8);
  auto &result_home = section_byte(destination_home, 0);
  bool copied =
      copy_x_section_node(source, edx, destination, pointer(word(graph_home)));
  result_home = copied;
  if (!copied)
    return false;

  word(destination, 0x15) = word(source, 0x15);
  word(destination, 0x19) = word(source, 0x19);
  section_byte(destination, 0x14) = section_byte(source, 0x14);
  word(destination, 0x25) = word(source, 0x25);
  section_halfword(destination, 0x29) = section_halfword(source, 0x29);
  word(destination, 0x2b) = word(source, 0x2b);
  word(destination, 0x2f) = word(source, 0x2f);
  word(destination, 0x33) = word(source, 0x33);
  copy_section_dwords(destination, source, 0x37, 0x18);
  copy_section_dwords(destination, source, 0x97, 0x24);

  if (auto *const child = pointer(word(source, 0x1d))) {
    auto *const copy =
        clone_section_child(child, nullptr, pointer(word(graph_home)));
    word(destination, 0x1d) = address(copy);
    if (!copy)
      result_home = 0;
    copied = result_home != 0;
  }
  auto *const child = pointer(word(source, 0x21));
  if (!child || !copied)
    return copied;
  auto *const copy =
      clone_section_child(child, nullptr, pointer(word(graph_home)));
  word(destination, 0x21) = address(copy);
  return copy && result_home;
}

// Main 005E69A0 / Server 005E64B0. The flag and each lane element are
// independent transfers, including the interleaved control and binary64 data.
__declspec(noinline) Word __fastcall
archive_fixed_section_lane(void *object, void *, Archive *archive, Word lane,
                           Word present) {
  if (!present)
    return 1;
  const Word flag = 0x25u + lane;
  if (!archive->transferBytes(add(object, flag), 1))
    return 0;
  if (section_byte(object, flag))
    return 1;
  const Word controls = 0x2bu + 2u * lane;
  const Word first_pair = 0x37u + 16u * lane;
  for (Word i = 0; i != 2; ++i) {
    if (!archive->transferBytes(add(object, controls + i), 1) ||
        !archive->transferBytes(add(object, first_pair + 8u * i), 8))
      return 0;
  }
  const Word second_triple = 0x97u + 24u * lane;
  for (Word i = 0; i != 3; ++i) {
    if (!archive->transferBytes(add(object, second_triple + 8u * i), 8))
      return 0;
  }
  return 1;
}

// Main 005E6A50 / Server 005E6560.
__declspec(noinline) Word __fastcall
archive_fixed_section(void *object, void *edx, Archive *) {
  auto *const argument = add(_AddressOfReturnAddress(), 4);
  auto *const archive = reinterpret_cast<Archive *>(word(argument));
  auto &version = *static_cast<volatile std::int32_t *>(argument);
  if (archive_renderer_base(object, edx, archive) != 1)
    return 0;
  version = 5;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&version), 4))
    return 0;
  const Word initial_mode = word(archive, 5);
  const auto initial_version = version;
  if (!initial_mode && initial_version > 5)
    return 0;

  alignas(8) std::uint64_t scratch;
  if (!archive_x_section_float<false>(archive, add(object, 0x0c),
                                      !initial_mode && initial_version < 5,
                                      scratch) ||
      !archive_x_section_float<false>(archive, add(object, 0x10),
                                      !word(archive, 5) && version < 5,
                                      scratch))
    return 0;
  if (!word(archive, 5) && version < 3) {
    section_byte(object, 0x14) = 0;
  } else if (!archive->transferBytes(add(object, 0x14), 1)) {
    return 0;
  }
  if (!word(archive, 5) && version < 4) {
    word(object, 0x19) = 1;
  } else if (!archive->transferBytes(add(object, 0x19), 4)) {
    return 0;
  }
  if (!archive->transferBytes(add(object, 0x15), 4) ||
      !archive_section_appearance(archive, add(object, 0x1d)))
    return 0;

  auto *appearance = pointer(word(object, 0x1d));
  // The native gate omits appearance+0x1c (the lane 4 presence word).
  if (!appearance || (!word(appearance, 0x0c) && !word(appearance, 0x10) &&
                      !word(appearance, 0x14) && !word(appearance, 0x18) &&
                      !word(appearance, 0x20)))
    return 1;
  if (!archive->transferPersistentObject(
          static_cast<PersistentObject **>(add(object, 0x21))))
    return 0;

  if (!word(archive, 5)) {
    appearance = pointer(word(object, 0x1d));
    if (word(appearance, 0x18)) {
      auto *const vertices = pointer(word(object, 0x21));
      if (!word(vertices, 0x40)) {
        const Word scale = word(appearance, 0x90);
        scale_section_geometry(vertices, pointer(scale), scale);
      }
    }
  }
  if (word(pointer(word(object, 0x21)), 0x70) != 4)
    return 0;
  if (version == 1)
    return word(archive, 5) == 0 ? 1u : 0u;

  appearance = pointer(word(object, 0x1d));
  if (!archive_fixed_section_lane(object, nullptr, archive, 0,
                                  word(appearance, 0x0c)))
    return 0;
  appearance = pointer(word(object, 0x1d));
  if (!archive_fixed_section_lane(object, nullptr, archive, 1,
                                  word(appearance, 0x10)))
    return 0;
  appearance = pointer(word(object, 0x1d));
  if (!section_byte(appearance, 0x9c)) {
    if (!archive_fixed_section_lane(object, nullptr, archive, 2,
                                    word(appearance, 0x18)))
      return 0;
  } else {
    const auto flag = section_byte(object, 0x25);
    section_byte(object, 0x27) = flag;
    if (!flag) {
      section_halfword(object, 0x2f) = section_halfword(object, 0x2b);
      for (Word offset = 0; offset != 16; offset += 4)
        word(object, 0x57 + offset) = word(object, 0x37 + offset);
      copy_section_dwords(add(object, 0x30), object, 0x97, 6);
    }
  }
  appearance = pointer(word(object, 0x1d));
  if (!archive_fixed_section_lane(object, nullptr, archive, 3,
                                  word(appearance, 0x14)))
    return 0;
  appearance = pointer(word(object, 0x1d));
  if (!archive_fixed_section_lane(object, nullptr, archive, 4,
                                  word(appearance, 0x1c)))
    return 0;
  appearance = pointer(word(object, 0x1d));
  if (!archive_fixed_section_lane(object, nullptr, archive, 5,
                                  word(appearance, 0x20)))
    return 0;
  return 1;
}

// Main 005E4BA0 / Server 005E46B0.
__declspec(noinline) void *__cdecl create_fixed_section() {
  void *storage;
  if (!_memAlloc(&storage, 0x127) || !storage)
    return nullptr;
  auto *const object = construct_fixed_section(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// Main 005E6E20 / Server 005E6930. On a miss don't overwrite the factory's
// outgoing EDX before calling the copy; a graph hit returns directly.
void *__fastcall clone_fixed_section(void *object, void *edx, void *graph) {
  if (auto *const found = lookup_descriptor_copy(graph, edx, object))
    return found;
  void *copy;
  void *factory_edx;
  __asm {
    call create_fixed_section
    mov copy, eax
    mov factory_edx, edx
  }
  if (!copy) return nullptr;
  if (!copy_fixed_section(object, factory_edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto *const table = methods(graph);
  reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void **>(table),
                                           object, copy);
  return copy;
}

// Main 005E8EA0/B0/C0/D0 / Server 005E89B0/C0/D0/E0.
const char *__fastcall fixed_section_name(void *) {
  return fixed_section_names.method;
}
Word __fastcall fixed_section_zero_first(void *) { return 0; }
void *__fastcall fixed_section_identity(void *object) { return object; }
Word __fastcall fixed_section_zero_second(void *) { return 0; }

// Main 006F8A50 / Server 006F7A50.
__declspec(allocate(".rdata$track_descriptor")) constexpr FixedSectionMethods
    fixed_section_methods{
        {archive_fixed_section, fixed_section_name, destroy_fixed_section,
         describe_renderer_base, query_renderer_base, clone_fixed_section},
        fixed_section_zero_first,
        fixed_section_identity,
        fixed_section_zero_second,
    };
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E4700, record 00F6D4B0.
__declspec(noinline) auto __cdecl register_fixed_section_005e4700()
    -> decltype(nr2003::core::LoadingHeadAccess::getHead()) {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d4b0 - 0x00760000));
  record->name = fixed_section_names.registration;
  record->factory = create_fixed_section;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = pointer(word(head));
  word(head) = address(record);
  return head;
}

// Server 005E46F0, five-byte root.
__declspec(naked) void __cdecl cpp_initializer_005e46f0() {
  __asm { jmp register_fixed_section_005e4700 }
}
} // namespace nr2003::server
#else
// Main 005E4BF0, record 00F6E440.
__declspec(noinline) void **__cdecl register_fixed_section_005e4bf0() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e440 - 0x00761000));
  return register_descriptor(*record, fixed_section_names.registration,
                             create_fixed_section);
}
} // namespace nr::physics

namespace nr2003::core {
// Main 005E4BE0, five-byte root.
__declspec(naked) void __cdecl cpp_initializer_005e4be0() {
  __asm { jmp nr::physics::register_fixed_section_005e4bf0 }
}
} // namespace nr2003::core
#endif

// W_SectionDescriptor, CRT slot 3460 in both images.
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr::physics {
#endif
namespace {
const struct {
  char registration[sizeof("W_SectionDescriptor")];
  char method[sizeof("W_SectionDescriptor")];
} walled_section_names{"W_SectionDescriptor", "W_SectionDescriptor"};

// Unlike X, W's identity is the last slot.
struct WalledSectionMethods {
  DescriptorMethods descriptor;
  Word(__fastcall *zero_first)(void *);
  Word(__fastcall *zero_second)(void *);
  void *(__fastcall *identity)(void *);
};
static_assert(sizeof(WalledSectionMethods) == 0x24);
extern const WalledSectionMethods walled_section_methods;

constexpr Word walled_record_bytes = 0x61;
constexpr Word walled_array_count = 0x59;
constexpr Word walled_array_pointer = 0x5d;
constexpr Word walled_lane_bytes = 0x53a;
constexpr Word walled_groups = 5;
constexpr Word walled_vertex_column = 0x14;
constexpr Word walled_optional_bytes = 0x28;

__forceinline void *walled_lane_field(const void *object, Word offset) {
  return add(pointer(word(object, walled_array_pointer)), offset);
}

// Inline in the two allocation windows at 005E7064/005E76EE or
// 005E6B74/005E71FE. Do not initialize the untouched lane payload.
void *allocate_walled_lanes(Word count, void *&storage) {
  if (!_memAlloc(&storage, count * walled_lane_bytes) || !storage)
    return nullptr;
  // Native tests signed (count - 1) *after* wrapping, then decrements the
  // restored count to zero. In read mode the count is not validated first.
  if (static_cast<std::int32_t>(count - 1u) >= 0) {
    Word offset = 0;
    for (Word lane = 0; lane != count; ++lane, offset += walled_lane_bytes) {
      auto *const row = add(storage, offset);
      for (Word group = 0; group != walled_groups; ++group) {
        const Word child = 4u * group;
        const Word flags = 0x30 + 6u * group;
        word(row, child) = 0;
        word(row, child + walled_vertex_column) = 0;
        word(row, flags) = 0x01010101u;
        section_halfword(row, flags + 4) = 0x0101u;
      }
    }
  }
  return storage;
}

// Main 005E6E70 / Server 005E6980.
__declspec(noinline) void *__fastcall construct_walled_section(void *object) {
  initialize_renderer_base(object);
  word(object) = address(&walled_section_methods);
  section_byte(object, 0x14) = 0;
  for (Word offset = 0x49; offset != walled_record_bytes; offset += 4)
    word(object, offset) = 0;
  word(object, 0x45) = 0xffffffffu;
  return object;
}

// Main 005E4C20 / Server 005E4730.
__declspec(noinline) void *__cdecl create_walled_section() {
  void *storage;
  if (!_memAlloc(&storage, walled_record_bytes) || !storage)
    return nullptr;
  auto *const object = construct_walled_section(storage);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// Main 005E6EA0 / Server 005E69B0.
__declspec(noinline) void __fastcall dispose_walled_section(void *object) {
  const auto initial_count =
      static_cast<std::int32_t>(word(object, walled_array_count));
  word(object) = address(&walled_section_methods);
  if (initial_count > 0) {
    Word lane = 0;
    Word row = 0;
    do {
      for (Word group = 0; group != walled_groups; ++group) {
        const Word offset = row + 4u * group;
        // Both calls happen even for null children. Release may replace the
        // lane pointer, so load it again for the second call and next pair.
        PersistentObject::release(static_cast<PersistentObject *>(
            pointer(word(walled_lane_field(object, offset)))));
        PersistentObject::release(static_cast<PersistentObject *>(pointer(
            word(walled_lane_field(object, offset + walled_vertex_column)))));
      }
      ++lane;
      row += walled_lane_bytes;
    } while (static_cast<std::int32_t>(lane) <
             static_cast<std::int32_t>(word(object, walled_array_count)));
  }
  if (auto *rows = pointer(word(object, walled_array_pointer)))
    _memFree(rows);
  auto *const block = pointer(word(object, 0x4d));
  word(object, walled_array_pointer) = 0;
  if (block) {
    _memFree(block);
    word(object, 0x4d) = 0;
  }
  word(object) = address(&x_section_node_methods);
  dispose_renderer_base(object);
}

// Main 005E8F50 / Server 005E8A60. Only the low flags byte is tested,
// from the caller's stack home after derived disposal.
__declspec(noinline) void *__fastcall
destroy_walled_section(void *object, void *, std::uint8_t) {
  auto *const flags =
      static_cast<const volatile std::uint8_t *>(_AddressOfReturnAddress()) + 4;
  dispose_walled_section(object);
  if ((*flags & 1u) && object)
    _memFree(object);
  return object;
}

__forceinline void walled_copy_row_words(void *destination, const void *source,
                                         Word offset, Word count) {
  auto *const input = walled_lane_field(source, offset);
  auto *const output = walled_lane_field(destination, offset);
  copy_section_dwords(output, input, 0, count);
}

__forceinline bool copy_walled_subordinate(void *source, void *destination,
                                           const void *graph_home,
                                           Word offset) {
  auto *const child = pointer(word(walled_lane_field(source, offset)));
  if (!child)
    return true;
  auto *const copied =
      clone_section_child(child, nullptr, pointer(word(graph_home)));
  word(walled_lane_field(destination, offset)) = address(copied);
  return word(walled_lane_field(destination, offset)) != 0;
}

// Main 005E6F40 / Server 005E6A50. Only AL carries the copy result.
__declspec(noinline) bool __fastcall
copy_walled_section(void *source, void *edx, void *, void *) {
  auto *const return_home = _AddressOfReturnAddress();
  auto *const destination_home = add(return_home, 4);
  auto *const destination = pointer(word(destination_home));
  auto *const graph_home = add(return_home, 8);
  auto &result_home = section_byte(destination_home, 0);
  const bool copied =
      copy_x_section_node(source, edx, destination, pointer(word(graph_home)));
  result_home = copied;
  if (!copied)
    return false;
  for (Word offset = 0x15; offset != 0x49; offset += 4)
    word(destination, offset) = word(source, offset);
  const Word block_kind = word(source, 0x49);
  word(destination, 0x49) = block_kind;
  const bool copy_block = block_kind == 1 && word(source, 0x4d) != 0;
  auto *const previous_block = pointer(word(destination, 0x4d));
  if (copy_block) {
    if (!previous_block) {
      void *storage;
      const auto allocated = _memAlloc(&storage, walled_optional_bytes);
      word(destination, 0x4d) = allocated ? address(storage) : 0;
    }
    auto *const input = pointer(word(source, 0x4d));
    auto *const output = pointer(word(destination, 0x4d));
    // Native does the ten DWORD copy even if the allocation published null.
    copy_section_dwords(output, input, 0, walled_optional_bytes / 4);
  } else if (previous_block) {
    _memFree(previous_block);
    word(destination, 0x4d) = 0;
  }
  word(destination, 0x51) = word(source, 0x51);
  word(destination, 0x55) = word(source, 0x55);
  section_byte(destination, 0x14) = section_byte(source, 0x14);
  word(destination, walled_array_count) = word(source, walled_array_count);
  if (auto *rows = pointer(word(destination, walled_array_pointer)))
    _memFree(rows); // No per-child releases on this copy path.
  word(destination, walled_array_pointer) = 0;
  const Word count = word(source, walled_array_count);
  if (static_cast<std::int32_t>(count) <= 0)
    return result_home != 0;
  void *lane_storage;
  auto *const rows = allocate_walled_lanes(count, lane_storage);
  word(destination, walled_array_pointer) = address(rows);
  if (!rows)
    return false;

  Word row = 0;
  for (Word lane = 0;
       static_cast<std::int32_t>(lane) <
       static_cast<std::int32_t>(word(source, walled_array_count));
       ++lane, row += walled_lane_bytes) {
    auto *const output = walled_lane_field(destination, row + 0x30);
    auto *const input = walled_lane_field(source, row + 0x30);
    copy_section_dwords(output, input, 0, 7);
    section_halfword(output, 0x1c) = section_halfword(input, 0x1c);
    walled_copy_row_words(destination, source, row + 0x4e, 0x0f);
    walled_copy_row_words(destination, source, row + 0x8a, 0x78);
    walled_copy_row_words(destination, source, row + 0x26a, 0xb4);
    for (Word group = 0; group != walled_groups; ++group) {
      const Word offset = row + 4u * group;
      if (!copy_walled_subordinate(source, destination, graph_home, offset) ||
          !copy_walled_subordinate(source, destination, graph_home,
                                   offset + walled_vertex_column)) {
        result_home = 0;
        break; // Skip only the remainder of this lane, not later lanes.
      }
    }
  }
  return result_home != 0;
}

// Main 005E7A20 / Server 005E7530.
void *__fastcall clone_walled_section(void *object, void *edx, void *graph) {
  if (auto *const found = lookup_descriptor_copy(graph, edx, object))
    return found;
  void *copy;
  void *factory_edx;
  __asm {
    call create_walled_section
    mov copy, eax
    mov factory_edx, edx
  }
  if (!copy) return nullptr;
  if (!copy_walled_section(object, factory_edx, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto *const table = methods(graph);
  reinterpret_cast<RegisterCopy>(table[2])(graph, const_cast<void **>(table),
                                           object, copy);
  return copy;
}

// Main 005E71F0 / Server 005E6D00. All five stack arguments are callee
// cleaned. A channel's presence comes from the current appearance object.
__declspec(noinline) Word __fastcall
archive_walled_lane_channel(void *object, void *, Archive *archive, Word lane,
                            Word group, Word channel, Word present) {
  if (!present)
    return 1;
  const Word row = lane * walled_lane_bytes;
  const Word index = 6u * group + channel;
  const Word flag = row + 0x30 + index;
  if (!archive->transferBytes(walled_lane_field(object, flag), 1))
    return 0;
  if (section_byte(walled_lane_field(object, flag), 0))
    return 1;
  for (Word component = 0; component != 2; ++component) {
    if (!archive->transferBytes(
            walled_lane_field(object, row + 0x4e + 2u * index + component),
            1) ||
        !archive->transferBytes(
            walled_lane_field(object,
                              row + 0x8a + 16u * index + 8u * component),
            8) ||
        !archive->transferBytes(
            walled_lane_field(object,
                              row + 0x26a + 24u * index + 8u * component),
            8))
      return 0;
  }
  return 1;
}

// The forced bump channel copies channel zero's flag and, when it is clear,
// its two scalar pairs and all three components of the second vector.
__forceinline void mirror_walled_lane_channel(void *row, Word group) {
  const Word flags = 0x30 + 6u * group;
  const auto flag = section_byte(row, flags);
  section_byte(row, flags + 2) = flag;
  if (flag)
    return;
  const Word controls = 0x4e + 12u * group;
  section_halfword(row, controls + 4) = section_halfword(row, controls);
  const Word first = 0x8a + 0x60u * group;
  for (Word offset = 0; offset != 0x10; offset += 4)
    word(row, first + 0x20 + offset) = word(row, first + offset);
  const Word second = 0x26a + 0x90u * group;
  copy_section_dwords(add(row, 0x30), row, second, 6);
}

__forceinline bool archive_walled_group(void *object, Archive *archive,
                                        volatile std::int32_t &version,
                                        void *row, Word lane, Word group) {
  auto *const appearance_field = add(row, 4u * group);
  if (!archive_section_appearance(archive, appearance_field))
    return false;
  auto *appearance = pointer(word(appearance_field));
  if (!appearance || !(word(appearance, 0x0c) || word(appearance, 0x10) ||
                       word(appearance, 0x14) || word(appearance, 0x18) ||
                       word(appearance, 0x20)))
    return true;

  auto *const vertex_field = add(appearance_field, walled_vertex_column);
  if (!archive->transferPersistentObject(
          static_cast<PersistentObject **>(vertex_field)))
    return false;
  if (!word(archive, 5)) {
    appearance = pointer(word(appearance_field));
    if (word(appearance, 0x18)) {
      auto *const vertex = pointer(word(vertex_field));
      if (!word(vertex, 0x40)) {
        const Word scale_bits = word(appearance, 0x90);
        scale_section_geometry(vertex, pointer(scale_bits), scale_bits);
      }
    }
  }
  if (word(pointer(word(vertex_field)), 0x70) != 4)
    return false;
  if (version <= 1)
    return true;

  const auto transfer = [&](Word channel, Word present) {
    return archive_walled_lane_channel(object,
                                       pointer(channel < 2 ? present : lane),
                                       archive, lane, group, channel, present);
  };
  if (!transfer(0, word(pointer(word(appearance_field)), 0x0c)) ||
      !transfer(1, word(pointer(word(appearance_field)), 0x10)))
    return false;
  appearance = pointer(word(appearance_field));
  if (section_byte(appearance, 0x9c)) {
    mirror_walled_lane_channel(row, group);
  } else if (!transfer(2, word(appearance, 0x18))) {
    return false;
  }
  return transfer(3, word(pointer(word(appearance_field)), 0x14)) &&
         transfer(4, word(pointer(word(appearance_field)), 0x1c)) &&
         transfer(5, word(pointer(word(appearance_field)), 0x20));
}

// Main 006EF718 / Server 006EE718: bytes 00 00 00 00 00 00 59 40.
const std::uint64_t walled_double_bound = 0x4059000000000000ull;

__forceinline bool archive_walled_double(Archive *archive, void *field) {
  if (!archive->transferBytes(field, 8))
    return false;
  unsigned short status;
  __asm {
    mov eax, field
    fld qword ptr [eax]
    fcomp qword ptr [walled_double_bound]
    fnstsw ax
    mov status, ax
  }
  // Unlike W's float fields or X's double fields these have no NaN filter.
  return (status & section_range_mask) != 0;
}

// Main 005E7330 / Server 005E6E40.
Word __fastcall archive_walled_section(void *object, void *edx,
                                       Archive *archive) {
  if (archive_renderer_base(object, edx, archive) != 1)
    return 0;
  volatile std::int32_t version = 7;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&version), 4))
    return 0;
  const Word initial_mode = word(archive, 5);
  const auto initial_version = version;
  if (!initial_mode && initial_version > 7)
    return 0;

  alignas(8) std::uint64_t legacy_float;
  if (!archive_x_section_float<false>(archive, add(object, 0x0c),
                                      !initial_mode && initial_version < 6,
                                      legacy_float) ||
      !archive_x_section_float<false>(archive, add(object, 0x10),
                                      !word(archive, 5) && version < 6,
                                      legacy_float))
    return 0;
  if (!word(archive, 5) && version < 3) {
    section_byte(object, 0x14) = 0;
  } else if (!archive->transferBytes(add(object, 0x14), 1)) {
    return 0;
  }
  if (!word(archive, 5) && version < 4) {
    word(object, 0x55) = 1;
  } else if (!archive->transferBytes(add(object, 0x55), 4)) {
    return 0;
  }
  if (!archive_walled_double(archive, add(object, 0x15)) ||
      !archive_walled_double(archive, add(object, 0x1d)))
    return 0;
  for (Word offset = 0x25; offset != 0x45; offset += 8) {
    if (!archive->transferBytes(add(object, offset), 8))
      return 0;
  }
  if (!archive->transferBytes(add(object, 0x45), 4))
    return 0;
  if (!word(archive, 5) && version < 7) {
    word(object, 0x49) = 0;
  } else if (!archive->transferBytes(add(object, 0x49), 4)) {
    return 0;
  }
  if (word(object, 0x49) == 1) {
    if (!word(archive, 5)) {
      auto *const storage = reinterpret_cast<void **>(&legacy_float);
      const auto allocated = _memAlloc(storage, walled_optional_bytes);
      word(object, 0x4d) = allocated ? address(*storage) : 0;
    }
    auto *const block = pointer(word(object, 0x4d));
    if (block && !archive->transferBytes(block, walled_optional_bytes))
      return 0;
  }
  if (word(object, 0x45) == 0xffffffffu ||
      !archive->transferBytes(add(object, 0x51), 4))
    return 0;
  if (!word(archive, 5) && version < 5) {
    word(object, walled_array_count) = 1;
  } else if (!archive->transferBytes(add(object, walled_array_count), 4)) {
    return 0;
  }
  if (!word(archive, 5)) {
    void *lane_storage;
    auto *const rows =
        allocate_walled_lanes(word(object, walled_array_count), lane_storage);
    word(object, walled_array_pointer) = address(rows);
    if (!rows)
      return 0;
  }

  Word row_offset = 0;
  for (Word lane = 0;
       static_cast<std::int32_t>(lane) <
       static_cast<std::int32_t>(word(object, walled_array_count));
       ++lane, row_offset += walled_lane_bytes) {
    auto *const row = walled_lane_field(object, row_offset);
    if (!word(archive, 5) && version < 5) {
      word(row, 0x28) = 0;
      word(row, 0x2c) = 0;
    } else if (!archive->transferBytes(add(row, 0x28), 8)) {
      return 0;
    }
    // The outer archive keeps this row address; the channel helper instead
    // reloads object+0x5d for each transfer and the flag test.
    for (Word group = 0; group != walled_groups; ++group) {
      if (!archive_walled_group(object, archive, version, row, lane, group))
        return 0;
    }
  }
  return 1;
}

// Main 005E8F10/005E8F20/005E8F30/005E8F40; Server
// 005E8A20/005E8A30/005E8A40/005E8A50.
const char *__fastcall walled_section_name(void *) {
  return walled_section_names.method;
}
Word __fastcall walled_section_zero_first(void *) { return 0; }
Word __fastcall walled_section_zero_second(void *) { return 0; }
void *__fastcall walled_section_identity(void *object) { return object; }

// Main 006F8A74 / Server 006F7A74.
__declspec(allocate(".rdata$track_descriptor")) constexpr WalledSectionMethods
    walled_section_methods{
        {archive_walled_section, walled_section_name, destroy_walled_section,
         describe_renderer_base, query_renderer_base, clone_walled_section},
        walled_section_zero_first,
        walled_section_zero_second,
        walled_section_identity,
    };
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
void **__cdecl register_walled_section_005e4770() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f6d474 - 0x00760000));
  record->name = walled_section_names.registration;
  record->factory = create_walled_section;
  auto *const head =
      reinterpret_cast<void **>(nr2003::core::LoadingHeadAccess::getHead());
  record->next = pointer(word(head));
  word(head) = address(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005e4760() {
  __asm jmp register_walled_section_005e4770
}
} // namespace nr2003::server
#else
void **__cdecl register_walled_section_005e4c60() {
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e404 - 0x00761000));
  return register_descriptor(*record, walled_section_names.registration,
                             create_walled_section);
}
} // namespace nr::physics

namespace nr2003::core {
__declspec(naked) void __cdecl cpp_initializer_005e4c50() {
  __asm jmp nr::physics::register_walled_section_005e4c60
}
} // namespace nr2003::core
#endif
