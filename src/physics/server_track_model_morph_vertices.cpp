#include "server_track_model_morph_vertices.h"
#include "graphics/renderer_clone_methods.h"
#include "graphics/server_renderer_vertex_list.h"
#include "rts_persistent_fields.h"
#include "track_model_descriptor_startup.h"
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server Morph vertices require Win32 MSVC.
#endif
#pragma runtime_checks("", off)
namespace nr2003::server {
using U = std::uint32_t;
using nr::physics::persistent_detail::add;
using nr::physics::persistent_detail::address;
using nr::physics::persistent_detail::pointer;
using nr::physics::persistent_detail::word;

extern std::uint8_t server_zero_state_00760000[0x84f000];

char morph_registration_name_007537dc[26] = "MorphVertexListDescriptor";
char lod_morph_registration_name_007537f8[29] = "LodMorphVertexListDescriptor";
char morph_class_name_0075403c[26] = "MorphVertexListDescriptor";
char lod_morph_class_name_007540cc[29] = "LodMorphVertexListDescriptor";
char morph_vertices_format_00753b40[21] = "%snum_vertices = %f\n";
char morph_keyframes_format_00753b58[22] = "%snum_keyframes = %f\n";
char morph_array_dimension_00754058[12] = "array_dim_1";
char morph_row_dimension_00754064[12] = "array_dim_2";
char morph_array_file_00754070[60] =
    "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\src\\gfxnodes.cpp";

namespace {
extern const void *const morph_vertices_table_006f775c[9];
extern const void *const lod_morph_table_006f77b0[9];
extern const void *const morph_visitor_table_006f7780[1];
constexpr U group_ends[] = {0x24, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90};
inline std::int32_t signed_word(U value) {
  return static_cast<std::int32_t>(value);
}
} // namespace

// Base returns self in EDX; the initializer and both factories preserve it.
__declspec(naked) void *__fastcall
construct_model_morph_vertices_005dac30(void *) {
  __asm {
    push esi
    mov esi, ecx
    call initialize_vertex_list_005d9b10
    xor eax, eax
    mov dword ptr [esi], offset morph_vertices_table_006f775c
    mov ecx, 0ch
  zero_fields:
    mov [esi + ecx], eax
    add ecx, 4
    cmp ecx, 90h
    jne zero_fields
    mov eax, esi
    pop esi
    ret
  }
}

__declspec(naked) void *__fastcall construct_lod_morph_005dcf60(void *) {
  __asm {
    push esi
    mov esi, ecx
    call construct_model_morph_vertices_005dac30
    mov dword ptr [esi + 90h], 0
    mov dword ptr [esi], offset lod_morph_table_006f77b0
    mov eax, esi
    pop esi
    ret
  }
}

// The incoming ECX is the actual allocator out home, including the returned
// ECX.
#define MORPH_FACTORY(name, size, init)                                        \
  __declspec(naked) void *__cdecl name() {                                     \
    __asm push ecx __asm lea eax,                                              \
        [esp] __asm push size __asm push eax __asm call _memAlloc __asm add    \
            esp,                                                               \
        8 __asm test eax,                                                      \
        eax __asm jz failed __asm mov ecx, [esp] __asm test ecx,               \
        ecx __asm jz failed __asm call init __asm test eax,                    \
        eax __asm jz done __asm inc dword ptr[eax + 4] __asm done              \
        : __asm pop ecx __asm ret __asm failed                                 \
        : __asm xor eax, eax __asm pop ecx __asm ret                           \
  }
MORPH_FACTORY(create_model_morph_vertices_005d7dd0, 90h,
              construct_model_morph_vertices_005dac30)
MORPH_FACTORY(create_lod_morph_005d7e50, 94h, construct_lod_morph_005dcf60)
#undef MORPH_FACTORY

__declspec(noinline) void __fastcall
dispose_model_morph_vertices_005dacc0(void *self) {
  const U first_column = word(self, 0x14);
  word(self) = address(morph_vertices_table_006f775c);
  U first = 0x14;
  for (const U end : group_ends) {
    for (U field = first; field != end; field += 4) {
      if (field == 0x14 ? !first_column : !word(self, field))
        continue;
      if (signed_word(word(self, 0x10)) <= 0)
        continue;
      U row = 0;
      do {
        const U row_address = word(pointer(word(self, field)), row * 4u);
        if (row_address)
          _memFree(pointer(row_address));
        ++row;
      } while (signed_word(row) < signed_word(word(self, 0x10)));
    }
    for (U field = first; field != end; field += 4)
      if (const U column = word(self, field))
        _memFree(pointer(column));
    first = end;
  }
  for (U field = 0xc; field != 0x90; field += 4)
    word(self, field) = 0;
  dispose_vertex_list_005d9b80(self);
}

__declspec(noinline) void __fastcall dispose_lod_morph_005dcf80(void *self) {
  const U allocation = word(self, 0x90);
  word(self) = address(lod_morph_table_006f77b0);
  if (allocation)
    _memFree(pointer(allocation));
  word(self, 0x90) = 0;
  dispose_model_morph_vertices_005dacc0(self);
}

const char *__fastcall model_morph_vertices_class_005e39a0(void *) {
  return morph_class_name_0075403c;
}
const char *__fastcall lod_morph_class_005e3c20(void *) {
  return lod_morph_class_name_007540cc;
}

__declspec(noinline) void *__fastcall
delete_model_morph_vertices_005e39b0(void *self, void *, volatile U flags) {
  dispose_model_morph_vertices_005dacc0(self);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && self)
    _memFree(self);
  return self;
}
__declspec(noinline) void *__fastcall
delete_lod_morph_005e3c30(void *self, void *, volatile U flags) {
  dispose_lod_morph_005dcf80(self);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && self)
    _memFree(self);
  return self;
}

