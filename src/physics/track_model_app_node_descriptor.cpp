#include "graphics/renderer_clone_methods.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"
#include "track_model_pointer_archive.h"

#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error AppNodeDescriptor requires the Win32 MSVC ABI.
#endif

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
static_assert(sizeof(AppNodeFields) == 0x4c);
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
static_assert(sizeof(AppNodeMethods) == 0x18);
static_assert(offsetof(AppNodeMethods, archive) == 0x00);
static_assert(offsetof(AppNodeMethods, className) == 0x04);
static_assert(offsetof(AppNodeMethods, destroy) == 0x08);
static_assert(offsetof(AppNodeMethods, describe) == 0x0c);
static_assert(offsetof(AppNodeMethods, visit) == 0x10);
static_assert(offsetof(AppNodeMethods, clone) == 0x14);
extern const AppNodeMethods APP_METHODS;

__declspec(naked) void *__fastcall APP_CTOR(void *) {
  __asm {
        push esi
        mov esi, ecx
        call APP_GROUP_CTOR
        xor eax, eax
        mov dword ptr [esi + 3ch], -1
        mov dword ptr [esi + 40h], eax
        mov dword ptr [esi + 44h], eax
        mov dword ptr [esi + 48h], eax
        mov dword ptr [esi], offset APP_METHODS
        mov eax, esi
        mov edx, esi
        pop esi
        ret
  }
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

// The initial allocator home is the incoming ECX, not a new zero slot.
__declspec(naked) void *__cdecl APP_CREATE() {
  __asm {
        push ecx
        lea eax, [esp]
        push 4ch
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je create_failed
        mov ecx, dword ptr [esp]
        test ecx, ecx
        je create_failed
        call APP_CTOR
        test eax, eax
        je create_done
        inc dword ptr [eax + 4h]
    create_done:
        pop ecx
        ret
    create_failed:
        xor eax, eax
        pop ecx
        ret
  }
}

__declspec(naked) bool __fastcall APP_COPY(void *, void *, void *, void *) {
  __asm {
        push ecx
        mov eax, dword ptr [esp + 0ch]
        push ebx
        mov ebx, dword ptr [esp + 0ch]
        push ebp
        push eax
        push ebx
        mov ebp, ecx
        call APP_GROUP_COPY
        test al, al
        mov byte ptr [esp + 10h], al
        je copy_done
        mov ecx, dword ptr [ebp + 3ch]
        mov dword ptr [ebx + 3ch], ecx
        mov edx, dword ptr [ebp + 44h]
        mov dword ptr [ebx + 44h], edx
        mov eax, dword ptr [ebp + 44h]
        push eax
        lea eax, [esp + 0ch]
        push eax
        call _memAlloc
        mov edx, dword ptr [esp + 10h]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, edx
        test eax, eax
        mov dword ptr [ebx + 40h], eax
        je copy_child
        mov ecx, dword ptr [ebp + 44h]
        push esi
        mov esi, dword ptr [ebp + 40h]
        mov edx, ecx
        push edi
        mov edi, eax
        shr ecx, 2h
        rep movsd
        mov ecx, edx
        and ecx, 3h
        rep movsb
        pop edi
        pop esi
    copy_child:
         // EDX remains source length if bytes were copied, raw allocator home
         // otherwise.
        mov ebp, dword ptr [ebp + 48h]
        test ebp, ebp
        je copy_success
        mov ecx, dword ptr [esp + 14h]
        mov eax, dword ptr [ebp]
        push ecx
        mov ecx, ebp
        call dword ptr [eax + 14h]
        test eax, eax
        mov dword ptr [ebx + 48h], eax
        jne copy_success
        pop ebp
        xor al, al
        pop ebx
        pop ecx
        ret 8h
    copy_success:
        mov al, byte ptr [esp + 10h]
    copy_done:
        pop ebp
        pop ebx
        pop ecx
        ret 8h
  }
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

__declspec(naked) std::uint32_t __fastcall APP_VISIT(void *, void *, void *) {
  __asm {
        push esi
        push edi
        mov edi, dword ptr [esp + 0ch]
        mov esi, ecx
        push esi
        mov ecx, edi
        mov eax, dword ptr [edi]
        call dword ptr [eax + 8h]
        test eax, eax
        jne visit_done
        mov ecx, dword ptr [esi + 48h]
        test ecx, ecx
        je visit_done
        mov edx, dword ptr [ecx]
        push edi
        call dword ptr [edx + 10h]
    visit_done:
        pop edi
        pop esi
        ret 4h
  }
}

__declspec(naked) void *__fastcall APP_CLONE(void *, void *, void *) {
  __asm {
        push ebx
        push esi
        mov esi, dword ptr [esp + 0ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, dword ptr [esi]
        call dword ptr [eax + 0ch]
        test eax, eax
        jne clone_hit
        push edi
        call APP_CREATE
        mov edi, eax
        test edi, edi
        je clone_done
        push esi
        push edi
        mov ecx, ebx
        call APP_COPY
        test al, al
        push edi
        jne clone_insert
        call PersistentObject::release
        add esp, 4h
        xor edi, edi
        mov eax, edi
        pop edi
        pop esi
        pop ebx
        ret 4h
    clone_insert:
        mov edx, dword ptr [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx + 8h]
    clone_done:
        mov eax, edi
        pop edi
    clone_hit:
        pop esi
        pop ebx
        ret 4h
  }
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
__declspec(naked) void __cdecl cpp_initializer_005d8650() {
  __asm { jmp APP_REGISTER }
}
} // namespace nr2003::server
#else
} // namespace nr::physics

namespace nr2003::core {
__declspec(naked) void __cdecl cpp_initializer_005d8b40() {
  __asm { jmp nr::physics::APP_REGISTER }
}
} // namespace nr2003::core
#endif
#pragma runtime_checks("", restore)
