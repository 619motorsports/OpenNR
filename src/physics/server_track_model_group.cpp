#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server GroupDescriptor requires Win32 MSVC.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char group_registration_name_007536f0[16] = "GroupDescriptor";
char group_descriptor_name_00753f58[16] = "GroupDescriptor";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;

struct GroupMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
static_assert(sizeof(GroupMethods) == 0x18);
static_assert(offsetof(GroupMethods, archive) == 0x00);
static_assert(offsetof(GroupMethods, name) == 0x04);
static_assert(offsetof(GroupMethods, destroy) == 0x08);
static_assert(offsetof(GroupMethods, describe) == 0x0c);
static_assert(offsetof(GroupMethods, query) == 0x10);
static_assert(offsetof(GroupMethods, clone) == 0x14);
extern const GroupMethods group_descriptor_table_006f763c;

struct GroupFields {
  const GroupMethods *table;
  unsigned char inherited[0x38];
  std::int32_t child_count;
  PersistentObject **children;
};
static_assert(sizeof(GroupFields) == 0x44);
static_assert(offsetof(GroupFields, child_count) == 0x3c);
static_assert(offsetof(GroupFields, children) == 0x40);
} // namespace

// 005D8860. _memAlloc overwrites the original incoming count home.
__declspec(noinline) Word __cdecl
allocate_model_child_array_005d8860(volatile Word count_home) {
  const Word bytes = count_home << 2u;
  const auto status = _memAlloc(
      reinterpret_cast<void **>(const_cast<Word *>(&count_home)), bytes);
  const Word allocation = count_home;
  return status != 0 ? allocation : 0;
}

// 005D8910. The base returns the receiver in EDX as well as EAX.
__declspec(naked) void *__fastcall construct_model_group_005d8910(void *) {
  __asm {
        push esi
        mov esi, ecx
        call construct_grouping_node_005d88b0
        xor eax, eax
        mov dword ptr [esi], offset group_descriptor_table_006f763c
        mov [esi + 3ch], eax
        mov [esi + 40h], eax
        mov eax, esi
        pop esi
        ret
  }
}

