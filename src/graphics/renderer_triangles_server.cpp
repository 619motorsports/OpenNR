#include "../platform/msvc_alias.h"
#include "renderer_clone_methods.h"
#include "renderer_triangle_base_server.h"
#include "server_renderer_vertex_list.h"

#include <cstddef>
#include <cstdint>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86) ||                                 \
    !defined(NR2003_SERVER_FOREGROUND))
#error Server triangle descriptors require Server Win32 MSVC x86.
#endif

extern "C" std::int32_t __cdecl server_bgcar_alloc_005cf7f4(
    void **memory, std::uint32_t bytes);

namespace nr2003::server {

extern unsigned char server_zero_state_00760000[0x84f000];
void __cdecl pure_call_006c45d0();

namespace {

using Word = std::uint32_t;
struct Methods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
  void(__fastcall *visit)(void *, void *, void *);
};
struct Primitive {
  const Methods *methods;
  Word references;
  char *name;
  PersistentObject *vertices;
};
struct Triangle {
  Primitive base;
  Word count;
  Word *indices;
};
struct Registration {
  PersistentLoadingInfo *next;
  const char *name;
  void *(__cdecl *factory)();
};
NR_ASSERT_LAYOUT_32((sizeof(Methods) == 0x1c && offsetof(Methods, clone) == 0x14 &&
              offsetof(Methods, visit) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(Primitive) == 0x10 &&
              offsetof(Primitive, references) == 4 &&
              offsetof(Primitive, name) == 8 &&
              offsetof(Primitive, vertices) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(Triangle) == 0x18 && offsetof(Triangle, count) == 0x10 &&
              offsetof(Triangle, indices) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(Registration) == 0xc &&
              offsetof(Registration, name) == 4 &&
              offsetof(Registration, factory) == 8), "");

extern const Methods primitive_table_006f7824;
extern const Methods triangle_strip_table_006f7840;
extern const Methods triangle_fan_table_006f785c;
extern const Methods triangle_list_table_006f7878;

// Distinct stock data homes, including the repeated names and formats.
alignas(4) char strip_registry_00753858[20] = "TriStripDescriptor";
alignas(4) char fan_registry_0075386c[20] = "TriFanDescriptor";
alignas(4) char list_registry_00753880[20] = "TriListDescriptor";
alignas(4) char primitive_name_0075412c[28] = "PrimitiveGeometryDescriptor";
alignas(4) char strip_name_00754148[20] = "TriStripDescriptor";
alignas(4) char fan_name_0075415c[20] = "TriFanDescriptor";
alignas(4) char list_name_00754170[20] = "TriListDescriptor";
alignas(4) char strip_count_00753ba0[24] = "%snum_vertices = %d\n";
alignas(4) char fan_count_00753bb8[24] = "%snum_vertices = %d\n";
alignas(4) char list_count_00753bd0[24] = "%snum_vertices = %d\n";

enum : Word {
  strip_registration = 0x00f6d39cu - 0x00760000u,
  fan_registration = 0x00f5d950u - 0x00760000u,
  list_registration = 0x00f6d420u - 0x00760000u,
};
NR_ASSERT_LAYOUT_32((strip_registration + sizeof(Registration) <=
              sizeof(server_zero_state_00760000)), "");
NR_ASSERT_LAYOUT_32((fan_registration + sizeof(Registration) <=
              sizeof(server_zero_state_00760000)), "");
NR_ASSERT_LAYOUT_32((list_registration + sizeof(Registration) <=
              sizeof(server_zero_state_00760000)), "");

} // namespace

// NR2003_Server.exe 0x005ddcd0.
void *__fastcall initialize_renderer_node_base_005ddcd0(void *object) {
  initialize_renderer_object_005d8710(object);
  auto *const node = static_cast<volatile Primitive *>(object);
  node->vertices = nullptr;
  node->methods = &primitive_table_006f7824;
  return object;
}

// NR2003_Server.exe 0x005ddd20.
void __fastcall dispose_renderer_node_base_005ddd20(void *object) {
  auto *const node = static_cast<volatile Primitive *>(object);
  auto *const vertices = node->vertices;
  node->methods = &primitive_table_006f7824;
  PersistentObject::release(vertices);
  node->vertices = nullptr;
  dispose_renderer_object_005d8730(object);
}

