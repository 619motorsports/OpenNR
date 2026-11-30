#include "graphics/renderer_shape.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error PortalDescriptor requires Win32 MSVC.
#endif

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
static_assert(sizeof(PortalMethods) == 0x18);
static_assert(offsetof(PortalMethods, archive) == 0x00);
static_assert(offsetof(PortalMethods, name) == 0x04);
static_assert(offsetof(PortalMethods, destroy) == 0x08);
static_assert(offsetof(PortalMethods, describe) == 0x0c);
static_assert(offsetof(PortalMethods, visit) == 0x10);
static_assert(offsetof(PortalMethods, clone) == 0x14);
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
static_assert(sizeof(PortalFields) == 0x18);
static_assert(offsetof(PortalFields, ref_count) == 0x04);
static_assert(offsetof(PortalFields, base_name) == 0x08);
static_assert(offsetof(PortalFields, vertex_count) == 0x0c);
static_assert(offsetof(PortalFields, vertex_data) == 0x10);
static_assert(offsetof(PortalFields, child) == 0x14);
} // namespace

char PORTAL_REG_TEXT[17] = "PortalDescriptor";
char PORTAL_NAME_TEXT[17] = "PortalDescriptor";
char PORTAL_FORMAT[21] = "%snum_vertices = %d\n";

// Both ChildNode providers return the receiver in EAX and EDX.
__declspec(naked) void *__fastcall PORTAL_CTOR(void *) {
  __asm {
        call PORTAL_BASE_CTOR
        xor ecx, ecx
        mov dword ptr [eax], offset PORTAL_METHODS
        mov [eax + 0ch], ecx
        mov [eax + 10h], ecx
        mov [eax + 14h], ecx
        ret
  }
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

__declspec(naked) void *__cdecl PORTAL_CREATE() {
  __asm {
        push ecx
        lea eax, [esp]
        push 18h
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je create_failed
        mov ecx, [esp]
        test ecx, ecx
        je create_failed
        call PORTAL_CTOR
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

// Save base AL in the destination argument's low byte; reuse saved ECX as the
// allocator out home.
__declspec(naked) bool __fastcall PORTAL_COPY(void *, void *, void *, void *) {
  __asm {
        push ecx
        mov eax, [esp + 0ch]
        push ebx
        mov ebx, [esp + 0ch]
        push ebp
        push eax
        push ebx
        mov ebp, ecx
        call PORTAL_BASE_COPY
        test al, al
        mov byte ptr [esp + 10h], al
        je copy_done
        mov ecx, [ebp + 0ch]
        mov [ebx + 0ch], ecx
        mov ecx, [ebp + 10h]
        test ecx, ecx
        je copy_child
        mov eax, [ebp + 0ch]
        lea edx, [esp + 8h]
        shl eax, 2
        push eax
        push edx
        call _memAlloc
        mov edx, [esp + 10h]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, edx
        test eax, eax
        mov [ebx + 10h], eax
        je copy_no_buffer
        mov ecx, [ebp + 0ch]
        push esi
        mov esi, [ebp + 10h]
        push edi
        shl ecx, 2
        mov edi, eax
        mov eax, ecx
        shr ecx, 2
        rep movsd
        pop edi
        pop esi
        jmp copy_load_status
    copy_no_buffer:
        mov byte ptr [esp + 10h], 0
    copy_load_status:
        mov al, byte ptr [esp + 10h]
    copy_child:
        mov ecx, [ebp + 14h]
        test ecx, ecx
        je copy_done
        test al, al
        je copy_done
        mov eax, [esp + 14h]
        mov edx, [ecx]
        push eax
        call dword ptr [edx + 14h]
        test eax, eax
        mov [ebx + 14h], eax
        jne copy_child_success
        xor al, al
        jmp copy_done
    copy_child_success:
        mov al, byte ptr [esp + 10h]
    copy_done:
        pop ebp
        pop ebx
        pop ecx
        ret 8h
  }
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

__declspec(naked) Word __fastcall PORTAL_VISIT(void *, void *, void *) {
  __asm {
        push esi
        push edi
        mov edi, [esp + 0ch]
        mov esi, ecx
        push esi
        mov ecx, edi
        mov eax, [edi]
        call dword ptr [eax + 8h]
        test eax, eax
        jne visit_done
        mov ecx, [esi + 14h]
        test ecx, ecx
        je visit_done
        mov edx, [ecx]
        push edi
        call dword ptr [edx + 10h]
    visit_done:
        pop edi
        pop esi
        ret 4h
  }
}

__declspec(naked) void *__fastcall PORTAL_CLONE(void *, void *, void *) {
  __asm {
        push ebx
        push esi
        mov esi, [esp + 0ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, [esi]
        call dword ptr [eax + 0ch]
        test eax, eax
        jne clone_hit
        push edi
        call PORTAL_CREATE
        mov edi, eax
        test edi, edi
        je clone_done
        push esi
        push edi
        mov ecx, ebx
        call PORTAL_COPY
        test al, al
        push edi
        jne clone_insert
        call PersistentObject::release
        add esp, 4h
        xor edi, edi
        jmp clone_done
    clone_insert:
        mov edx, [esi]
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
__declspec(naked) void __cdecl cpp_initializer_005d8480() {
  __asm { jmp PORTAL_REGISTER }
}
} // namespace nr2003::server
#else
} // namespace nr::physics
namespace nr2003::core {
__declspec(naked) void __cdecl cpp_initializer_005d8970() {
  __asm { jmp nr::physics::PORTAL_REGISTER }
}
} // namespace nr2003::core
#endif
#pragma runtime_checks("", restore)
