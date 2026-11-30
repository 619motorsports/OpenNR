#include "graphics/renderer_clone_methods.h"
#include "graphics/server_renderer_vertex_channels.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include "track_model_grouping_node.h"

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server SelfLighting and TextureCoords require Win32 MSVC.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char self_lighting_registration_name_00753770[] = "SelfLightingDescriptor";
char texture_coords_registration_name_00753788[] = "TextureCoordsDescriptor";
char self_lighting_class_text_00753fd8[] = "SelfLightingDescriptor";
char texture_coords_class_text_00754024[] = "TextureCoordsDescriptor";
char diffuse_true_00753a68[] = "true";
char diffuse_false_00753a70[] = "false";
char diffuse_format_00753a78[] =
    "%sdiffuse light set, r, g, b = %s, %f, %f, %f\n";
char specular_true_00753aa8[] = "true";
char specular_false_00753ab0[] = "false";
char specular_format_00753ab8[] =
    "%sspecular light set, r, g, b = %s, %f, %f, %f\n";
char ambient_true_00753ae8[] = "true";
char ambient_false_00753af0[] = "false";
char ambient_format_00753af8[] =
    "%sambient light set, r, g, b = %s, %f, %f, %f\n";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::word;
using ArchiveSlot = Word(__fastcall *)(void *, void *, Archive *);
using NameSlot = const char *(__fastcall *)(void *);
using DeleteSlot = void *(__fastcall *)(void *, void *, Word);
using DescribeSlot = void(__fastcall *)(void *, void *, void *);
using QuerySlot = Word(__fastcall *)(void *, void *, void *);
using CloneSlot = void *(__fastcall *)(void *, void *, void *);
struct PrimaryMethods {
  ArchiveSlot archive;
  NameSlot name;
  DeleteSlot destroy;
  DescribeSlot describe;
  QuerySlot query;
  CloneSlot clone;
};
struct TextureCoordsMethods {
  PrimaryMethods primary;
  DeleteSlot secondary_destroy;
};
static_assert(sizeof(PrimaryMethods) == 0x18);
static_assert(sizeof(TextureCoordsMethods) == 0x1c);
static_assert(offsetof(TextureCoordsMethods, secondary_destroy) == 0x18);
extern const PrimaryMethods self_lighting_table_006f76d4;
extern const TextureCoordsMethods texture_coords_table_006f7740;

__declspec(noinline) void *__fastcall initialize_lighting_fields(void *object) {
  auto *bytes = static_cast<volatile unsigned char *>(object);
  for (unsigned i = 0x3c; i != 0x3f; ++i)
    bytes[i] = 0;
  for (unsigned i = 0x3f; i != 0x87; i += 8)
    word(object, i) = 0;
  word(object, 0x87) = 0;
  for (unsigned i = 0x43; i != 0x8b; i += 8)
    word(object, i) = 0x3ff00000;
  *static_cast<const PrimaryMethods *volatile *>(object) =
      &self_lighting_table_006f76d4;
  return object;
}

PersistentLoadingInfo **register_descriptor(Word address, char *name,
                                            void *(__cdecl *factory)()) {
  auto &record = *reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (address - 0x00760000u));
  record.name = name;
  record.factory = factory;
  auto *head = nr2003::core::LoadingHeadAccess::getHead();
  auto *cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record.next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(&record);
  return head;
}
} // namespace

__declspec(naked) void *__fastcall construct_self_lighting_005d9830(void *) {
  __asm {
    push esi
    mov esi, ecx
    call construct_grouping_node_005d88b0
    push edx
    mov ecx, esi
    call initialize_lighting_fields
    pop edx
    mov ecx, 3FF00000h
    pop esi
    ret
  }
}

__declspec(naked) void *__fastcall construct_texture_coords_005dab40(void *) {
  __asm {
    push esi
    mov esi, ecx
    mov edx, ecx
    call initialize_renderer_object_005d8710
    mov edx, esi // stock base leaves EDX undisturbed
    add esi, 0Ch
    mov ecx, esi
    call initialize_vertex_channels_005d9b90
    mov eax, offset texture_coords_table_006f7740
    lea ecx, [eax + 18h]
    mov [esi], ecx
    mov dword ptr [edx + 70h], 0
    mov [edx], eax
    mov eax, edx
    xor ecx, ecx
    pop esi
    ret
  }
}