// NR2003_Server.exe 0x005ddd50.
bool __fastcall copy_renderer_node_links_005ddd50(void *object, void *edx,
                                                  void *destination,
                                                  void *graph) {
  const bool copied =
      copy_renderer_object_data_005d8800(object, edx, destination, graph);
  if (!copied)
    return false;
  auto *const src = static_cast<volatile Primitive *>(object);
  auto *const dst = static_cast<volatile Primitive *>(destination);
  auto *const vertices = src->vertices;
  if (vertices == nullptr)
    return copied;
  using CloneFn = PersistentObject *(__fastcall *)(void *, void *, void *);
  const auto vtable = *reinterpret_cast<void *const *const *>(vertices);
  const auto clone = reinterpret_cast<CloneFn>(vtable[5]);
  auto *const cloned = clone(vertices, nullptr, graph);
  dst->vertices = cloned;
  return cloned != nullptr ? copied : false;
}

// NR2003_Server.exe 0x005e2100.
Word __fastcall archive_renderer_node_base_005e2100(void *object, void *,
                                                    Archive *archive) {
  if (archive_renderer_object_005dfe10(object, nullptr, archive) != 1u)
    return 0;
  std::int32_t version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  const auto mode = *reinterpret_cast<const std::uint32_t *>(
      reinterpret_cast<const std::uint8_t *>(archive) + 5);
  if (mode == 0 && version != 1)
    return 0;
  auto *const node = static_cast<Primitive *>(object);
  return archive->transferPersistentObject(&node->vertices) != 0 ? 1u : 0u;
}

// NR2003_Server.exe 0x005e3ce0.
void __fastcall visit_renderer_node_base_005e3ce0(void *, void *, void *) {}

namespace {

void *initialize_triangle_common(void *object, const Methods *table) {
  initialize_renderer_node_base_005ddcd0(object);
  auto *const tri = static_cast<volatile Triangle *>(object);
  tri->base.methods = table;
  tri->count = 0;
  tri->indices = nullptr;
  return object;
}

// NR2003_Server.exe 0x005ddda0.
void *__fastcall initialize_triangle_strip_005ddda0(void *object) {
  return initialize_triangle_common(object, &triangle_strip_table_006f7840);
}

// NR2003_Server.exe 0x005ddf70.
void *__fastcall initialize_triangle_fan_005ddf70(void *object) {
  return initialize_triangle_common(object, &triangle_fan_table_006f785c);
}

// NR2003_Server.exe 0x005de110.
void *__fastcall initialize_triangle_list_005de110(void *object) {
  return initialize_triangle_common(object, &triangle_list_table_006f7878);
}

void *create_triangle_common(void *(__fastcall *ctor)(void *)) {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(Triangle)) == 0 || allocation == nullptr)
    return nullptr;
  auto *const object = ctor(allocation);
  if (object != nullptr) {
    auto *const node = static_cast<volatile Primitive *>(object);
    node->references = node->references + 1u;
  }
  return object;
}

// NR2003_Server.exe 0x005d7fd0.
void *__cdecl create_triangle_strip_005d7fd0() {
  return create_triangle_common(initialize_triangle_strip_005ddda0);
}

// NR2003_Server.exe 0x005d8040.
void *__cdecl create_triangle_fan_005d8040() {
  return create_triangle_common(initialize_triangle_fan_005ddf70);
}

} // namespace

// NR2003_Server.exe 0x005d80b0.
void *__cdecl create_triangle_list_005d80b0() {
  void *allocation = nullptr;
  if (server_bgcar_alloc_005cf7f4(&allocation, sizeof(Triangle)) == 0 ||
      allocation == nullptr)
    return nullptr;
  auto *const object = initialize_triangle_list_005de110(allocation);
  if (object != nullptr) {
    auto *const node = static_cast<volatile Primitive *>(object);
    node->references = node->references + 1u;
  }
  return object;
}

