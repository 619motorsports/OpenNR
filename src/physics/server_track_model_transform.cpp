#include "server_track_model_transform.h"
#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__) ||           \
    !defined(NR2003_SERVER_FOREGROUND)
#error Server TransformDescriptor requires Server Win32 MSVC x86.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;

char transform_registration_name_00753748[20] = "TransformDescriptor";
char transform_descriptor_class_00753f94[20] = "TransformDescriptor";
char transform_position_format_007539e8[24] = "%sx, y, z = %f, %f, %f\n";
char transform_angles_format_00753a00[33] = "%spitch, yaw, roll = %f, %f, %f\n";
} // namespace

// GroupingNode leaves the receiver in EDX as well as EAX.
__declspec(naked) void *__fastcall construct_model_transform_005d90d0(void *) {
  __asm {
    push esi
    mov esi, ecx
    call construct_grouping_node_005d88b0
    xor eax, eax
    mov dword ptr [esi], offset transform_descriptor_table_006f7684
    mov [esi + 3Ch], eax
    mov [esi + 40h], eax
    mov [esi + 44h], eax
    mov [esi + 48h], eax
    mov [esi + 4Ch], eax
    mov [esi + 50h], eax
    mov [esi + 54h], eax
    mov [esi + 58h], eax
    mov [esi + 5Ch], eax
    mov [esi + 60h], eax
    mov [esi + 64h], eax
    mov [esi + 68h], eax
    mov [esi + 6Ch], eax
    mov eax, esi
    pop esi
    ret
  }
}

__declspec(noinline) void __fastcall
dispose_model_transform_005d9110(void *object) {
  auto *const fields = static_cast<volatile ModelTransformFields *>(object);
  auto *const child = fields->child;
  fields->table = &transform_descriptor_table_006f7684;
  PersistentObject::release(child);
  fields->child = nullptr;
  dispose_grouping_node_005d88d0(object);
}

