#include "../platform/msvc_alias.h"
#include "server_renderer_vertex_lists_internal.h"

#include "physics/track_model_descriptor_startup.h"
#include "renderer_clone_methods.h"
#include "runtime/rts.h"
#include "server_renderer_vertex_channels.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl normalize_track_vector_005f6580(float *);

namespace {
using namespace vertex_lists_detail;
using nr::physics::ModelDescriptorRegistration;
using nr2003::core::LoadingHeadAccess;
enum : U { plain_registration = 0x80d3fc, region_registration = 0x80d3b4 };
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorRegistration, next) == 0), "");
NR_ASSERT_LAYOUT_32((plain_registration + sizeof(ModelDescriptorRegistration) <
              sizeof(server_zero_state_00760000)), "");
NR_ASSERT_LAYOUT_32((region_registration + sizeof(ModelDescriptorRegistration) <
              sizeof(server_zero_state_00760000)), "");
char plain_registration_name_007537a0[] = "PlainVertexListDescriptor";
char plain_class_name_00754008[] = "PlainVertexListDescriptor";
char region_registration_name_007537bc[] = "RegionMorphVertexListDescriptor";
char region_class_name_007540ac[] = "RegionMorphVertexListDescriptor";
char plain_count_text_00753b28[] = "%snum_vertices = %d\n";

using ArchiveSlot = U(__fastcall *)(void *, void *, Archive *);
using NameSlot = const char *(__fastcall *)(void *);
using DeleteSlot = void *(__fastcall *)(void *, void *, U);
using DescribeSlot = void(__fastcall *)(void *, void *, void *);
using GraphSlot = void *(__fastcall *)(void *, void *, void *);
using CoordinatesSlot = void(__fastcall *)(void *, void *, U, float *);
using CountSlot = U(__fastcall *)(void *);
using VisitorSlot = void(__fastcall *)(void *, void *, U, U, U, U);
struct Methods {
  ArchiveSlot archive;
  NameSlot name;
  DeleteSlot destroy;
  DescribeSlot describe;
  decltype(&query_renderer_object_005d87f0) query;
  GraphSlot clone;
  GraphSlot build;
  CoordinatesSlot coordinates;
  CountSlot count;
};
NR_ASSERT_LAYOUT_32((sizeof(Methods) == 9 * 4), "");
extern const Methods plain_table_006f7718;
extern const Methods region_table_006f7788;
extern const DeleteSlot plain_secondary_006f7714[1];
extern const DeleteSlot region_secondary_006f7784[1];
extern const VisitorSlot plain_visitor_006f773c[1];
extern const VisitorSlot region_visitor_006f77ac[1];

void free_if_present(U value) {
  if (value)
    _memFree(pointer(value));
}
void __fastcall dispose_plain_vertices_005da580(void *object) {
  const auto first = word(object, 0x74);
  word(object) = address(&plain_table_006f7718);
  word(object, 0xc) = address(plain_secondary_006f7714);
  free_if_present(first);
  for (U offset = 0x78; offset != 0x90; offset += 4)
    free_if_present(word(object, offset));
  for (U offset = 0x70; offset != 0x90; offset += 4)
    word(object, offset) = 0;
  dispose_vertex_channels_005d9bf0(add(object, 0xc));
  dispose_vertex_list_005d9b80(object);
}
void __fastcall dispose_region_morph_005dc3a0(void *object) {
  const auto first = word(object, 0x74);
  word(object) = address(&region_table_006f7788);
  word(object, 0xc) = address(region_secondary_006f7784);
  free_if_present(first);
  for (U offset = 0x78; offset != 0x94; offset += 4)
    free_if_present(word(object, offset));
  const auto records = word(object, 0x98);
  if (records) {
    const auto allocation = records - 4u;
    const auto count = word(pointer(allocation));
    auto cursor = records + count * record_size;
    if (static_cast<std::int32_t>(count - 1u) >= 0) {
      auto remaining = count;
      do {
        cursor -= record_size;
        dispose_region_morph_record_005e3a20(pointer(cursor));
      } while (--remaining);
    }
    free_if_present(allocation);
  }
  for (U offset = 0x74; offset != 0x94; offset += 4)
    word(object, offset) = 0;
  word(object, 0x98) = 0;
  word(object, 0x70) = 0;
  word(object, 0x94) = 0;
  dispose_vertex_channels_005d9bf0(add(object, 0xc));
  dispose_vertex_list_005d9b80(object);
}

