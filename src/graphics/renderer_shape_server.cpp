#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "physics/track_model_descriptor_startup.h"
#include "physics/track_model_grouping_node.h"
#include "renderer_clone_methods.h"

#include <cstddef>
#include <cstdint>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86) ||                                 \
    !defined(NR2003_SERVER_FOREGROUND))
#error Server ShapeDescriptor requires Server Win32 MSVC x86.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
using Word = std::uint32_t;

Word __fastcall archive_shape_descriptor_005e2ac0(void *, void *, Archive *);
const char *__fastcall shape_descriptor_name_005e3ef0(void *);
void *__fastcall destroy_shape_descriptor_005e3f00(void *, void *, Word);
void __fastcall describe_shape_descriptor_005df140(void *, void *, void *);
Word __fastcall query_shape_descriptor_005df180(void *, void *, void *);
void *__fastcall copy_shape_descriptor_graph_005df1c0(void *, void *, void *);

struct ShapeMethods {
  decltype(&archive_shape_descriptor_005e2ac0) archive;
  decltype(&shape_descriptor_name_005e3ef0) name;
  decltype(&destroy_shape_descriptor_005e3f00) destroy;
  decltype(&describe_shape_descriptor_005df140) describe;
  decltype(&query_shape_descriptor_005df180) query;
  decltype(&copy_shape_descriptor_graph_005df1c0) clone;
};
NR_ASSERT_LAYOUT_32((sizeof(ShapeMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeMethods, name) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeMethods, destroy) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeMethods, query) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeMethods, clone) == 0x14), "");
extern const ShapeMethods shape_descriptor_table_006f7900;

namespace {
char shape_registration_name_007538ec[16] = "ShapeDescriptor";
char shape_method_name_007541dc[16] = "ShapeDescriptor";

struct ShapeDescriptor {
  const ShapeMethods *table;
  Word references;
  char *name;
  PersistentObject *first;
  PersistentObject *second;
};
NR_ASSERT_LAYOUT_32((sizeof(ShapeDescriptor) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeDescriptor, references) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeDescriptor, name) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeDescriptor, first) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(ShapeDescriptor, second) == 0x10), "");

#pragma pack(push, 1)
struct ArchiveMode {
  unsigned char prefix[5];
  Word mode;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((offsetof(ArchiveMode, mode) == 5), "");
} // namespace

const ShapeMethods shape_descriptor_table_006f7900{
    archive_shape_descriptor_005e2ac0, shape_descriptor_name_005e3ef0,
    destroy_shape_descriptor_005e3f00, describe_shape_descriptor_005df140,
    query_shape_descriptor_005df180,   copy_shape_descriptor_graph_005df1c0,
};

// Child left the object in both result registers; the factory forwards EDX.
__declspec(noinline) std::uint64_t __fastcall
initialize_shape_descriptor_005df090(void *object) {
  initialize_child_node_005d8890(object);
  auto *const shape = static_cast<volatile ShapeDescriptor *>(object);
  shape->table = &shape_descriptor_table_006f7900;
  shape->first = nullptr;
  shape->second = nullptr;
  const auto self = nr::platform::ptr_to_u32(object);
  return (static_cast<std::uint64_t>(self) << 32) | self;
}

__declspec(noinline) void __fastcall
dispose_shape_descriptor_005df0b0(void *object) {
  auto *const shape = static_cast<volatile ShapeDescriptor *>(object);
  auto *const first = shape->first;
  shape->table = &shape_descriptor_table_006f7900;
  PersistentObject::release(first);
  PersistentObject::release(shape->second);
  shape->first = nullptr;
  shape->second = nullptr;
  dispose_child_node_005d88a0(object);
}

// Server 005D8300.
void *__cdecl create_shape_descriptor_005d8300() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, 0x14u)) != 0 &&
      allocation != nullptr) {
    auto *const shape = reinterpret_cast<void *>(
        static_cast<Word>(initialize_shape_descriptor_005df090(allocation)));
    if (shape != nullptr) {
      ++*reinterpret_cast<Word *>(static_cast<std::uint8_t *>(shape) + 4);
    }
    return shape;
  }
  return nullptr;
}