// The allocator's out word initially contains incoming ECX.
__declspec(naked) void *__cdecl create_model_transform_005d7b00() {
  __asm {
    push ecx
    lea eax, [esp]
    push 70h
    push eax
    call _memAlloc
    add esp, 8
    test eax, eax
    jz allocation_failed
    mov ecx, [esp]
    test ecx, ecx
    jz allocation_failed
    call construct_model_transform_005d90d0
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
initialize_transform_registration_005d7b40() {
  using Record = nr::physics::ModelDescriptorRegistration;
  constexpr auto offset = 0x00f6d438u - 0x00760000u;
  static_assert(offset == 0x80d438u);
  static_assert(offset + sizeof(Record) <= sizeof(server_zero_state_00760000));
  auto *const record =
      reinterpret_cast<Record *>(server_zero_state_00760000 + offset);
  record->name = transform_registration_name_00753748;
  record->factory = create_model_transform_005d7b00;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d7b30() {
  __asm { jmp initialize_transform_registration_005d7b40 }
}

// Preserve the exact factory input, EDX from +68, and the two reads of +6C.
__declspec(naked) void *__fastcall share_model_transform_005d9140(void *) {
  __asm {
    push esi
    mov esi, ecx
    call create_model_transform_005d7b00
    mov ecx, [esi + 3Ch]
    mov [eax + 3Ch], ecx
    mov edx, [esi + 40h]
    mov [eax + 40h], edx
    mov ecx, [esi + 44h]
    mov [eax + 44h], ecx
    mov edx, [esi + 48h]
    mov [eax + 48h], edx
    mov ecx, [esi + 4Ch]
    mov [eax + 4Ch], ecx
    mov edx, [esi + 50h]
    mov [eax + 50h], edx
    mov ecx, [esi + 54h]
    mov [eax + 54h], ecx
    mov edx, [esi + 58h]
    mov [eax + 58h], edx
    mov ecx, [esi + 5Ch]
    mov [eax + 5Ch], ecx
    mov edx, [esi + 60h]
    mov [eax + 60h], edx
    mov ecx, [esi + 64h]
    mov [eax + 64h], ecx
    mov edx, [esi + 68h]
    mov [eax + 68h], edx
    mov ecx, [esi + 6Ch]
    mov [eax + 6Ch], ecx
    mov esi, [esi + 6Ch]
    test esi, esi
    jz shared
    inc dword ptr [esi + 4]
  shared:
    pop esi
    ret
  }
}

// Raw continuation: the last numeric loads or child result are live above AL.
__declspec(naked) std::uint32_t __fastcall
copy_model_transform_005d91b0(void *, void *, void *, void *) {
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
    jz copy_status
    mov ecx, [esi + 3Ch]
    mov [edi + 3Ch], ecx
    mov edx, [esi + 40h]
    mov [edi + 40h], edx
    mov eax, [esi + 44h]
    mov [edi + 44h], eax
    mov ecx, [esi + 48h]
    mov [edi + 48h], ecx
    mov edx, [esi + 4Ch]
    mov [edi + 4Ch], edx
    mov eax, [esi + 50h]
    mov [edi + 50h], eax
    mov ecx, [esi + 54h]
    mov [edi + 54h], ecx
    mov edx, [esi + 58h]
    mov [edi + 58h], edx
    mov eax, [esi + 5Ch]
    mov [edi + 5Ch], eax
    mov ecx, [esi + 60h]
    mov [edi + 60h], ecx
    mov edx, [esi + 64h]
    mov [edi + 64h], edx
    mov eax, [esi + 68h]
    mov [edi + 68h], eax
    mov ecx, [esi + 6Ch]
    test ecx, ecx
    jz copy_status
    mov eax, [esp + 14h]
    mov edx, [ecx]
    push eax
    call dword ptr [edx + 14h]
    test eax, eax
    mov [edi + 6Ch], eax
    jnz copy_status
    pop edi
    pop esi
    xor al, al
    pop ebx
    ret 8
  copy_status:
    pop edi
    mov al, bl
    pop esi
    pop ebx
    ret 8
  }
}

// Aligned local scope, raw cdecl vararg packets, and live formatter EDX.
__declspec(naked) void __fastcall
describe_model_transform_005d9240(void *, void *, void *) {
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
    mov ecx, [esi + 4Ch]
    mov edx, [esi + 48h]
    push eax
    mov eax, [esi + 44h]
    push ecx
    mov ecx, [esi + 40h]
    push edx
    mov edx, [esi + 3Ch]
    push eax
    lea edi, [ebx + 4]
    push ecx
    push edx
    push edi
    push offset transform_position_format_007539e8
    call renderer_diagnostic_006c70b5
    mov eax, [esi + 68h]
    mov ecx, [esi + 64h]
    mov edx, [esi + 58h]
    push eax
    mov eax, [esi + 54h]
    push ecx
    mov ecx, [esi + 60h]
    push edx
    mov edx, [esi + 5Ch]
    push eax
    push ecx
    push edx
    push edi
    push offset transform_angles_format_00753a00
    call renderer_diagnostic_006c70b5
    mov ecx, [esi + 6Ch]
    add esp, 40h
    test ecx, ecx
    jz close_scope
    mov eax, [ecx]
    push ebx
    call dword ptr [eax + 0Ch]
  close_scope:
    lea ecx, [esp + 0Ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret 4
  }
}

__declspec(naked) Word __fastcall query_model_transform_005d92d0(void *, void *,
                                                                 void *) {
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
    mov ecx, [esi + 6Ch]
    test ecx, ecx
    jz query_done
    mov edx, [ecx]
    push edi
    call dword ptr [edx + 10h]
  query_done:
    pop edi
    pop esi
    ret 4
  }
}

__declspec(naked) void *__fastcall
clone_model_transform_005d9300(void *, void *, void *) {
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
    jnz clone_hit
    push edi
    call create_model_transform_005d7b00
    mov edi, eax
    test edi, edi
    jz clone_done
    push esi
    push edi
    mov ecx, ebx
    call copy_model_transform_005d91b0
    test al, al
    push edi
    jnz clone_insert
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
archive_transform_descriptor_005e0300(void *object, void *edx,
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
  auto *const bytes = static_cast<unsigned char *>(object);
  for (Word offset = 0x3c; offset != 0x6c; offset += 8) {
    if (!archive->transferBytes(bytes + offset, 8))
      return 0;
  }
  return archive->transferPersistentObject(
             &static_cast<ModelTransformFields *>(object)->child) != 0;
}

const char *__fastcall model_transform_class_005e3780(void *) {
  return transform_descriptor_class_00753f94;
}

__declspec(noinline) void *__fastcall
delete_model_transform_005e3790(void *object, void *, volatile Word flags) {
  dispose_model_transform_005d9110(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

const ModelTransformMethods transform_descriptor_table_006f7684{
    archive_transform_descriptor_005e0300, model_transform_class_005e3780,
    delete_model_transform_005e3790,       describe_model_transform_005d9240,
    query_model_transform_005d92d0,        clone_model_transform_005d9300,
    share_model_transform_005d9140,
};

} // namespace nr2003::server
#pragma runtime_checks("", restore)
