#include "../platform/msvc_alias.h"
#include "graphics/renderer_shape.h"
#include "physics/track_model_descriptor_startup.h"
#include "physics/track_model_grouping_node.h"
#include "runtime/main_loading_head.h"
#include <cstring>

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
#define PROG_IMAGE(main, server) server
namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
#else
#define PROG_IMAGE(main, server) main
namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
using menus::archive_child_node_005e0360;
using menus::archive_renderer_object_005e0300;
using menus::begin_renderer_description_005d8b90;
using menus::copy_renderer_object_data_005d8cf0;
using menus::dispose_child_node_005d8d90;
using menus::dispose_renderer_object_005d8c20;
using menus::end_renderer_description_005d8be0;
using menus::initialize_child_node_005d8d80;
using menus::initialize_renderer_object_005d8c00;
using menus::renderer_diagnostic_006c75a5;
#endif

namespace {
#define PROG_MOD_TABLE                                                         \
  PROG_IMAGE(progressive_modification_table_006f8960,                          \
             progressive_modification_table_006f7960)
#define PROG_MESH_TABLE                                                        \
  PROG_IMAGE(progressive_mesh_table_006f8978, progressive_mesh_table_006f7978)
#define PROG_MOD_CTOR                                                          \
  PROG_IMAGE(construct_modification_005dfc80, construct_modification_005df790)
#define PROG_MESH_CTOR                                                         \
  PROG_IMAGE(construct_mesh_005dffb0, construct_mesh_005dfac0)
#define PROG_MOD_DTOR                                                          \
  PROG_IMAGE(dispose_modification_005dfcb0, dispose_modification_005df7c0)
#define PROG_MESH_DTOR PROG_IMAGE(dispose_mesh_005dffe0, dispose_mesh_005dfaf0)
#define PROG_MOD_COPY                                                          \
  PROG_IMAGE(copy_modification_005dfd20, copy_modification_005df830)
#define PROG_MESH_COPY PROG_IMAGE(copy_mesh_005e0070, copy_mesh_005dfb80)
#define PROG_MOD_FACTORY                                                       \
  PROG_IMAGE(create_modification_005d89b0, create_modification_005d84c0)
#define PROG_MESH_FACTORY PROG_IMAGE(create_mesh_005d8a20, create_mesh_005d8530)
#define PROG_ALLOC_VERTEX                                                      \
  PROG_IMAGE(allocate_vertex_changes_005dfe30, allocate_vertex_changes_005df940)
#define PROG_ALLOC_TRI                                                         \
  PROG_IMAGE(allocate_triangle_changes_005dfe60,                               \
             allocate_triangle_changes_005df970)
#define PROG_ALLOC_CHANGES                                                     \
  PROG_IMAGE(allocate_mesh_changes_005e0280, allocate_mesh_changes_005dfd90)
#define PROG_COPY_BASE                                                         \
  PROG_IMAGE(copy_renderer_object_data_005d8cf0,                               \
             copy_renderer_object_data_005d8800)
#define PROG_BEGIN                                                             \
  PROG_IMAGE(begin_renderer_description_005d8b90,                              \
             begin_renderer_description_005d86a0)
#define PROG_END                                                               \
  PROG_IMAGE(end_renderer_description_005d8be0,                                \
             end_renderer_description_005d86f0)
#define PROG_DIAGNOSTIC                                                        \
  PROG_IMAGE(renderer_diagnostic_006c75a5, renderer_diagnostic_006c70b5)

using Word = std::uint32_t;
struct Methods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *, void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *visit)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
extern const Methods PROG_MOD_TABLE, PROG_MESH_TABLE;
struct Header {
  const Methods *methods;
  Word refs;
  char *label;
};
struct Modification {
  Header header;
  Word vertex_delta, vertex_count;
  void *vertex_changes;
  PersistentObject *vertices;
  Word triangle_delta, triangle_count;
  void *triangle_changes;
  PersistentObject *triangles;
};
struct Mesh {
  Header header;
  PersistentObject *vertices;
  PersistentObject *indices;
  PersistentObject *triangles;
  Word active_vertices, active_triangles;
  std::int32_t change_count;
  PersistentObject **changes;
};
NR_ASSERT_LAYOUT_32((sizeof(Word) == sizeof(void *) && sizeof(Methods) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(Header) == 0x0c && offsetof(Header, refs) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(Modification) == 0x2c &&
              offsetof(Modification, vertex_changes) == 0x14 &&
              offsetof(Modification, triangle_changes) == 0x24 &&
              offsetof(Modification, triangles) == 0x28), "");