namespace {
bool transfer_morph_columns(void *self, Archive *archive, U first, U end) {
  for (U offset = first; offset != end; offset += 4) {
    const U bytes = word(self, 0x10) << 2;
    if (!archive->transferPointerButNotData(
            static_cast<void **>(add(self, offset)), bytes))
      return false;
  }
  if (signed_word(word(self, 0x10)) > 0) {
    U row = 0;
    do {
      for (U offset = first; offset != end; offset += 4) {
        if (const U column = word(self, offset)) {
          const U bytes = word(self, 0xc) << 3;
          if (!archive->transferPointer(
                  static_cast<void **>(add(pointer(column), 4u * row)), bytes))
            return false;
        }
      }
      ++row;
    } while (signed_word(row) < signed_word(word(self, 0x10)));
  }
  return true;
}
} // namespace

// Save the archive, then transfer a version through this call's own stack word.
__declspec(safebuffers) __declspec(noinline) U __fastcall
archive_model_morph_vertices_005e1240(void *self, void *edx,
                                      Archive *volatile incoming) {
  Archive *const archive = incoming;
  if (archive_vertex_list_005e06f0(self, edx, archive) != 1)
    return 0;
  incoming = reinterpret_cast<Archive *>(2);
  if (!archive->transferBytes(const_cast<Archive **>(&incoming), 4))
    return 0;
  if (!word(archive, 5) && address(incoming) != 2)
    return 0;
  if (!archive->transferBytes(add(self, 0xc), 4))
    return 0;
  if (!archive->transferBytes(add(self, 0x10), 4))
    return 0;
  if (signed_word(word(self, 0xc)) > 0x4098)
    return 0;
  U first = 0x14;
  for (const U end : group_ends) {
    if (first != 0x40 || signed_word(address(incoming)) >= 2 ||
        word(archive, 5)) {
      if (!transfer_morph_columns(self, archive, first, end))
        return 0;
    }
    first = end;
  }
  return 1;
}

__declspec(safebuffers) __declspec(noinline) U __fastcall
archive_lod_morph_005e1c80(void *self, void *edx, Archive *volatile incoming) {
  Archive *const archive = incoming;
  if (archive_model_morph_vertices_005e1240(self, edx, archive) != 1)
    return 0;
  incoming = reinterpret_cast<Archive *>(1);
  if (!archive->transferBytes(const_cast<Archive **>(&incoming), 4))
    return 0;
  if (!word(archive, 5) && address(incoming) != 1)
    return 0;
  const U bytes = word(self, 0x10) << 3;
  return archive->transferPointer(static_cast<void **>(add(self, 0x90)),
                                  bytes) != 0;
}

