#include "../platform/msvc_alias.h"
#include "physics/track_model_descriptor_startup.h"
#include "renderer_clone_methods.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "renderer_triangle_base_server.h"
extern "C" std::int32_t __cdecl server_bgcar_alloc_005cf7f4(
    void **memory, std::uint32_t bytes);
#define BC_CREATE create_bicubic_patch_005d8120
#define BC_CTOR initialize_bicubic_patch_005de330
#define BC_DISPOSE dispose_bicubic_patch_005de350
#define BC_COPY copy_bicubic_patch_data_005de360
#define BC_CLONE clone_bicubic_patch_005de3e0
#define BC_ARCHIVE archive_bicubic_patch_005e23f0
#define BC_ARCHIVE_FIRST archive_bicubic_words_005e2350
#define BC_ARCHIVE_PAIR archive_bicubic_pair_005e2370
#define BC_ARCHIVE_TAIL archive_bicubic_tail_005e23b0
#define BC_NAME bicubic_patch_name_005e3df0
#define BC_DELETE destroy_bicubic_patch_005e3e00
#define BC_REGISTER register_bicubic_patch_005d8170
#define BC_TABLE bicubic_patch_table_006f7894
#define BC_REG_NAME bicubic_patch_registration_name_00753894
#define BC_METHOD_NAME bicubic_patch_method_name_00754184
#define BC_BASE_CTOR initialize_renderer_node_base_005ddcd0
#define BC_BASE_DISPOSE dispose_renderer_node_base_005ddd20
#define BC_BASE_COPY copy_renderer_node_links_005ddd50
#define BC_BASE_ARCHIVE archive_renderer_node_base_005e2100
#define BC_BASE_DESCRIBE describe_renderer_object_005d87d0
#define BC_BASE_QUERY query_renderer_object_005d87f0
#define BC_BASE_VISIT visit_renderer_node_base_005e3ce0
#define BC_ARENA server_zero_state_00760000
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
enum : unsigned {
  bicubic_record_offset = 0x00f6d444u - 0x00760000u,
  geometry_record_offset = 0x00f6d3f0u - 0x00760000u,
};
#else
#define BC_CREATE create_bicubic_patch_005d8610
#define BC_CTOR initialize_bicubic_patch_005de820
#define BC_DISPOSE dispose_bicubic_patch_005de840
#define BC_COPY copy_bicubic_patch_data_005de850
#define BC_CLONE clone_bicubic_patch_005de8d0
#define BC_ARCHIVE archive_bicubic_patch_005e28e0
#define BC_ARCHIVE_FIRST archive_bicubic_words_005e2840
#define BC_ARCHIVE_PAIR archive_bicubic_pair_005e2860
#define BC_ARCHIVE_TAIL archive_bicubic_tail_005e28a0
#define BC_NAME bicubic_patch_name_005e42e0
#define BC_DELETE destroy_bicubic_patch_005e42f0
#define BC_REGISTER register_bicubic_patch_005d8660
#define BC_TABLE bicubic_patch_table_006f8894
#define BC_REG_NAME bicubic_patch_registration_name_0075482c
#define BC_METHOD_NAME bicubic_patch_method_name_0075511c
#define BC_BASE_CTOR initialize_renderer_node_base_005de1c0
#define BC_BASE_DISPOSE dispose_renderer_node_base_005de210
#define BC_BASE_COPY copy_renderer_node_links_005de240
#define BC_BASE_ARCHIVE archive_renderer_node_base_005e25f0
#define BC_BASE_DESCRIBE describe_renderer_object_005d8cc0
#define BC_BASE_QUERY query_renderer_object_005d8ce0
#define BC_BASE_VISIT renderer_node_base_visit_005e41d0
#define BC_ARENA nr2003::core::main_zero_state_00761000
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr2003::menus {
enum : unsigned { bicubic_record_offset = 0x00f6e3d4u - 0x00761000u };
#endif

using Word = std::uint32_t;
struct ModelDescriptorMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
struct BiCubicPatchMethods {
  ModelDescriptorMethods primary;
  void(__fastcall *visit)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(ModelDescriptorMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorMethods, name) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorMethods, query) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(ModelDescriptorMethods, clone) == 0x14), "");
