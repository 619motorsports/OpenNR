#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "graphics/server_renderer_vertex_channels.h"
#include "graphics/server_renderer_vertex_list.h"
#include "physics/server_track_model_morph_vertices.h"
#include "rts_persistent_fields.h"
#include "runtime/rts.h"
#include "track_model_descriptor_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char state_morph_registration_name_00753818[31] =
    "StateMorphVertexListDescriptor";
char spanning_registration_name_00753838[29] = "SpanningVertexListDescriptor";
char state_morph_class_name_007540ec[31] = "StateMorphVertexListDescriptor";
char spanning_class_name_0075410c[29] = "SpanningVertexListDescriptor";
char spanning_vertex_format_00753b70[21] = "%snum_vertices = %f\n";
char spanning_frame_format_00753b88[23] = "%snum_ref_frames = %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;
using Delete = void *(__fastcall *)(void *, void *, Word);
using Visit = void(__fastcall *)(void *, void *, Word, Word, Word, Word);
struct Methods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  Delete destroy;
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
  void *(__fastcall *build)(void *, void *, void *);
  void(__fastcall *coordinates)(void *, void *, Word, float *);
  Word(__fastcall *count)(void *);
};
struct StateMorphLayout {
  std::uint8_t morph[0x90];
  void *state_words;
};
struct SpanningLayout {
  std::uint8_t vertex_list[0x0c];
  std::uint8_t vertex_channels[0x64];
  Word vertices, frames;
  PersistentObject **children;
  void **columns[8];
};
NR_ASSERT_LAYOUT_32((sizeof(void *) == 4 && sizeof(Methods) == 0x24), "");
NR_ASSERT_LAYOUT_32((offsetof(Methods, destroy) == 8 &&
              offsetof(Methods, build) == 0x18 &&
              offsetof(Methods, count) == 0x20 && sizeof(Delete) == 4 &&
              sizeof(Visit) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(StateMorphLayout) == 0x94 &&
              offsetof(StateMorphLayout, state_words) == 0x90), "");
NR_ASSERT_LAYOUT_32((sizeof(SpanningLayout) == 0x9c &&
              offsetof(SpanningLayout, vertex_channels) == 0x0c &&
              offsetof(SpanningLayout, vertices) == 0x70 &&
              offsetof(SpanningLayout, frames) == 0x74 &&
              offsetof(SpanningLayout, children) == 0x78 &&
              offsetof(SpanningLayout, columns) == 0x7c), "");
extern const Methods state_morph_table_006f77d4, spanning_table_006f77fc;
extern Delete const spanning_embedded_table_006f77f8[1];
extern Visit const spanning_visitor_table_006f7820[1];

void free_spanning_rows(SpanningLayout *layout, std::size_t col_index) {
  if (!layout->columns[col_index])
    return;
  for (Word i = 0; i < layout->frames; ++i) {
    if (void *const row = layout->columns[col_index][i])
      _memFree(row);
  }
}

void free_spanning_vector(void *ptr) {
  if (ptr)
    _memFree(ptr);
}

bool copy_spanning_column(void **&dst_col, void **src_col, Word frames,
                          Word vertices, bool use_array_alloc) {
  void **outer = nullptr;
  if (use_array_alloc) {
    outer = reinterpret_cast<void **>(allocate_morph_array_00470c70(
        frames * 4u, 0x10000, morph_array_dimension_00754058,
        morph_array_file_00754070, 0x48));
  } else {
    void *alloc = nullptr;
    outer = _memAlloc(&alloc, frames * 4u) != 0 ? static_cast<void **>(alloc)
                                                : nullptr;
  }
  dst_col = outer;
  if (!outer)
    return false;

  for (std::int32_t i = 0; i < static_cast<std::int32_t>(frames); ++i) {
    void *const row = reinterpret_cast<void *>(allocate_morph_array_00470c70(
        vertices * 8u, 0x10000, morph_row_dimension_00754064,
        morph_array_file_00754070, 0x4d));
    dst_col[i] = row;
    if (!row)
      return false;
    if (static_cast<std::int32_t>(vertices) > 0)
      std::memcpy(row, src_col[i], vertices * 8u);
  }
  return true;
}
} // namespace

// 005DD080.
void *__fastcall construct_state_morph_005dd080(void *object) {
  construct_model_morph_vertices_005dac30(object);
  auto *const state = static_cast<StateMorphLayout *>(object);
  state->state_words = nullptr;
  *static_cast<const Methods **>(object) = &state_morph_table_006f77d4;
  return object;
}

