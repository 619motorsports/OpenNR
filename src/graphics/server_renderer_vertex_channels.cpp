#include "server_renderer_vertex_channels.h"

#include "physics/rts_persistent_fields.h"
#include "runtime/rts.h"

#include <cstddef>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server VertexChannels requires Win32 MSVC.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {
namespace {
using nr::physics::persistent_detail::word;
using DeleteChannel = decltype(&destroy_vertex_channels_005e38f0);
const DeleteChannel vertex_channels_table_006f7710[1]{
    destroy_vertex_channels_005e38f0};
struct VertexChannels {
  const DeleteChannel *table;
  void *slots[24];
};
static_assert(sizeof(VertexChannels) == 0x64);
static_assert(offsetof(VertexChannels, slots) == 4);

__declspec(noinline) void *__fastcall initialize_channel_fields(void *object) {
  auto &channels = *static_cast<volatile VertexChannels *>(object);
  for (auto &slot : channels.slots)
    slot = nullptr;
  channels.table = vertex_channels_table_006f7710;
  return object;
}

__declspec(noinline) std::uint32_t __fastcall
archive_channels_body(void *object, void *, Archive *archive,
                      std::uint32_t count, volatile std::int32_t *version) {
  *version = 3;
  if (!archive->transferBytes(const_cast<std::int32_t *>(version), 4))
    return 0;
  if (word(archive, 5) == 0 && *version > 3)
    return 0;
  auto &channels = *static_cast<VertexChannels *>(object);
  const auto size = count * 8u;
  for (unsigned i = 0; i != 4; ++i) {
    if (!archive->transferPointer(&channels.slots[i], size))
      return 0;
  }
  const auto first = (*version < 3 && word(archive, 5) == 0) ? 8u : 4u;
  for (unsigned i = first; i != 24; ++i) {
    if (!archive->transferPointer(&channels.slots[i], size))
      return 0;
  }
  return 1;
}
} // namespace

__declspec(naked) void *__fastcall initialize_vertex_channels_005d9b90(void *) {
  __asm {
    push edx
    call initialize_channel_fields
    pop edx
    xor ecx, ecx
    ret
  }
}

__declspec(noinline) void __fastcall
dispose_vertex_channels_005d9bf0(void *object) {
  auto &channels = *static_cast<volatile VertexChannels *>(object);
  auto *first = channels.slots[0];
  channels.table = vertex_channels_table_006f7710;
  if (first)
    _memFree(first);
  for (unsigned i = 1; i != 24; ++i) {
    if (auto *allocation = channels.slots[i])
      _memFree(allocation);
  }
  for (auto &slot : channels.slots)
    slot = nullptr;
}

void *__fastcall
destroy_vertex_channels_005e38f0(void *object, void *,
                                 volatile std::uint32_t flags) {
  dispose_vertex_channels_005d9bf0(object);
  if ((reinterpret_cast<const volatile unsigned char &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

// Physical count-home alias, forward MOVSD, and native AL/EAX/EDX/ECX exits.
__declspec(naked) bool __fastcall
copy_vertex_channels_005d9dd0(void *, void *, void *, void *, std::uint32_t) {
  __asm {
    push ecx
    push ebx
    mov ebx, [esp + 14h] // original count
    push ebp
    mov ebp, ecx
    push esi
    push edi
    push 4 // channel offset; below original saved words
    mov byte ptr [esp + 17h], 1 // high byte of saved ECX
  next_slot:
    mov ecx, [esp]
    mov eax, [ebp + ecx]
    test eax, eax
    je advance_slot
    lea esi, [8 * ebx]
    lea eax, [esp + 24h] // physical incoming count word
    push esi
    push eax
    call _memAlloc
    mov edx, [esp + 2Ch] // load out even on allocation failure
    mov ecx, [esp + 24h] // physical incoming destination word
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    mov edi, [esp]
    mov [ecx + edi], eax
    test eax, eax
    je allocation_failed
    mov edx, esi // residual EDX = wrapped byte count
    mov esi, [ebp + edi] // reload only after publishing destination
    mov edi, eax
    mov ecx, edx
    shr ecx, 2
    rep movsd
    jmp advance_slot
  allocation_failed:
    cmp dword ptr [esp], 60h
    je failed_last_slot
    mov byte ptr [esp + 17h], 0
  advance_slot:
    add dword ptr [esp], 4
    cmp dword ptr [esp], 64h
    jb next_slot
    mov al, byte ptr [esp + 17h]
    jmp copy_exit
  failed_last_slot:
    xor al, al
  copy_exit:
    add esp, 4
    pop edi
    pop esi
    pop ebp
    pop ebx
    pop ecx
    ret 0Ch
  }
}

__declspec(naked) std::uint32_t __fastcall
archive_vertex_channels_005e0750(void *, void *, Archive *, std::uint32_t) {
  __asm {
    push ecx
    mov eax, esp
    push eax
    push dword ptr [esp + 10h] // original count
    push dword ptr [esp + 10h] // original archive
    call archive_channels_body
    pop ecx // possibly overwritten version word
    ret 8
  }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
