#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_group.h"
#include "track_model_grouping_node.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server LodSwitchDescriptor requires the Win32 MSVC ABI.
#endif

#pragma runtime_checks("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char lod_registration_name_00753700[20] = "LodSwitchDescriptor";
char lod_descriptor_name_00753f68[20] = "LodSwitchDescriptor";
char lod_position_format_007539c0[24] = "%sx, y, z = %f, %f, %f\n";
char lod_distance_format_007539d8[13] = "%sdist = %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::word;

struct LodMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
static_assert(sizeof(LodMethods) == 0x18);
static_assert(offsetof(LodMethods, archive) == 0x00);
static_assert(offsetof(LodMethods, name) == 0x04);
static_assert(offsetof(LodMethods, destroy) == 0x08);
static_assert(offsetof(LodMethods, describe) == 0x0c);
static_assert(offsetof(LodMethods, query) == 0x10);
static_assert(offsetof(LodMethods, clone) == 0x14);
extern const LodMethods lod_descriptor_table_006f7654;

#pragma pack(push, 1)
struct LodFields {
  const LodMethods *table;
  unsigned char inherited[0x38];
  std::int32_t count;
  void *samples;
  PersistentObject **children;
  Word position_x[2];
  Word position_y[2];
  Word position_z[2];
  unsigned char option;
};
#pragma pack(pop)
static_assert(sizeof(LodFields) == 0x61);
static_assert(offsetof(LodFields, count) == 0x3c);
static_assert(offsetof(LodFields, samples) == 0x40);
static_assert(offsetof(LodFields, children) == 0x44);
static_assert(offsetof(LodFields, position_x) == 0x48);
static_assert(offsetof(LodFields, position_y) == 0x50);
static_assert(offsetof(LodFields, position_z) == 0x58);
static_assert(offsetof(LodFields, option) == 0x60);

} // namespace

// Caller's live EDX from the base constructor survives untouched.
__declspec(naked) void *__fastcall construct_model_lod_005d8ae0(void *) {
  __asm {
        push esi
        mov esi, ecx
        call construct_grouping_node_005d88b0
        xor eax, eax
        mov dword ptr [esi], offset lod_descriptor_table_006f7654
        mov [esi + 3ch], eax
        mov [esi + 40h], eax
        mov [esi + 44h], eax
        mov [esi + 48h], eax
        mov [esi + 4ch], eax
        mov [esi + 50h], eax
        mov [esi + 54h], eax
        mov [esi + 58h], eax
        mov [esi + 5ch], eax
        mov [esi + 60h], al
        mov eax, esi
        pop esi
        ret
  }
}

