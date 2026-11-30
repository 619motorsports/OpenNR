#include "graphics/renderer_clone_methods.h"
#include "rts_persistent_fields.h"
#include "server_track_model_transform.h"
#include "track_model_descriptor_startup.h"

#include <cstdint>
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server AnimatedTransformDescriptor requires Win32 MSVC.
#endif

#pragma intrinsic(__movsd)
#pragma runtime_checks("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern const ModelTransformMethods animated_transform_table_006f76a0;
static_assert(sizeof(ModelTransformMethods) == 0x1c);

char animated_transform_registration_name_0075372c[28] =
    "AnimatedTransformDescriptor";
char animated_transform_class_name_00753fa8[28] = "AnimatedTransformDescriptor";

namespace {
using Word = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

Word terminated_bytes(const char *text) {
  // The stock REPNE SCASB starts with ECX=0xffffffff and includes the NUL.
  Word remaining = 0xffffffffu;
  auto *cursor = reinterpret_cast<const volatile unsigned char *>(text);
  while (remaining != 0) {
    --remaining;
    if (*cursor++ == 0)
      break;
  }
  return ~remaining;
}

void copy_name(char *dest, const char *source) {
  auto *out = reinterpret_cast<volatile unsigned char *>(dest);
  auto *in = reinterpret_cast<const volatile unsigned char *>(source);
  unsigned char byte;
  do {
    byte = *in++;
    *out++ = byte;
  } while (byte != 0);
}

__declspec(noinline) void *__fastcall
share_animated_transform_payload(void *source, void *dest) {
  // Stock share assumes the factory succeeded; do not turn it into clone.
  for (Word offset = 0x3c; offset != 0x6c; offset += 4)
    word(dest, offset) = word(source, offset);
  word(dest, 0x74) = word(source, 0x74);

  void *allocation;
  const Word name_bytes =
      terminated_bytes(static_cast<const char *>(pointer(word(source, 0x70))));
  const int name_status = _memAlloc(&allocation, name_bytes);
  auto *const name =
      name_status != 0 ? static_cast<char *>(allocation) : nullptr;
  word(dest, 0x70) = address(name);
  if (name) {
    copy_name(name, static_cast<const char *>(pointer(word(source, 0x70))));
    const Word alloc_bytes = word(source, 0x74) << 5u;
    const int key_status = _memAlloc(&allocation, alloc_bytes);
    auto *const keys =
        key_status != 0 ? static_cast<unsigned long *>(allocation) : nullptr;
    word(dest, 0x78) = address(keys);
    if (keys) {
      const Word copy_count = word(source, 0x74);
      auto *const in =
          static_cast<const unsigned long *>(pointer(word(source, 0x78)));
      __movsd(keys, in, (copy_count << 5u) >> 2u);
    }
  }

  word(dest, 0x6c) = word(source, 0x6c);
  if (auto *const child = pointer(word(source, 0x6c)))
    word(child, 4) = word(child, 4) + 1u;
  return dest;
}
} // namespace

// Preserve the EDX from the real Transform constructor; return original in EAX.
__declspec(naked) void *__fastcall
construct_animated_transform_005d9350(void *) {
  __asm {
    push esi
    mov esi, ecx
    call construct_model_transform_005d90d0
    xor eax, eax
    mov dword ptr [esi], offset animated_transform_table_006f76a0
    mov [esi + 70h], eax
    mov [esi + 74h], eax
    mov [esi + 78h], eax
    mov eax, esi
    pop esi
    ret
  }
}

__declspec(noinline) void __fastcall
dispose_animated_transform_005d9370(void *object) {
  auto *const name = pointer(word(object, 0x70));
  word(object) = address(&animated_transform_table_006f76a0);
  if (name)
    _memFree(name);
  if (auto *const keys = pointer(word(object, 0x78)))
    _memFree(keys);
  word(object, 0x78) = 0;
  word(object, 0x70) = 0;
  word(object, 0x74) = 0;
  dispose_model_transform_005d9110(object);
}

// The physical allocator output home begins with incoming ECX.
__declspec(naked) void *__cdecl create_animated_transform_005d7a90() {
  __asm {
    push ecx
    lea eax, [esp]
    push 7ch
    push eax
    call _memAlloc
    add esp, 8h
    test eax, eax
    je factory_failed
    mov ecx, [esp]
    test ecx, ecx
    je factory_failed
    call construct_animated_transform_005d9350
    test eax, eax
    je factory_done
    inc dword ptr [eax + 4h]
  factory_done:
    pop ecx
    ret
  factory_failed:
    xor eax, eax
    pop ecx
    ret
  }
}

// At stock +18 the source is still in ECX when the factory is called.
__declspec(naked) void *__fastcall share_animated_transform_005d93c0(void *) {
  __asm {
    push ecx
    call create_animated_transform_005d7a90
    pop ecx
    mov edx, eax
    jmp share_animated_transform_payload
  }
}