NR_ASSERT_LAYOUT_32((sizeof(Mesh) == 0x28 && offsetof(Mesh, triangles) == 0x14 &&
              offsetof(Mesh, change_count) == 0x20 &&
              offsetof(Mesh, changes) == 0x24), "");

#define PROG_MOD_REG_NAME                                                      \
  PROG_IMAGE(modification_registration_name_007548d8,                          \
             modification_registration_name_00753940)
#define PROG_MESH_REG_NAME                                                     \
  PROG_IMAGE(mesh_registration_name_007548fc, mesh_registration_name_00753964)
#define PROG_MOD_CLASS_NAME                                                    \
  PROG_IMAGE(modification_class_name_007551c8, modification_class_name_00754230)
#define PROG_MESH_CLASS_NAME                                                   \
  PROG_IMAGE(mesh_class_name_007551ec, mesh_class_name_00754254)
#define PROG_VERTEX_DELTA_FORMAT                                               \
  PROG_IMAGE(vertex_delta_format_00754dbc, vertex_delta_format_00753e24)
#define PROG_MODIFIED_VERTICES_FORMAT                                          \
  PROG_IMAGE(modified_vertices_format_00754dd8,                                \
             modified_vertices_format_00753e40)
#define PROG_TRIANGLE_DELTA_FORMAT                                             \
  PROG_IMAGE(triangle_delta_format_00754df8, triangle_delta_format_00753e60)
#define PROG_MODIFIED_TRIANGLES_FORMAT                                         \
  PROG_IMAGE(modified_triangles_format_00754e10,                               \
             modified_triangles_format_00753e78)
#define PROG_ACTIVE_VERTICES_FORMAT                                            \
  PROG_IMAGE(active_vertices_format_00754e2c, active_vertices_format_00753e94)
#define PROG_ACTIVE_TRIANGLES_FORMAT                                           \
  PROG_IMAGE(active_triangles_format_00754e48, active_triangles_format_00753eb0)
#define PROG_CHANGES_FORMAT                                                    \
  PROG_IMAGE(changes_format_00754e68, changes_format_00753ed0)

char PROG_MOD_REG_NAME[34] = "ProgressiveModificationDescriptor";
char PROG_MESH_REG_NAME[26] = "ProgressiveMeshDescriptor";
char PROG_MOD_CLASS_NAME[34] = "ProgressiveModificationDescriptor";
char PROG_MESH_CLASS_NAME[26] = "ProgressiveMeshDescriptor";
char PROG_VERTEX_DELTA_FORMAT[28] = "%schange_num_vertices = %d\n";
char PROG_MODIFIED_VERTICES_FORMAT[30] = "%snum_modified_vertices = %d\n";
char PROG_TRIANGLE_DELTA_FORMAT[24] = "%schange_num_tris = %d\n";
char PROG_MODIFIED_TRIANGLES_FORMAT[26] = "%snum_modified_tris = %d\n";
char PROG_ACTIVE_VERTICES_FORMAT[28] = "%snum_active_vertices = %d\n";
char PROG_ACTIVE_TRIANGLES_FORMAT[29] = "%snum_active_triangles = %d\n";
char PROG_CHANGES_FORMAT[20] = "%snum_changes = %d\n";

void *__fastcall PROG_MOD_CTOR(void *object) {
  PROG_IMAGE(initialize_renderer_object_005d8c00,
             initialize_renderer_object_005d8710)(object);
  auto *const self = static_cast<Modification *>(object);
  self->header.methods = &PROG_MOD_TABLE;
  self->vertex_delta = 0;
  self->vertex_count = 0;
  self->vertex_changes = nullptr;
  self->vertices = nullptr;
  self->triangle_delta = 0;
  self->triangle_count = 0;
  self->triangle_changes = nullptr;
  self->triangles = nullptr;
  return object;
}