// 005D7940. The allocator's output word initially contains incoming ECX.
__declspec(naked) void *__cdecl create_model_group_005d7940() {
  __asm {
        push ecx
        lea eax, [esp]
        push 44h
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je create_failed
        mov ecx, [esp]
        test ecx, ecx
        je create_failed
        call construct_model_group_005d8910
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

// 005D8930. AL is status; the context argument's low byte saves it.
__declspec(naked) std::uint8_t __fastcall
copy_model_group_005d8930(void *, void *, void *, void *) {
  __asm {
        push ebx
        mov ebx, [esp + 0ch]
        push ebp
        mov ebp, [esp + 0ch]
        push esi
        push edi
        push ebx
        push ebp
        mov edi, ecx
        call copy_grouping_node_data_005d88e0
        test al, al
        mov byte ptr [esp + 18h], al
        je copy_done
        mov eax, [edi + 3ch]
        mov [ebp + 3ch], eax
        mov ecx, [edi + 3ch]
        push ecx
        call allocate_model_child_array_005d8860
        add esp, 4h
        mov [ebp + 40h], eax
        test eax, eax
        je copy_failed
        mov eax, [edi + 3ch]
        xor esi, esi
        test eax, eax
        jle copy_success
    copy_child:
        mov edx, [edi + 40h]
        push ebx
        mov ecx, [edx + esi * 4]
        mov eax, [ecx]
        call dword ptr [eax + 14h]
        mov ecx, [ebp + 40h]
        mov [ecx + esi * 4], eax
        mov edx, [ebp + 40h]
        cmp dword ptr [edx + esi * 4], 0
        je copy_failed
        mov eax, [edi + 3ch]
        inc esi
        cmp esi, eax
        jl copy_child
    copy_success:
        mov al, byte ptr [esp + 18h]
        jmp copy_done
    copy_failed:
        xor al, al
    copy_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 8h
  }
}

// 005D89B0. The initial array is a gate, not the array used across callbacks.
__declspec(noinline) void __fastcall
dispose_model_group_005d89b0(void *object) {
  auto *const group = static_cast<volatile GroupFields *>(object);
  auto *const initial_children = group->children;
  group->table = &group_descriptor_table_006f763c;
  if (initial_children != nullptr) {
    for (std::int32_t index = 0; index < group->child_count; ++index)
      PersistentObject::release(group->children[index]);
  }
  if (auto *const children = group->children)
    _memFree(children);
  group->children = nullptr;
  group->child_count = 0;
  dispose_grouping_node_005d88d0(object);
}

// 005DFF40. Use our own incoming argument home and keep the captured archive.
__declspec(noinline) Word __fastcall
archive_model_children_005dff40(void *object, void *edx,
                                Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version = reinterpret_cast<volatile Word *>(&archive_home);
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  *version = 1;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  if (word(archive, 5) == 0 && *version != 1)
    return 0;

  auto *const group = static_cast<volatile GroupFields *>(object);
  if (!archive->transferBytes(const_cast<std::int32_t *>(&group->child_count),
                              4))
    return 0;
  auto *const array_home = const_cast<PersistentObject ***>(&group->children);
  if (!archive->transferPointerButNotData(reinterpret_cast<void **>(array_home),
                                          static_cast<Word>(group->child_count)
                                              << 2u))
    return 0;
  if (group->children != nullptr) {
    for (std::int32_t index = 0; index < group->child_count; ++index) {
      if (!archive->transferPersistentObject(group->children + index))
        return 0;
    }
  }
  return 1;
}

const char *__fastcall model_group_class_005e36c0(void *) {
  return group_descriptor_name_00753f58;
}

void *__fastcall delete_model_group_005e36d0(void *object, void *,
                                             volatile Word flags) {
  dispose_model_group_005d89b0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// 005D8A10. Begin/end share the overwritten home; children use the original
// context.
__declspec(noinline) void __fastcall
describe_model_group_005d8a10(void *object, void *edx, void *context_home) {
  void *const context = context_home;
  auto *const scope = &context_home;
  begin_renderer_description_005d86a0(scope, edx, context, object);
  auto *const group = static_cast<const volatile GroupFields *>(object);
  using Describe = void(__fastcall *)(void *, void *, void *);
  for (std::int32_t index = 0; index < group->child_count; ++index) {
    auto *const child = group->children[index];
    auto *const table = *reinterpret_cast<void **volatile *>(child);
    reinterpret_cast<Describe>(table[3])(child, table, context);
  }
  end_renderer_description_005d86f0(scope);
}

// 005D8A50. The visitor gets inherited EDX; each child gets its table in EDX.
__declspec(naked) Word __fastcall query_model_group_005d8a50(void *, void *,
                                                             void *) {
  __asm {
        push ebx
        mov ebx, [esp + 8h]
        push esi
        mov esi, ecx
        mov eax, [ebx]
        push edi
        push esi
        mov ecx, ebx
        call dword ptr [eax + 8h]
        test eax, eax
        jne query_done
        mov ecx, [esi + 3ch]
        xor edi, edi
        test ecx, ecx
        jle query_done
    query_child:
        mov ecx, [esi + 40h]
        push ebx
        mov ecx, [ecx + edi * 4]
        mov edx, [ecx]
        call dword ptr [edx + 10h]
        test eax, eax
        jne query_done
        mov ecx, [esi + 3ch]
        inc edi
        cmp edi, ecx
        jl query_child
    query_done:
        pop edi
        pop esi
        pop ebx
        ret 4h
  }
}

// 005D8A90. Keep lookup's ECX into the factory and factory's EDX into copy.
__declspec(naked) void *__fastcall clone_model_group_005d8a90(void *, void *,
                                                              void *) {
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
        call create_model_group_005d7940
        mov edi, eax
        test edi, edi
        je clone_done
        push esi
        push edi
        mov ecx, ebx
        call copy_model_group_005d8930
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

namespace {
const GroupMethods group_descriptor_table_006f763c{
    archive_model_children_005dff40, model_group_class_005e36c0,
    delete_model_group_005e36d0,     describe_model_group_005d8a10,
    query_model_group_005d8a50,      clone_model_group_005d8a90,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_group_005d7980() {
  using nr::physics::ModelDescriptorRegistration;
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d390u - 0x00760000u));
  record->name = group_registration_name_007536f0;
  record->factory = create_model_group_005d7940;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d7970() {
  __asm { jmp register_model_group_005d7980 }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
