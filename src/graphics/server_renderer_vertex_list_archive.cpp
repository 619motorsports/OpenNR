#include "server_renderer_vertex_lists_internal.h"

#include "renderer_clone_methods.h"
#include "runtime/rts.h"
#include "server_renderer_vertex_channels.h"

#pragma runtime_checks("", off)
namespace nr2003::server::vertex_lists_detail {
namespace {
// No allocator here: it ran with B+1C as its out home. The archive cursor then
// reuses that same word; callbacks can change it or the record count in place.
__declspec(noinline) U __cdecl archive_records(Archive *archive, void *object,
                                               void *frame) {
  const auto initial_count = word(object, 0x94);
  word(frame, 0x14) = 0;
  if (!positive(initial_count))
    return 1;
  word(frame, 0x1c) = 0;
  do {
    const auto base = word(object, 0x98);
    auto *record = pointer(base + word(frame, 0x1c));
    if (!archive->transferString(static_cast<char **>(record)))
      return 0;
    for (U offset = 4; offset <= 0xc; offset += 4)
      if (!archive->transferBytes(add(record, offset), 4u))
        return 0;
    for (U offset = 0x14; offset != record_size; offset += 4) {
      const auto bytes = word(record, 0xc) * 8u;
      if (!archive->transferPointer(static_cast<void **>(add(record, offset)),
                                    bytes))
        return 0;
    }
    if (!archive->transferPointer(static_cast<void **>(add(record, 0x10)),
                                  word(record, 0xc) * 4u))
      return 0;
    const auto index = word(frame, 0x14) + 1u;
    const auto offset = word(frame, 0x1c) + record_size;
    const auto count = word(object, 0x94);
    word(frame, 0x14) = index;
    word(frame, 0x1c) = offset;
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(count))
      return 1;
  } while (true);
}
} // namespace

#define NR_POINTER_LANE(COUNT, OBJECT, ARC, FIELD, SIZE, ADDR)                 \
  __asm mov SIZE, [COUNT] __asm lea ADDR, [OBJECT + FIELD] __asm shl SIZE,     \
      3 __asm push SIZE __asm push ADDR __asm mov ecx,                         \
      ARC __asm call Archive::transferPointer __asm test eax,                  \
      eax __asm jz finished

__declspec(naked) U __fastcall archive_plain_vertices_005e0d00(void *, void *,
                                                               Archive *) {
  __asm {
        push ebx
        push esi
        mov esi, [esp+0ch]
        push edi
        mov edi, ecx
        push esi
        call archive_vertex_list_005e06f0
        cmp eax, 1
        jne failed
        lea eax, [esp+10h]
        push 4
        push eax
        mov ecx, esi
        mov dword ptr [esp+18h], 1
        call Archive::transferBytes
        test eax, eax
        jz finished
        cmp dword ptr [esi+5], 0
        jne vertices
        cmp dword ptr [esp+10h], 1
        jne failed
    vertices:
        lea ebx, [edi+70h]
        push 4
        push ebx
        mov ecx, esi
        call Archive::transferBytes
        test eax, eax
        jz finished
        mov eax, [ebx]
        cmp eax, 4098h
        jg failed
        lea ecx, [eax*8]
        lea edx, [edi+74h]
        push ecx
        push edx
        mov ecx, esi
        call Archive::transferPointer
        test eax, eax
        jz finished
  }
  NR_POINTER_LANE(ebx, edi, esi, 78h, eax, ecx)
  NR_POINTER_LANE(ebx, edi, esi, 7ch, edx, eax)
  NR_POINTER_LANE(ebx, edi, esi, 80h, ecx, edx)
  NR_POINTER_LANE(ebx, edi, esi, 84h, eax, ecx)
  NR_POINTER_LANE(ebx, edi, esi, 88h, edx, eax)
  NR_POINTER_LANE(ebx, edi, esi, 8ch, ecx, edx)
  __asm {
        mov eax, [ebx]
        lea ecx, [edi+0ch]
        push eax
        push esi
        call archive_vertex_channels_005e0750
        cmp eax, 1
        jne failed
        jmp finished
    failed:
        xor eax, eax
    finished:
        pop edi
        pop esi
        pop ebx
        ret 4
  }
}

__declspec(naked) U __fastcall archive_region_morph_005e0e60(void *, void *,
                                                             Archive *) {
  __asm {
        sub esp, 8
        push ebx
        push ebp
        push esi
        push edi
        mov edi, [esp+1ch]
        mov ebp, ecx
        push edi
        call archive_vertex_list_005e06f0
        cmp eax, 1
        jne failed
        lea eax, [esp+10h]
        push 4
        push eax
        mov ecx, edi
        mov dword ptr [esp+18h], 1
        call Archive::transferBytes
        test eax, eax
        jz finished
        cmp dword ptr [edi+5], 0
        jne vertices
        cmp dword ptr [esp+10h], 1
        jne failed
    vertices:
        lea esi, [ebp+70h]
        push 4
        push esi
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz finished
        mov eax, [esi]
        cmp eax, 4098h
        jg failed
        lea ecx, [eax*8]
        lea edx, [ebp+74h]
        push ecx
        push edx
        mov ecx, edi
        call Archive::transferPointer
        test eax, eax
        jz finished
  }
  NR_POINTER_LANE(esi, ebp, edi, 78h, eax, ecx)
  NR_POINTER_LANE(esi, ebp, edi, 7ch, edx, eax)
  NR_POINTER_LANE(esi, ebp, edi, 80h, ecx, edx)
  NR_POINTER_LANE(esi, ebp, edi, 84h, eax, ecx)
  NR_POINTER_LANE(esi, ebp, edi, 88h, edx, eax)
  NR_POINTER_LANE(esi, ebp, edi, 8ch, ecx, edx)
  NR_POINTER_LANE(esi, ebp, edi, 90h, eax, ecx)
  __asm {
        mov edx, [esi]
        lea ecx, [ebp+0ch]
        push edx
        push edi
        call archive_vertex_channels_005e0750
        cmp eax, 1
        jne failed
        lea esi, [ebp+94h]
        push 4
        push esi
        mov ecx, edi
        call Archive::transferBytes
        test eax, eax
        jz finished
        cmp dword ptr [edi+5], 0
        jne all_records
        mov esi, [esi]
        test esi, esi
        jle no_records
        imul edx, esi, 34h
        add edx, 4
        lea eax, [esp+1ch]
        push edx
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz allocation_failed
        mov eax, [esp+1ch]
        test eax, eax
        jz allocation_failed
        push esi
        push eax
        call initialize_records
        add esp, 8
        mov [ebp+98h], eax
        test eax, eax
        jz finished
        jmp all_records
    allocation_failed:
        mov dword ptr [ebp+98h], 0
        jmp failed
    no_records:
        mov dword ptr [ebp+98h], 0
    all_records:
        mov eax, esp
        push eax
        push ebp
        push edi
        call archive_records
        add esp, 0ch
        jmp finished
    failed:
        xor eax, eax
    finished:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 8
        ret 4
  }
}

#undef NR_POINTER_LANE
} // namespace nr2003::server::vertex_lists_detail
#pragma runtime_checks("", restore)