void *__fastcall PROG_MESH_CTOR(void *object) {
  PROG_IMAGE(initialize_child_node_005d8d80,
             initialize_child_node_005d8890)(object);
  auto *const self = static_cast<Mesh *>(object);
  self->header.methods = &PROG_MESH_TABLE;
  self->vertices = nullptr;
  self->indices = nullptr;
  self->triangles = nullptr;
  self->active_vertices = 0;
  self->active_triangles = 0;
  self->change_count = 0;
  self->changes = nullptr;
  return object;
}

#define PROG_FACTORY(name, construct, bytes)                                   \
  void *__cdecl name() {                                                       \
    void *raw = nullptr;                                                       \
    if (!_memAlloc(&raw, bytes) || raw == nullptr)                             \
      return nullptr;                                                          \
    void *const obj = construct(raw);                                          \
    if (obj != nullptr)                                                        \
      ++static_cast<Header *>(obj)->refs;                                      \
    return obj;                                                                \
  }
PROG_FACTORY(PROG_MOD_FACTORY, PROG_MOD_CTOR, sizeof(Modification))
PROG_FACTORY(PROG_MESH_FACTORY, PROG_MESH_CTOR, sizeof(Mesh))
#undef PROG_FACTORY

__declspec(noinline) void __fastcall PROG_MOD_DTOR(void *object) {
  auto *const self = static_cast<volatile Modification *>(object);
  auto *const first = self->vertex_changes;
  self->header.methods = &PROG_MOD_TABLE;
  if (first)
    _memFree(first);
  PersistentObject::release(self->vertices);
  if (auto *const second = self->triangle_changes)
    _memFree(second);
  PersistentObject::release(self->triangles);
  self->vertex_delta = 0;
  self->vertex_count = 0;
  self->vertex_changes = nullptr;
  self->vertices = nullptr;
  self->triangle_delta = 0;
  self->triangle_count = 0;
  self->triangle_changes = nullptr;
  self->triangles = nullptr;
  PROG_IMAGE(dispose_renderer_object_005d8c20,
             dispose_renderer_object_005d8730)(object);
}

__declspec(noinline) void __fastcall PROG_MESH_DTOR(void *object) {
  auto *const self = static_cast<volatile Mesh *>(object);
  auto *const first = self->vertices;
  self->header.methods = &PROG_MESH_TABLE;
  PersistentObject::release(first);
  PersistentObject::release(self->indices);
  PersistentObject::release(self->triangles);
  if (self->changes != nullptr) {
    for (std::int32_t i = 0; i < self->change_count; ++i)
      PersistentObject::release(
          static_cast<PersistentObject *volatile *>(self->changes)[i]);
  }
  if (auto *const changes = self->changes)
    _memFree(changes);
  self->vertices = nullptr;
  self->indices = nullptr;
  self->triangles = nullptr;
  self->change_count = 0;
  self->changes = nullptr;
  self->active_vertices = 0;
  self->active_triangles = 0;
  PROG_IMAGE(dispose_child_node_005d8d90, dispose_child_node_005d88a0)(object);
}

void *__fastcall PROG_IMAGE(delete_modification_005e44f0,
                            delete_modification_005e4000)(void *object, void *,
                                                          volatile Word flags) {
  PROG_MOD_DTOR(object);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}
void *__fastcall PROG_IMAGE(delete_mesh_005e4530,
                            delete_mesh_005e4040)(void *object, void *,
                                                  volatile Word flags) {
  PROG_MESH_DTOR(object);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

#pragma pack(push, 1)
struct ArchiveMode {
  unsigned char prefix[5];
  volatile Word mode;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(ArchiveMode, mode) == 5), "");