// AL carries base-copy status. Both allocator outputs overwrite the original
// public context word, not either argument word passed to the base call.
__declspec(naked) Word __fastcall
copy_animated_transform_005d94c0(void *, void *, void *, void *) {
  __asm {
    mov eax, [esp + 8h]
    push ebx
    push ebp
    mov ebp, [esp + 0ch]
    push esi
    push edi
    push eax
    push ebp
    mov esi, ecx
    call copy_model_transform_005d91b0
    mov bl, al
    test bl, bl
    je copy_done

    mov ecx, [esi + 74h]
    xor eax, eax
    mov [ebp + 74h], ecx
    mov edi, [esi + 70h]
    or ecx, -1
    lea edx, [esp + 18h]
    repne scasb
    not ecx
    push ecx
    push edx
    call _memAlloc
    mov edx, [esp + 20h]
    add esp, 8h
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [ebp + 70h], eax
    je copy_alloc_failed

    mov edx, [esi + 70h]
  copy_name_bytes:
    mov cl, [edx]
    inc edx
    mov [eax], cl
    inc eax
    test cl, cl
    jne copy_name_bytes

    mov eax, [esi + 74h]
    shl eax, 5
    push eax
    lea eax, [esp + 1ch]
    push eax
    call _memAlloc
    mov edx, [esp + 20h]
    add esp, 8h
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [ebp + 78h], eax
    je copy_alloc_failed

    mov ecx, [esi + 74h]
    mov esi, [esi + 78h]
    shl ecx, 5
    mov edx, ecx
    mov edi, eax
    shr ecx, 2
    rep movsd
    mov ecx, edx
    and ecx, 3
    rep movsb
  copy_done:
    pop edi
    pop esi
    mov al, bl
    pop ebp
    pop ebx
    ret 8h
  copy_alloc_failed:
    pop edi
    pop esi
    pop ebp
    xor al, al
    pop ebx
    ret 8h
  }
}

__declspec(noinline) Word __fastcall
archive_animated_transform_005e03f0(void *object, void *edx,
                                    Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (archive_transform_descriptor_005e0300(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (archive->transferBytes(const_cast<Archive **>(&archive_home), 4) == 0)
    return 0;
  if (word(archive, 5) == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  if (archive->transferString(static_cast<char **>(add(object, 0x70))) == 0)
    return 0;
  auto *const count = add(object, 0x74);
  if (archive->transferBytes(count, 4) == 0)
    return 0;
  return archive->transferPointer(static_cast<void **>(add(object, 0x78)),
                                  word(count) << 5u) != 0;
}

const char *__fastcall animated_transform_class_005e37c0(void *) {
  return animated_transform_class_name_00753fa8;
}

__declspec(noinline) void *__fastcall
delete_animated_transform_005e37d0(void *object, void *, volatile Word flags) {
  dispose_animated_transform_005d9370(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) != 0 &&
      object)
    _memFree(object);
  return object;
}

// Keep the incoming visitor home as scope storage and the original visitor in
// EDI.
__declspec(naked) void __fastcall
describe_animated_transform_005d9570(void *, void *, void *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0ch]
    mov esi, ecx
    push esi
    push edi
    lea ecx, [esp + 14h]
    call begin_renderer_description_005d86a0
    mov ecx, [esi + 6ch]
    test ecx, ecx
    je describe_end
    mov eax, [ecx]
    push edi
    call dword ptr [eax + 0ch]
  describe_end:
    lea ecx, [esp + 0ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    ret 4h
  }
}

__declspec(naked) Word __fastcall
query_animated_transform_005d95a0(void *, void *, void *) {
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
    ret 4h
  }
}

__declspec(naked) void *__fastcall
clone_animated_transform_005d95d0(void *, void *, void *) {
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
    call create_animated_transform_005d7a90
    mov edi, eax
    test edi, edi
    je clone_done
    push esi
    push edi
    mov ecx, ebx
    call copy_animated_transform_005d94c0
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

const ModelTransformMethods animated_transform_table_006f76a0{
    archive_animated_transform_005e03f0, animated_transform_class_005e37c0,
    delete_animated_transform_005e37d0,  describe_animated_transform_005d9570,
    query_animated_transform_005d95a0,   clone_animated_transform_005d95d0,
    share_animated_transform_005d93c0,
};

__declspec(noinline) PersistentLoadingInfo **__cdecl
initialize_animated_transform_registration_005d7ad0() {
  auto *const record =
      reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
          server_zero_state_00760000 + (0x00f5d8fcu - 0x00760000u));
  record->name = animated_transform_registration_name_0075372c;
  record->factory = create_animated_transform_005d7a90;
  auto *const head = nr2003::core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}

__declspec(naked) void __cdecl cpp_initializer_005d7ac0() {
  __asm { jmp initialize_animated_transform_registration_005d7ad0 }
}
} // namespace nr2003::server

#pragma runtime_checks("", restore)