// NR2003_Server.exe 0x005da530.
void *__fastcall initialize_plain_vertices_005da530(void *object) {
  initialize_vertex_list_005d9b10(object);
  initialize_vertex_channels_005d9b90(add(object, 0x0c));
  word(object) = address(&plain_table_006f7718);
  for (U offset = 0x70; offset != 0x90; offset += 4)
    word(object, offset) = 0;
  word(object, 0x0c) = address(plain_secondary_006f7714);
  return object;
}

// NR2003_Server.exe 0x005d7cd0.
void *__cdecl create_plain_vertices_005d7cd0() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x90) == 0 || allocation == nullptr)
    return nullptr;
  auto *const object = initialize_plain_vertices_005da530(allocation);
  if (object != nullptr)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// NR2003_Server.exe 0x005e3920.
const char *__fastcall plain_name_005e3920(void *) {
  return plain_class_name_00754008;
}

// NR2003_Server.exe 0x005da830.
U __fastcall plain_count_005da830(void *object) { return word(object, 0x70); }

// NR2003_Server.exe 0x005e3930.
void *__fastcall delete_plain_vertices_005e3930(void *object, void *,
                                                U volatile flags) {
  dispose_plain_vertices_005da580(object);
  if ((*reinterpret_cast<volatile unsigned char *>(&flags) & 1u) && object)
    _memFree(object);
  return object;
}

// NR2003_Server.exe 0x005e4520.
void *__fastcall delete_plain_secondary_005e4520(void *object, void *edx,
                                                 U flags) {
  return delete_plain_vertices_005e3930(
      static_cast<std::uint8_t *>(object) - 0x0c, edx, flags);
}

// NR2003_Server.exe 0x005da840.
void __fastcall plain_coordinates_005da840(void *object, void *,
                                           std::uint32_t index, float *out) {
  const auto *const x = static_cast<const double *>(pointer(word(object, 0x74)));
  const auto *const y = static_cast<const double *>(pointer(word(object, 0x78)));
  const auto *const z = static_cast<const double *>(pointer(word(object, 0x7c)));
  out[0] = static_cast<float>(x[index]);
  out[1] = static_cast<float>(y[index]);
  out[2] = static_cast<float>(z[index]);
}

// NR2003_Server.exe 0x005dc340.
void *__fastcall initialize_region_morph_005dc340(void *object) {
  initialize_vertex_list_005d9b10(object);
  initialize_vertex_channels_005d9b90(add(object, 0x0c));
  word(object) = address(&region_table_006f7788);
  for (U offset = 0x70; offset != 0x9c; offset += 4)
    word(object, offset) = 0;
  word(object, 0x0c) = address(region_secondary_006f7784);
  return object;
}

// NR2003_Server.exe 0x005d7d50.
void *__cdecl create_region_morph_005d7d50() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x9c) == 0 || allocation == nullptr)
    return nullptr;
  auto *const object = initialize_region_morph_005dc340(allocation);
  if (object != nullptr)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// NR2003_Server.exe 0x005e39e0.
const char *__fastcall region_name_005e39e0(void *) {
  return region_class_name_007540ac;
}

// NR2003_Server.exe 0x005dc6c0.
U __fastcall region_count_005dc6c0(void *object) { return word(object, 0x70); }

// NR2003_Server.exe 0x005e39f0.
void *__fastcall delete_region_morph_005e39f0(void *object, void *,
                                              U volatile flags) {
  dispose_region_morph_005dc3a0(object);
  if ((*reinterpret_cast<volatile unsigned char *>(&flags) & 1u) && object)
    _memFree(object);
  return object;
}