// 00470C70 ignores the last four public words but uses the first as actual out.
__declspec(naked) U __cdecl allocate_morph_array_00470c70(U, U, const char *,
                                                          const char *, U) {
  __asm {
    mov eax, [esp + 4]
    lea ecx, [esp + 4]
    push eax
    push ecx
    call _memAlloc
    mov ecx, [esp + 0ch]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, ecx
    ret
  }
}

// The live aligned output cell starts as incoming ECX. Use original public
// count/source homes after allocation and between the two destination stores.
__declspec(naked) U __cdecl copy_morph_rows_005e43f0(void **, void *, U, U) {
  __asm {
    push ebp
    mov ebp, esp
    and esp, -8
    push ecx
    push ebx
    mov ebx, [ebp + 10h]
    push esi
    push edi
    lea eax, [4 * ebx]
    lea ecx, [esp + 0ch]
    push eax
    push ecx
    call _memAlloc
    mov edx, [esp + 14h]
    mov edi, [ebp + 8]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [edi], eax
    je rows_failed
    xor esi, esi
    test ebx, ebx
    jle rows_done
    mov ebx, [ebp + 14h]
  next_row:
    lea eax, [8 * ebx]
    lea edx, [esp + 0ch]
    push eax
    push edx
    call _memAlloc
    mov ecx, [esp + 14h]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, ecx
    mov ecx, [edi]
    mov [ecx + esi * 4], eax
    mov edx, [edi]
    cmp dword ptr [edx + esi * 4], 0
    je rows_failed
    xor eax, eax
    test ebx, ebx
    jle next_row_test
  next_vertex:
    mov ecx, [ebp + 0ch]
    inc eax
    mov edx, [ecx + esi * 4]
    mov ecx, [edi]
    mov ecx, [ecx + esi * 4]
    mov ebx, [edx + eax * 8 - 8]
    mov [ecx + eax * 8 - 8], ebx
    mov edx, [edx + eax * 8 - 4]
    mov ebx, [ebp + 14h]
    mov [ecx + eax * 8 - 4], edx
    cmp eax, ebx
    jl next_vertex
  next_row_test:
    mov eax, [ebp + 10h]
    inc esi
    cmp esi, eax
    jl next_row
  rows_done:
    mov al, 1
    jmp rows_exit
  rows_failed:
    xor al, al
  rows_exit:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret
  }
}

