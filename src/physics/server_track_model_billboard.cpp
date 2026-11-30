#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server BillboardDescriptor requires Win32 MSVC.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char billboard_registration_name_0075375c[20] = "BillboardDescriptor";
char billboard_descriptor_class_00753fc4[20] = "BillboardDescriptor";
char billboard_translation_format_00753a24[34] =
    "%stranslate x, y, z = %f, %f, %f\n";
char billboard_axis_format_00753a48[29] = "%saxis x, y, z = %f, %f, %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::word;

struct BillboardMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
static_assert(sizeof(BillboardMethods) == 0x18);
static_assert(offsetof(BillboardMethods, archive) == 0x00);
static_assert(offsetof(BillboardMethods, name) == 0x04);
static_assert(offsetof(BillboardMethods, destroy) == 0x08);
static_assert(offsetof(BillboardMethods, describe) == 0x0c);
static_assert(offsetof(BillboardMethods, query) == 0x10);
static_assert(offsetof(BillboardMethods, clone) == 0x14);
extern const BillboardMethods billboard_descriptor_table_006f76bc;
} // namespace

// The GroupingNode constructor leaves the receiver in EDX as well as EAX.
__declspec(naked) void *__fastcall construct_model_billboard_005d9620(void *) {
  __asm {
    push esi
    mov esi, ecx
    call construct_grouping_node_005d88b0
    xor eax, eax
    mov dword ptr [esi], offset billboard_descriptor_table_006f76bc
    mov [esi + 3ch], eax
    mov [esi + 40h], eax
    mov [esi + 44h], eax
    mov [esi + 48h], eax
    mov [esi + 4ch], eax
    mov [esi + 50h], eax
    mov [esi + 54h], eax
    mov [esi + 58h], eax
    mov [esi + 5ch], eax
    mov [esi + 60h], eax
    mov [esi + 64h], eax
    mov [esi + 68h], eax
    mov [esi + 6ch], eax
    mov eax, esi
    pop esi
    ret
  }
}

// The allocator output word starts as the incoming ECX and is popped back.
__declspec(naked) void *__cdecl create_model_billboard_005d7b70() {
  __asm {
    push ecx
    lea eax, [esp]
    push 70h
    push eax
    call _memAlloc
    add esp, 8
    test eax, eax
    je allocation_failed
    mov ecx, [esp]
    test ecx, ecx
    je allocation_failed
    call construct_model_billboard_005d9620
    test eax, eax
    je allocation_done
    inc dword ptr [eax + 4]
  allocation_done:
    pop ecx
    ret
  allocation_failed:
    xor eax, eax
    pop ecx
    ret
  }
}

__declspec(noinline) void __fastcall
dispose_model_billboard_005d9660(void *object) {
  auto *const child = reinterpret_cast<PersistentObject *>(word(object, 0x6c));
  *static_cast<const BillboardMethods *volatile *>(object) =
      &billboard_descriptor_table_006f76bc;
  PersistentObject::release(child);
  word(object, 0x6c) = 0;
  dispose_grouping_node_005d88d0(object);
}

const char *__fastcall model_billboard_class_005e3800(void *) {
  return billboard_descriptor_class_00753fc4;
}