// NR2003_Server.exe 0x005e4530.
void *__fastcall delete_region_secondary_005e4530(void *object, void *edx,
                                                  U flags) {
  return delete_region_morph_005e39f0(
      static_cast<std::uint8_t *>(object) - 0x0c, edx, flags);
}

// NR2003_Server.exe 0x005dc6d0.
void __fastcall region_coordinates_005dc6d0(void *object, void *,
                                            std::uint32_t index, float *out) {
  const auto *const x = static_cast<const double *>(pointer(word(object, 0x74)));
  const auto *const y = static_cast<const double *>(pointer(word(object, 0x78)));
  const auto *const z = static_cast<const double *>(pointer(word(object, 0x7c)));
  out[0] = static_cast<float>(x[index]);
  out[1] = static_cast<float>(y[index]);
  out[2] = static_cast<float>(z[index]);
}

// NR2003_Server.exe 0x005da650.
void __fastcall visit_plain_vertices_005da650(void *visitor, void *,
                                              std::uint32_t out_index,
                                              std::uint32_t i0,
                                              std::uint32_t i1,
                                              std::uint32_t i2) {
  auto *const source = pointer(word(visitor, 8));
  const auto *const src_x = static_cast<const double *>(pointer(word(source, 0x74)));
  const auto *const src_y = static_cast<const double *>(pointer(word(source, 0x78)));
  const auto *const src_z = static_cast<const double *>(pointer(word(source, 0x7c)));

  const float p0x = static_cast<float>(src_x[i0]);
  const float p0y = static_cast<float>(src_y[i0]);
  const float p0z = static_cast<float>(src_z[i0]);

  const double x1 = src_x[i1];
  const double y1 = src_y[i1];
  const float p1z = static_cast<float>(src_z[i1]);

  const double x2 = src_x[i2];
  const float p2y = static_cast<float>(src_y[i2]);
  const float p2z = static_cast<float>(src_z[i2]);

  const float e1x = static_cast<float>(x1 - p0x);
  const float e1y = static_cast<float>(y1 - p0y);
  const float e1z = p1z - p0z;

  const float e2x = static_cast<float>(x2 - x1);
  const double e2y = p2y - y1;
  const double e2z = p2z - p1z;

  float normal[3];
  normal[2] = static_cast<float>(e1y * e2x - e2y * e1x);
  normal[0] = static_cast<float>(e2y * e1z - e2z * e1y);
  normal[1] = static_cast<float>(e2z * e1x - e1z * e2x);

  normalize_track_vector_005f6580(normal);

  auto *const dst = pointer(word(visitor, 4));
  static_cast<double *>(pointer(word(dst, 0x74)))[out_index] = p0x;
  static_cast<double *>(pointer(word(dst, 0x78)))[out_index] = p0y;
  static_cast<double *>(pointer(word(dst, 0x7c)))[out_index] = p0z;
  static_cast<double *>(pointer(word(dst, 0x84)))[out_index] = normal[0];
  static_cast<double *>(pointer(word(dst, 0x88)))[out_index] = normal[1];
  static_cast<double *>(pointer(word(dst, 0x8c)))[out_index] = normal[2];
}

// NR2003_Server.exe 0x005dc4d0.
void __fastcall visit_region_morph_005dc4d0(void *visitor, void *, U out_index,
                                            U src_index, U, U) {
  auto *const source = pointer(word(visitor, 8));
  auto *const dst = pointer(word(visitor, 4));
  for (U offset = 0x74; offset <= 0x7c; offset += 4) {
    const auto src_col = word(source, offset);
    const auto dst_col = word(dst, offset);
    word(pointer(dst_col), out_index * 8u) = word(pointer(src_col), src_index * 8u);
    word(pointer(dst_col), out_index * 8u + 4u) =
        word(pointer(src_col), src_index * 8u + 4u);
  }
}