// Keep stock frame F (ESP after saving EDI/ESI/EBX). Stock uses F+13 for
// status and F+14..+24 for row/column scratch. F+0C is otherwise unused;
// it carries only the compact loop's field selector. Every outgoing import
// packet and exposed allocation home retains its original offset.
__declspec(naked) U __fastcall
copy_model_morph_vertices_005db620(void *, void *, void *, void *) {
  __asm {
    push ebp
    mov ebp, esp
    and esp, -8
    sub esp, 1ch
    mov eax, [ebp + 0ch]
    push ebx
    push esi
    mov esi, [ebp + 8]
    push edi
    push eax
    push esi
    mov edi, ecx
    call copy_renderer_object_data_005d8800
    test al, al
    je copy_exit
    mov ecx, [edi + 0ch]
    mov [esi + 0ch], ecx
    mov edx, [edi + 10h]
    mov [esi + 10h], edx
    mov dword ptr [esp + 0ch], 14h
  lead_column:
    mov ebx, [esp + 0ch]
    mov ecx, [edi + ebx]
    cmp ebx, 14h
    je upper_source
    cmp ebx, 24h
    jae upper_source
    mov [esp + 20h], ecx
    jmp test_column
  upper_source:
    mov [esp + 24h], ecx
  test_column:
    test ecx, ecx
    je lead_advance
    test al, al
    je lead_advance
    mov eax, [edi + 0ch]
    cmp ebx, 24h
    jae array_packet
    cmp ebx, 14h
    jne lower_source_vertices
    lea edx, [esp + 20h]
    mov [esp + 14h], eax
    jmp pointer_packet
  lower_source_vertices:
    lea edx, [esp + 24h]
    mov [esp + 18h], eax
  pointer_packet:
    mov eax, [edi + 10h]
    mov [esp + 1ch], eax
    mov byte ptr [esp + 13h], 1
    lea ecx, [4 * eax]
    push ecx
    push edx
    call _memAlloc
    mov ecx, [esp + 0ch + 8]
    cmp ecx, 14h
    jne higher_output
    mov edx, [esp + 28h]
    jmp mask_output
  higher_output:
    mov edx, [esp + 2ch]
  mask_output:
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    jmp save_column
  array_packet:
    push 48h
    mov [esp + 1ch], eax
    mov eax, [edi + 10h]
    push offset morph_array_file_00754070
    push offset morph_array_dimension_00754058
    lea ecx, [4 * eax]
    push 10000h
    push ecx
    mov [esp + 30h], eax
    mov byte ptr [esp + 27h], 1
    call allocate_morph_array_00470c70
    add esp, 14h
  save_column:
    mov ecx, [esp + 0ch]
    mov [esi + ecx], eax
    test eax, eax
    je column_failed
    mov eax, [esp + 1ch]
    xor ebx, ebx
    cmp ecx, 14h
    jne first_row_common
    mov [esp + 18h], ebx
    jmp first_row_test
  first_row_common:
    mov [esp + 14h], ebx
  first_row_test:
    test eax, eax
    jle column_status
  allocate_row:
    mov ecx, [esp + 0ch]
    cmp ecx, 14h
    je row_14
    cmp ecx, 24h
    jae row_with_edx
    mov eax, [esp + 18h]
    jmp row_shift
  row_14:
    mov eax, [esp + 14h]
    jmp row_shift
  row_with_edx:
    mov edx, [esp + 18h]
    lea eax, [8 * edx]
    jmp row_packet
  row_shift:
    shl eax, 3
  row_packet:
    push 4dh
    push offset morph_array_file_00754070
    push offset morph_row_dimension_00754064
    push 10000h
    push eax
    call allocate_morph_array_00470c70
    mov ecx, [esp + 20h]
    mov ecx, [esi + ecx]
    add esp, 14h
    mov [ecx + ebx * 4], eax
    mov edx, [esp + 0ch]
    mov edx, [esi + edx]
    cmp dword ptr [edx + ebx * 4], 0
    je column_failed
    mov ecx, [esp + 0ch]
    cmp ecx, 14h
    jne vertex_count_common
    mov ecx, [esp + 14h]
    jmp vertex_test
  vertex_count_common:
    mov ecx, [esp + 18h]
  vertex_test:
    xor eax, eax
    test ecx, ecx
    jle advance_row
  copy_vertex:
    mov ecx, [esp + 0ch]
    cmp ecx, 14h
    je read_upper_source
    cmp ecx, 24h
    jae read_upper_source
    mov ecx, [esp + 20h]
    jmp copy_pair
  read_upper_source:
    mov ecx, [esp + 24h]
  copy_pair:
    inc eax
    mov edx, [ecx + ebx * 4]
    mov ecx, [esp + 0ch]
    mov ecx, [esi + ecx]
    mov ecx, [ecx + ebx * 4]
    mov ebx, [edx + eax * 8 - 8]
    mov [ecx + eax * 8 - 8], ebx
    mov edx, [edx + eax * 8 - 4]
    cmp dword ptr [esp + 0ch], 14h
    je store_14
    mov ebx, [esp + 14h]
    mov [ecx + eax * 8 - 4], edx
    mov ecx, [esp + 18h]
    jmp compare_vertex
  store_14:
    mov ebx, [esp + 18h]
    mov [ecx + eax * 8 - 4], edx
    mov ecx, [esp + 14h]
  compare_vertex:
    cmp eax, ecx
    jl copy_vertex
  advance_row:
    mov eax, [esp + 1ch]
    inc ebx
    cmp dword ptr [esp + 0ch], 14h
    jne save_row_common
    mov [esp + 18h], ebx
    jmp compare_row
  save_row_common:
    mov [esp + 14h], ebx
  compare_row:
    cmp ebx, eax
    jl allocate_row
    jmp column_status
  column_failed:
    mov byte ptr [esp + 13h], 0
  column_status:
    mov al, [esp + 13h]
  lead_advance:
    add dword ptr [esp + 0ch], 4
    cmp dword ptr [esp + 0ch], 40h
    jne lead_column

              // The first and last helper seed their aligned output home with
              // the source column; intermediate calls seed it with
              // &destination[column].
    mov ebx, 40h
  later_column:
    mov ecx, [edi + ebx]
    test ecx, ecx
    je later_advance
    test al, al
    je later_advance
    cmp ebx, 40h
    je column_40
    cmp ebx, 8ch
    je column_8c
    mov edx, [edi + 0ch]
    mov eax, [edi + 10h]
    push edx
    push eax
    push ecx
    lea ecx, [esi + ebx]
    push ecx
    jmp call_rows
  column_40:
    mov eax, [edi + 0ch]
    mov edx, [edi + 10h]
    push eax
    push edx
    lea eax, [esi + 40h]
    push ecx
    push eax
    jmp call_rows
  column_8c:
    mov edx, [edi + 0ch]
    mov eax, [edi + 10h]
    push edx
    push eax
    add esi, 8ch
    push ecx
    push esi
  call_rows:
    call copy_morph_rows_005e43f0
    add esp, 10h
  later_advance:
    add ebx, 4
    cmp ebx, 90h
    jne later_column
  copy_exit:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret 8
  }
}