namespace {

void dispose_triangle_common(void *object, const Methods *table) {
  auto *const tri = static_cast<volatile Triangle *>(object);
  auto *const indices = tri->indices;
  tri->base.methods = table;
  if (indices != nullptr)
    _memFree(indices);
  tri->indices = nullptr;
  tri->count = 0;
  dispose_renderer_node_base_005ddd20(object);
}

// NR2003_Server.exe 0x005dddc0.
void __fastcall dispose_triangle_strip_005dddc0(void *object) {
  dispose_triangle_common(object, &triangle_strip_table_006f7840);
}

// NR2003_Server.exe 0x005ddf90.
void __fastcall dispose_triangle_fan_005ddf90(void *object) {
  dispose_triangle_common(object, &triangle_fan_table_006f785c);
}

// NR2003_Server.exe 0x005de130.
void __fastcall dispose_triangle_list_005de130(void *object) {
  dispose_triangle_common(object, &triangle_list_table_006f7878);
}

void *destroy_node_common(void *object, void(__fastcall *dispose)(void *),
                          Word flags) {
  dispose(object);
  const auto flag = *reinterpret_cast<volatile std::uint8_t *>(&flags);
  if ((flag & 1u) != 0 && object != nullptr)
    _memFree(object);
  return object;
}

// NR2003_Server.exe 0x005e3d00.
void *__fastcall destroy_renderer_node_base_005e3d00(void *object, void *,
                                                     Word flags) {
  return destroy_node_common(object, dispose_renderer_node_base_005ddd20, flags);
}

// NR2003_Server.exe 0x005e3d40.
void *__fastcall destroy_triangle_strip_005e3d40(void *object, void *,
                                                 Word flags) {
  return destroy_node_common(object, dispose_triangle_strip_005dddc0, flags);
}

// NR2003_Server.exe 0x005e3d80.
void *__fastcall destroy_triangle_fan_005e3d80(void *object, void *,
                                               Word flags) {
  return destroy_node_common(object, dispose_triangle_fan_005ddf90, flags);
}

// NR2003_Server.exe 0x005e3dc0.
void *__fastcall destroy_triangle_list_005e3dc0(void *object, void *,
                                                Word flags) {
  return destroy_node_common(object, dispose_triangle_list_005de130, flags);
}

// NR2003_Server.exe 0x005e3cf0.
const char *__fastcall renderer_node_base_name_005e3cf0(void *) {
  return primitive_name_0075412c;
}

// NR2003_Server.exe 0x005e3d30.
const char *__fastcall triangle_strip_name_005e3d30(void *) {
  return strip_name_00754148;
}

// NR2003_Server.exe 0x005e3d70.
const char *__fastcall triangle_fan_name_005e3d70(void *) {
  return fan_name_0075415c;
}

// NR2003_Server.exe 0x005e3db0.
const char *__fastcall triangle_list_name_005e3db0(void *) {
  return list_name_00754170;
}

Word archive_triangle_common(void *object, Archive *archive) {
  if (archive_renderer_node_base_005e2100(object, nullptr, archive) != 1u)
    return 0;
  std::int32_t version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  const auto mode = *reinterpret_cast<const std::uint32_t *>(
      reinterpret_cast<const std::uint8_t *>(archive) + 5);
  if (mode == 0 && version != 1)
    return 0;
  auto *const tri = static_cast<Triangle *>(object);
  if (!archive->transferBytes(&tri->count, 4))
    return 0;
  if (static_cast<std::int32_t>(tri->count) > 0x4098)
    return 0;
  return archive->transferPointer(reinterpret_cast<void **>(&tri->indices),
                                  tri->count * 4u) != 0
             ? 1u
             : 0u;
}

// NR2003_Server.exe 0x005e2170.
Word __fastcall archive_triangle_strip_005e2170(void *object, void *,
                                                Archive *archive) {
  return archive_triangle_common(object, archive);
}

// NR2003_Server.exe 0x005e2210.
Word __fastcall archive_triangle_fan_005e2210(void *object, void *,
                                              Archive *archive) {
  return archive_triangle_common(object, archive);
}

// NR2003_Server.exe 0x005e22b0.
Word __fastcall archive_triangle_list_005e22b0(void *object, void *,
                                               Archive *archive) {
  return archive_triangle_common(object, archive);
}

void describe_triangle_common(void *object, void *edx, void *context,
                              const char *format) {
  void *scope = context;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  const auto count = static_cast<const volatile Triangle *>(object)->count;
  renderer_diagnostic_006c70b5(format, static_cast<const char *>(context) + 4,
                               count);
  end_renderer_description_005d86f0(&scope);
}

// NR2003_Server.exe 0x005ddee0.
void __fastcall describe_triangle_strip_005ddee0(void *object, void *edx,
                                                 void *context) {
  describe_triangle_common(object, edx, context, strip_count_00753ba0);
}

// NR2003_Server.exe 0x005de080.
void __fastcall describe_triangle_fan_005de080(void *object, void *edx,
                                               void *context) {
  describe_triangle_common(object, edx, context, fan_count_00753bb8);
}

// NR2003_Server.exe 0x005de2a0.
void __fastcall describe_triangle_list_005de2a0(void *object, void *edx,
                                                void *context) {
  describe_triangle_common(object, edx, context, list_count_00753bd0);
}

bool copy_triangle_common(void *object, void *edx, void *destination,
                          void *graph) {
  const bool copied =
      copy_renderer_node_links_005ddd50(object, edx, destination, graph);
  if (!copied)
    return false;
  auto *const src = static_cast<volatile Triangle *>(object);
  auto *const dst = static_cast<volatile Triangle *>(destination);
  dst->count = src->count;
  if (src->indices != nullptr) {
    auto *const allocated =
        static_cast<Word *>(allocate_vertex_indices_005ddcf0(src->count));
    dst->indices = allocated;
    if (allocated == nullptr)
      return false;
    const Word words = (src->count * 4u) / 4u;
    const auto *from = static_cast<const volatile Word *>(src->indices);
    auto *to = static_cast<volatile Word *>(allocated);
    for (Word i = 0; i != words; ++i)
      to[i] = from[i];
  }
  return copied;
}

// NR2003_Server.exe 0x005dde70.
bool __fastcall copy_triangle_strip_data_005dde70(void *object, void *edx,
                                                  void *destination,
                                                  void *graph) {
  return copy_triangle_common(object, edx, destination, graph);
}

// NR2003_Server.exe 0x005de010.
bool __fastcall copy_triangle_fan_data_005de010(void *object, void *edx,
                                                void *destination,
                                                void *graph) {
  return copy_triangle_common(object, edx, destination, graph);
}

// NR2003_Server.exe 0x005de230.
bool __fastcall copy_triangle_list_data_005de230(void *object, void *edx,
                                                 void *destination,
                                                 void *graph) {
  return copy_triangle_common(object, edx, destination, graph);
}

void *clone_triangle_common(void *object, void *graph,
                            void *(__cdecl *factory)(),
                            bool(__fastcall *copy)(void *, void *, void *,
                                                   void *)) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);

  const auto lookup_table = *static_cast<void *const *const *>(graph);
  const auto lookup = reinterpret_cast<LookupFn>(lookup_table[3]);
  if (auto *const existing = lookup(graph, nullptr, object))
    return existing;

  auto *const created = factory();
  if (created == nullptr)
    return nullptr;

  if (!copy(object, nullptr, created, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(created));
    return nullptr;
  }

  const auto insert_table = *static_cast<void *const *const *>(graph);
  const auto insert = reinterpret_cast<InsertFn>(insert_table[2]);
  insert(graph, const_cast<void *>(static_cast<const void *>(insert_table)),
         object, created);
  return created;
}