NR_ASSERT_LAYOUT_32((sizeof(BiCubicPatchMethods) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(BiCubicPatchMethods, visit) == 0x18), "");
NR_ASSERT_LAYOUT_32((bicubic_record_offset +
                  sizeof(nr::physics::ModelDescriptorRegistration) <=
              sizeof(BC_ARENA)), "");

alignas(4) char BC_REG_NAME[24] = "BiCubicPatchDescriptor";
alignas(4) char BC_METHOD_NAME[24] = "BiCubicPatchDescriptor";
extern const BiCubicPatchMethods BC_TABLE;

// Main 005DE820 / Server 005DE330.
void *__fastcall BC_CTOR(void *object) {
  BC_BASE_CTOR(object);
  *static_cast<const BiCubicPatchMethods **>(object) = &BC_TABLE;
  return object;
}

// Main 005DE840 / Server 005DE350.
void __fastcall BC_DISPOSE(void *object) {
  *static_cast<const BiCubicPatchMethods **>(object) = &BC_TABLE;
  BC_BASE_DISPOSE(object);
}

// Main 005D8610 / Server 005D8120.
void *__cdecl BC_CREATE() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, 0x80u)) != 0 &&
      allocation != nullptr) {
    void *const patch = BC_CTOR(allocation);
    if (patch != nullptr) {
      ++*reinterpret_cast<Word *>(static_cast<std::uint8_t *>(patch) + 4);
    }
    return patch;
  }
  return nullptr;
}

// Main 005DE850 / Server 005DE360.
// Forward-copy the raw object representation without floating-point loads.
bool __fastcall BC_COPY(void *source, void *edx, void *destination,
                        void *graph) {
  if (!BC_BASE_COPY(source, edx, destination, graph)) {
    return false;
  }
  std::memcpy(static_cast<std::uint8_t *>(destination) + 0x10,
              static_cast<const std::uint8_t *>(source) + 0x10, 0x70);
  return true;
}

// Main 005DE8D0 / Server 005DE3E0.
void *__fastcall BC_CLONE(void *object, void *, void *graph) {
  using Lookup = void *(__thiscall *)(void *, void *);
  using Insert = void(__thiscall *)(void *, void *, void *);
  const auto lookup_table = *static_cast<void ***>(graph);
  if (void *const existing =
          reinterpret_cast<Lookup>(lookup_table[3])(graph, object)) {
    return existing;
  }
  void *const copy = BC_CREATE();
  if (copy == nullptr) {
    return nullptr;
  }
  if (!BC_COPY(object, nullptr, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto insert_table = *static_cast<void ***>(graph);
  reinterpret_cast<Insert>(insert_table[2])(graph, object, copy);
  return copy;
}

// Main 005E2840 / Server 005E2350.
Word __fastcall BC_ARCHIVE_FIRST(void *object, void *, Archive *archive,
                                 Word *) {
  return archive->transferBytes(static_cast<std::uint8_t *>(object) + 0x10,
                                0x40) != 0
             ? 1u
             : 0u;
}

// Main 005E2860 / Server 005E2370.
Word __fastcall BC_ARCHIVE_PAIR(void *object, void *, Archive *archive,
                                Word *) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  if (!archive->transferBytes(bytes + 0x50, 8)) {
    return 0;
  }
  return archive->transferBytes(bytes + 0x58, 8) != 0 ? 1u : 0u;
}

// Main 005E28A0 / Server 005E23B0.
Word __fastcall BC_ARCHIVE_TAIL(void *object, void *, Archive *archive,
                                Word *) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  if (!archive->transferBytes(bytes + 0x60, 0x10)) {
    return 0;
  }
  return archive->transferBytes(bytes + 0x70, 0x10) != 0 ? 1u : 0u;
}

// Main 005E28E0 / Server 005E23F0.
Word __fastcall BC_ARCHIVE(void *object, void *edx, Archive *archive) {
  if (!BC_BASE_ARCHIVE(object, edx, archive)) {
    return 0;
  }
  Word version = 1;
  if (!archive->transferBytes(&version, 4)) {
    return 0;
  }
  const auto mode = *reinterpret_cast<const Word *>(
      reinterpret_cast<const std::uint8_t *>(archive) + 5);
  if (mode == 0 && version != 1) {
    return 0;
  }
  if (!BC_ARCHIVE_FIRST(object, nullptr, archive, &version)) {
    return 0;
  }
  if (!BC_ARCHIVE_PAIR(object, nullptr, archive, &version)) {
    return 0;
  }
  return BC_ARCHIVE_TAIL(object, nullptr, archive, &version) != 0 ? 1u : 0u;
}