// Allocation reuses this public copy's context word, not a private local.
__declspec(naked) U __fastcall copy_lod_morph_005dcfb0(void *, void *, void *,
                                                       void *) {
  __asm {
    mov eax, [esp + 8]
    push ebx
    push esi
    push edi
    mov edi, [esp + 10h]
    push eax
    push edi
    mov esi, ecx
    call copy_model_morph_vertices_005db620
    mov bl, al
    test bl, bl
    je lod_done
    mov eax, [esi + 90h]
    test eax, eax
    je lod_done
    mov eax, [esi + 10h]
    lea ecx, [esp + 14h]
    shl eax, 3
    push eax
    push ecx
    call _memAlloc
    mov edx, [esp + 1ch]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [edi + 90h], eax
    je lod_failed
    mov ecx, [esi + 10h]
    mov esi, [esi + 90h]
    shl ecx, 3
    mov edx, ecx
    mov edi, eax
    shr ecx, 2
    rep movsd
    mov ecx, edx
    and ecx, 3
    rep movsb
  lod_done:
    mov al, bl
    pop edi
    pop esi
    pop ebx
    ret 8
  lod_failed:
    xor al, al
    pop edi
    pop esi
    pop ebx
    ret 8
  }
}

// Context's lookup receives inherited EDX; allocation sees lookup's ECX;
// copy receives allocator/constructor EDX. Reload the publication table.
#define MORPH_CLONE(name, factory, copy)                                       \
  __declspec(naked) void *__fastcall name(void *, void *, void *){             \
    __asm push ebx __asm push esi __asm mov esi,                               \
    [esp + 0ch] __asm mov ebx,                                                 \
    ecx __asm push ebx __asm mov ecx,                                          \
    esi __asm mov eax,                                                         \
    [esi] __asm call dword ptr[eax + 0ch] __asm test eax,                      \
    eax __asm jne clone_exit __asm push edi __asm call factory __asm mov edi,  \
    eax __asm test edi,                                                        \
    edi __asm je clone_result __asm push esi __asm push edi __asm mov ecx,     \
    ebx __asm call copy __asm test al,                                         \
    al __asm push edi __asm jne clone_publish __asm call                       \
        PersistentObject::release __asm add esp,                               \
    4 __asm xor edi,                                                           \
    edi __asm jmp clone_result __asm clone_publish : __asm mov edx,            \
    [esi] __asm push ebx __asm mov ecx,                                        \
    esi __asm call dword ptr[edx + 8] __asm clone_result : __asm mov eax,      \
    edi __asm pop edi __asm                                                    \
    clone_exit : __asm pop esi __asm pop ebx __asm ret 4                       \
  }
MORPH_CLONE(clone_model_morph_vertices_005dc2f0,
            create_model_morph_vertices_005d7dd0,
            copy_model_morph_vertices_005db620)
MORPH_CLONE(clone_lod_morph_005dd030, create_lod_morph_005d7e50,
            copy_lod_morph_005dcfb0)
#undef MORPH_CLONE

// Real stack context word doubles as description scope; both diagnostics
// push a single raw count word, despite the stock "%f" literals.
__declspec(naked) void __fastcall
describe_model_morph_vertices_005dc2a0(void *, void *, void *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0ch]
    mov esi, ecx
    push esi
    push edi
    lea ecx, [esp + 14h]
    call begin_renderer_description_005d86a0
    mov eax, [esi + 0ch]
    add edi, 4
    push eax
    push edi
    push offset morph_vertices_format_00753b40
    call renderer_diagnostic_006c70b5
    mov ecx, [esi + 10h]
    push ecx
    push edi
    push offset morph_keyframes_format_00753b58
    call renderer_diagnostic_006c70b5
    add esp, 18h
    lea ecx, [esp + 0ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    ret 4
  }
}

