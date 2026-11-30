#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server StateSwitchDescriptor requires the Win32 MSVC ABI.
#endif

#pragma runtime_checks("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl compare_strings_006c6040(const char *, const char *);

alignas(4) char state_switch_registration_name_00753714[22] =
    "StateSwitchDescriptor";
alignas(4) char state_switch_class_name_00753f7c[22] = "StateSwitchDescriptor";
alignas(4) char state_switch_weather_00753ee4[8] = "weather";
alignas(4) char state_switch_weekend_00753eec[8] = "weekend";
alignas(4) char state_switch_day_night_00753ef4[10] = "day_night";

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::word;

struct StateSwitchMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
static_assert(sizeof(StateSwitchMethods) == 0x18);
static_assert(offsetof(StateSwitchMethods, archive) == 0x00 &&
              offsetof(StateSwitchMethods, name) == 0x04 &&
              offsetof(StateSwitchMethods, destroy) == 0x08 &&
              offsetof(StateSwitchMethods, describe) == 0x0c &&
              offsetof(StateSwitchMethods, query) == 0x10 &&
              offsetof(StateSwitchMethods, clone) == 0x14);
extern const StateSwitchMethods state_switch_table_006f766c;

struct StatePair {
  Word values[2];
};
#pragma pack(push, 1)
struct StateSwitchFields {
  const StateSwitchMethods *table;
  Byte inherited[0x38];
  Byte selected_only;
  char *name;
  std::int32_t child_count;
  Word period[2];
  StatePair *pairs;
  PersistentObject **children;
};
#pragma pack(pop)
static_assert(sizeof(StatePair) == 8 && sizeof(StateSwitchFields) == 0x55);
static_assert(offsetof(StateSwitchFields, table) == 0x00 &&
              offsetof(StateSwitchFields, selected_only) == 0x3c &&
              offsetof(StateSwitchFields, name) == 0x3d &&
              offsetof(StateSwitchFields, child_count) == 0x41 &&
              offsetof(StateSwitchFields, period) == 0x45 &&
              offsetof(StateSwitchFields, pairs) == 0x4d &&
              offsetof(StateSwitchFields, children) == 0x51);

} // namespace

// The base constructor's EDX remains live for callers.
__declspec(naked) void *__fastcall
construct_model_state_switch_005d8dc0(void *) {
  __asm {
        push esi
        mov esi, ecx
        call construct_grouping_node_005d88b0
        xor eax, eax
        mov dword ptr [esi], offset state_switch_table_006f766c
        mov [esi + 3ch], al
        mov [esi + 3dh], eax
        mov [esi + 41h], eax
        mov [esi + 45h], eax
        mov [esi + 49h], eax
        mov [esi + 4dh], eax
        mov [esi + 51h], eax
        mov eax, esi
        pop esi
        ret
  }
}