// 005DD0A0.
void __fastcall dispose_state_morph_005dd0a0(void *object) {
  auto *const state = static_cast<StateMorphLayout *>(object);
  void *const words = state->state_words;
  *static_cast<const Methods **>(object) = &state_morph_table_006f77d4;
  if (words)
    _memFree(words);
  state->state_words = nullptr;
  dispose_model_morph_vertices_005dacc0(object);
}

// 005DD0D0.
Word __fastcall copy_state_morph_005dd0d0(void *source, void *edx, void *dest,
                                          void *context) {
  const std::uint8_t base_status = static_cast<std::uint8_t>(
      copy_model_morph_vertices_005db620(source, edx, dest, context));
  if (!base_status)
    return 0;
  auto *const src = static_cast<const StateMorphLayout *>(source);
  auto *const dst = static_cast<StateMorphLayout *>(dest);
  if (!src->state_words)
    return base_status;

  void *allocation = nullptr;
  const Word bytes = word(source, 0x10) << 3u;
  void *const copied =
      _memAlloc(&allocation, bytes) != 0 ? allocation : nullptr;
  dst->state_words = copied;
  if (!copied)
    return 0;
  std::memcpy(copied, src->state_words, word(source, 0x10) << 3u);
  return base_status;
}

// 005E1CF0.
Word __fastcall archive_state_morph_005e1cf0(void *object, void *edx,
                                             Archive *archive) {
  if (archive_model_morph_vertices_005e1240(object, edx, archive) != 1)
    return 0;
  Word version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  if (word(archive, 5) == 0 && version != 1)
    return 0;
  auto *const state = static_cast<StateMorphLayout *>(object);
  return archive->transferPointer(&state->state_words,
                                  word(object, 0x10) << 3u) != 0;
}

const char *__fastcall state_morph_class_005e3c60(void *) {
  return state_morph_class_name_007540ec;
}
const char *__fastcall spanning_class_005e3ca0(void *) {
  return spanning_class_name_0075410c;
}

void *__fastcall construct_spanning_005dd1a0(void *);
void __fastcall dispose_spanning_005dd200(void *);
Word __fastcall copy_spanning_005dd6f0(void *, void *, void *, void *);

