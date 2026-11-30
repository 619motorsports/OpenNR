#include "physics/track_model_descriptor_startup.h"
#include "physics/track_model_grouping_node.h"
#include "renderer_clone_methods.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) ||                                 \
    !defined(NR2003_SERVER_FOREGROUND)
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
static_assert(sizeof(ShapeMethods) == 0x18);
static_assert(offsetof(ShapeMethods, name) == 4);
static_assert(offsetof(ShapeMethods, destroy) == 8);
static_assert(offsetof(ShapeMethods, describe) == 0x0c);
static_assert(offsetof(ShapeMethods, query) == 0x10);
static_assert(offsetof(ShapeMethods, clone) == 0x14);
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
static_assert(sizeof(ShapeDescriptor) == 0x14);
static_assert(offsetof(ShapeDescriptor, references) == 4);
static_assert(offsetof(ShapeDescriptor, name) == 8);
static_assert(offsetof(ShapeDescriptor, first) == 0x0c);
static_assert(offsetof(ShapeDescriptor, second) == 0x10);

#pragma pack(push, 1)
struct ArchiveMode {
  unsigned char prefix[5];
  Word mode;
};
#pragma pack(pop)
static_assert(offsetof(ArchiveMode, mode) == 5);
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
  const auto self = reinterpret_cast<Word>(object);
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

// Incoming saved ECX is the allocator's out word; do not discard live EDX.
__declspec(naked) void *__cdecl create_shape_descriptor_005d8300() {
  __asm {
    push ecx
    lea eax, [esp]
    push 14h
    push eax
    call _memAlloc
    add esp, 8
    test eax, eax
    jz allocation_failed
    mov ecx, [esp]
    test ecx, ecx
    jz allocation_failed
    call initialize_shape_descriptor_005df090
    test eax, eax
    jz created
    inc dword ptr [eax + 4]
  created:
    pop ecx
    ret
  allocation_failed:
    xor eax, eax
    pop ecx
    ret
  }
}

__declspec(noinline) PersistentLoadingInfo **__cdecl
initialize_shape_registration_005d8340() {
  constexpr auto offset = 0x00f6d3d8u - 0x00760000u;
  using Record = nr::physics::ModelDescriptorRegistration;
  static_assert(offset + sizeof(Record) <= sizeof(server_zero_state_00760000));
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

// Retain direct void CRT binding while forwarding the body's actual EAX.
__declspec(naked) void __cdecl cpp_initializer_005d8330() {
  __asm { jmp initialize_shape_registration_005d8340 }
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

// Preserve the stack scope home and the live EDX on the first virtual call.
__declspec(naked) void __fastcall
describe_shape_descriptor_005df140(void *, void *, void *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0Ch]
    mov esi, ecx
    push esi
    push edi
    lea ecx, [esp + 14h]
    call begin_renderer_description_005d86a0
    mov ecx, [esi + 0Ch]
    test ecx, ecx
    jz describe_second
    mov eax, [ecx]
    push edi
    call dword ptr [eax + 0Ch]
  describe_second:
    mov ecx, [esi + 10h]
    test ecx, ecx
    jz close_scope
    mov edx, [ecx]
    push edi
    call dword ptr [edx + 0Ch]
  close_scope:
    lea ecx, [esp + 0Ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    ret 4
  }
}

// Preserve both callback return words on each of the three possible exits.
__declspec(naked) Word __fastcall
query_shape_descriptor_005df180(void *, void *, void *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0Ch]
    mov esi, ecx
    push esi
    mov ecx, edi
    mov eax, [edi]
    call dword ptr [eax + 8]
    test eax, eax
    jnz query_done
    mov ecx, [esi + 0Ch]
    test ecx, ecx
    jz query_second
    mov edx, [ecx]
    push edi
    call dword ptr [edx + 10h]
    test eax, eax
    jnz query_done
  query_second:
    mov ecx, [esi + 10h]
    test ecx, ecx
    jz query_done
    mov eax, [ecx]
    push edi
    call dword ptr [eax + 10h]
  query_done:
    pop edi
    pop esi
    ret 4
  }
}

// AL alone is the copy result. EAX's high bytes and EDX remain live.
__declspec(naked) bool __fastcall
copy_shape_descriptor_data_005df0e0(void *, void *, void *, void *) {
  __asm {
    push ebx
    push ebp
    mov ebp, [esp + 0Ch]
    push esi
    push edi
    mov edi, [esp + 18h]
    push edi
    push ebp
    mov esi, ecx
    call copy_renderer_object_data_005d8800
    mov bl, al
    test bl, bl
    jz copy_done
    mov ecx, [esi + 0Ch]
    test ecx, ecx
    jz copy_second
    mov eax, [ecx]
    push edi
    call dword ptr [eax + 14h]
    test eax, eax
    mov [ebp + 0Ch], eax
    jnz copy_second
    xor bl, bl
  copy_second:
    mov ecx, [esi + 10h]
    test ecx, ecx
    jz copy_done
    test bl, bl
    jz copy_done
    mov edx, [ecx]
    push edi
    call dword ptr [edx + 14h]
    test eax, eax
    mov [ebp + 10h], eax
    jnz copy_done
    xor bl, bl
  copy_done:
    pop edi
    pop esi
    mov al, bl
    pop ebp
    pop ebx
    ret 8
  }
}

// Lookup, factory, copy, release, and insertion form one register chain.
__declspec(naked) void *__fastcall
copy_shape_descriptor_graph_005df1c0(void *, void *, void *) {
  __asm {
    push ebx
    push esi
    mov esi, [esp + 0Ch]
    mov ebx, ecx
    push ebx
    mov ecx, esi
    mov eax, [esi]
    call dword ptr [eax + 0Ch]
    test eax, eax
    jnz lookup_hit
    push edi
    call create_shape_descriptor_005d8300
    mov edi, eax
    test edi, edi
    jz return_clone
    push esi
    push edi
    mov ecx, ebx
    call copy_shape_descriptor_data_005df0e0
    test al, al
    push edi
    jnz publish_clone
    call PersistentObject::release
    add esp, 4
    xor edi, edi
    jmp return_clone
  publish_clone:
    mov edx, [esi]
    push ebx
    mov ecx, esi
    call dword ptr [edx + 8]
  return_clone:
    mov eax, edi
    pop edi
  lookup_hit:
    pop esi
    pop ebx
    ret 4
  }
}

} // namespace nr2003::server
#pragma runtime_checks("", restore)