// NR2003_Server.exe 0x005daab0.
void __fastcall describe_plain_vertices_005daab0(void *object, void *edx,
                                                 void *context) {
  void *scope = context;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  const auto count = word(object, 0x70);
  renderer_diagnostic_registers_006c70b5(
      plain_count_text_00753b28, static_cast<const char *>(context) + 4, count);
  end_renderer_description_005d86f0(&scope);
}

// NR2003_Server.exe 0x005dcb90.
void __fastcall describe_region_morph_005dcb90(void *object, void *edx,
                                               void *context) {
  void *scope = context;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  end_renderer_description_005d86f0(&scope);
}

// NR2003_Server.exe 0x005daaf0.
void *__fastcall clone_plain_vertices_005daaf0(void *object, void *,
                                               void *graph) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);

  const auto lookup_table = word(graph);
  const auto lookup =
      reinterpret_cast<LookupFn>(word(pointer(lookup_table), 0x0c));
  if (auto *const existing = lookup(graph, nullptr, object))
    return existing;

  auto *const copy = create_plain_vertices_005d7cd0();
  if (copy == nullptr)
    return nullptr;

  if (!copy_plain_vertices_data_005da870(object, nullptr, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }

  const auto insert_table = word(graph);
  const auto insert =
      reinterpret_cast<InsertFn>(word(pointer(insert_table), 8));
  insert(graph, pointer(insert_table), object, copy);
  return copy;
}

// NR2003_Server.exe 0x005dcf10.
void *__fastcall clone_region_morph_005dcf10(void *object, void *,
                                             void *graph) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);

  const auto lookup_table = word(graph);
  const auto lookup =
      reinterpret_cast<LookupFn>(word(pointer(lookup_table), 0x0c));
  if (auto *const existing = lookup(graph, nullptr, object))
    return existing;

  auto *const copy = create_region_morph_005d7d50();
  if (copy == nullptr)
    return nullptr;

  if (!copy_region_morph_data_005dcbb0(object, nullptr, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }

  const auto insert_table = word(graph);
  const auto insert =
      reinterpret_cast<InsertFn>(word(pointer(insert_table), 8));
  insert(graph, pointer(insert_table), object, copy);
  return copy;
}

// NR2003_Server.exe 0x005da790.
void *__fastcall build_plain_vertices_005da790(void *object, void *,
                                               void *builder) {
  using CountFn = U(__fastcall *)(void *);
  using PopulateFn = void(__fastcall *)(void *, void *, void *);
  struct VisitorContext {
    const VisitorSlot *table;
    void *destination;
    void *source;
  };

  auto *const result = create_plain_vertices_005d7cd0();
  if (result == nullptr)
    return nullptr;

  const auto count_fn =
      reinterpret_cast<CountFn>(word(pointer(word(builder)), 8));
  const U count = count_fn(builder);
  word(result, 0x70) = count;
  word(result, 0x74) = address(allocate_vertex_channel_005d9b20(count));
  word(result, 0x78) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x7c) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x84) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x88) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x8c) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));

  VisitorContext visitor{plain_visitor_006f773c, result, object};
  const auto populate_fn =
      reinterpret_cast<PopulateFn>(word(pointer(word(builder)), 0x0c));
  populate_fn(builder, nullptr, &visitor);
  return result;
}

