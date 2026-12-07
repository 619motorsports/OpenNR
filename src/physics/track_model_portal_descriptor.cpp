#include "../platform/msvc_alias.h"
#include "graphics/renderer_shape.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
#define PORTAL_CTOR construct_portal_005df5a0
#define PORTAL_DISPOSE dispose_portal_005df5c0
#define PORTAL_CREATE create_portal_005d8450
#define PORTAL_COPY copy_portal_data_005df610
#define PORTAL_ARCHIVE archive_portal_005e2e10
#define PORTAL_NAME portal_class_name_005e3fb0
#define PORTAL_DELETE delete_portal_005e3fc0
#define PORTAL_DESCRIBE describe_portal_005df6c0
#define PORTAL_VISIT visit_portal_005df710
#define PORTAL_CLONE clone_portal_005df740
#define PORTAL_REGISTER register_portal_005d8490
#define PORTAL_METHODS portal_methods_006f7948
#define PORTAL_REG_TEXT portal_registration_name_0075392c
#define PORTAL_NAME_TEXT portal_method_name_0075421c
#define PORTAL_FORMAT portal_vertex_count_format_00753e0c
#define PORTAL_BASE_CTOR initialize_child_node_005d8890
#define PORTAL_BASE_DISPOSE dispose_child_node_005d88a0
#define PORTAL_BASE_ARCHIVE archive_child_node_005dfe70
#define PORTAL_BASE_COPY copy_renderer_object_data_005d8800
#define PORTAL_SCOPE_BEGIN begin_renderer_description_005d86a0
#define PORTAL_SCOPE_END end_renderer_description_005d86f0
#define PORTAL_DIAGNOSTIC renderer_diagnostic_006c70b5
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
#define PORTAL_CTOR construct_portal_005dfa90
#define PORTAL_DISPOSE dispose_portal_005dfab0
#define PORTAL_CREATE create_portal_005d8940
#define PORTAL_COPY copy_portal_data_005dfb00
#define PORTAL_ARCHIVE archive_portal_005e3300
#define PORTAL_NAME portal_class_name_005e44a0
#define PORTAL_DELETE delete_portal_005e44b0
#define PORTAL_DESCRIBE describe_portal_005dfbb0
#define PORTAL_VISIT visit_portal_005dfc00
#define PORTAL_CLONE clone_portal_005dfc30
#define PORTAL_REGISTER register_portal_005d8980
#define PORTAL_METHODS portal_methods_006f8948
#define PORTAL_REG_TEXT portal_registration_name_007548c4
#define PORTAL_NAME_TEXT portal_method_name_007551b4
#define PORTAL_FORMAT portal_vertex_count_format_00754da4
#define PORTAL_BASE_CTOR nr2003::menus::initialize_child_node_005d8d80
#define PORTAL_BASE_DISPOSE nr2003::menus::dispose_child_node_005d8d90
#define PORTAL_BASE_ARCHIVE nr2003::menus::archive_child_node_005e0360
#define PORTAL_BASE_COPY nr2003::menus::copy_renderer_object_data_005d8cf0
#define PORTAL_SCOPE_BEGIN nr2003::menus::begin_renderer_description_005d8b90
#define PORTAL_SCOPE_END nr2003::menus::end_renderer_description_005d8be0
#define PORTAL_DIAGNOSTIC nr2003::menus::renderer_diagnostic_006c75a5
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr::physics {
#endif

using Word = std::uint32_t;
using nr::physics::ModelDescriptorRegistration;
using nr::physics::persistent_detail::word;
using nr2003::core::LoadingHeadAccess;

struct PortalMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *visit)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(PortalMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalMethods, name) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalMethods, visit) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalMethods, clone) == 0x14), "");
extern const PortalMethods PORTAL_METHODS;

namespace {
struct PortalFields {
  const PortalMethods *methods;
  Word ref_count;
  char *base_name;
  Word vertex_count;
  Word *vertex_data;
  PersistentObject *child;
};
NR_ASSERT_LAYOUT_32((sizeof(PortalFields) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalFields, ref_count) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalFields, base_name) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalFields, vertex_count) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalFields, vertex_data) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(PortalFields, child) == 0x14), "");
} // namespace

char PORTAL_REG_TEXT[17] = "PortalDescriptor";
char PORTAL_NAME_TEXT[17] = "PortalDescriptor";
char PORTAL_FORMAT[21] = "%snum_vertices = %d\n";

void *__fastcall PORTAL_CTOR(void *object) {
  auto *const base = PORTAL_BASE_CTOR(object);
  auto *const portal = static_cast<PortalFields *>(base);
  portal->methods = &PORTAL_METHODS;
  portal->vertex_count = 0;
  portal->vertex_data = nullptr;
  portal->child = nullptr;
  return base;
}

__declspec(noinline) void __fastcall PORTAL_DISPOSE(void *object) {
  auto *const portal = static_cast<volatile PortalFields *>(object);
  auto *const buffer = portal->vertex_data;
  portal->methods = &PORTAL_METHODS;
  if (buffer)
    _memFree(buffer);
  PersistentObject::release(portal->child);
  portal->vertex_data = nullptr;
  portal->child = nullptr;
  portal->vertex_count = 0;
  PORTAL_BASE_DISPOSE(object);
}