// Main 005E42E0 / Server 005E3DF0.
const char *__fastcall BC_NAME(void *) { return BC_METHOD_NAME; }

// Main 005E42F0 / Server 005E3E00.
void *__fastcall BC_DELETE(void *object, void *, Word flags) {
  BC_DISPOSE(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

const BiCubicPatchMethods BC_TABLE{
    {BC_ARCHIVE, BC_NAME, BC_DELETE, BC_BASE_DESCRIBE, BC_BASE_QUERY, BC_CLONE},
    BC_BASE_VISIT,
};

// Main 005D8660 / Server 005D8170.
PersistentLoadingInfo **__cdecl BC_REGISTER() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          BC_ARENA + bicubic_record_offset);
  record->name = BC_REG_NAME;
  record->factory = BC_CREATE;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = *head;
  *head = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Server 005D8160.
void __cdecl cpp_initializer_005d8160() { BC_REGISTER(); }

NR_ASSERT_LAYOUT_32((geometry_record_offset +
                  sizeof(nr::physics::ModelDescriptorRegistration) <=
              sizeof(BC_ARENA)), "");
alignas(4) char geometry_registration_name_007538ac[20] = "GeometryDescriptor";
alignas(4) char geometry_method_name_0075419c[20] = "GeometryDescriptor";
extern const ModelDescriptorMethods geometry_table_006f78b0;

// Server 005DE430.
void *__fastcall initialize_geometry_005de430(void *object) {
  initialize_renderer_object_005d8710(object);
  auto *const words = static_cast<Word *>(object);
  *static_cast<const ModelDescriptorMethods **>(object) =
      &geometry_table_006f78b0;
  words[3] = 0;
  words[4] = 0;
  return object;
}

// Server 005DE450.
void __fastcall dispose_geometry_005de450(void *object) {
  auto *const slots = static_cast<PersistentObject **>(object);
  PersistentObject *const first = slots[3];
  *static_cast<const ModelDescriptorMethods **>(object) =
      &geometry_table_006f78b0;
  PersistentObject::release(first);
  PersistentObject::release(slots[4]);
  slots[3] = nullptr;
  slots[4] = nullptr;
  dispose_renderer_object_005d8730(object);
}

// Server 005D81A0.
void *__cdecl create_geometry_005d81a0() {
  void *allocation = nullptr;
  if (server_bgcar_alloc_005cf7f4(&allocation, 0x14u) != 0 &&
      allocation != nullptr) {
    void *const geometry = initialize_geometry_005de430(allocation);
    if (geometry != nullptr) {
      ++*reinterpret_cast<Word *>(static_cast<std::uint8_t *>(geometry) + 4);
    }
    return geometry;
  }
  return nullptr;
}

// Server 005DE480.
bool __fastcall copy_geometry_data_005de480(void *source, void *edx,
                                            void *destination, void *graph) {
  bool ok = copy_renderer_object_data_005d8800(source, edx, destination, graph);
  if (!ok) {
    return false;
  }
  auto *const input_slots = static_cast<void *const *>(source);
  auto *const output_slots = static_cast<void **>(destination);
  using CloneChild = void *(__thiscall *)(void *, void *);
  if (input_slots[3] != nullptr) {
    const auto table = *static_cast<void ***>(input_slots[3]);
    output_slots[3] =
        reinterpret_cast<CloneChild>(table[5])(input_slots[3], graph);
    if (output_slots[3] == nullptr) {
      ok = false;
    }
  }
  if (input_slots[4] != nullptr && ok) {
    const auto table = *static_cast<void ***>(input_slots[4]);
    output_slots[4] =
        reinterpret_cast<CloneChild>(table[5])(input_slots[4], graph);
    if (output_slots[4] == nullptr) {
      ok = false;
    }
  }
  return ok;
}

// Server 005DE4E0.
void __fastcall describe_geometry_005de4e0(void *object, void *edx,
                                           void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  auto *const slots = static_cast<void *const *>(object);
  using DescribeChild = void(__thiscall *)(void *, void *);
  if (slots[3] != nullptr) {
    const auto table = *static_cast<void ***>(slots[3]);
    reinterpret_cast<DescribeChild>(table[3])(slots[3], context);
  }
  for (void *node = slots[4]; node != nullptr;
       node = static_cast<void *const *>(node)[3]) {
    const auto table = *static_cast<void ***>(node);
    reinterpret_cast<DescribeChild>(table[3])(node, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// Server 005DE530.
Word __fastcall query_geometry_005de530(void *object, void *, void *graph) {
  using Query = Word(__thiscall *)(void *, void *);
  const auto graph_table = *static_cast<void ***>(graph);
  Word result = reinterpret_cast<Query>(graph_table[2])(graph, object);
  if (result != 0) {
    return result;
  }
  auto *const slots = static_cast<void *const *>(object);
  if (slots[3] != nullptr) {
    const auto table = *static_cast<void ***>(slots[3]);
    result = reinterpret_cast<Query>(table[4])(slots[3], graph);
    if (result != 0) {
      return result;
    }
  }
  for (void *node = slots[4]; node != nullptr && result == 0;
       node = static_cast<void *const *>(node)[3]) {
    const auto table = *static_cast<void ***>(node);
    result = reinterpret_cast<Query>(table[4])(node, graph);
  }
  return result;
}

// Server 005DE580.
void *__fastcall clone_geometry_005de580(void *object, void *, void *graph) {
  using Lookup = void *(__thiscall *)(void *, void *);
  using Insert = void(__thiscall *)(void *, void *, void *);
  const auto lookup_table = *static_cast<void ***>(graph);
  if (void *const existing =
          reinterpret_cast<Lookup>(lookup_table[3])(graph, object)) {
    return existing;
  }
  void *const copy = create_geometry_005d81a0();
  if (copy == nullptr) {
    return nullptr;
  }
  if (!copy_geometry_data_005de480(object, nullptr, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto insert_table = *static_cast<void ***>(graph);
  reinterpret_cast<Insert>(insert_table[2])(graph, object, copy);
  return copy;
}

// Server 005E2470.
Word __fastcall archive_geometry_005e2470(void *object, void *edx,
                                          Archive *archive) {
  if (archive_renderer_object_005dfe10(object, edx, archive) != 1) {
    return 0;
  }
  Word version = 1;
  if (!archive->transferBytes(&version, 4)) {
    return 0;
  }
  const auto mode = *reinterpret_cast<const Word *>(
      reinterpret_cast<const std::uint8_t *>(archive) + 5);
  if (mode == 0 && version != 1) {
    return 0;
  }
  auto *const slots = static_cast<PersistentObject **>(object);
  if (!archive->transferPersistentObject(&slots[3])) {
    return 0;
  }
  return archive->transferPersistentObject(&slots[4]) != 0 ? 1u : 0u;
}

// Server 005E3E30.
const char *__fastcall geometry_name_005e3e30(void *) {
  return geometry_method_name_0075419c;
}

// Server 005E3E40.
void *__fastcall destroy_geometry_005e3e40(void *object, void *, Word flags) {
  dispose_geometry_005de450(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

const ModelDescriptorMethods geometry_table_006f78b0{
    archive_geometry_005e2470, geometry_name_005e3e30,
    destroy_geometry_005e3e40, describe_geometry_005de4e0,
    query_geometry_005de530,   clone_geometry_005de580,
};

// Server 005D81E0.
PersistentLoadingInfo **__cdecl register_geometry_005d81e0() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          BC_ARENA + geometry_record_offset);
  record->name = geometry_registration_name_007538ac;
  record->factory = create_geometry_005d81a0;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  record->next = *head;
  *head = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// Server 005D81D0.
void __cdecl cpp_initializer_005d81d0() { register_geometry_005d81e0(); }
} // namespace nr2003::server
#else
} // namespace nr2003::menus
namespace nr2003::core {
// Main 005D8650.
void __cdecl cpp_initializer_005d8650() { nr2003::menus::BC_REGISTER(); }
} // namespace nr2003::core
#endif