// NR2003_Server.exe 0x005dc530.
void *__fastcall build_region_morph_005dc530(void *object, void *,
                                             void *builder) {
  using CountFn = U(__fastcall *)(void *);
  using PopulateFn = void(__fastcall *)(void *, void *, void *);
  struct VisitorContext {
    const VisitorSlot *table;
    void *destination;
    void *source;
  };

  auto *const result = create_region_morph_005d7d50();
  if (result == nullptr)
    return nullptr;

  const auto count_fn =
      reinterpret_cast<CountFn>(word(pointer(word(builder)), 8));
  const U count = count_fn(builder);
  word(result, 0x70) = count;
  word(result, 0x74) = address(allocate_vertex_channel_005d9b20(count));
  word(result, 0x78) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x7c) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x84) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x88) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));
  word(result, 0x8c) = address(allocate_vertex_channel_005d9b20(word(result, 0x70)));

  VisitorContext visitor{region_visitor_006f77ac, result, object};
  const auto populate_fn =
      reinterpret_cast<PopulateFn>(word(pointer(word(builder)), 0x0c));
  populate_fn(builder, nullptr, &visitor);

  word(result, 0x94) = 0;
  const U record_count = word(object, 0x94);
  if (!positive(record_count))
    return result;

  void *allocation = nullptr;
  const auto bytes = record_count * record_size + 4u;
  U records = 0;
  if (_memAlloc(&allocation, bytes) != 0 && allocation != nullptr)
    records = initialize_records(allocation, record_count);
  word(result, 0x98) = records;
  if (records == 0 || !positive(word(object, 0x94)))
    return result;

  U byte_offset = 0;
  for (U i = 0;
       static_cast<std::int32_t>(i) < static_cast<std::int32_t>(word(object, 0x94));
       ++i, byte_offset += record_size) {
    if (remap_region_record_005dc700(pointer(word(result, 0x98) + byte_offset),
                                     nullptr,
                                     pointer(word(object, 0x98) + byte_offset),
                                     builder) != 1u) {
      PersistentObject::release(static_cast<PersistentObject *>(result));
      return nullptr;
    }
    word(result, 0x94) = word(result, 0x94) + 1u;
  }
  return result;
}

const DeleteSlot plain_secondary_006f7714[1] = {
    delete_plain_secondary_005e4520};
const DeleteSlot region_secondary_006f7784[1] = {
    delete_region_secondary_005e4530};
const VisitorSlot plain_visitor_006f773c[1] = {visit_plain_vertices_005da650};
const VisitorSlot region_visitor_006f77ac[1] = {visit_region_morph_005dc4d0};
const Methods plain_table_006f7718{
    archive_plain_vertices_005e0d00,
    plain_name_005e3920,
    delete_plain_vertices_005e3930,
    describe_plain_vertices_005daab0,
    query_renderer_object_005d87f0,
    clone_plain_vertices_005daaf0,
    build_plain_vertices_005da790,
    plain_coordinates_005da840,
    plain_count_005da830,
};
const Methods region_table_006f7788{
    archive_region_morph_005e0e60,  region_name_005e39e0,
    delete_region_morph_005e39f0,   describe_region_morph_005dcb90,
    query_renderer_object_005d87f0, clone_region_morph_005dcf10,
    build_region_morph_005dc530,    region_coordinates_005dc6d0,
    region_count_005dc6c0,
};

// NR2003_Server.exe 0x005d7d20.
PersistentLoadingInfo **__cdecl register_plain_vertices_005d7d20() {
  auto &entry = *reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + plain_registration);
  entry.name = plain_registration_name_007537a0;
  entry.factory = create_plain_vertices_005d7cd0;
  auto **const head = LoadingHeadAccess::getHead();
  entry.next = *head;
  *head = reinterpret_cast<PersistentLoadingInfo *>(&entry);
  return head;
}

// NR2003_Server.exe 0x005d7da0.
PersistentLoadingInfo **__cdecl register_region_morph_005d7da0() {
  auto &entry = *reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + region_registration);
  entry.name = region_registration_name_007537bc;
  entry.factory = create_region_morph_005d7d50;
  auto **const head = LoadingHeadAccess::getHead();
  entry.next = *head;
  *head = reinterpret_cast<PersistentLoadingInfo *>(&entry);
  return head;
}

} // namespace

// NR2003_Server.exe 0x005d7d10.
void __cdecl cpp_initializer_005d7d10() { register_plain_vertices_005d7d20(); }

// NR2003_Server.exe 0x005d7d90.
void __cdecl cpp_initializer_005d7d90() { register_region_morph_005d7da0(); }

} // namespace nr2003::server