void *__cdecl PORTAL_CREATE() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, sizeof(PortalFields))) == 0 ||
      allocation == nullptr)
    return nullptr;
  auto *const object = PORTAL_CTOR(allocation);
  if (object != nullptr)
    ++static_cast<PortalFields *>(object)->ref_count;
  return object;
}

bool __fastcall PORTAL_COPY(void *object, void *edx, void *destination,
                            void *context) {
  bool status = PORTAL_BASE_COPY(object, edx, destination, context) != 0;
  if (!status)
    return false;
  const auto *const src = static_cast<const PortalFields *>(object);
  auto *const dst = static_cast<PortalFields *>(destination);
  dst->vertex_count = src->vertex_count;
  if (src->vertex_data != nullptr) {
    void *allocation = nullptr;
    auto *const buffer =
        static_cast<int>(_memAlloc(&allocation, src->vertex_count << 2u)) != 0
            ? static_cast<Word *>(allocation)
            : nullptr;
    dst->vertex_data = buffer;
    if (buffer != nullptr) {
      std::memcpy(buffer, src->vertex_data, src->vertex_count << 2u);
    } else {
      status = false;
    }
  }
  if (src->child != nullptr && status) {
    auto *const table = *reinterpret_cast<void ***>(src->child);
    using Clone = PersistentObject *(__thiscall *)(PersistentObject *, void *);
    auto *const cloned = reinterpret_cast<Clone>(table[5])(src->child, context);
    dst->child = cloned;
    if (cloned == nullptr)
      return false;
  }
  return status;
}

__declspec(noinline) Word __fastcall PORTAL_ARCHIVE(void *object, void *edx,
                                                    Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version = reinterpret_cast<volatile Word *>(&archive_home);
  if (PORTAL_BASE_ARCHIVE(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  if (word(archive, 5) == 0 && *version != 1)
    return 0;

  auto *const portal = static_cast<volatile PortalFields *>(object);
  if (!archive->transferPersistentObject(
          const_cast<PersistentObject **>(&portal->child)))
    return 0;
  if (!archive->transferBytes(const_cast<Word *>(&portal->vertex_count), 4))
    return 0;
  auto *const buffer_home = const_cast<Word **>(&portal->vertex_data);
  return archive->transferPointer(reinterpret_cast<void **>(buffer_home),
                                  portal->vertex_count << 2u) != 0;
}

const char *__fastcall PORTAL_NAME(void *) { return PORTAL_NAME_TEXT; }

void *__fastcall PORTAL_DELETE(void *object, void *, volatile Word flags) {
  PORTAL_DISPOSE(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

__declspec(noinline) void __fastcall PORTAL_DESCRIBE(void *object, void *edx,
                                                     void *context_home) {
  void *const context = context_home;
  auto *const scope = &context_home;
  PORTAL_SCOPE_BEGIN(scope, edx, context, object);
  auto *const portal = static_cast<const volatile PortalFields *>(object);
  PORTAL_DIAGNOSTIC(PORTAL_FORMAT, static_cast<const char *>(context) + 4,
                    static_cast<int>(portal->vertex_count));
  if (auto *const child = portal->child) {
    auto *const table = *reinterpret_cast<void **volatile *>(child);
    using Describe = void(__fastcall *)(void *, void *, void *);
    reinterpret_cast<Describe>(table[3])(child, table, context);
  }
  PORTAL_SCOPE_END(scope);
}

Word __fastcall PORTAL_VISIT(void *object, void *, void *visitor) {
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  using Visit = Word(__thiscall *)(void *, void *);
  auto result = reinterpret_cast<Visit>(visitor_table[2])(visitor, object);
  if (result != 0)
    return result;
  auto *const child = static_cast<const PortalFields *>(object)->child;
  if (child != nullptr) {
    auto *const child_table = *reinterpret_cast<void ***>(child);
    result = reinterpret_cast<Visit>(child_table[4])(child, visitor);
  }
  return result;
}

void *__fastcall PORTAL_CLONE(void *object, void *, void *context) {
  auto *const table = *reinterpret_cast<void ***>(context);
  using Lookup = void *(__thiscall *)(void *, void *);
  if (auto *const existing = reinterpret_cast<Lookup>(table[3])(context, object))
    return existing;
  auto *const clone = PORTAL_CREATE();
  if (clone == nullptr)
    return nullptr;
  if (!PORTAL_COPY(object, nullptr, clone, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(clone));
    return nullptr;
  }
  auto *const publish_table = *reinterpret_cast<void ***>(context);
  using Publish = void(__thiscall *)(void *, void *, void *);
  reinterpret_cast<Publish>(publish_table[2])(context, object, clone);
  return clone;
}

const PortalMethods PORTAL_METHODS{
    PORTAL_ARCHIVE,  PORTAL_NAME,  PORTAL_DELETE,
    PORTAL_DESCRIBE, PORTAL_VISIT, PORTAL_CLONE,
};

__declspec(noinline) PersistentLoadingInfo **__cdecl PORTAL_REGISTER() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d42cu - 0x00760000u));
#else
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e3bcu - 0x00761000u));
#endif
  record->name = PORTAL_REG_TEXT;
  record->factory = PORTAL_CREATE;
  auto *const head = LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_005d8480() { PORTAL_REGISTER(); }
} // namespace nr2003::server
#else
} // namespace nr::physics
namespace nr2003::core {
void __cdecl cpp_initializer_005d8970() { nr::physics::PORTAL_REGISTER(); }
} // namespace nr2003::core
#endif
#pragma runtime_checks("", restore)