__declspec(naked) void *__cdecl create_model_state_switch_005d7a20() {
  __asm {
        push ecx
        lea eax, [esp]
        push 55h
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je create_failed
        mov ecx, [esp]
        test ecx, ecx
        je create_failed
        call construct_model_state_switch_005d8dc0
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

__declspec(naked) Word __fastcall
allocate_state_switch_pairs_005d8ef0(void *, void *, Word) {
  __asm {
        mov eax, [esp + 4h]
        lea edx, [esp + 4h]
        lea ecx, [eax * 8]
        push ecx
        push edx
        call _memAlloc
        mov ecx, [esp + 0ch]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, ecx
        ret 4h
  }
}

// Live register/flags and original stack homes couple this copy's callback
// edges.
__declspec(naked) Byte __fastcall
copy_model_state_switch_005d8df0(void *, void *, void *, void *) {
  __asm {
        push ecx
        mov eax, [esp + 0ch]
        push ebx
        mov ebx, [esp + 0ch]
        push ebp
        push esi
        push eax
        push ebx
        mov ebp, ecx
        call copy_grouping_node_data_005d88e0
        test al, al
        mov byte ptr [esp + 14h], al
        je copy_done
        mov cl, [ebp + 3ch]
        push edi
        mov [ebx + 3ch], cl
        mov edx, [ebp + 41h]
        mov [ebx + 41h], edx
        mov eax, [ebp + 45h]
        mov [ebx + 45h], eax
        mov ecx, [ebp + 49h]
        mov [ebx + 49h], ecx
        mov edi, [ebp + 3dh]
        or ecx, -1
        xor eax, eax
        repne scasb
        not ecx
        lea edx, [esp + 10h]
        push ecx
        push edx
        call _memAlloc
        mov ecx, [esp + 18h]
        add esp, 8h
        neg eax
        sbb eax, eax
        and eax, ecx
        mov ecx, ebp
        mov [ebx + 3dh], eax
        mov eax, [ebp + 41h]
        push eax
        call allocate_state_switch_pairs_005d8ef0
        mov [ebx + 4dh], eax
        mov ecx, [ebp + 41h]
        push ecx
        call allocate_model_child_array_005d8860
        mov edx, [ebx + 3dh]
        add esp, 4h
        test edx, edx
        mov [ebx + 51h], eax
        pop edi
        je copy_failed
        mov ecx, [ebx + 4dh]
        test ecx, ecx
        je copy_failed
        test eax, eax
        je copy_failed
        mov ecx, [ebp + 3dh]
    copy_text:
        mov al, [ecx]
        inc ecx
        mov [edx], al
        inc edx
        test al, al
        jne copy_text
        mov eax, [ebp + 41h]
        xor esi, esi
        test eax, eax
        jle copy_success
    copy_child:
        mov edx, [ebp + 4dh]
        mov eax, [ebx + 4dh]
        mov ecx, [edx + esi * 8]
        mov [eax + esi * 8], ecx
        mov edx, [edx + esi * 8 + 4h]
        mov [eax + esi * 8 + 4h], edx
        mov eax, [ebp + 51h]
        mov ecx, [eax + esi * 4]
        mov eax, [esp + 18h]
        push eax
        mov edx, [ecx]
        call dword ptr [edx + 14h]
        mov ecx, [ebx + 51h]
        mov [ecx + esi * 4], eax
        mov edx, [ebx + 51h]
        cmp dword ptr [edx + esi * 4], 0
        je copy_failed
        mov eax, [ebp + 41h]
        inc esi
        cmp esi, eax
        jl copy_child
    copy_success:
        mov al, [esp + 14h]
    copy_done:
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 8h
    copy_failed:
        pop esi
        pop ebp
        xor al, al
        pop ebx
        pop ecx
        ret 8h
  }
}

void __fastcall dispose_model_state_switch_005d8f80(void *object) {
  auto *const fields = static_cast<volatile StateSwitchFields *>(object);
  auto *const name = fields->name;
  fields->table = &state_switch_table_006f766c;
  if (name)
    _memFree(name);
  auto *const pairs = fields->pairs;
  fields->name = nullptr;
  if (pairs)
    _memFree(pairs);
  auto *const initial_children = fields->children;
  fields->pairs = nullptr;
  if (initial_children) {
    for (std::int32_t i = 0; i < fields->child_count; ++i)
      PersistentObject::release(fields->children[i]);
  }
  if (auto *const children = fields->children)
    _memFree(children);
  fields->children = nullptr;
  fields->child_count = 0;
  dispose_grouping_node_005d88d0(object);
}

const char *__fastcall model_state_switch_class_005e3740(void *) {
  return state_switch_class_name_00753f7c;
}

void *__fastcall delete_model_state_switch_005e3750(void *object, void *,
                                                    volatile Word flags) {
  dispose_model_state_switch_005d8f80(object);
  if ((reinterpret_cast<const volatile Byte &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// The child callback receives the live array in EAX; begin/end reuse the
// caller's home.
__declspec(naked) void __fastcall
describe_model_state_switch_005d9000(void *, void *, void *) {
  __asm {
        push ebx
        mov ebx, [esp + 8h]
        push esi
        push edi
        mov edi, ecx
        lea ecx, [esp + 10h]
        push edi
        push ebx
        call begin_renderer_description_005d86a0
        mov eax, [edi + 41h]
        xor esi, esi
        test eax, eax
        jle describe_end
    describe_child:
        mov eax, [edi + 51h]
        push ebx
        mov ecx, [eax + esi * 4]
        mov edx, [ecx]
        call dword ptr [edx + 0ch]
        mov eax, [edi + 41h]
        inc esi
        cmp esi, eax
        jl describe_child
    describe_end:
        lea ecx, [esp + 10h]
        call end_renderer_description_005d86f0
        pop edi
        pop esi
        pop ebx
        ret 4h
  }
}

__declspec(naked) Word __fastcall
query_model_state_switch_005d9040(void *, void *, void *) {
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
        mov ecx, [esi + 41h]
        xor edi, edi
        test ecx, ecx
        jle query_done
    query_child:
        mov ecx, [esi + 51h]
        push ebx
        mov ecx, [ecx + edi * 4]
        mov edx, [ecx]
        call dword ptr [edx + 10h]
        test eax, eax
        jne query_done
        mov ecx, [esi + 41h]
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

__declspec(naked) void *__fastcall
clone_model_state_switch_005d9080(void *, void *, void *) {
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
        call create_model_state_switch_005d7a20
        mov edi, eax
        test edi, edi
        je clone_done
        push esi
        push edi
        mov ecx, ebx
        call copy_model_state_switch_005d8df0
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
__declspec(noinline) Word __cdecl
archive_state_switch_fields(void *object, Archive *archive,
                            volatile Word *version, volatile Byte *scope_home) {
  auto *const fields = static_cast<volatile StateSwitchFields *>(object);
  *version = 2;
  if (!archive->transferBytes(const_cast<Word *>(version), 4))
    return 0;
  if (!word(archive, 5) && static_cast<std::int32_t>(*version) < 1)
    return 0;
  if (!archive->transferString(const_cast<char **>(&fields->name)))
    return 0;
  if (word(archive, 5) || static_cast<std::int32_t>(*version) >= 2) {
    if (!archive->transferBytes(const_cast<Byte *>(&fields->selected_only), 1))
      return 0;
  }
  if (!word(archive, 5) &&
      (!compare_strings_006c6040(fields->name, state_switch_weather_00753ee4) ||
       !compare_strings_006c6040(fields->name, state_switch_weekend_00753eec) ||
       !compare_strings_006c6040(fields->name,
                                 state_switch_day_night_00753ef4)))
    fields->selected_only = 1;
  if (!archive->transferBytes(const_cast<std::int32_t *>(&fields->child_count),
                              4))
    return 0;
  if (!archive->transferBytes(const_cast<Word *>(&fields->period[0]), 8))
    return 0;
  if (!archive->transferPointer(
          reinterpret_cast<void **>(const_cast<StatePair **>(&fields->pairs)),
          static_cast<Word>(fields->child_count) * 8u + 8u))
    return 0;
  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(
              const_cast<PersistentObject ***>(&fields->children)),
          static_cast<Word>(fields->child_count) * 4u))
    return 0;
  if (fields->children) {
    const auto selected_only = fields->selected_only;
    auto &scope = *static_cast<volatile Byte *>(add(archive, 0x0a));
    *scope_home = scope;
    if (selected_only)
      scope = 0;
    for (std::int32_t i = 0; i < fields->child_count; ++i) {
      if (!archive->transferPersistentObject(fields->children + i))
        return 0;
    }
    if (fields->selected_only)
      scope = *scope_home;
  }
  return 1;
}
} // namespace

// Keep base-call registers, version scratch, and the caller's scope byte
// distinct.
__declspec(naked) Word __fastcall
archive_model_state_switch_005e0150(void *, void *, Archive *) {
  __asm {
        push ecx
        push ebx
        push ebp
        push esi
        mov esi, [esp + 14h]
        push edi
        push esi
        mov edi, ecx
        call archive_model_transform_005dfed0
        cmp eax, 1
        jne archive_base_failed
        lea eax, [esp + 10h]
        lea edx, [esp + 18h]
        push edx
        push eax
        push esi
        push edi
        call archive_state_switch_fields
        add esp, 10h
        jmp archive_done
    archive_base_failed:
        xor eax, eax
    archive_done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        pop ecx
        ret 4h
  }
}

namespace {
const StateSwitchMethods state_switch_table_006f766c{
    archive_model_state_switch_005e0150, model_state_switch_class_005e3740,
    delete_model_state_switch_005e3750,  describe_model_state_switch_005d9000,
    query_model_state_switch_005d9040,   clone_model_state_switch_005d9080,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_state_switch_005d7a60() {
  using nr::physics::ModelDescriptorRegistration;
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (0x00f6d3a8u - 0x00760000u));
  record->name = state_switch_registration_name_00753714;
  record->factory = create_model_state_switch_005d7a20;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d7a50() {
  __asm { jmp register_model_state_switch_005d7a60 }
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