// NR2003_Server.exe 0x005ddf20.
void *__fastcall clone_triangle_strip_005ddf20(void *object, void *,
                                               void *graph) {
  return clone_triangle_common(object, graph, create_triangle_strip_005d7fd0,
                               copy_triangle_strip_data_005dde70);
}

// NR2003_Server.exe 0x005de0c0.
void *__fastcall clone_triangle_fan_005de0c0(void *object, void *,
                                             void *graph) {
  return clone_triangle_common(object, graph, create_triangle_fan_005d8040,
                               copy_triangle_fan_data_005de010);
}

// NR2003_Server.exe 0x005de2e0.
void *__fastcall clone_triangle_list_005de2e0(void *object, void *,
                                              void *graph) {
  return clone_triangle_common(object, graph, create_triangle_list_005d80b0,
                               copy_triangle_list_data_005de230);
}

// NR2003_Server.exe 0x005dddf0.
void __fastcall visit_triangle_strip_005dddf0(void *object, void *,
                                              void *visitor) {
  using VisitTriangleFn = void(__fastcall *)(void *, void *, const Word *);
  auto *const tri = static_cast<const Triangle *>(object);
  std::int32_t remaining = static_cast<std::int32_t>(tri->count) - 2;
  if (remaining <= 0)
    return;

  const Word *cursor = tri->indices;
  Word second = 1;
  Word third = 2;
  do {
    second = ((second - 1u) ^ 1u) + 1u;
    third = ((third - 1u) ^ 1u) + 1u;
    const Word v0 = cursor[0];
    const Word v2 = cursor[third];
    if (v0 != v2) {
      const Word v1 = cursor[second];
      if (v0 != v1 && v1 != v2) {
        Word scratch[3] = {v0, cursor[second], cursor[third]};
        const auto vtable = *static_cast<void *const *const *>(visitor);
        const auto emit = reinterpret_cast<VisitTriangleFn>(vtable[0]);
        emit(visitor, nullptr, scratch);
      }
    }
    ++cursor;
  } while (--remaining != 0);
}