// This callback visits only position X/Y/Z. Its source index is the live
// second incoming stack word. EDX:EAX retains the native exit values.
__declspec(safebuffers) __declspec(noinline) std::uint64_t __fastcall
visit_morph_vertices_005db460(void *visitor, void *, U destination_index,
                              volatile U source_home, U, U) {
  auto *target = pointer(word(visitor, 4));
  const U entry_count = word(target, 0x10);
  if (signed_word(entry_count) <= 0)
    return std::uint64_t(entry_count) << 32;
  U source_index = source_home;
  const U dst = destination_index * 8u;
  U row = 0;
  do {
    auto *source = pointer(word(visitor, 8));
    auto *to_column = pointer(word(target, 0x14));
    auto *from_column = pointer(word(source, 0x14));
    auto *to = pointer(word(to_column, row * 4u));
    auto *from = pointer(word(from_column, row * 4u));
    word(to, dst) = word(from, source_index * 8u);
    source_index = source_home;
    word(to, dst + 4u) = word(from, source_index * 8u + 4u);

    source = pointer(word(visitor, 8));
    target = pointer(word(visitor, 4));
    from_column = pointer(word(source, 0x18));
    to_column = pointer(word(target, 0x18));
    from = pointer(word(from_column, row * 4u));
    to = pointer(word(to_column, row * 4u));
    word(to, dst) = word(from, source_index * 8u);
    source_index = source_home;
    word(to, dst + 4u) = word(from, source_index * 8u + 4u);

    source = pointer(word(visitor, 8));
    from_column = pointer(word(source, 0x1c));
    from = pointer(word(from_column, row * 4u));
    target = pointer(word(visitor, 4));
    to_column = pointer(word(target, 0x1c));
    const U lower = word(from, source_index * 8u);
    to = pointer(word(to_column, row * 4u));
    word(to, dst) = lower;
    source_index = source_home;
    word(to, dst + 4u) = word(from, source_index * 8u + 4u);
    target = pointer(word(visitor, 4));
    ++row;
  } while (signed_word(row) < signed_word(word(target, 0x10)));
  return (std::uint64_t(destination_index) << 32) | row;
}

// Keep all six actual cdecl argument homes pending during each row and
// the three-word visitor in this frame. This deliberately has no column
// allocation/null guard that wasn't in stock.
__declspec(naked) void *__fastcall
build_model_morph_vertices_005db510(void *, void *, void *) {
  __asm {
    sub esp, 0ch
    push ebx
    push esi
    mov ebx, ecx
    call create_model_morph_vertices_005d7dd0
    mov esi, eax
    test esi, esi
    je build_done
    push ebp
    mov ebp, [esp + 1ch]
    push edi
    mov ecx, ebp
    mov eax, [ebp]
    call dword ptr [eax + 8]
    mov [esi + 0ch], eax
    mov ecx, [ebx + 10h]
    mov [esi + 10h], ecx
    mov eax, [ebx + 10h]
    xor edi, edi
    test eax, eax
    jle build_visit
  build_row:
    mov edx, [esi + 0ch]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 14h]
    mov [ecx + edi * 4], eax
    mov edx, [esi + 0ch]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 18h]
    mov [ecx + edi * 4], eax
    mov edx, [esi + 0ch]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 1ch]
    mov [ecx + edi * 4], eax
    mov edx, [esi + 0ch]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 24h]
    mov [ecx + edi * 4], eax
    mov edx, [esi + 0ch]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 28h]
    mov [ecx + edi * 4], eax
    mov edx, [esi + 0ch]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 2ch]
    add esp, 18h
    mov [ecx + edi * 4], eax
    mov eax, [ebx + 10h]
    inc edi
    cmp edi, eax
    jl build_row
  build_visit:
    mov edx, [ebp]
    lea eax, [esp + 10h]
    push eax
    mov ecx, ebp
    mov [esp + 18h], esi
    mov [esp + 1ch], ebx
    mov dword ptr [esp + 14h], offset morph_visitor_table_006f7780
    call dword ptr [edx + 0ch]
    pop edi
    pop ebp
  build_done:
    mov eax, esi
    pop esi
    pop ebx
    add esp, 0ch
    ret 4
  }
}