__declspec(noinline) Word __fastcall
PROG_IMAGE(archive_modification_005e33a0,
           archive_modification_005e2eb0)(void *object, void *edx,
                                          Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (PROG_IMAGE(archive_renderer_object_005e0300,
                 archive_renderer_object_005dfe10)(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (reinterpret_cast<const ArchiveMode *>(archive)->mode == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  auto *const self = static_cast<Modification *>(object);
  if (!archive->transferBytes(&self->vertex_delta, 4))
    return 0;
  if (!archive->transferBytes(&self->vertex_count, 4))
    return 0;
  if (!archive->transferPointer(
          &self->vertex_changes,
          static_cast<volatile Modification *>(self)->vertex_count * 4u))
    return 0;
  if (!archive->transferPersistentObject(&self->vertices))
    return 0;
  if (!archive->transferBytes(&self->triangle_delta, 4))
    return 0;
  if (!archive->transferBytes(&self->triangle_count, 4))
    return 0;
  if (!archive->transferPointer(
          &self->triangle_changes,
          static_cast<volatile Modification *>(self)->triangle_count * 4u))
    return 0;
  return archive->transferPersistentObject(&self->triangles) != 0;
}

__declspec(noinline) Word __fastcall
PROG_IMAGE(archive_mesh_005e34b0,
           archive_mesh_005e2fc0)(void *object, void *edx,
                                  Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (PROG_IMAGE(archive_child_node_005e0360,
                 archive_child_node_005dfe70)(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (reinterpret_cast<const ArchiveMode *>(archive)->mode == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  auto *const self = static_cast<Mesh *>(object);
  auto *const live = static_cast<volatile Mesh *>(self);
  if (!archive->transferPersistentObject(&self->vertices))
    return 0;
  if (!archive->transferPersistentObject(&self->indices))
    return 0;
  if (!archive->transferPersistentObject(&self->triangles))
    return 0;
  if (!archive->transferBytes(&self->active_vertices, 4))
    return 0;
  if (!archive->transferBytes(&self->active_triangles, 4))
    return 0;
  if (!archive->transferBytes(&self->change_count, 4))
    return 0;
  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(&self->changes),
          static_cast<Word>(live->change_count) * 4u))
    return 0;
  if (live->changes != nullptr) {
    for (std::int32_t i = 0; i < live->change_count; ++i)
      if (!archive->transferPersistentObject(live->changes + i))
        return 0;
  }
  return 1;
}

const char *__fastcall PROG_IMAGE(name_modification_005e44e0,
                                  name_modification_005e3ff0)(void *, void *) {
  return PROG_MOD_CLASS_NAME;
}
const char *__fastcall PROG_IMAGE(name_mesh_005e4520,
                                  name_mesh_005e4030)(void *, void *) {
  return PROG_MESH_CLASS_NAME;
}

using Table = void *const volatile *;
using Describe = void(__fastcall *)(void *, void *, void *);

Table description_table(PersistentObject *child) {
  return *reinterpret_cast<Table volatile *>(child);
}
void *description_indent(void *context) {
  return static_cast<unsigned char *>(context) + 4;
}

void describe_with_table(PersistentObject *child, void *context) {
  if (child != nullptr) {
    const auto table = description_table(child);
    reinterpret_cast<Describe>(table[3])(child, const_cast<void **>(table),
                                         context);
  }
}

__declspec(noinline) void __fastcall
PROG_IMAGE(describe_modification_005dfe90,
           describe_modification_005df9a0)(void *object, void *edx,
                                           void *volatile description_home) {
  auto *const context = description_home;
  auto *const state = const_cast<void **>(&description_home);
  auto *const self = static_cast<volatile Modification *>(object);
  PROG_BEGIN(state, edx, context, object);
  auto *const indent = static_cast<const char *>(description_indent(context));
  PROG_DIAGNOSTIC(PROG_VERTEX_DELTA_FORMAT, indent,
                  static_cast<std::int32_t>(self->vertex_delta));
  PROG_DIAGNOSTIC(PROG_MODIFIED_VERTICES_FORMAT, indent,
                  static_cast<std::int32_t>(self->vertex_count));
  describe_with_table(self->vertices, context);
  PROG_DIAGNOSTIC(PROG_TRIANGLE_DELTA_FORMAT, indent,
                  static_cast<std::int32_t>(self->triangle_delta));
  PROG_DIAGNOSTIC(PROG_MODIFIED_TRIANGLES_FORMAT, indent,
                  static_cast<std::int32_t>(self->triangle_count));
  describe_with_table(self->triangles, context);
  PROG_END(state);
}

void __fastcall PROG_IMAGE(describe_mesh_005e0160, describe_mesh_005dfc70)(
    void *object, void *edx, void *volatile description_home) {
  auto *const context = description_home;
  auto *const state = const_cast<void **>(&description_home);
  auto *const self = static_cast<volatile Mesh *>(object);
  PROG_BEGIN(state, edx, context, object);
  describe_with_table(self->vertices, context);
  describe_with_table(self->indices, context);
  describe_with_table(self->triangles, context);
  auto *const indent = static_cast<const char *>(description_indent(context));
  PROG_DIAGNOSTIC(PROG_ACTIVE_VERTICES_FORMAT, indent,
                  static_cast<std::int32_t>(self->active_vertices));
  PROG_DIAGNOSTIC(PROG_ACTIVE_TRIANGLES_FORMAT, indent,
                  static_cast<std::int32_t>(self->active_triangles));
  PROG_DIAGNOSTIC(PROG_CHANGES_FORMAT, indent,
                  static_cast<std::int32_t>(self->change_count));
  PROG_END(state);
}

Word __fastcall PROG_IMAGE(visit_modification_005dff20,
                           visit_modification_005dfa30)(void *object, void *,
                                                        void *visitor) {
  using VisitSelf = Word(__fastcall *)(void *, void *, void *);
  using VisitChild = Word(__fastcall *)(void *, void *, void *);
  auto *const self = static_cast<Modification *>(object);
  auto *const vtable = *reinterpret_cast<void *const *const *>(visitor);
  if (Word r = reinterpret_cast<VisitSelf>(vtable[2])(visitor, nullptr, object))
    return r;
  if (self->vertices != nullptr) {
    auto *const ct = *reinterpret_cast<void *const *const *>(self->vertices);
    if (Word r = reinterpret_cast<VisitChild>(ct[4])(self->vertices, nullptr,
                                                     visitor))
      return r;
  }
  if (self->triangles != nullptr) {
    auto *const ct = *reinterpret_cast<void *const *const *>(self->triangles);
    return reinterpret_cast<VisitChild>(ct[4])(self->triangles, nullptr,
                                               visitor);
  }
  return 0;
}

Word __fastcall PROG_IMAGE(visit_mesh_005e01e0, visit_mesh_005dfcf0)(
    void *object, void *, void *visitor) {
  using VisitSelf = Word(__fastcall *)(void *, void *, void *);
  using VisitChild = Word(__fastcall *)(void *, void *, void *);
  auto *const self = static_cast<Mesh *>(object);
  auto *const vtable = *reinterpret_cast<void *const *const *>(visitor);
  if (Word r = reinterpret_cast<VisitSelf>(vtable[2])(visitor, nullptr, object))
    return r;
  if (self->vertices != nullptr) {
    auto *const ct = *reinterpret_cast<void *const *const *>(self->vertices);
    if (Word r = reinterpret_cast<VisitChild>(ct[4])(self->vertices, nullptr,
                                                     visitor))
      return r;
  }
  if (self->indices != nullptr) {
    auto *const ct = *reinterpret_cast<void *const *const *>(self->indices);
    if (Word r = reinterpret_cast<VisitChild>(ct[4])(self->indices, nullptr,
                                                     visitor))
      return r;
  }
  if (self->triangles != nullptr) {
    auto *const ct = *reinterpret_cast<void *const *const *>(self->triangles);
    return reinterpret_cast<VisitChild>(ct[4])(self->triangles, nullptr,
                                               visitor);
  }
  return 0;
}

#define PROG_ALLOC_ARRAY(name)                                                 \
  __declspec(noinline) void *__cdecl name(Word volatile count_home) {          \
    const auto bytes = count_home * 4u;                                        \
    const auto ok = _memAlloc(                                                 \
        reinterpret_cast<void **>(const_cast<Word *>(&count_home)), bytes);    \
    const auto allocation = count_home;                                        \
    return ok ? reinterpret_cast<void *>(allocation) : nullptr;                \
  }
PROG_ALLOC_ARRAY(PROG_ALLOC_VERTEX)
PROG_ALLOC_ARRAY(PROG_ALLOC_TRI)
PROG_ALLOC_ARRAY(PROG_ALLOC_CHANGES)
#undef PROG_ALLOC_ARRAY

bool __fastcall PROG_MOD_COPY(void *source_obj, void *, void *dest_obj,
                              void *context) {
  if (!PROG_COPY_BASE(source_obj, nullptr, dest_obj, context))
    return false;
  auto *const src = static_cast<Modification *>(source_obj);
  auto *const dst = static_cast<Modification *>(dest_obj);
  dst->vertex_delta = src->vertex_delta;
  dst->vertex_count = src->vertex_count;
  dst->triangle_delta = src->triangle_delta;
  dst->triangle_count = src->triangle_count;
  bool ok = true;
  if (src->vertex_changes != nullptr) {
    dst->vertex_changes = PROG_ALLOC_VERTEX(src->vertex_count);
    if (dst->vertex_changes != nullptr) {
      std::memcpy(dst->vertex_changes, src->vertex_changes,
                  static_cast<std::size_t>(src->vertex_count) * 4u);
    } else {
      ok = false;
    }
  }
  using CloneFn = PersistentObject *(__fastcall *)(void *, void *, void *);
  if (ok && src->vertices != nullptr) {
    auto *const vt = *reinterpret_cast<void *const *const *>(src->vertices);
    dst->vertices =
        reinterpret_cast<CloneFn>(vt[5])(src->vertices, nullptr, context);
    if (dst->vertices == nullptr)
      ok = false;
  }
  if (ok && src->triangle_changes != nullptr) {
    dst->triangle_changes = PROG_ALLOC_TRI(src->triangle_count);
    if (dst->triangle_changes != nullptr) {
      std::memcpy(dst->triangle_changes, src->triangle_changes,
                  static_cast<std::size_t>(src->triangle_count) * 4u);
    } else {
      ok = false;
    }
  }
  if (ok && src->triangles != nullptr) {
    auto *const vt = *reinterpret_cast<void *const *const *>(src->triangles);
    dst->triangles =
        reinterpret_cast<CloneFn>(vt[5])(src->triangles, nullptr, context);
    if (dst->triangles == nullptr)
      ok = false;
  }
  return ok;
}

bool __fastcall PROG_MESH_COPY(void *source_obj, void *, void *dest_obj,
                               void *context) {
  if (!PROG_COPY_BASE(source_obj, nullptr, dest_obj, context))
    return false;
  auto *const src = static_cast<Mesh *>(source_obj);
  auto *const dst = static_cast<Mesh *>(dest_obj);
  dst->active_vertices = src->active_vertices;
  dst->active_triangles = src->active_triangles;
  dst->change_count = src->change_count;
  bool ok = true;
  using CloneFn = PersistentObject *(__fastcall *)(void *, void *, void *);
  if (src->vertices != nullptr) {
    auto *const vt = *reinterpret_cast<void *const *const *>(src->vertices);
    dst->vertices =
        reinterpret_cast<CloneFn>(vt[5])(src->vertices, nullptr, context);
    if (dst->vertices == nullptr)
      ok = false;
  }
  if (ok && src->indices != nullptr) {
    auto *const vt = *reinterpret_cast<void *const *const *>(src->indices);
    dst->indices =
        reinterpret_cast<CloneFn>(vt[5])(src->indices, nullptr, context);
    if (dst->indices == nullptr)
      ok = false;
  }
  if (ok && src->triangles != nullptr) {
    auto *const vt = *reinterpret_cast<void *const *const *>(src->triangles);
    dst->triangles =
        reinterpret_cast<CloneFn>(vt[5])(src->triangles, nullptr, context);
    if (dst->triangles == nullptr)
      ok = false;
  }
  if (ok && src->changes != nullptr) {
    dst->changes = static_cast<PersistentObject **>(
        PROG_ALLOC_CHANGES(static_cast<Word>(src->change_count)));
    if (dst->changes == nullptr)
      return false;
    for (std::int32_t i = 0; i < src->change_count; ++i) {
      auto *const ch = src->changes[i];
      auto *const vt = *reinterpret_cast<void *const *const *>(ch);
      dst->changes[i] = reinterpret_cast<CloneFn>(vt[5])(ch, nullptr, context);
      if (dst->changes[i] == nullptr)
        return false;
    }
  }
  return ok;
}

#define PROG_CLONE(name, factory, copy)                                        \
  void *__fastcall name(void *object, void *, void *context) {                 \
    using LookupFn = void *(__fastcall *)(void *, void *, void *);             \
    using InsertFn = void(__fastcall *)(void *, void *, void *, void *);       \
    auto *const vt = *reinterpret_cast<void *const *const *>(context);         \
    if (void *existing =                                                       \
            reinterpret_cast<LookupFn>(vt[3])(context, nullptr, object))       \
      return existing;                                                         \
    void *created = factory();                                                 \
    if (created == nullptr)                                                    \
      return nullptr;                                                          \
    if (!copy(object, nullptr, created, context)) {                            \
      PersistentObject::release(static_cast<PersistentObject *>(created));     \
      return nullptr;                                                          \
    }                                                                          \
    auto *const vt2 = *reinterpret_cast<void *const *const *>(context);        \
    reinterpret_cast<InsertFn>(vt2[2])(context, nullptr, object, created);     \
    return created;                                                            \
  }
PROG_CLONE(PROG_IMAGE(clone_modification_005dff60, clone_modification_005dfa70),
           PROG_MOD_FACTORY, PROG_MOD_COPY)
PROG_CLONE(PROG_IMAGE(clone_mesh_005e0230, clone_mesh_005dfd40),
           PROG_MESH_FACTORY, PROG_MESH_COPY)
#undef PROG_CLONE

const Methods PROG_MOD_TABLE{
    PROG_IMAGE(archive_modification_005e33a0, archive_modification_005e2eb0),
    PROG_IMAGE(name_modification_005e44e0, name_modification_005e3ff0),
    PROG_IMAGE(delete_modification_005e44f0, delete_modification_005e4000),
    PROG_IMAGE(describe_modification_005dfe90, describe_modification_005df9a0),
    PROG_IMAGE(visit_modification_005dff20, visit_modification_005dfa30),
    PROG_IMAGE(clone_modification_005dff60, clone_modification_005dfa70),
};
const Methods PROG_MESH_TABLE{
    PROG_IMAGE(archive_mesh_005e34b0, archive_mesh_005e2fc0),
    PROG_IMAGE(name_mesh_005e4520, name_mesh_005e4030),
    PROG_IMAGE(delete_mesh_005e4530, delete_mesh_005e4040),
    PROG_IMAGE(describe_mesh_005e0160, describe_mesh_005dfc70),
    PROG_IMAGE(visit_mesh_005e01e0, visit_mesh_005dfcf0),
    PROG_IMAGE(clone_mesh_005e0230, clone_mesh_005dfd40),
};

using nr::physics::ModelDescriptorRegistration;
using nr::physics::RtsPersistentFactory;

#define PROG_REGISTER_MOD                                                      \
  PROG_IMAGE(register_modification_005d89f0, register_modification_005d8500)
#define PROG_REGISTER_MESH                                                     \
  PROG_IMAGE(register_mesh_005d8a60, register_mesh_005d8570)

__forceinline void **register_descriptor(unsigned char *storage,
                                         const char *name,
                                         RtsPersistentFactory factory) {
  auto &record = *reinterpret_cast<ModelDescriptorRegistration *>(storage);
  record.name = name;
  record.factory = factory;
#if defined(NR2003_SERVER_FOREGROUND)
  auto **const head =
      reinterpret_cast<void **>(core::LoadingHeadAccess::getHead());
#else
  auto **const head = loading_info_head_005cfcea();
#endif
  auto *const head_word = static_cast<void *volatile *>(head);
  record.next = *head_word;
  *head_word = &record;
  return head;
}

__declspec(noinline) void **__cdecl PROG_REGISTER_MOD() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const cell = server_zero_state_00760000 + (0x00f6d3c0u - 0x00760000u);
#else
  auto *const cell = main_zero_state_00761000 + (0x00f6e350u - 0x00761000u);
#endif
  return register_descriptor(cell, PROG_MOD_REG_NAME, PROG_MOD_FACTORY);
}
__declspec(noinline) void **__cdecl PROG_REGISTER_MESH() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const cell = server_zero_state_00760000 + (0x00f5d920u - 0x00760000u);
#else
  auto *const cell = main_zero_state_00761000 + (0x00f5e8b0u - 0x00761000u);
#endif
  return register_descriptor(cell, PROG_MESH_REG_NAME, PROG_MESH_FACTORY);
}
} // namespace

void __cdecl PROG_IMAGE(cpp_initializer_005d89e0,
                        cpp_initializer_005d84f0)() {
  (void)PROG_REGISTER_MOD();
}
void __cdecl PROG_IMAGE(cpp_initializer_005d8a50,
                        cpp_initializer_005d8560)() {
  (void)PROG_REGISTER_MESH();
}
} // namespace nr2003::<image>
#pragma runtime_checks("", restore)