// 005D7ED0.
void *__cdecl create_state_morph_005d7ed0() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(StateMorphLayout)) == 0 || !allocation)
    return nullptr;
  void *const object = construct_state_morph_005dd080(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005D7F50.
void *__cdecl create_spanning_005d7f50() {
  void *allocation = nullptr;
  if (_memAlloc(&allocation, sizeof(SpanningLayout)) == 0 || !allocation)
    return nullptr;
  void *const object = construct_spanning_005dd1a0(allocation);
  if (object)
    word(object, 4) = word(object, 4) + 1u;
  return object;
}

// 005E3C70.
void *__fastcall delete_state_morph_005e3c70(void *object, void *, Word flags) {
  dispose_state_morph_005dd0a0(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// 005E3CB0.
void *__fastcall delete_spanning_005e3cb0(void *object, void *, Word flags) {
  dispose_spanning_005dd200(object);
  if ((flags & 1u) && object)
    _memFree(object);
  return object;
}

// 005E4540.
void *__fastcall delete_spanning_embedded_005e4540(void *embedded, void *edx,
                                                   Word flags) {
  return delete_spanning_005e3cb0(
      static_cast<unsigned char *>(embedded) - 0x0c, edx, flags);
}

// 005DD150.
void *__fastcall clone_state_morph_005dd150(void *object, void *edx,
                                            void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_state_morph_005d7ed0();
  if (!copy)
    return nullptr;
  if ((copy_state_morph_005dd0d0(object, nullptr, copy, context) & 0xffu) == 0) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

// 005DDC80.
void *__fastcall clone_spanning_005ddc80(void *object, void *edx,
                                         void *context) {
  using LookupFn = void *(__fastcall *)(void *, void *, void *);
  using InsertFn = void(__fastcall *)(void *, void *, void *, void *);
  auto *const table = *reinterpret_cast<void ***>(context);
  if (void *const existing = reinterpret_cast<LookupFn>(table[3])(context, edx, object))
    return existing;
  void *const copy = create_spanning_005d7f50();
  if (!copy)
    return nullptr;
  if ((copy_spanning_005dd6f0(object, nullptr, copy, context) & 0xffu) == 0) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  auto *const insert_table = *reinterpret_cast<void ***>(context);
  reinterpret_cast<InsertFn>(insert_table[2])(context, insert_table, object, copy);
  return copy;
}

// 005DD1A0.
void *__fastcall construct_spanning_005dd1a0(void *object) {
  initialize_vertex_list_005d9b10(object);
  auto *const layout = static_cast<SpanningLayout *>(object);
  initialize_vertex_channels_005d9b90(layout->vertex_channels);
  *static_cast<const Methods **>(object) = &spanning_table_006f77fc;
  layout->vertices = 0;
  layout->frames = 0;
  layout->children = nullptr;
  std::memset(layout->columns, 0, sizeof(layout->columns));
  *reinterpret_cast<const Delete **>(layout->vertex_channels) =
      spanning_embedded_table_006f77f8;
  return object;
}

// 005DD200.
void __fastcall dispose_spanning_005dd200(void *object) {
  auto *const layout = static_cast<SpanningLayout *>(object);
  auto *const initial_children = layout->children;
  *static_cast<const Methods **>(object) = &spanning_table_006f77fc;
  *reinterpret_cast<const Delete **>(layout->vertex_channels) =
      spanning_embedded_table_006f77f8;
  if (initial_children) {
    for (Word i = 0; i < layout->frames; ++i)
      PersistentObject::release(layout->children[i]);
  }
  free_spanning_vector(layout->children);

  free_spanning_rows(layout, 0);
  free_spanning_vector(layout->columns[0]);

  for (std::size_t col = 1; col <= 4; ++col)
    free_spanning_rows(layout, col);
  for (std::size_t col = 1; col <= 4; ++col)
    free_spanning_vector(layout->columns[col]);

  for (std::size_t col = 5; col <= 7; ++col)
    free_spanning_rows(layout, col);
  for (std::size_t col = 5; col <= 7; ++col)
    free_spanning_vector(layout->columns[col]);

  layout->vertices = 0;
  layout->frames = 0;
  layout->children = nullptr;
  std::memset(layout->columns, 0, sizeof(layout->columns));
  dispose_vertex_channels_005d9bf0(layout->vertex_channels);
  dispose_vertex_list_005d9b80(object);
}

// 005DD4A0.
void __fastcall visit_spanning_005dd4a0(void *visitor, void *, Word dst_index,
                                        Word src_index, Word, Word) {
  struct SpanningVisitor {
    const Visit *table;
    SpanningLayout *target;
    const SpanningLayout *source;
  };
  auto *const v = static_cast<SpanningVisitor *>(visitor);
  for (Word frame = 0; frame < v->target->frames; ++frame) {
    for (std::size_t col = 1; col <= 3; ++col) {
      auto *const dst_row =
          static_cast<std::uint64_t *>(v->target->columns[col][frame]);
      const auto *const src_row =
          static_cast<const std::uint64_t *>(v->source->columns[col][frame]);
      dst_row[dst_index] = src_row[src_index];
    }
  }
}

// 005DD570.
void __fastcall spanning_coordinates_005dd570(void *object, void *, Word index,
                                              float *out) {
  const auto *const layout = static_cast<const SpanningLayout *>(object);
  const auto *const x = static_cast<const double *>(layout->columns[1][0]);
  out[0] = static_cast<float>(x[index]);
  const auto *const y = static_cast<const double *>(layout->columns[2][0]);
  out[1] = static_cast<float>(y[index]);
  const auto *const z = static_cast<const double *>(layout->columns[3][0]);
  out[2] = static_cast<float>(z[index]);
}

// 005DD5B0.
void *__fastcall build_spanning_005dd5b0(void *object, void *, void *builder) {
  void *const created = create_spanning_005d7f50();
  if (!created)
    return nullptr;

  auto *const src = static_cast<const SpanningLayout *>(object);
  auto *const dst = static_cast<SpanningLayout *>(created);
  using CountFn = Word(__fastcall *)(void *);
  using ShareFn = void *(__fastcall *)(void *);
  using VisitBuilderFn = void(__fastcall *)(void *, void *, void *);

  auto *const builder_table = *reinterpret_cast<void ***>(builder);
  dst->vertices = reinterpret_cast<CountFn>(builder_table[2])(builder);
  dst->frames = src->frames;

  if (src->children) {
    void *child_alloc = nullptr;
    dst->children = _memAlloc(&child_alloc, src->frames * 4u) != 0
                        ? static_cast<PersistentObject **>(child_alloc)
                        : nullptr;
    if (dst->children) {
      for (Word i = 0; i < src->frames; ++i) {
        void *const child = src->children[i];
        auto *const child_table = *reinterpret_cast<void ***>(child);
        void *const shared = reinterpret_cast<ShareFn>(child_table[6])(child);
        dst->children[i] = static_cast<PersistentObject *>(shared);
        if (!dst->children[i])
          break;
      }
    }
  }

  // Stock stores through the current outer vectors without allocating them.
  constexpr std::size_t kFrameCols[] = {1, 2, 3, 5, 6, 7};
  for (Word frame = 0; frame < src->frames; ++frame) {
    for (const std::size_t col : kFrameCols)
      dst->columns[col][frame] = allocate_vertex_channel_005d9b20(dst->vertices);
  }

  struct SpanningVisitor {
    const Visit *table;
    void *target;
    void *source;
  } visitor{spanning_visitor_table_006f7820, created, object};
  auto *const visit_table = *reinterpret_cast<void ***>(builder);
  reinterpret_cast<VisitBuilderFn>(visit_table[3])(builder, visit_table, &visitor);
  return created;
}

// 005DD6E0.
Word __fastcall spanning_count_005dd6e0(void *object) {
  return static_cast<const SpanningLayout *>(object)->vertices;
}

// 005DDBF0. Both diagnostics push a single raw count word despite the stock
// "%f" format literals.
void __fastcall describe_spanning_005ddbf0(void *object, void *edx,
                                           void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  const auto *const layout = static_cast<const SpanningLayout *>(object);
  auto *const indent = static_cast<unsigned char *>(context) + 4;
  renderer_diagnostic_006c70b5(spanning_vertex_format_00753b70, indent,
                               layout->vertices);
  renderer_diagnostic_006c70b5(spanning_frame_format_00753b88, indent,
                               layout->frames);
  end_renderer_description_005d86f0(&scope);
}

// 005DDC40.
Word __fastcall query_spanning_005ddc40(void *object, void *edx,
                                        void *visitor) {
  using VisitFn = Word(__fastcall *)(void *, void *, void *);
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  if (const Word hit = reinterpret_cast<VisitFn>(visitor_table[2])(visitor, edx, object))
    return hit;
  const auto *const layout = static_cast<const SpanningLayout *>(object);
  for (Word i = 0; i < layout->frames; ++i) {
    void *const child = layout->children[i];
    if (!child)
      continue;
    auto *const child_table = *reinterpret_cast<void ***>(child);
    if (const Word hit = reinterpret_cast<VisitFn>(child_table[4])(child, child_table, visitor))
      return hit;
  }
  return 0;
}

// 005DD6F0.
Word __fastcall copy_spanning_005dd6f0(void *source, void *edx, void *dest,
                                       void *context) {
  if (!copy_renderer_object_data_005d8800(source, edx, dest, context))
    return 0;
  auto *const src = static_cast<const SpanningLayout *>(source);
  auto *const dst = static_cast<SpanningLayout *>(dest);
  dst->vertices = src->vertices;
  dst->frames = src->frames;

  bool ok = true;
  if (src->children) {
    void *child_alloc = nullptr;
    dst->children = _memAlloc(&child_alloc, src->frames * 4u) != 0
                        ? static_cast<PersistentObject **>(child_alloc)
                        : nullptr;
    if (!dst->children) {
      ok = false;
    } else {
      using CloneFn = void *(__fastcall *)(void *, void *, void *);
      for (Word i = 0; i < src->frames; ++i) {
        void *const child = src->children[i];
        auto *const table = *reinterpret_cast<void ***>(child);
        void *const cloned = reinterpret_cast<CloneFn>(table[5])(child, table, context);
        dst->children[i] = static_cast<PersistentObject *>(cloned);
        if (!dst->children[i]) {
          ok = false;
          break;
        }
      }
    }
  }

  for (std::size_t col = 0; col < 4; ++col) {
    if (src->columns[col] && ok) {
      ok = copy_spanning_column(dst->columns[col], src->columns[col],
                                src->frames, src->vertices, col >= 2);
    }
  }

  for (std::size_t col = 4; col < 8; ++col) {
    if (src->columns[col] && ok) {
      ok = (copy_morph_rows_005e43f0(reinterpret_cast<void **>(&dst->columns[col]),
                                     src->columns[col], src->frames,
                                     src->vertices) &
            0xffu) != 0;
    }
  }

  return ok ? 1 : 0;
}

// 005E1D60.
Word __fastcall archive_spanning_005e1d60(void *object, void *edx,
                                          Archive *archive) {
  if (archive_vertex_list_005e06f0(object, edx, archive) != 1)
    return 0;
  Word version = 1;
  if (!archive->transferBytes(&version, 4))
    return 0;
  if (word(archive, 5) == 0 && version != 1)
    return 0;

  auto *const layout = static_cast<SpanningLayout *>(object);
  if (!archive->transferBytes(&layout->vertices, 4))
    return 0;
  if (!archive->transferBytes(&layout->frames, 4))
    return 0;
  if (layout->vertices > 0x4098u)
    return 0;

  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(&layout->children), layout->frames << 2u))
    return 0;
  if (layout->children) {
    for (Word i = 0; i < layout->frames; ++i) {
      if (!archive->transferPersistentObject(layout->children + i))
        return 0;
    }
  }

  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(&layout->columns[0]), layout->frames << 2u))
    return 0;
  if (layout->columns[0]) {
    for (Word i = 0; i < layout->frames; ++i) {
      if (!archive->transferPointer(&layout->columns[0][i],
                                    layout->vertices << 3u))
        return 0;
    }
  }

  for (std::size_t col = 1; col <= 4; ++col) {
    if (!archive->transferPointerButNotData(
            reinterpret_cast<void **>(&layout->columns[col]),
            layout->frames << 2u))
      return 0;
  }
  for (Word i = 0; i < layout->frames; ++i) {
    for (std::size_t col = 1; col <= 4; ++col) {
      if (layout->columns[col] &&
          !archive->transferPointer(&layout->columns[col][i],
                                    layout->vertices << 3u))
        return 0;
    }
  }

  for (std::size_t col = 5; col <= 7; ++col) {
    if (!archive->transferPointerButNotData(
            reinterpret_cast<void **>(&layout->columns[col]),
            layout->frames << 2u))
      return 0;
  }
  for (Word i = 0; i < layout->frames; ++i) {
    for (std::size_t col = 5; col <= 7; ++col) {
      if (layout->columns[col] &&
          !archive->transferPointer(&layout->columns[col][i],
                                    layout->vertices << 3u))
        return 0;
    }
  }

  return archive_vertex_channels_005e0750(layout->vertex_channels, nullptr,
                                          archive, layout->vertices) == 1;
}

