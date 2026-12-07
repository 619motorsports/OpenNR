#include "../platform/msvc_alias.h"
#include "graphics/renderer_clone_methods.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"
#include "track_model_pointer_archive.h"

#include <cstring>
#include <intrin.h>

#pragma runtime_checks("", off)

#if defined(NR2003_SERVER_FOREGROUND)
#define APP_CTOR construct_app_node_005e3200
#define APP_DISPOSE dispose_app_node_005e3230
#define APP_CREATE create_app_node_005d8620
#define APP_COPY copy_app_node_data_005e3270
#define APP_ARCHIVE archive_app_node_005e3110
#define APP_NAME app_node_class_name_005e4070
#define APP_DELETE delete_app_node_005e4080
#define APP_DESCRIBE describe_app_node_005e3310
#define APP_VISIT visit_app_node_005e3350
#define APP_CLONE clone_app_node_005e3380
#define APP_REGISTER register_app_node_005d8660
#define APP_METHODS app_node_methods_006f7998
#define APP_REG_TEXT app_node_registration_name_00753990
#define APP_NAME_TEXT app_node_method_name_00754270
#define APP_TYPE_FORMAT app_node_type_format_00753f00
#define APP_GROUP_CTOR construct_grouping_node_005d88b0
#define APP_GROUP_DISPOSE dispose_grouping_node_005d88d0
#define APP_GROUP_COPY copy_grouping_node_data_005d88e0
#define APP_GROUP_ARCHIVE archive_model_transform_005dfed0
#define APP_SCOPE_BEGIN begin_renderer_description_005d86a0
#define APP_SCOPE_END end_renderer_description_005d86f0
#define APP_DIAGNOSTIC renderer_diagnostic_006c70b5
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
#else
#define APP_CTOR construct_app_node_005e36f0
#define APP_DISPOSE dispose_app_node_005e3720
#define APP_CREATE create_app_node_005d8b10
#define APP_COPY copy_app_node_data_005e3760
#define APP_ARCHIVE archive_app_node_005e3600
#define APP_NAME app_node_class_name_005e4560
#define APP_DELETE delete_app_node_005e4570
#define APP_DESCRIBE describe_app_node_005e3800
#define APP_VISIT visit_app_node_005e3840
#define APP_CLONE clone_app_node_005e3870
#define APP_REGISTER register_app_node_005d8b50
#define APP_METHODS app_node_methods_006f8998
#define APP_REG_TEXT app_node_registration_name_00754928
#define APP_NAME_TEXT app_node_method_name_00755208
#define APP_TYPE_FORMAT app_node_type_format_00754e98
#define APP_GROUP_CTOR construct_grouping_node_005d8da0
#define APP_GROUP_DISPOSE dispose_grouping_node_005d8dc0
#define APP_GROUP_COPY copy_grouping_node_data_005d8dd0
#define APP_GROUP_ARCHIVE archive_model_transform_005e03c0
#define APP_SCOPE_BEGIN nr2003::menus::begin_renderer_description_005d8b90
#define APP_SCOPE_END nr2003::menus::end_renderer_description_005d8be0
#define APP_DIAGNOSTIC nr2003::menus::renderer_diagnostic_006c75a5
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr::physics {
#endif

using nr::physics::ModelDescriptorRegistration;
using nr2003::core::LoadingHeadAccess;
using Word = std::uint32_t;

namespace {
#pragma pack(push, 1)
struct AppNodeFields {
  unsigned char group[0x3c];
  Word type;
  void *buffer;
  Word size;
  PersistentObject *child;
};
struct ArchiveMode {
  unsigned char prefix[5];
  Word mode;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(AppNodeFields) == 0x4c), "");
} // namespace

char APP_REG_TEXT[18] = "AppNodeDescriptor";
char APP_NAME_TEXT[18] = "AppNodeDescriptor";
char APP_TYPE_FORMAT[12] = "%type = %d\n";

struct AppNodeMethods {
  std::uint32_t(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *className)(void *);
  void *(__fastcall *destroy)(void *, void *, std::uint32_t);
  void(__fastcall *describe)(void *, void *, void *);
  std::uint32_t(__fastcall *visit)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
NR_ASSERT_LAYOUT_32((sizeof(AppNodeMethods) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(AppNodeMethods, archive) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(AppNodeMethods, className) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(AppNodeMethods, destroy) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(AppNodeMethods, describe) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(AppNodeMethods, visit) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(AppNodeMethods, clone) == 0x14), "");
extern const AppNodeMethods APP_METHODS;

void *__fastcall APP_CTOR(void *object) {
  APP_GROUP_CTOR(object);
  auto *const node = static_cast<AppNodeFields *>(object);
  node->type = static_cast<Word>(-1);
  node->buffer = nullptr;
  node->size = 0;
  node->child = nullptr;
  *static_cast<const AppNodeMethods **>(object) = &APP_METHODS;
  return object;
}

__declspec(noinline) void __fastcall APP_DISPOSE(void *object) {
  auto *const node = static_cast<volatile AppNodeFields *>(object);
  void *const buffer = node->buffer;
  *static_cast<const AppNodeMethods *volatile *>(object) = &APP_METHODS;
  if (buffer) {
    _memFree(buffer);
    node->buffer = nullptr;
  }
  PersistentObject::release(node->child);
  node->child = nullptr;
  APP_GROUP_DISPOSE(object);
}

void *__cdecl APP_CREATE() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, sizeof(AppNodeFields))) == 0 ||
      allocation == nullptr)
    return nullptr;
  auto *const object = APP_CTOR(allocation);
  if (object != nullptr)
    ++reinterpret_cast<Word *>(object)[1];
  return object;
}

