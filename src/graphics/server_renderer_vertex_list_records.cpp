#include "server_renderer_vertex_lists_internal.h"

#include "runtime/rts.h"

#pragma runtime_checks("", off)
namespace nr2003::server {
using namespace vertex_lists_detail;

void __fastcall dispose_region_morph_record_005e3a20(void *record) {
  if (auto *name = pointer(word(record)))
    _memFree(name);
  for (U offset = 0x14; offset != record_size; offset += 4)
    if (auto *column = pointer(word(record, offset)))
      _memFree(column);
  if (auto *indices = pointer(word(record, 0x10)))
    _memFree(indices);
  for (U offset = 0x10; offset != record_size; offset += 4)
    word(record, offset) = 0;
  word(record, 0xc) = 0;
}

namespace vertex_lists_detail {
__declspec(noinline) U __cdecl initialize_records(void *allocation, U count) {
  word(allocation) = count;
  const auto records = address(allocation) + 4u;
  if (static_cast<std::int32_t>(count - 1u) >= 0) {
    auto cursor = records;
    do {
      for (U offset = 0; offset != record_size; offset += 4)
        word(pointer(cursor), offset) = 0;
      cursor += record_size;
    } while (--count);
  }
  return records;
}

namespace {
// The stock scratch-relative homes can alias a callback's output. Keep them
// at B+10..B+1C, and do not cache counts across stores into the mapped arrays.
__declspec(noinline) void __cdecl emit_remapped(void *frame, void *source_home,
                                                U index, U mapped) {
  const auto target = pointer(word(frame, 0x1c));
  const auto start = word(frame, 0x14);
  word(frame, 0x10) = mapped;
  const auto output = word(target, 0x10);
  forward_words(output + start * 4u, address(add(frame, 0x20)), mapped);
  if (!word(target, 0x14) || !word(target, 0x18) || !word(target, 0x1c))
    return;
  const auto copies = word(frame, 0x10);
  if (!positive(copies))
    return;
  auto cursor = word(frame, 0x14) * 8u;
  word(frame, 0x18) = copies;
  do {
    for (U offset = 0x14; offset != 0x20; offset += 4) {
      const auto source = pointer(word(source_home));
      const auto to = word(target, offset);
      const auto from = word(source, offset);
      const auto lower = word(pointer(from), index * 8u);
      word(pointer(to), cursor) = lower;
      const auto upper = word(pointer(from), index * 8u + 4u);
      word(pointer(to), cursor + 4u) = upper;
    }
    cursor += 8u;
    const auto remaining = word(frame, 0x18) - 1u;
    word(frame, 0x18) = remaining;
    if (!remaining)
      break;
  } while (true);
}
} // namespace

// SRC and EBX are held above the allocator; HOME identifies the actual out
// word (copy: incoming source word, remap: scratch's B+10 word).
#define NR_RECORD_NAME(SRC, HOME)                                              \
  __asm test edi, edi __asm jz name_done __asm or ecx, -1 __asm xor eax,       \
      eax __asm repne scasb __asm not ecx __asm lea eax,                       \
      [esp +                                                                   \
       HOME] __asm push ecx __asm push eax __asm call _memAlloc __asm mov edx, \
      [esp + HOME + 8] __asm add esp, 8 __asm neg eax __asm sbb eax,           \
      eax __asm and eax, edx __asm mov[ebx],                                   \
      eax __asm jz failed __asm mov edx, [SRC] __asm next_byte                 \
      : __asm mov cl, [edx] __asm inc edx __asm mov[eax],                      \
        cl __asm inc eax __asm test cl, cl __asm jne next_byte __asm name_done \
      : __asm mov ecx, [SRC + 4] __asm mov[ebx + 4],                           \
        ecx __asm mov edx, [SRC + 8] __asm mov[ebx + 8], edx

#define NR_RECORD_COPY_LANE(FIELD, NEXT)                                       \
  __asm mov eax, [ebp + FIELD] __asm test eax,                                 \
      eax __asm jz NEXT __asm mov eax,                                         \
      [ebx + 0ch] __asm push eax __asm call                                    \
          allocate_vertex_channel_005d9b20 __asm add esp,                      \
      4 __asm mov[ebx + FIELD], eax __asm test eax,                            \
      eax __asm jz failed __asm mov ecx, [ebx + 0ch] __asm mov esi,            \
      [ebp + FIELD] __asm shl ecx, 3 __asm mov edx, ecx __asm mov edi,         \
      eax __asm shr ecx, 2 __asm rep movsd __asm NEXT                          \
      :

__declspec(naked) U __fastcall copy_region_record_005dc920(void *, void *,
                                                           void *) {
  __asm {
        push ebx
        push ebp
        mov ebp, [esp+0ch]
        push esi
        push edi
        mov ebx, ecx
        mov edi, [ebp]
  }
  NR_RECORD_NAME(ebp, 14h)
  __asm {
        mov eax, [ebp+0ch]
        test eax, eax
        jle succeeded
        push eax
        call allocate_vertex_indices_005ddcf0
        add esp, 4
        mov [ebx+10h], eax
        test eax, eax
        jz failed
        mov ecx, [ebp+0ch]
        mov edi, eax
        mov [ebx+0ch], ecx
        mov esi, [ebp+10h]
        rep movsd
  }
  NR_RECORD_COPY_LANE(14h, lane_18)
  NR_RECORD_COPY_LANE(18h, lane_1c)
  NR_RECORD_COPY_LANE(1ch, lane_20)
  NR_RECORD_COPY_LANE(20h, lane_24)
  NR_RECORD_COPY_LANE(24h, lane_28)
  NR_RECORD_COPY_LANE(28h, lane_2c)
  NR_RECORD_COPY_LANE(2ch, lane_30)
  NR_RECORD_COPY_LANE(30h, succeeded)
  __asm {
        mov eax, 1
    failed:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 4
  }
}

#define NR_REMAP_ALLOC_LANE(FIELD, COUNT, NEXT)                                \
  __asm cmp dword ptr[esi + FIELD], 0 __asm jz NEXT __asm mov COUNT,           \
      [ebx + 0ch] __asm push COUNT __asm call                                  \
          allocate_vertex_channel_005d9b20 __asm add esp,                      \
      4 __asm mov[ebx + FIELD], eax __asm test eax,                            \
      eax __asm jz failed __asm NEXT                                           \
      :

__declspec(naked) U __fastcall remap_region_record_005dc700(void *, void *,
                                                            void *, void *) {
  __asm {
        push ebp
        mov ebp, esp
        and esp, -8
        sub esp, 94h
        push ebx
        push esi
        mov esi, [ebp+8]
        push edi
        mov ebx, ecx
        mov edi, [esi]
        mov [esp+1ch], ebx
  }
  NR_RECORD_NAME(esi, 10h)
  __asm {
        xor edi, edi
        mov eax, [esi+0ch]
        test eax, eax
        jle succeeded
        mov [ebx+0ch], edi
        cmp dword ptr [esi+0ch], 0
        jle alloc_indices
    count_next:
        mov ecx, [ebp+0ch]
        lea edx, [esp+20h]
        push 20h
        push edx
        mov edx, [esi+10h]
        mov eax, [ecx]
        mov edx, [edx+edi*4]
        push edx
        call dword ptr [eax+10h]
        mov edx, [ebx+0ch]
        add edx, eax
        inc edi
        mov [ebx+0ch], edx
        mov eax, [esi+0ch]
        cmp edi, eax
        jl count_next
    alloc_indices:
        mov eax, [ebx+0ch]
        push eax
        call allocate_vertex_indices_005ddcf0
        xor edi, edi
        add esp, 4
        mov [ebx+10h], eax
        test eax, eax
        jnz allocate_columns
        mov [ebx+0ch], edi
        jmp failed
    allocate_columns:
  }
  NR_REMAP_ALLOC_LANE(14h, ecx, alloc_18)
  NR_REMAP_ALLOC_LANE(18h, edx, alloc_1c)
  NR_REMAP_ALLOC_LANE(1ch, eax, mapped_pass)
  __asm {
        mov eax, [esi+0ch]
        xor ebx, ebx
        mov [esp+14h], edi
        test eax, eax
        jle succeeded
        jmp map_next
    reload_source:
        mov esi, [ebp+8]
    map_next:
        mov ecx, [ebp+0ch]
        lea eax, [esp+20h]
        push 20h
        push eax
        mov eax, [esi+10h]
        mov edx, [ecx]
        mov eax, [eax+ebx*4]
        push eax
        call dword ptr [edx+10h]
        mov edx, esp
        lea ecx, [ebp+8]
        push eax
        push ebx
        push ecx
        push edx
        call emit_remapped
        add esp, 10h
        mov ecx, [esp+10h]
        mov edx, [esp+14h]
        add edx, ecx
        inc ebx
        mov [esp+14h], edx
        mov edx, [ebp+8]
        cmp ebx, [edx+0ch]
        jl reload_source
    succeeded:
        mov eax, 1
    failed:
        pop edi
        pop esi
        pop ebx
        mov esp, ebp
        pop ebp
        ret 8
  }
}
#undef NR_REMAP_ALLOC_LANE
#undef NR_RECORD_COPY_LANE
#undef NR_RECORD_NAME
} // namespace vertex_lists_detail
} // namespace nr2003::server
#pragma runtime_checks("", restore)