U __fastcall morph_vertices_count_005db5e0(void *self) {
  return word(self, 0xc);
}

// Native x87 precision, three separate stores, and fresh pointer loads.
__declspec(naked) void __fastcall
morph_vertices_coordinates_005db5f0(void *, void *, U, float *) {
  __asm {
    mov edx, [ecx + 14h]
    mov eax, [esp + 4]
    push esi
    mov edx, [edx]
    fld qword ptr [edx + eax * 8]
    mov edx, [esp + 0ch]
    fstp dword ptr [edx]
    mov esi, [ecx + 18h]
    mov esi, [esi]
    fld qword ptr [esi + eax * 8]
    fstp dword ptr [edx + 4]
    mov ecx, [ecx + 1ch]
    pop esi
    mov ecx, [ecx]
    fld qword ptr [ecx + eax * 8]
    fstp dword ptr [edx + 8]
    ret 8
  }
}

namespace {
const void *const morph_vertices_table_006f775c[9] = {
    reinterpret_cast<const void *>(archive_model_morph_vertices_005e1240),
    reinterpret_cast<const void *>(model_morph_vertices_class_005e39a0),
    reinterpret_cast<const void *>(delete_model_morph_vertices_005e39b0),
    reinterpret_cast<const void *>(describe_model_morph_vertices_005dc2a0),
    reinterpret_cast<const void *>(query_renderer_object_005d87f0),
    reinterpret_cast<const void *>(clone_model_morph_vertices_005dc2f0),
    reinterpret_cast<const void *>(build_model_morph_vertices_005db510),
    reinterpret_cast<const void *>(morph_vertices_coordinates_005db5f0),
    reinterpret_cast<const void *>(morph_vertices_count_005db5e0),
};
const void *const lod_morph_table_006f77b0[9] = {
    reinterpret_cast<const void *>(archive_lod_morph_005e1c80),
    reinterpret_cast<const void *>(lod_morph_class_005e3c20),
    reinterpret_cast<const void *>(delete_lod_morph_005e3c30),
    reinterpret_cast<const void *>(describe_model_morph_vertices_005dc2a0),
    reinterpret_cast<const void *>(query_renderer_object_005d87f0),
    reinterpret_cast<const void *>(clone_lod_morph_005dd030),
    reinterpret_cast<const void *>(build_model_morph_vertices_005db510),
    reinterpret_cast<const void *>(morph_vertices_coordinates_005db5f0),
    reinterpret_cast<const void *>(morph_vertices_count_005db5e0),
};
const void *const morph_visitor_table_006f7780[1] = {
    reinterpret_cast<const void *>(visit_morph_vertices_005db460)};
static_assert(sizeof morph_vertices_table_006f775c == 0x24);
static_assert(sizeof lod_morph_table_006f77b0 == 0x24);
static_assert(sizeof morph_visitor_table_006f7780 == 4);

template <U StockAddress>
PersistentLoadingInfo **
register_morph(const char *name, nr::physics::RtsPersistentFactory factory) {
  auto *record = reinterpret_cast<nr::physics::ModelDescriptorRegistration *>(
      server_zero_state_00760000 + (StockAddress - 0x00760000u));
  record->name = name;
  record->factory = factory;
  auto **head = nr2003::core::LoadingHeadAccess::getHead();
  auto *cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_model_morph_vertices_005d7e20() {
  return register_morph<0x00f5d92c>(morph_registration_name_007537dc,
                                    create_model_morph_vertices_005d7dd0);
}
__declspec(noinline) PersistentLoadingInfo **__cdecl
register_lod_morph_005d7ea0() {
  return register_morph<0x00f5d908>(lod_morph_registration_name_007537f8,
                                    create_lod_morph_005d7e50);
}
__declspec(naked) void __cdecl cpp_initializer_005d7e10() {
  __asm { jmp register_model_morph_vertices_005d7e20 }
}
__declspec(naked) void __cdecl cpp_initializer_005d7e90() {
  __asm { jmp register_lod_morph_005d7ea0 }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
