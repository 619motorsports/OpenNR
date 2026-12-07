#include "../platform/msvc_alias.h"
#include "server_track_model_morph_vertices.h"
#include "graphics/renderer_clone_methods.h"
#include "graphics/server_renderer_vertex_list.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include <cstdint>
#include <cstring>

#pragma runtime_checks("", off)
namespace nr2003::server {
using U = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

extern std::uint8_t server_zero_state_00760000[0x84f000];

char morph_registration_name_007537dc[26] = "MorphVertexListDescriptor";
char lod_morph_registration_name_007537f8[29] = "LodMorphVertexListDescriptor";
char morph_class_name_0075403c[26] = "MorphVertexListDescriptor";
char lod_morph_class_name_007540cc[29] = "LodMorphVertexListDescriptor";
char morph_vertices_format_00753b40[21] = "%snum_vertices = %f\n";
char morph_keyframes_format_00753b58[22] = "%snum_keyframes = %f\n";
char morph_array_dimension_00754058[12] = "array_dim_1";
char morph_row_dimension_00754064[12] = "array_dim_2";
char morph_array_file_00754070[60] =
    "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\src\\gfxnodes.cpp";

namespace {
extern const void *const morph_vertices_table_006f775c[9];
extern const void *const lod_morph_table_006f77b0[9];
extern const void *const morph_visitor_table_006f7780[1];
constexpr U group_ends[] = {0x24, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90};
inline std::int32_t signed_word(U value) {
  return static_cast<std::int32_t>(value);
}
} // namespace

// 005DAC30.
void *__fastcall construct_model_morph_vertices_005dac30(void *object) {
  initialize_vertex_list_005d9b10(object);
  word(object, 0x00) = address(morph_vertices_table_006f775c);
  std::memset(static_cast<unsigned char *>(object) + 0x0c, 0, 0x90 - 0x0c);
  return object;
}

// 005DCF60.
void *__fastcall construct_lod_morph_005dcf60(void *object) {
  construct_model_morph_vertices_005dac30(object);
  word(object, 0x90) = 0;
  word(object, 0x00) = address(lod_morph_table_006f77b0);
  return object;
}

// 005D7DD0.
void *__cdecl create_model_morph_vertices_005d7dd0() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x90) == 0 || !allocation)
    return nullptr;
  void *const object = construct_model_morph_vertices_005dac30(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D7E50.
void *__cdecl create_lod_morph_005d7e50() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, 0x94) == 0 || !allocation)
    return nullptr;
  void *const object = construct_lod_morph_005dcf60(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

__declspec(noinline) void __fastcall
dispose_model_morph_vertices_005dacc0(void *self) {
  const U first_column = word(self, 0x14);
  word(self) = address(morph_vertices_table_006f775c);
  U first = 0x14;
  for (const U end : group_ends) {
    for (U field = first; field != end; field += 4) {
      if (field == 0x14 ? !first_column : !word(self, field))
        continue;
      if (signed_word(word(self, 0x10)) <= 0)
        continue;
      U row = 0;
      do {
        const U row_address = word(pointer(word(self, field)), row * 4u);
        if (row_address)
          _memFree(pointer(row_address));
        ++row;
      } while (signed_word(row) < signed_word(word(self, 0x10)));
    }
    for (U field = first; field != end; field += 4)
      if (const U column = word(self, field))
        _memFree(pointer(column));
    first = end;
  }
  for (U field = 0xc; field != 0x90; field += 4)
    word(self, field) = 0;
  dispose_vertex_list_005d9b80(self);
}

__declspec(noinline) void __fastcall dispose_lod_morph_005dcf80(void *self) {
  const U allocation = word(self, 0x90);
  word(self) = address(lod_morph_table_006f77b0);
  if (allocation)
    _memFree(pointer(allocation));
  word(self, 0x90) = 0;
  dispose_model_morph_vertices_005dacc0(self);
}

const char *__fastcall model_morph_vertices_class_005e39a0(void *) {
  return morph_class_name_0075403c;
}
const char *__fastcall lod_morph_class_005e3c20(void *) {
  return lod_morph_class_name_007540cc;
}

__declspec(noinline) void *__fastcall
delete_model_morph_vertices_005e39b0(void *self, void *, volatile U flags) {
  dispose_model_morph_vertices_005dacc0(self);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && self)
    _memFree(self);
  return self;
}
__declspec(noinline) void *__fastcall
delete_lod_morph_005e3c30(void *self, void *, volatile U flags) {
  dispose_lod_morph_005dcf80(self);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && self)
    _memFree(self);
  return self;
}