__declspec(noinline) PersistentLoadingInfo **__cdecl
initialize_shape_registration_005d8340() {
  constexpr auto offset = 0x00f6d3d8u - 0x00760000u;
  using Record = nr::physics::ModelDescriptorRegistration;
  NR_ASSERT_LAYOUT_32((offset + sizeof(Record) <= sizeof(server_zero_state_00760000)), "");
  auto *const record =
      reinterpret_cast<Record *>(server_zero_state_00760000 + offset);
  record->name = shape_registration_name_007538ec;
  record->factory = create_shape_descriptor_005d8300;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

// Server 005D8330.
void __cdecl cpp_initializer_005d8330() {
  initialize_shape_registration_005d8340();
}

const char *__fastcall shape_descriptor_name_005e3ef0(void *) {
  return shape_method_name_007541dc;
}

void *__fastcall destroy_shape_descriptor_005e3f00(void *object, void *,
                                                   volatile Word flags) {
  dispose_shape_descriptor_005df0b0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

__declspec(noinline) Word __fastcall
archive_shape_descriptor_005e2ac0(void *object, void *edx,
                                  Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version = reinterpret_cast<volatile Word *>(&archive_home);
  if (archive_child_node_005dfe70(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  const auto *const mode =
      reinterpret_cast<const volatile ArchiveMode *>(archive);
  if (mode->mode == 0 && *version != 1)
    return 0;
  auto *const shape = static_cast<ShapeDescriptor *>(object);
  if (!archive->transferPersistentObject(&shape->first))
    return 0;
  return archive->transferPersistentObject(&shape->second) != 0;
}

// Server 005DF140.
void __fastcall describe_shape_descriptor_005df140(void *object, void *edx,
                                                   void *context) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, context, object);
  const auto *const shape = static_cast<const ShapeDescriptor *>(object);
  using DescribeChild = void(__thiscall *)(void *, void *);
  if (shape->first != nullptr) {
    const auto table = *reinterpret_cast<void ***>(shape->first);
    reinterpret_cast<DescribeChild>(table[3])(shape->first, context);
  }
  if (shape->second != nullptr) {
    const auto table = *reinterpret_cast<void ***>(shape->second);
    reinterpret_cast<DescribeChild>(table[3])(shape->second, context);
  }
  end_renderer_description_005d86f0(&scope);
}

// Server 005DF180.
Word __fastcall query_shape_descriptor_005df180(void *object, void *,
                                                void *graph) {
  using Query = Word(__thiscall *)(void *, void *);
  const auto graph_table = *static_cast<void ***>(graph);
  Word result = reinterpret_cast<Query>(graph_table[2])(graph, object);
  if (result != 0) {
    return result;
  }
  const auto *const shape = static_cast<const ShapeDescriptor *>(object);
  if (shape->first != nullptr) {
    const auto table = *reinterpret_cast<void ***>(shape->first);
    result = reinterpret_cast<Query>(table[4])(shape->first, graph);
    if (result != 0) {
      return result;
    }
  }
  if (shape->second != nullptr) {
    const auto table = *reinterpret_cast<void ***>(shape->second);
    result = reinterpret_cast<Query>(table[4])(shape->second, graph);
  }
  return result;
}

// Server 005DF0E0.
bool __fastcall copy_shape_descriptor_data_005df0e0(void *source, void *edx,
                                                    void *destination,
                                                    void *graph) {
  bool ok = copy_renderer_object_data_005d8800(source, edx, destination, graph);
  if (!ok) {
    return false;
  }
  const auto *const input = static_cast<const ShapeDescriptor *>(source);
  auto *const output = static_cast<ShapeDescriptor *>(destination);
  using CloneChild = PersistentObject *(__thiscall *)(void *, void *);
  if (input->first != nullptr) {
    const auto table = *reinterpret_cast<void ***>(input->first);
    output->first = reinterpret_cast<CloneChild>(table[5])(input->first, graph);
    if (output->first == nullptr) {
      ok = false;
    }
  }
  if (input->second != nullptr && ok) {
    const auto table = *reinterpret_cast<void ***>(input->second);
    output->second =
        reinterpret_cast<CloneChild>(table[5])(input->second, graph);
    if (output->second == nullptr) {
      ok = false;
    }
  }
  return ok;
}

// Server 005DF1C0.
void *__fastcall copy_shape_descriptor_graph_005df1c0(void *object, void *,
                                                      void *graph) {
  using Lookup = void *(__thiscall *)(void *, void *);
  using Insert = void(__thiscall *)(void *, void *, void *);
  const auto lookup_table = *static_cast<void ***>(graph);
  if (void *const existing =
          reinterpret_cast<Lookup>(lookup_table[3])(graph, object)) {
    return existing;
  }
  void *const copy = create_shape_descriptor_005d8300();
  if (copy == nullptr) {
    return nullptr;
  }
  if (!copy_shape_descriptor_data_005df0e0(object, nullptr, copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto insert_table = *static_cast<void ***>(graph);
  reinterpret_cast<Insert>(insert_table[2])(graph, object, copy);
  return copy;
}

} // namespace nr2003::server
#pragma runtime_checks("", restore)