void *__fastcall delete_model_billboard_005e3810(void *object, void *,
                                                 volatile Word flags) {
  dispose_model_billboard_005d9660(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// AL is the status; the untouched EAX high bytes and EDX depend on the path.
__declspec(naked) std::uint8_t __fastcall
copy_model_billboard_005d9690(void *, void *, void *, void *) {
  __asm {
    mov eax, [esp + 8]
    push ebx
    push esi
    push edi
    mov edi, [esp + 10h]
    push eax
    push edi
    mov esi, ecx
    call copy_grouping_node_data_005d88e0
    mov bl, al
    test bl, bl
    je copy_done
    mov ecx, [esi + 3ch]
    mov [edi + 3ch], ecx
    mov edx, [esi + 40h]
    mov [edi + 40h], edx
    mov eax, [esi + 44h]
    mov [edi + 44h], eax
    mov ecx, [esi + 48h]
    mov [edi + 48h], ecx
    mov edx, [esi + 4ch]
    mov [edi + 4ch], edx
    mov eax, [esi + 50h]
    mov [edi + 50h], eax
    mov ecx, [esi + 54h]
    mov [edi + 54h], ecx
    mov edx, [esi + 58h]
    mov [edi + 58h], edx
    mov eax, [esi + 5ch]
    mov [edi + 5ch], eax
    mov ecx, [esi + 60h]
    mov [edi + 60h], ecx
    mov edx, [esi + 64h]
    mov [edi + 64h], edx
    mov eax, [esi + 68h]
    mov [edi + 68h], eax
    mov ecx, [esi + 6ch]
    test ecx, ecx
    je copy_done
    mov eax, [esp + 14h]
    mov edx, [ecx]
    push eax
    call dword ptr [edx + 14h]
    test eax, eax
    mov [edi + 6ch], eax
    jne copy_done
    xor bl, bl
  copy_done:
    pop edi
    mov al, bl
    pop esi
    pop ebx
    ret 8
  }
}

// Two pending cdecl packets; use integer pushes to keep all binary64 bits.
__declspec(naked) void __fastcall
describe_model_billboard_005d9720(void *, void *, void *) {
  __asm {
    push ebp
    mov ebp, esp
    and esp, -8
    push ecx
    push ebx
    mov ebx, [ebp + 8]
    push esi
    mov esi, ecx
    push edi
    push esi
    push ebx
    lea ecx, [esp + 14h]
    call begin_renderer_description_005d86a0

    mov eax, [esi + 50h]
    mov ecx, [esi + 4ch]
    mov edx, [esi + 48h]
    push eax
    mov eax, [esi + 44h]
    push ecx
    mov ecx, [esi + 40h]
    push edx
    mov edx, [esi + 3ch]
    push eax
    lea edi, [ebx + 4]
    push ecx
    push edx
    push edi
    push offset billboard_translation_format_00753a24
    call renderer_diagnostic_006c70b5

    mov eax, [esi + 68h]
    mov ecx, [esi + 64h]
    mov edx, [esi + 60h]
    push eax
    mov eax, [esi + 5ch]
    push ecx
    mov ecx, [esi + 58h]
    push edx
    mov edx, [esi + 54h]
    push eax
    push ecx
    push edx
    push edi
    push offset billboard_axis_format_00753a48
    call renderer_diagnostic_006c70b5

    mov ecx, [esi + 6ch]
    add esp, 40h
    test ecx, ecx
    je describe_end
    mov eax, [ecx]
    push ebx
    call dword ptr [eax + 0ch]
  describe_end:
    lea ecx, [esp + 0ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret 4
  }
}

// First call inherits EDX; the second gets the child's table in EDX.
__declspec(naked) Word __fastcall query_model_billboard_005d97b0(void *, void *,
                                                                 void *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0ch]
    mov esi, ecx
    push esi
    mov ecx, edi
    mov eax, [edi]
    call dword ptr [eax + 8]
    test eax, eax
    jne query_done
    mov ecx, [esi + 6ch]
    test ecx, ecx
    je query_done
    mov edx, [ecx]
    push edi
    call dword ptr [edx + 10h]
  query_done:
    pop edi
    pop esi
    ret 4
  }
}

// Keep lookup's ECX into the allocator path and factory's EDX into copy.
__declspec(naked) void *__fastcall
clone_model_billboard_005d97e0(void *, void *, void *) {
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
    call create_model_billboard_005d7b70
    mov edi, eax
    test edi, edi
    je clone_done
    push esi
    push edi
    mov ecx, ebx
    call copy_model_billboard_005d9690
    test al, al
    push edi
    jne clone_insert
    call PersistentObject::release
    add esp, 4
    xor edi, edi
    jmp clone_done
  clone_insert:
    mov edx, [esi]
    push ebx
    mov ecx, esi
    call dword ptr [edx + 8]
  clone_done:
    mov eax, edi
    pop edi
  clone_hit:
    pop esi
    pop ebx
    ret 4
  }
}

__declspec(noinline) Word __fastcall
archive_model_billboard_005e0490(void *object, void *edx,
                                 Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (word(archive, 5) == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  for (Word offset = 0x3c; offset != 0x6c; offset += 8) {
    if (!archive->transferBytes(add(object, offset), 8))
      return 0;
  }
  return archive->transferPersistentObject(
             static_cast<PersistentObject **>(add(object, 0x6c))) != 0;
}

namespace {
const BillboardMethods billboard_descriptor_table_006f76bc{
    archive_model_billboard_005e0490, model_billboard_class_005e3800,
    delete_model_billboard_005e3810,  describe_model_billboard_005d9720,
    query_model_billboard_005d97b0,   clone_model_billboard_005d97e0,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_billboard_005d7bb0() {
  using nr::physics::ModelDescriptorRegistration;
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f5d8f0u - 0x00760000u));
  record->name = billboard_registration_name_0075375c;
  record->factory = create_model_billboard_005d7b70;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d7ba0() {
  __asm { jmp register_model_billboard_005d7bb0 }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