// NR2003_Server.exe 0x005ddfc0.
void __fastcall visit_triangle_fan_005ddfc0(void *object, void *,
                                            void *visitor) {
  using VisitTriangleFn = void(__fastcall *)(void *, void *, const Word *);
  auto *const tri = static_cast<const Triangle *>(object);
  std::int32_t remaining = static_cast<std::int32_t>(tri->count) - 2;
  if (remaining <= 0)
    return;

  const Word *cursor = tri->indices + 2;
  do {
    const Word *const indices = tri->indices;
    Word scratch[3] = {indices[0], cursor[-1], cursor[0]};
    const auto vtable = *static_cast<void *const *const *>(visitor);
    const auto emit = reinterpret_cast<VisitTriangleFn>(vtable[0]);
    emit(visitor, nullptr, scratch);
    ++cursor;
  } while (--remaining != 0);
}

// NR2003_Server.exe 0x005de160.
void __fastcall visit_triangle_list_005de160(void *object, void *,
                                             void *visitor) {
  using VisitTriangleFn = void(__fastcall *)(void *, void *, const Word *);
  auto *const tri = static_cast<const Triangle *>(object);
  std::int32_t remaining = static_cast<std::int32_t>(tri->count) / 3;
  if (remaining <= 0)
    return;

  const Word *cursor = tri->indices;
  do {
    Word scratch[3] = {cursor[0], cursor[1], cursor[2]};
    const auto vtable = *static_cast<void *const *const *>(visitor);
    const auto emit = reinterpret_cast<VisitTriangleFn>(vtable[0]);
    emit(visitor, nullptr, scratch);
    cursor += 3;
  } while (--remaining != 0);
}

const Methods primitive_table_006f7824{
    archive_renderer_node_base_005e2100,
    renderer_node_base_name_005e3cf0,
    destroy_renderer_node_base_005e3d00,
    describe_renderer_object_005d87d0,
    query_renderer_object_005d87f0,
    reinterpret_cast<decltype(Methods::clone)>(pure_call_006c45d0),
    visit_renderer_node_base_005e3ce0,
};
const Methods triangle_strip_table_006f7840{
    archive_triangle_strip_005e2170, triangle_strip_name_005e3d30,
    destroy_triangle_strip_005e3d40, describe_triangle_strip_005ddee0,
    query_renderer_object_005d87f0,  clone_triangle_strip_005ddf20,
    visit_triangle_strip_005dddf0,
};
const Methods triangle_fan_table_006f785c{
    archive_triangle_fan_005e2210,  triangle_fan_name_005e3d70,
    destroy_triangle_fan_005e3d80,  describe_triangle_fan_005de080,
    query_renderer_object_005d87f0, clone_triangle_fan_005de0c0,
    visit_triangle_fan_005ddfc0,
};
const Methods triangle_list_table_006f7878{
    archive_triangle_list_005e22b0, triangle_list_name_005e3db0,
    destroy_triangle_list_005e3dc0, describe_triangle_list_005de2a0,
    query_renderer_object_005d87f0, clone_triangle_list_005de2e0,
    visit_triangle_list_005de160,
};

void register_triangle_common(const char *name, void *(__cdecl *factory)(),
                              Word home) {
  auto &entry = *reinterpret_cast<Registration *>(
      server_zero_state_00760000 + home);
  entry.name = name;
  entry.factory = factory;
  auto **const head = nr2003::core::LoadingHeadAccess::getHead();
  entry.next = *head;
  *head = reinterpret_cast<PersistentLoadingInfo *>(&entry);
}

// NR2003_Server.exe 0x005d8010.
void __cdecl register_triangle_strip_005d8010() {
  register_triangle_common(strip_registry_00753858,
                           create_triangle_strip_005d7fd0, strip_registration);
}

// NR2003_Server.exe 0x005d8080.
void __cdecl register_triangle_fan_005d8080() {
  register_triangle_common(fan_registry_0075386c, create_triangle_fan_005d8040,
                           fan_registration);
}

// NR2003_Server.exe 0x005d80f0.
void __cdecl register_triangle_list_005d80f0() {
  register_triangle_common(list_registry_00753880, create_triangle_list_005d80b0,
                           list_registration);
}

} // namespace

// NR2003_Server.exe 0x005d8000.
void __cdecl cpp_initializer_005d8000() { register_triangle_strip_005d8010(); }

// NR2003_Server.exe 0x005d8070.
void __cdecl cpp_initializer_005d8070() { register_triangle_fan_005d8080(); }

// NR2003_Server.exe 0x005d80e0.
void __cdecl cpp_initializer_005d80e0() { register_triangle_list_005d80f0(); }

} // namespace nr2003::server