namespace {
bool transfer_morph_columns(void *self, Archive *archive, U first, U end) {
  for (U offset = first; offset != end; offset += 4) {
    const U bytes = word(self, 0x10) << 2;
    if (!archive->transferPointerButNotData(
            static_cast<void **>(add(self, offset)), bytes))
      return false;
  }
  if (signed_word(word(self, 0x10)) > 0) {
    U row = 0;
    do {
      for (U offset = first; offset != end; offset += 4) {
        if (const U column = word(self, offset)) {
          const U bytes = word(self, 0xc) << 3;
          if (!archive->transferPointer(
                  static_cast<void **>(add(pointer(column), 4u * row)), bytes))
            return false;
        }
      }
      ++row;
    } while (signed_word(row) < signed_word(word(self, 0x10)));
  }
  return true;
}
} // namespace

// Save the archive, then transfer a version through this call's own stack word.
__declspec(safebuffers) __declspec(noinline) U __fastcall
archive_model_morph_vertices_005e1240(void *self, void *edx,
                                      Archive *volatile incoming) {
  Archive *const archive = incoming;
  if (archive_vertex_list_005e06f0(self, edx, archive) != 1)
    return 0;
  incoming = reinterpret_cast<Archive *>(2);
  if (!archive->transferBytes(const_cast<Archive **>(&incoming), 4))
    return 0;
  if (!word(archive, 5) && address(incoming) != 2)
    return 0;
  if (!archive->transferBytes(add(self, 0xc), 4))
    return 0;
  if (!archive->transferBytes(add(self, 0x10), 4))
    return 0;
  if (signed_word(word(self, 0xc)) > 0x4098)
    return 0;
  U first = 0x14;
  for (const U end : group_ends) {
    if (first != 0x40 || signed_word(address(incoming)) >= 2 ||
        word(archive, 5)) {
      if (!transfer_morph_columns(self, archive, first, end))
        return 0;
    }
    first = end;
  }
  return 1;
}

__declspec(safebuffers) __declspec(noinline) U __fastcall
archive_lod_morph_005e1c80(void *self, void *edx, Archive *volatile incoming) {
  Archive *const archive = incoming;
  if (archive_model_morph_vertices_005e1240(self, edx, archive) != 1)
    return 0;
  incoming = reinterpret_cast<Archive *>(1);
  if (!archive->transferBytes(const_cast<Archive **>(&incoming), 4))
    return 0;
  if (!word(archive, 5) && address(incoming) != 1)
    return 0;
  const U bytes = word(self, 0x10) << 3;
  return archive->transferPointer(static_cast<void **>(add(self, 0x90)),
                                  bytes) != 0;
}

// 00470C70.
U __cdecl allocate_morph_array_00470c70(U bytes, U, const char *, const char *,
                                        U) {
  void *allocation = nullptr;
  return _memAlloc(&allocation, bytes) != 0 ? address(allocation) : 0;
}

// 005E43F0.
U __cdecl copy_morph_rows_005e43f0(void **dest_out, void *source_col,
                                   U row_count, U vertex_count) {
  void *outer_alloc = nullptr;
  auto **const dst_rows =
      _memAlloc(&outer_alloc, row_count * 4u) != 0
          ? static_cast<void **>(outer_alloc)
          : nullptr;
  *dest_out = dst_rows;
  if (!dst_rows)
    return 0;

  auto *const *const src_rows = static_cast<void *const *>(source_col);
  for (std::int32_t row = 0; row < signed_word(row_count); ++row) {
    void *row_alloc = nullptr;
    void *const dst_row =
        _memAlloc(&row_alloc, vertex_count * 8u) != 0 ? row_alloc : nullptr;
    dst_rows[row] = dst_row;
    if (!dst_row)
      return 0;
    if (signed_word(vertex_count) > 0)
      std::memcpy(dst_row, src_rows[row], vertex_count * 8u);
  }
  return 1;
}