#define DESCRIPTOR_FACTORY(NAME, SIZE, CONSTRUCTOR)                            \
  __declspec(naked) void *__cdecl NAME() {                                     \
    __asm { push ecx }                                                           \
    __asm { lea eax, [esp] }                                                   \
    __asm { push SIZE }                                                          \
    __asm { push eax }                                                         \
    __asm { call _memAlloc }                                                     \
    __asm {add esp, 8} __asm { test eax, eax }                                 \
    __asm { je factory_null }                                                    \
    __asm { mov ecx, [esp] }                                                   \
    __asm { test ecx, ecx }                                                       \
    __asm { je factory_null }                                                  \
    __asm { call CONSTRUCTOR }                                                   \
    __asm { test eax, eax }                                                    \
    __asm { je factory_done }                                                    \
    __asm { inc dword ptr[eax + 4] }                                           \
    __asm { factory_done: }                                                     \
    __asm { pop ecx }                                                          \
    __asm { ret }                                                               \
    __asm {                                                                    \
    factory_null:                                                              \
    }                                                                          \
    __asm { xor eax, eax }                                                        \
    __asm { pop ecx }                                                          \
    __asm { ret }                                                               \
  }
DESCRIPTOR_FACTORY(create_self_lighting_005d7be0, 8Bh,
                   construct_self_lighting_005d9830)
DESCRIPTOR_FACTORY(create_texture_coords_005d7c60, 74h,
                   construct_texture_coords_005dab40)
#undef DESCRIPTOR_FACTORY

__declspec(noinline) void __fastcall
dispose_self_lighting_005d98a0(void *object) {
  auto *child = reinterpret_cast<PersistentObject *>(word(object, 0x87));
  *static_cast<const PrimaryMethods *volatile *>(object) =
      &self_lighting_table_006f76d4;
  PersistentObject::release(child);
  word(object, 0x87) = 0;
  dispose_grouping_node_005d88d0(object);
}

__declspec(noinline) void __fastcall
dispose_texture_coords_005dab70(void *object) {
  *static_cast<const PrimaryMethods *volatile *>(object) =
      &texture_coords_table_006f7740.primary;
  word(object, 0x70) = 0;
  auto *channels = add(object, 0x0c);
  *static_cast<const DeleteSlot *volatile *>(channels) =
      &texture_coords_table_006f7740.secondary_destroy;
  dispose_vertex_channels_005d9bf0(channels);
  dispose_renderer_object_005d8730(object);
}

const char *__fastcall self_lighting_class_005e3840(void *) {
  return self_lighting_class_text_00753fd8;
}
const char *__fastcall texture_coords_class_005e3960(void *) {
  return texture_coords_class_text_00754024;
}
void *__fastcall destroy_self_lighting_005e3850(void *object, void *,
                                                volatile Word flags) {
  dispose_self_lighting_005d98a0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}
void *__fastcall destroy_texture_coords_005e3970(void *object, void *,
                                                 volatile Word flags) {
  dispose_texture_coords_005dab70(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}
__declspec(naked) void *__fastcall
adjust_destroy_texture_coords_005e4550(void *, void *, Word) {
  __asm {
    sub ecx, 0Ch
    jmp destroy_texture_coords_005e3970
  }
}

#define COPY_LIGHT_TRIPLE(A, B, C)                                             \
  __asm { mov ecx, [esi + A] }                                                      \
  __asm { mov[edi + A], ecx }                                                  \
  __asm { mov edx, [esi + B] }                                                      \
  __asm { mov[edi + B], edx }                                                  \
  __asm { mov eax, [esi + C] }                                                      \
  __asm { mov[edi + C], eax }

__declspec(naked) std::uint8_t __fastcall
copy_self_lighting_005d98d0(void *, void *, void *, void *) {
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
    mov cl, [esi + 3Ch]
    mov [edi + 3Ch], cl
    mov dl, [esi + 3Dh]
    mov [edi + 3Dh], dl
    mov al, [esi + 3Eh]
    mov [edi + 3Eh], al
  }
  COPY_LIGHT_TRIPLE(3Fh, 43h, 47h)
  COPY_LIGHT_TRIPLE(4Bh, 4Fh, 53h)
  COPY_LIGHT_TRIPLE(57h, 5Bh, 5Fh)
  COPY_LIGHT_TRIPLE(63h, 67h, 6Bh)
  COPY_LIGHT_TRIPLE(6Fh, 73h, 77h)
  COPY_LIGHT_TRIPLE(7Bh, 7Fh, 83h)
  __asm {
    mov ecx, [esi + 87h]
    test ecx, ecx
    je copy_done
    mov eax, [esp + 14h]
    mov edx, [ecx]
    push eax
    call dword ptr [edx + 14h]
    mov [edi + 87h], eax
    test eax, eax
    jne copy_done
    xor bl, bl
  copy_done:
    mov al, bl
    pop edi
    pop esi
    pop ebx
    ret 8
  }
}
#undef COPY_LIGHT_TRIPLE