namespace {
const Methods state_morph_table_006f77d4{
    archive_state_morph_005e1cf0,        state_morph_class_005e3c60,
    delete_state_morph_005e3c70,         describe_model_morph_vertices_005dc2a0,
    query_renderer_object_005d87f0,      clone_state_morph_005dd150,
    build_model_morph_vertices_005db510, morph_vertices_coordinates_005db5f0,
    morph_vertices_count_005db5e0,
};
Delete const spanning_embedded_table_006f77f8[1]{
    delete_spanning_embedded_005e4540};
const Methods spanning_table_006f77fc{
    archive_spanning_005e1d60, spanning_class_005e3ca0,
    delete_spanning_005e3cb0,  describe_spanning_005ddbf0,
    query_spanning_005ddc40,   clone_spanning_005ddc80,
    build_spanning_005dd5b0,   spanning_coordinates_005dd570,
    spanning_count_005dd6e0,
};
Visit const spanning_visitor_table_006f7820[1]{visit_spanning_005dd4a0};
NR_ASSERT_LAYOUT_32((sizeof(state_morph_table_006f77d4) == 0x24 &&
              sizeof(spanning_table_006f77fc) == 0x24 &&
              sizeof(spanning_embedded_table_006f77f8) == 4 &&
              sizeof(spanning_visitor_table_006f7820) == 4), "");

template <Word Address>
__forceinline PersistentLoadingInfo **
publish_descriptor(const char *name,
                   nr::physics::RtsPersistentFactory factory) {
  using nr::physics::ModelDescriptorRegistration;
  constexpr Word offset = Address - 0x00760000u;
  static_assert(Address >= 0x00760000u && (Address & 3u) == 0);
  NR_ASSERT_LAYOUT_32((offset <= sizeof(server_zero_state_00760000) -
                              sizeof(ModelDescriptorRegistration)), "");
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + offset);
  record->name = name;
  record->factory = factory;
  auto *const head = core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_state_morph_005d7f20() {
  return publish_descriptor<0x00f6d408u>(state_morph_registration_name_00753818,
                                         create_state_morph_005d7ed0);
}
__declspec(noinline) PersistentLoadingInfo **__cdecl
register_spanning_005d7fa0() {
  return publish_descriptor<0x00f5d968u>(spanning_registration_name_00753838,
                                         create_spanning_005d7f50);
}

// 005D7F10.
void __cdecl cpp_initializer_005d7f10() {
  register_state_morph_005d7f20();
}

// 005D7F90.
void __cdecl cpp_initializer_005d7f90() {
  register_spanning_005d7fa0();
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