// 005DB620.
U __fastcall copy_model_morph_vertices_005db620(void *source, void *edx,
                                                void *dest, void *context) {
  if (!copy_renderer_object_data_005d8800(source, edx, dest, context))
    return 0;
  word(dest, 0x0c) = word(source, 0x0c);
  word(dest, 0x10) = word(source, 0x10);

  bool ok = true;
  for (U col = 0x14; col < 0x40; col += 4) {
    void *const src_col = pointer(word(source, col));
    if (!src_col || !ok)
      continue;
    const U vertex_count = word(source, 0x0c);
    const U row_count = word(source, 0x10);
    U dst_col_addr = 0;
    if (col < 0x24) {
      void *outer_alloc = nullptr;
      dst_col_addr = _memAlloc(&outer_alloc, row_count * 4u) != 0
                         ? address(outer_alloc)
                         : 0;
    } else {
      dst_col_addr = allocate_morph_array_00470c70(
          row_count * 4u, 0x10000, morph_array_dimension_00754058,
          morph_array_file_00754070, 0x48);
    }
    word(dest, col) = dst_col_addr;
    if (!dst_col_addr) {
      ok = false;
      continue;
    }
    auto **const dst_rows = static_cast<void **>(pointer(dst_col_addr));
    auto *const *const src_rows = static_cast<void *const *>(src_col);
    for (std::int32_t row = 0; row < signed_word(row_count); ++row) {
      const U row_addr = allocate_morph_array_00470c70(
          vertex_count * 8u, 0x10000, morph_row_dimension_00754064,
          morph_array_file_00754070, 0x4d);
      dst_rows[row] = pointer(row_addr);
      if (!row_addr) {
        ok = false;
        break;
      }
      if (signed_word(vertex_count) > 0)
        std::memcpy(dst_rows[row], src_rows[row], vertex_count * 8u);
    }
  }

  for (U col = 0x40; col < 0x90; col += 4) {
    void *const src_col = pointer(word(source, col));
    if (!src_col || !ok)
      continue;
    ok = (copy_morph_rows_005e43f0(static_cast<void **>(add(dest, col)),
                                   src_col, word(source, 0x10),
                                   word(source, 0x0c)) &
          0xffu) != 0;
  }
  return ok ? 1 : 0;
}

// 005DCFB0.
U __fastcall copy_lod_morph_005dcfb0(void *source, void *edx, void *dest,
                                     void *context) {
  const std::uint8_t base_status = static_cast<std::uint8_t>(
      copy_model_morph_vertices_005db620(source, edx, dest, context));
  if (!base_status)
    return 0;
  void *const src_lod = pointer(word(source, 0x90));
  if (!src_lod)
    return base_status;

  void *allocation = nullptr;
  const U bytes = word(source, 0x10) << 3u;
  void *const dst_lod =
      _memAlloc(&allocation, bytes) != 0 ? allocation : nullptr;
  word(dest, 0x90) = address(dst_lod);
  if (!dst_lod)
    return 0;
  std::memcpy(dst_lod, pointer(word(source, 0x90)), word(source, 0x10) << 3u);
  return base_status;
}