__declspec(naked) bool __fastcall copy_texture_coords_005daba0(void *, void *,
                                                               void *, void *) {
  __asm {
    push ebx
    mov ebx, [esp + 0Ch]
    push esi
    push edi
    mov edi, [esp + 10h]
    push ebx
    push edi
    mov esi, ecx
    call copy_renderer_object_data_005d8800
    test al, al
    je copy_done
    mov eax, [esi + 70h]
    mov [edi + 70h], eax
    mov ecx, [esi + 70h]
    push ecx
    add edi, 0Ch
    push ebx
    push edi
    lea ecx, [esi + 0Ch]
    call copy_vertex_channels_005d9dd0
  copy_done:
    pop edi
    pop esi
    pop ebx
    ret 8
  }
}

// Push raw binary64 words high then low, ending with ECX=high and EDX=low of
// the first value.
#define PUSH_LIGHT_DIAGNOSTIC(BASE, FMT)                                       \
  __asm { mov ecx, [esi + BASE + 14h] }                                               \
  __asm { mov edx, [esi + BASE + 10h] }                                        \
  __asm { push ecx }                                                             \
  __asm { mov ecx, [esi + BASE + 0Ch] }                                        \
  __asm { push edx }                                                             \
  __asm { mov edx, [esi + BASE + 08h] }                                        \
  __asm { push ecx }                                                             \
  __asm { mov ecx, [esi + BASE + 04h] }                                        \
  __asm { push edx }                                                             \
  __asm { mov edx, [esi + BASE] }                                              \
  __asm { push ecx }                                                             \
  __asm { push edx }                                                           \
  __asm { push eax }                                                             \
  __asm { push edi }                                                           \
  __asm { push offset FMT }                                                       \
  __asm { call renderer_diagnostic_006c70b5 }                                  \
  __asm { add esp, 24h }