// The allocator's output home starts as the saved ECX word.
__declspec(naked) void *__cdecl create_model_lod_005d79b0() {
  __asm {
        push ecx
        lea eax, [esp]
        push 61h
        push eax
        call _memAlloc
        add esp, 8h
        test eax, eax
        je create_failed
        mov ecx, [esp]
        test ecx, ecx
        je create_failed
        call construct_model_lod_005d8ae0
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

// The sample allocation uses the actual caller stack word as out storage.
__declspec(naked) Word __fastcall
allocate_model_lod_samples_005d8b20(void *, void *, Word) {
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

__declspec(noinline) void __fastcall dispose_model_lod_005d8b50(void *object) {
  auto *const lod = static_cast<volatile LodFields *>(object);
  auto *const samples = lod->samples;
  lod->table = &lod_descriptor_table_006f7654;
  if (samples)
    _memFree(samples);
  auto *const initial_children = lod->children;
  lod->samples = nullptr;
  if (initial_children) {
    for (std::int32_t index = 0; index < lod->count; ++index)
      PersistentObject::release(lod->children[index]);
  }
  if (auto *const children = lod->children)
    _memFree(children);
  lod->children = nullptr;
  lod->count = 0;
  dispose_grouping_node_005d88d0(object);
}

// Keep EDX and byte-return semantics on each branch; reload the live stack
// context and destination child slot around the child table dispatch.
__declspec(naked) std::uint8_t __fastcall
copy_model_lod_005d8bc0(void *, void *, void *, void *) {
  __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        push ecx
        mov eax, [ebp + 0ch]
        push ebx
        mov ebx, [ebp + 8h]
        push esi
        push edi
        push eax
        push ebx
        mov edi, ecx
        call copy_grouping_node_data_005d88e0
        test al, al
        mov byte ptr [esp + 0fh], al
        je copy_done

        mov ecx, [edi + 3ch]
        mov [ebx + 3ch], ecx
        mov edx, [edi + 48h]
        mov [ebx + 48h], edx
        mov eax, [edi + 4ch]
        mov [ebx + 4ch], eax
        mov ecx, [edi + 50h]
        mov [ebx + 50h], ecx
        mov edx, [edi + 54h]
        mov [ebx + 54h], edx
        mov eax, [edi + 58h]
        mov [ebx + 58h], eax
        mov ecx, [edi + 5ch]
        mov [ebx + 5ch], ecx
        mov dl, [edi + 60h]
        mov [ebx + 60h], dl

        mov eax, [edi + 3ch]
        push eax
        mov ecx, edi
        call allocate_model_lod_samples_005d8b20
        mov [ebx + 40h], eax
        mov ecx, [edi + 3ch]
        push ecx
        call allocate_model_child_array_005d8860
        mov ecx, [ebx + 40h]
        add esp, 4h
        test ecx, ecx
        mov [ebx + 44h], eax
        je copy_failed
        test eax, eax
        je copy_failed
        mov eax, [edi + 3ch]
        xor esi, esi
        test eax, eax
        jle copy_success
    copy_child:
        mov edx, [edi + 40h]
        mov eax, [ebx + 40h]
        mov ecx, [edx + esi * 8]
        mov [eax + esi * 8], ecx
        mov edx, [edx + esi * 8 + 4h]
        mov [eax + esi * 8 + 4h], edx
        mov eax, [edi + 44h]
        mov ecx, [eax + esi * 4]
        mov eax, [ebp + 0ch]
        push eax
        mov edx, [ecx]
        call dword ptr [edx + 14h]
        mov ecx, [ebx + 44h]
        mov [ecx + esi * 4], eax
        mov edx, [ebx + 44h]
        cmp dword ptr [edx + esi * 4], 0
        je copy_failed
        mov eax, [edi + 3ch]
        inc esi
        cmp esi, eax
        jl copy_child
    copy_success:
        mov al, byte ptr [esp + 0fh]
    copy_done:
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8h
    copy_failed:
        pop edi
        pop esi
        xor al, al
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8h
  }
}

// Two raw vararg packets and a shared native local scope. This deliberately
// does not load any sample or position into a floating-point register.
__declspec(naked) void __fastcall describe_model_lod_005d8ca0(void *, void *,
                                                              void *) {
  __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        push ecx
        push ebx
        mov ebx, [ebp + 8h]
        push esi
        mov esi, ecx
        push edi
        push esi
        push ebx
        lea ecx, [esp + 14h]
        call begin_renderer_description_005d86a0

        mov ecx, [esi + 5ch]
        mov edx, [esi + 58h]
        push ecx
        mov ecx, [esi + 54h]
        push edx
        mov edx, [esi + 50h]
        push ecx
        mov ecx, [esi + 4ch]
        push edx
        mov edx, [esi + 48h]
        lea eax, [ebx + 4h]
        push ecx
        push edx
        push eax
        push offset lod_position_format_007539c0
        call renderer_diagnostic_006c70b5
        mov eax, [esi + 3ch]
        add esp, 20h
        xor edi, edi
        test eax, eax
        jle describe_end
    describe_child:
        mov eax, [esi + 40h]
        mov ecx, [eax + edi * 8 + 4h]
        push ecx
        mov edx, [eax + edi * 8]
        lea eax, [ebx + 4h]
        push edx
        push eax
        push offset lod_distance_format_007539d8
        call renderer_diagnostic_006c70b5
        mov eax, [esi + 44h]
        add esp, 10h
        mov ecx, [eax + edi * 4]
        push ebx
        mov edx, [ecx]
        call dword ptr [edx + 0ch]
        mov eax, [esi + 3ch]
        inc edi
        cmp edi, eax
        jl describe_child
    describe_end:
        lea ecx, [esp + 0ch]
        call end_renderer_description_005d86f0
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 4h
  }
}

// The visitor inherits EDX; the children receive their own method tables.
__declspec(naked) Word __fastcall query_model_lod_005d8d30(void *, void *,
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
        mov ecx, [esi + 44h]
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

// Keep the register flow between lookup, construction, and AL-only copy.
__declspec(naked) void *__fastcall clone_model_lod_005d8d70(void *, void *,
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
        call create_model_lod_005d79b0
        mov edi, eax
        test edi, edi
        je clone_done
        push esi
        push edi
        mov ecx, ebx
        call copy_model_lod_005d8bc0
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

__declspec(noinline) Word __fastcall
archive_model_samples_005e0000(void *object, void *edx, Archive *archive_home) {
  Archive *const archive = archive_home;
  auto *const version =
      reinterpret_cast<volatile std::int32_t *>(&archive_home);
  if (archive_model_transform_005dfed0(object, edx, archive) != 1)
    return 0;
  *version = 2;
  if (!archive->transferBytes(const_cast<std::int32_t *>(version), 4))
    return 0;
  if (word(archive, 5) == 0 && *version > 2)
    return 0;

  auto *const lod = static_cast<volatile LodFields *>(object);
  if (!archive->transferBytes(const_cast<std::int32_t *>(&lod->count), 4) ||
      !archive->transferBytes(const_cast<Word *>(lod->position_x), 8) ||
      !archive->transferBytes(const_cast<Word *>(lod->position_y), 8) ||
      !archive->transferBytes(const_cast<Word *>(lod->position_z), 8))
    return 0;
  if (*version > 1 &&
      !archive->transferBytes(const_cast<unsigned char *>(&lod->option), 1))
    return 0;
  if (!archive->transferPointer(const_cast<void **>(&lod->samples),
                                static_cast<Word>(lod->count) << 3u))
    return 0;
  auto *const children_home = const_cast<PersistentObject ***>(&lod->children);
  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(children_home),
          static_cast<Word>(lod->count) << 2u))
    return 0;
  if (lod->children) {
    for (std::int32_t index = 0; index < lod->count; ++index) {
      if (!archive->transferPersistentObject(lod->children + index))
        return 0;
    }
  }
  return 1;
}

const char *__fastcall model_lod_class_005e3700(void *) {
  return lod_descriptor_name_00753f68;
}

void *__fastcall delete_model_lod_005e3710(void *object, void *,
                                           volatile Word flags) {
  dispose_model_lod_005d8b50(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

namespace {
const LodMethods lod_descriptor_table_006f7654{
    archive_model_samples_005e0000, model_lod_class_005e3700,
    delete_model_lod_005e3710,      describe_model_lod_005d8ca0,
    query_model_lod_005d8d30,       clone_model_lod_005d8d70,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_lod_005d79f0() {
  using nr::physics::ModelDescriptorRegistration;
  constexpr auto offset = 0x00f5d944u - 0x00760000u;
  static_assert(offset + sizeof(ModelDescriptorRegistration) <=
                sizeof(server_zero_state_00760000));
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + offset);
  record->name = lod_registration_name_00753700;
  record->factory = create_model_lod_005d79b0;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d79e0() {
  __asm { jmp register_model_lod_005d79f0 }
}

} // namespace nr2003::server

#pragma runtime_checks("", restore)