// 005DC2F0.
void *__fastcall clone_model_morph_vertices_005dc2f0(void *object, void *edx,
                                                     void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_model_morph_vertices_005d7dd0();
  if (!copy)
    return nullptr;
  if ((copy_model_morph_vertices_005db620(object, nullptr, copy, context) & 0xffu) == 0) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

// 005DD030.
void *__fastcall clone_lod_morph_005dd030(void *object, void *edx,
                                          void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_lod_morph_005d7e50();
  if (!copy)
    return nullptr;
  if ((copy_lod_morph_005dcfb0(object, nullptr, copy, context) & 0xffu) == 0) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

// 005DC2A0. Both diagnostics push a single raw count word despite the stock
// "%f" format literals.
void __fastcall describe_model_morph_vertices_005dc2a0(void *object, void *edx,
                                                       void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const indent = static_cast<unsigned char *>(context) + 4;
  renderer_diagnostic_006c70b5(morph_vertices_format_00753b40, indent,
                               word(object, 0x0c));
  renderer_diagnostic_006c70b5(morph_keyframes_format_00753b58, indent,
                               word(object, 0x10));
  end_renderer_description_005d86f0(&scope);
}

// This callback visits only position X/Y/Z. Its source index is the live
// second incoming stack word. EDX:EAX retains the native exit values.
__declspec(safebuffers) __declspec(noinline) std::uint64_t __fastcall
visit_morph_vertices_005db460(void *visitor, void *, U destination_index,
                              volatile U source_home, U, U) {
  auto *target = pointer(word(visitor, 4));
  const U entry_count = word(target, 0x10);
  if (signed_word(entry_count) <= 0)
    return std::uint64_t(entry_count) << 32;
  U source_index = source_home;
  const U dst = destination_index * 8u;
  U row = 0;
  do {
    auto *source = pointer(word(visitor, 8));
    auto *to_column = pointer(word(target, 0x14));
    auto *from_column = pointer(word(source, 0x14));
    auto *to = pointer(word(to_column, row * 4u));
    auto *from = pointer(word(from_column, row * 4u));
    word(to, dst) = word(from, source_index * 8u);
    source_index = source_home;
    word(to, dst + 4u) = word(from, source_index * 8u + 4u);

    source = pointer(word(visitor, 8));
    target = pointer(word(visitor, 4));
    from_column = pointer(word(source, 0x18));
    to_column = pointer(word(target, 0x18));
    from = pointer(word(from_column, row * 4u));
    to = pointer(word(to_column, row * 4u));
    word(to, dst) = word(from, source_index * 8u);
    source_index = source_home;
    word(to, dst + 4u) = word(from, source_index * 8u + 4u);

    source = pointer(word(visitor, 8));
    from_column = pointer(word(source, 0x1c));
    from = pointer(word(from_column, row * 4u));
    target = pointer(word(visitor, 4));
    to_column = pointer(word(target, 0x1c));
    const U lower = word(from, source_index * 8u);
    to = pointer(word(to_column, row * 4u));
    word(to, dst) = lower;
    source_index = source_home;
    word(to, dst + 4u) = word(from, source_index * 8u + 4u);
    target = pointer(word(visitor, 4));
    ++row;
  } while (signed_word(row) < signed_word(word(target, 0x10)));
  return (std::uint64_t(destination_index) << 32) | row;
}

// 005DB510. Deliberately preserves stock's absence of outer-column allocation.
void *__fastcall build_model_morph_vertices_005db510(void *self, void *,
                                                     void *builder) {
  void *const created = create_model_morph_vertices_005d7dd0();
  if (!created)
    return nullptr;

  using CountFn = U(__fastcall *)(void *);
  using VisitBuilderFn = void(__fastcall *)(void *, void *, void *);
  auto *const builder_table = *reinterpret_cast<void ***>(builder);
  word(created, 0x0c) = reinterpret_cast<CountFn>(builder_table[2])(builder);
  word(created, 0x10) = word(self, 0x10);

  constexpr U kRowColumns[] = {0x14, 0x18, 0x1c, 0x24, 0x28, 0x2c};
  for (std::int32_t row = 0; row < signed_word(word(self, 0x10)); ++row) {
    for (const U col : kRowColumns) {
      void *const channel = allocate_vertex_channel_005d9b20(word(created, 0x0c));
      auto **const rows = static_cast<void **>(pointer(word(created, col)));
      rows[row] = channel;
    }
  }

  struct MorphVisitor {
    const void *const *table;
    void *target;
    void *source;
  } visitor{morph_visitor_table_006f7780, created, self};
  auto *const visit_table = *reinterpret_cast<void ***>(builder);
  reinterpret_cast<VisitBuilderFn>(visit_table[3])(builder, visit_table, &visitor);
  return created;
}

U __fastcall morph_vertices_count_005db5e0(void *self) {
  return word(self, 0xc);
}

// 005DB5F0.
void __fastcall morph_vertices_coordinates_005db5f0(void *self, void *,
                                                    U index, float *out) {
  const auto *const x =
      *static_cast<const double *const *>(pointer(word(self, 0x14)));
  out[0] = static_cast<float>(x[index]);
  const auto *const y =
      *static_cast<const double *const *>(pointer(word(self, 0x18)));
  out[1] = static_cast<float>(y[index]);
  const auto *const z =
      *static_cast<const double *const *>(pointer(word(self, 0x1c)));
  out[2] = static_cast<float>(z[index]);
}

namespace {
const void *const morph_vertices_table_006f775c[9] = {
    reinterpret_cast<const void *>(archive_model_morph_vertices_005e1240),
    reinterpret_cast<const void *>(model_morph_vertices_class_005e39a0),
    reinterpret_cast<const void *>(delete_model_morph_vertices_005e39b0),
    reinterpret_cast<const void *>(describe_model_morph_vertices_005dc2a0),
    reinterpret_cast<const void *>(query_renderer_object_005d87f0),
    reinterpret_cast<const void *>(clone_model_morph_vertices_005dc2f0),
    reinterpret_cast<const void *>(build_model_morph_vertices_005db510),
    reinterpret_cast<const void *>(morph_vertices_coordinates_005db5f0),
    reinterpret_cast<const void *>(morph_vertices_count_005db5e0),
};
const void *const lod_morph_table_006f77b0[9] = {
    reinterpret_cast<const void *>(archive_lod_morph_005e1c80),
    reinterpret_cast<const void *>(lod_morph_class_005e3c20),
    reinterpret_cast<const void *>(delete_lod_morph_005e3c30),
    reinterpret_cast<const void *>(describe_model_morph_vertices_005dc2a0),
    reinterpret_cast<const void *>(query_renderer_object_005d87f0),
    reinterpret_cast<const void *>(clone_lod_morph_005dd030),
    reinterpret_cast<const void *>(build_model_morph_vertices_005db510),
    reinterpret_cast<const void *>(morph_vertices_coordinates_005db5f0),
    reinterpret_cast<const void *>(morph_vertices_count_005db5e0),
};
const void *const morph_visitor_table_006f7780[1] = {
    reinterpret_cast<const void *>(visit_morph_vertices_005db460)};
NR_ASSERT_LAYOUT_32((sizeof morph_vertices_table_006f775c == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof lod_morph_table_006f77b0 == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof morph_visitor_table_006f7780 == 4), "");

template <U StockAddress>
PersistentLoadingInfo **
register_morph(const char *name, nr::physics::RtsPersistentFactory factory) {
  auto *record = reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (StockAddress - 0x00760000u));
  record->name = name;
  record->factory = factory;
  auto **head = nr2003::core::LoadingHeadAccess::getHead();
  auto *cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_morph_vertices_005d7e20() {
  return register_morph<0x00f5d92c>(morph_registration_name_007537dc,
                                    create_model_morph_vertices_005d7dd0);
}
__declspec(noinline) PersistentLoadingInfo **__cdecl
register_lod_morph_005d7ea0() {
  return register_morph<0x00f5d908>(lod_morph_registration_name_007537f8,
                                    create_lod_morph_005d7e50);
}

// 005D7E10.
void __cdecl cpp_initializer_005d7e10() {
  register_model_morph_vertices_005d7e20();
}

// 005D7E90.
void __cdecl cpp_initializer_005d7e90() {
  register_lod_morph_005d7ea0();
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