__declspec(naked) void __fastcall
describe_self_lighting_005d99a0(void *, void *, void *) {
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
    lea edi, [ebx + 4]
    cmp byte ptr [esi + 3Ch], 0
    mov eax, offset diffuse_true_00753a68
    jne diffuse_ready
    mov eax, offset diffuse_false_00753a70
  diffuse_ready:
  }
  PUSH_LIGHT_DIAGNOSTIC(3Fh, diffuse_format_00753a78)
  __asm {
    cmp byte ptr [esi + 3Dh], 0
    mov eax, offset specular_true_00753aa8
    jne specular_ready
    mov eax, offset specular_false_00753ab0
  specular_ready:
  }
  PUSH_LIGHT_DIAGNOSTIC(57h, specular_format_00753ab8)
  __asm {
    cmp byte ptr [esi + 3Eh], 0
    mov eax, offset ambient_true_00753ae8
    jne ambient_ready
    mov eax, offset ambient_false_00753af0
  ambient_ready:
  }
  PUSH_LIGHT_DIAGNOSTIC(6Fh, ambient_format_00753af8)
  __asm {
    mov ecx, [esi + 87h]
    test ecx, ecx
    je describe_close
    mov eax, [ecx]
    push ebx
    call dword ptr [eax + 0Ch]
  describe_close:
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
#undef PUSH_LIGHT_DIAGNOSTIC

__declspec(naked) Word __fastcall query_self_lighting_005d9a90(void *, void *,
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
    jne query_done
    mov ecx, [esi + 87h]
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

#define DESCRIPTOR_CLONE(NAME, FACTORY, COPY)                                  \
  __declspec(naked) void *__fastcall NAME(void *, void *, void *) {            \
    __asm { push ebx }                                                           \
    __asm { push esi }                                                         \
    __asm { mov esi, [esp + 0Ch] }                                                  \
    __asm { mov ebx, ecx }                                                     \
    __asm { push ebx }                                                           \
    __asm { mov ecx, esi }                                                     \
    __asm { mov eax, [esi] }                                                      \
    __asm { call dword ptr[eax + 0Ch] }                                        \
    __asm { test eax, eax }                                                       \
    __asm { jne clone_hit }                                                    \
    __asm { push edi }                                                           \
    __asm { call FACTORY }                                                     \
    __asm { mov edi, eax }                                                        \
    __asm { test edi, edi }                                                    \
    __asm { je clone_done }                                                      \
    __asm { push esi }                                                         \
    __asm { push edi }                                                           \
    __asm { mov ecx, ebx }                                                     \
    __asm { call COPY }                                                          \
    __asm { test al, al }                                                      \
    __asm { push edi }                                                           \
    __asm { jne clone_insert }                                                 \
    __asm { call PersistentObject::release }                                     \
    __asm {add esp, 4} __asm { xor edi, edi }                                  \
    __asm { jmp clone_done }                                                     \
    __asm {                                                                    \
    clone_insert:                                                              \
    }                                                                          \
    __asm { mov edx, [esi] }                                                      \
    __asm { push ebx }                                                         \
    __asm { mov ecx, esi }                                                        \
    __asm { call dword ptr[edx + 8] }                                          \
    __asm { clone_done: }                                                       \
    __asm { mov eax, edi }                                                     \
    __asm { pop edi }                                                            \
    __asm {                                                                    \
    clone_hit:                                                                 \
    }                                                                          \
    __asm { pop esi }                                                            \
    __asm { pop ebx }                                                          \
    __asm { ret 4 }                                                              \
  }
DESCRIPTOR_CLONE(clone_self_lighting_005d9ac0, create_self_lighting_005d7be0,
                 copy_self_lighting_005d98d0)
DESCRIPTOR_CLONE(clone_texture_coords_005dabe0, create_texture_coords_005d7c60,
                 copy_texture_coords_005daba0)
#undef DESCRIPTOR_CLONE

__declspec(noinline) Word __fastcall
archive_self_lighting_005e0580(void *object, void *edx,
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
  for (unsigned i = 0x3c; i != 0x3f; ++i) {
    if (!archive->transferBytes(add(object, i), 1))
      return 0;
  }
  for (unsigned i = 0x3f; i != 0x87; i += 8) {
    if (!archive->transferBytes(add(object, i), 8))
      return 0;
  }
  return archive->transferPersistentObject(
             static_cast<PersistentObject **>(add(object, 0x87))) != 0;
}

__declspec(noinline) Word __fastcall
archive_texture_coords_005e09e0(void *object, void *edx,
                                Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (archive_renderer_object_005dfe10(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (word(archive, 5) == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  if (!archive->transferBytes(add(object, 0x70), 4))
    return 0;
  const auto count = word(object, 0x70);
  if (count > 0x4098u)
    return 0;
  // Stock EDX is residual from the count transfer; Channels does not
  // consume incoming EDX. Use the incoming named register argument as-is.
  return archive_vertex_channels_005e0750(add(object, 0x0c), edx, archive,
                                          count) == 1;
}

namespace {
const PrimaryMethods self_lighting_table_006f76d4{
    archive_self_lighting_005e0580, self_lighting_class_005e3840,
    destroy_self_lighting_005e3850, describe_self_lighting_005d99a0,
    query_self_lighting_005d9a90,   clone_self_lighting_005d9ac0,
};
const TextureCoordsMethods texture_coords_table_006f7740{
    {archive_texture_coords_005e09e0, texture_coords_class_005e3960,
     destroy_texture_coords_005e3970, describe_renderer_object_005d87d0,
     query_renderer_object_005d87f0, clone_texture_coords_005dabe0},
    adjust_destroy_texture_coords_005e4550,
};
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_self_lighting_005d7c30() {
  return register_descriptor(0x00f6d3cc,
                             self_lighting_registration_name_00753770,
                             create_self_lighting_005d7be0);
}
__declspec(noinline) PersistentLoadingInfo **__cdecl
register_texture_coords_005d7ca0() {
  return register_descriptor(0x00f6d3e4,
                             texture_coords_registration_name_00753788,
                             create_texture_coords_005d7c60);
}
__declspec(naked) void __cdecl cpp_initializer_005d7c20() {
  __asm { jmp register_self_lighting_005d7c30 }
}
__declspec(naked) void __cdecl cpp_initializer_005d7c90() {
  __asm { jmp register_texture_coords_005d7ca0 }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