bool __fastcall APP_COPY(void *object, void *edx, void *destination,
                         void *context) {
  const bool copied = APP_GROUP_COPY(object, edx, destination, context);
  if (!copied)
    return false;
  const auto *const src = static_cast<const AppNodeFields *>(object);
  auto *const dst = static_cast<AppNodeFields *>(destination);
  dst->type = src->type;
  dst->size = src->size;
  void *allocation = nullptr;
  void *const buffer =
      static_cast<int>(_memAlloc(&allocation, src->size)) != 0 ? allocation
                                                               : nullptr;
  dst->buffer = buffer;
  if (buffer != nullptr)
    std::memcpy(buffer, src->buffer, src->size);
  if (auto *const child = src->child) {
    auto *const table = *reinterpret_cast<void ***>(child);
    using Clone = PersistentObject *(__thiscall *)(PersistentObject *, void *);
    auto *const cloned = reinterpret_cast<Clone>(table[5])(child, context);
    dst->child = cloned;
    if (cloned == nullptr)
      return false;
  }
  return copied;
}

__declspec(noinline) Word __fastcall APP_ARCHIVE(void *object, void *edx,
                                                 Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version = reinterpret_cast<volatile Word *>(&archive_home);
  if (APP_GROUP_ARCHIVE(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  const auto *const mode =
      reinterpret_cast<const volatile ArchiveMode *>(archive);
  if (mode->mode == 0 && *version != 1)
    return 0;

  auto *const node = static_cast<volatile AppNodeFields *>(object);
  if (!archive->transferBytes(const_cast<Word *>(&node->type), 4) ||
      !archive->transferBytes(const_cast<Word *>(&node->size), 4))
    return 0;
  const Word size = node->size;
  if (size != 0) {
    if (mode->mode == 0) {
      // The original saved ECX out word initially holds the receiver.
      void *volatile memory = object;
      const auto allocated = _memAlloc(const_cast<void **>(&memory), size);
      node->buffer = allocated ? memory : nullptr;
    }
    void *const buffer = node->buffer;
    if (!buffer || !archive->transferBytes(buffer, node->size))
      return 0;
  }
  return archive->transferPersistentObject(
             const_cast<PersistentObject **>(&node->child)) != 0;
}

const char *__fastcall APP_NAME(void *) { return APP_NAME_TEXT; }

void *__fastcall APP_DELETE(void *object, void *, volatile Word flags) {
  APP_DISPOSE(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1) && object)
    _memFree(object);
  return object;
}

__declspec(noinline) void __fastcall APP_DESCRIBE(void *object, void *edx,
                                                  void *context) {
  // Begin and end share the original argument home. The child uses the captured
  // context.
  void *const captured_context = context;
  auto *const scope = &context;
  APP_SCOPE_BEGIN(scope, edx, captured_context, object);
  const auto *const node = static_cast<const volatile AppNodeFields *>(object);
  APP_DIAGNOSTIC(APP_TYPE_FORMAT, node->type);
  if (auto *const child = node->child) {
    auto *const table = *reinterpret_cast<void **volatile *>(child);
    using Describe = void(__fastcall *)(void *, void *, void *);
    reinterpret_cast<Describe>(table[3])(child, table, captured_context);
  }
  APP_SCOPE_END(scope);
}

std::uint32_t __fastcall APP_VISIT(void *object, void *, void *visitor) {
  auto *const visitor_table = *reinterpret_cast<void ***>(visitor);
  using Visit = std::uint32_t(__thiscall *)(void *, void *);
  auto result = reinterpret_cast<Visit>(visitor_table[2])(visitor, object);
  if (result != 0)
    return result;
  auto *const child = static_cast<const AppNodeFields *>(object)->child;
  if (child != nullptr) {
    auto *const child_table = *reinterpret_cast<void ***>(child);
    result = reinterpret_cast<Visit>(child_table[4])(child, visitor);
  }
  return result;
}

void *__fastcall APP_CLONE(void *object, void *, void *context) {
  auto *const table = *reinterpret_cast<void ***>(context);
  using Lookup = void *(__thiscall *)(void *, void *);
  if (auto *const existing = reinterpret_cast<Lookup>(table[3])(context, object))
    return existing;
  auto *const clone = APP_CREATE();
  if (clone == nullptr)
    return nullptr;
  if (!APP_COPY(object, nullptr, clone, context)) {
    PersistentObject::release(static_cast<PersistentObject *>(clone));
    return nullptr;
  }
  auto *const publish_table = *reinterpret_cast<void ***>(context);
  using Publish = void(__thiscall *)(void *, void *, void *);
  reinterpret_cast<Publish>(publish_table[2])(context, object, clone);
  return clone;
}

const AppNodeMethods APP_METHODS{
    APP_ARCHIVE, APP_NAME, APP_DELETE, APP_DESCRIBE, APP_VISIT, APP_CLONE,
};

__declspec(noinline) PersistentLoadingInfo **__cdecl APP_REGISTER() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d414u - 0x00760000u));
#else
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      nr2003::core::main_zero_state_00761000 + (0x00f6e3a4u - 0x00761000u));
#endif
  record->name = APP_REG_TEXT;
  record->factory = APP_CREATE;
  auto *const head = LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl cpp_initializer_005d8650() { APP_REGISTER(); }
} // namespace nr2003::server
#else
} // namespace nr::physics

namespace nr2003::core {
void __cdecl cpp_initializer_005d8b40() { nr::physics::APP_REGISTER(); }
} // namespace nr2003::core
#endif
#pragma runtime_checks("", restore)
