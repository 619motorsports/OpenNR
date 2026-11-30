#include "graphics/renderer_clone_methods.h"
#include "graphics/server_renderer_vertex_channels.h"
#include "graphics/server_renderer_vertex_list.h"
#include "physics/server_track_model_morph_vertices.h"
#include "runtime/rts.h"
#include "track_model_descriptor_startup.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86) || defined(__clang__)
#error Server StateMorph and Spanning descriptors require Win32 MSVC.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];

char state_morph_registration_name_00753818[31] =
    "StateMorphVertexListDescriptor";
char spanning_registration_name_00753838[29] = "SpanningVertexListDescriptor";
char state_morph_class_name_007540ec[31] = "StateMorphVertexListDescriptor";
char spanning_class_name_0075410c[29] = "SpanningVertexListDescriptor";
char spanning_vertex_format_00753b70[21] = "%snum_vertices = %f\n";
char spanning_frame_format_00753b88[23] = "%snum_ref_frames = %f\n";

namespace {
using Word = std::uint32_t;
using Delete = void *(__fastcall *)(void *, void *, Word);
using Visit = void(__fastcall *)(void *, void *, Word, Word, Word, Word);
struct Methods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  Delete destroy;
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
  void *(__fastcall *build)(void *, void *, void *);
  void(__fastcall *coordinates)(void *, void *, Word, float *);
  Word(__fastcall *count)(void *);
};
struct StateMorphLayout {
  std::uint8_t morph[0x90];
  void *state_words;
};
struct SpanningLayout {
  std::uint8_t vertex_list[0x0c];
  std::uint8_t vertex_channels[0x64];
  Word vertices, frames;
  PersistentObject **children;
  void **columns[8];
};
static_assert(sizeof(void *) == 4 && sizeof(Methods) == 0x24);
static_assert(offsetof(Methods, destroy) == 8 &&
              offsetof(Methods, build) == 0x18 &&
              offsetof(Methods, count) == 0x20 && sizeof(Delete) == 4 &&
              sizeof(Visit) == 4);
static_assert(sizeof(StateMorphLayout) == 0x94 &&
              offsetof(StateMorphLayout, state_words) == 0x90);
static_assert(sizeof(SpanningLayout) == 0x9c &&
              offsetof(SpanningLayout, vertex_channels) == 0x0c &&
              offsetof(SpanningLayout, vertices) == 0x70 &&
              offsetof(SpanningLayout, frames) == 0x74 &&
              offsetof(SpanningLayout, children) == 0x78 &&
              offsetof(SpanningLayout, columns) == 0x7c);
extern const Methods state_morph_table_006f77d4, spanning_table_006f77fc;
extern Delete const spanning_embedded_table_006f77f8[1];
extern Visit const spanning_visitor_table_006f7820[1];
} // namespace

__declspec(naked) void *__fastcall construct_state_morph_005dd080(void *) {
  __asm {
    push esi
    mov esi, ecx
    call construct_model_morph_vertices_005dac30
    mov dword ptr [esi + 90h], 0
    mov dword ptr [esi], offset state_morph_table_006f77d4
    mov eax, esi
    pop esi
    ret
  }
}

__declspec(naked) void __fastcall dispose_state_morph_005dd0a0(void *) {
  __asm {
    push esi
    mov esi, ecx
    mov eax, [esi + 90h]
    mov dword ptr [esi], offset state_morph_table_006f77d4
    test eax, eax
    je clear_state
    push eax
    call _memFree
    add esp, 4
  clear_state:
    mov dword ptr [esi + 90h], 0
    mov ecx, esi
    pop esi
    jmp dispose_model_morph_vertices_005dacc0
  }
}

// The existing context argument is the allocator's output word.
__declspec(naked) Word __fastcall copy_state_morph_005dd0d0(void *, void *,
                                                            void *, void *) {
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
    je copy_state_done
    mov eax, [esi + 90h]
    test eax, eax
    je copy_state_done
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
    je copy_state_failed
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
  copy_state_done:
    pop edi
    mov al, bl
    pop esi
    pop ebx
    ret 8
  copy_state_failed:
    pop edi
    pop esi
    xor al, al
    pop ebx
    ret 8
  }
}

__declspec(naked) Word __fastcall archive_state_morph_005e1cf0(void *, void *,
                                                               Archive *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0ch]
    mov esi, ecx
    push edi
    call archive_model_morph_vertices_005e1240
    cmp eax, 1
    jne state_bad_version
    lea eax, [esp + 0ch]
    push 4
    push eax
    mov ecx, edi
    mov dword ptr [esp + 14h], 1
    call Archive::transferBytes
    test eax, eax
    je state_archive_done
    mov eax, [edi + 5]
    test eax, eax
    jne state_array
    cmp dword ptr [esp + 0ch], 1
    jne state_bad_version
  state_array:
    mov ecx, [esi + 10h]
    add esi, 90h
    shl ecx, 3
    push ecx
    push esi
    mov ecx, edi
    call Archive::transferPointer
    neg eax
    sbb eax, eax
    pop edi
    neg eax
    pop esi
    ret 4
  state_bad_version:
    xor eax, eax
  state_archive_done:
    pop edi
    pop esi
    ret 4
  }
}

const char *__fastcall state_morph_class_005e3c60(void *) {
  return state_morph_class_name_007540ec;
}
const char *__fastcall spanning_class_005e3ca0(void *) {
  return spanning_class_name_0075410c;
}

#define SERVER_VERTEX_FACTORY(name, bytes, ctor)                               \
  __declspec(naked) void *__cdecl name() {                                     \
    __asm push ecx __asm lea eax,                                              \
        [esp] __asm push bytes __asm push eax __asm call _memAlloc __asm add   \
            esp,                                                               \
        8 __asm test eax,                                                      \
        eax __asm je failed __asm mov ecx, [esp] __asm test ecx,               \
        ecx __asm je failed __asm call ctor __asm test eax,                    \
        eax __asm je done __asm inc dword ptr[eax + 4] __asm done              \
        : __asm pop ecx __asm ret __asm failed                                 \
        : __asm xor eax, eax __asm pop ecx __asm ret                           \
  }
void *__fastcall construct_spanning_005dd1a0(void *);
SERVER_VERTEX_FACTORY(create_state_morph_005d7ed0, 94h,
                      construct_state_morph_005dd080)
SERVER_VERTEX_FACTORY(create_spanning_005d7f50, 9ch,
                      construct_spanning_005dd1a0)
#undef SERVER_VERTEX_FACTORY

#define SERVER_VERTEX_DELETE(name, dispose)                                    \
  __declspec(naked) void *__fastcall name(void *, void *, Word){               \
    __asm push esi __asm mov esi,                                              \
    ecx __asm call dispose __asm test byte ptr[esp + 8],                       \
    1 __asm je done __asm test esi,                                            \
    esi __asm je done __asm push esi __asm call _memFree __asm add esp,        \
    4 __asm done : __asm mov eax,                                              \
    esi __asm pop esi __asm ret 4                                              \
  }
void __fastcall dispose_spanning_005dd200(void *);
SERVER_VERTEX_DELETE(delete_state_morph_005e3c70, dispose_state_morph_005dd0a0)
SERVER_VERTEX_DELETE(delete_spanning_005e3cb0, dispose_spanning_005dd200)
#undef SERVER_VERTEX_DELETE

__declspec(naked) void *__fastcall
delete_spanning_embedded_005e4540(void *, void *, Word) {
  __asm {
    sub ecx, 0ch
    jmp delete_spanning_005e3cb0
  }
}

#define SERVER_VERTEX_CLONE(name, factory, copy)                               \
  __declspec(naked) void *__fastcall name(void *, void *, void *){             \
    __asm push ebx __asm push esi __asm mov esi,                               \
    [esp + 0ch] __asm mov ebx,                                                 \
    ecx __asm push ebx __asm mov ecx,                                          \
    esi __asm mov eax,                                                         \
    [esi] __asm call dword ptr[eax + 0ch] __asm test eax,                      \
    eax __asm jne done __asm push edi __asm call factory __asm mov edi,        \
    eax __asm test edi,                                                        \
    edi __asm je created __asm push esi __asm push edi __asm mov ecx,          \
    ebx __asm call copy __asm test al,                                         \
    al __asm push edi __asm jne publish __asm call                             \
        PersistentObject::release __asm add esp,                               \
    4 __asm xor edi,                                                           \
    edi __asm jmp created __asm publish : __asm mov edx,                       \
    [esi] __asm push ebx __asm mov ecx,                                        \
    esi __asm call dword ptr[edx + 8] __asm created : __asm mov eax,           \
    edi __asm pop edi __asm done : __asm pop esi __asm pop ebx __asm ret 4     \
  }
Word __fastcall copy_spanning_005dd6f0(void *, void *, void *, void *);
SERVER_VERTEX_CLONE(clone_state_morph_005dd150, create_state_morph_005d7ed0,
                    copy_state_morph_005dd0d0)
SERVER_VERTEX_CLONE(clone_spanning_005ddc80, create_spanning_005d7f50,
                    copy_spanning_005dd6f0)
#undef SERVER_VERTEX_CLONE

__declspec(naked) void *__fastcall construct_spanning_005dd1a0(void *) {
  __asm {
    push esi
    mov esi, ecx
    call initialize_vertex_list_005d9b10
    lea edx, [esi + 0ch]
    mov ecx, edx
    call initialize_vertex_channels_005d9b90
    xor eax, eax
    mov dword ptr [esi], offset spanning_table_006f77fc
    mov [esi + 70h], eax
    mov [esi + 74h], eax
    mov [esi + 78h], eax
    mov [esi + 7ch], eax
    mov [esi + 80h], eax
    mov [esi + 84h], eax
    mov [esi + 88h], eax
    mov [esi + 8ch], eax
    mov [esi + 90h], eax
    mov [esi + 94h], eax
    mov [esi + 98h], eax
    mov eax, esi
    mov dword ptr [edx], offset spanning_embedded_table_006f77f8
    pop esi
    ret
  }
}

#define SERVER_FREE_SPANNING_ROWS(field, reg, loop, next, done)                \
  __asm cmp dword ptr[esi + field],                                            \
      ebx __asm je done __asm mov eax, [esi + 74h] __asm xor edi,              \
      edi __asm cmp eax, ebx __asm jbe done __asm loop                         \
      : __asm mov reg, [esi + field] __asm mov eax,                            \
        [reg + edi * 4] __asm cmp eax,                                         \
        ebx __asm je next __asm push eax __asm call _memFree __asm add esp,    \
        4 __asm next                                                           \
      : __asm mov eax, [esi + 74h] __asm inc edi __asm cmp edi,                \
        eax __asm jb loop __asm done                                           \
      :
#define SERVER_FREE_SPANNING_VECTOR(field, done)                               \
  __asm mov eax, [esi + field] __asm cmp eax,                                  \
      ebx __asm je done __asm push eax __asm call _memFree __asm add esp,      \
      4 __asm done                                                             \
      :

__declspec(naked) void __fastcall dispose_spanning_005dd200(void *) {
  __asm {
    push ebx
    push ebp
    push esi
    mov esi, ecx
    xor ebx, ebx
    push edi
    mov eax, [esi + 78h]
    lea ebp, [esi + 0ch]
    cmp eax, ebx
    mov dword ptr [esi], offset spanning_table_006f77fc
    mov dword ptr [ebp], offset spanning_embedded_table_006f77f8
    je children_done
    mov eax, [esi + 74h]
    xor edi, edi
    cmp eax, ebx
    jbe children_done
  children:
    mov eax, [esi + 78h]
    mov ecx, [eax + edi*4]
    push ecx
    call PersistentObject::release
    mov eax, [esi + 74h]
    add esp, 4
    inc edi
    cmp edi, eax
    jb children
  children_done:
  }
  SERVER_FREE_SPANNING_VECTOR(78h, child_vector_done)
  SERVER_FREE_SPANNING_ROWS(7ch, edx, weight_rows, next_weight,
                            weight_rows_done)
  SERVER_FREE_SPANNING_VECTOR(7ch, weight_vector_done)
  SERVER_FREE_SPANNING_ROWS(80h, eax, x_rows, next_x, x_rows_done)
  SERVER_FREE_SPANNING_ROWS(84h, ecx, y_rows, next_y, y_rows_done)
  SERVER_FREE_SPANNING_ROWS(88h, edx, z_rows, next_z, z_rows_done)
  SERVER_FREE_SPANNING_ROWS(8ch, eax, extra_rows, next_extra, extra_rows_done)
  SERVER_FREE_SPANNING_VECTOR(80h, x_vector_done)
  SERVER_FREE_SPANNING_VECTOR(84h, y_vector_done)
  SERVER_FREE_SPANNING_VECTOR(88h, z_vector_done)
  SERVER_FREE_SPANNING_VECTOR(8ch, extra_vector_done)
  SERVER_FREE_SPANNING_ROWS(90h, ecx, tail_90_rows, next_90, tail_90_rows_done)
  SERVER_FREE_SPANNING_ROWS(94h, edx, tail_94_rows, next_94, tail_94_rows_done)
  SERVER_FREE_SPANNING_ROWS(98h, eax, tail_98_rows, next_98, tail_98_rows_done)
  SERVER_FREE_SPANNING_VECTOR(90h, tail_90_vector_done)
  SERVER_FREE_SPANNING_VECTOR(94h, tail_94_vector_done)
  SERVER_FREE_SPANNING_VECTOR(98h, tail_98_vector_done)
  __asm {
    mov ecx, ebp
    mov [esi + 70h], ebx
    mov [esi + 74h], ebx
    mov [esi + 78h], ebx
    mov [esi + 7ch], ebx
    mov [esi + 80h], ebx
    mov [esi + 84h], ebx
    mov [esi + 88h], ebx
    mov [esi + 8ch], ebx
    mov [esi + 90h], ebx
    mov [esi + 94h], ebx
    mov [esi + 98h], ebx
    call dispose_vertex_channels_005d9bf0
    mov ecx, esi
    pop edi
    pop esi
    pop ebp
    pop ebx
    jmp dispose_vertex_list_005d9b80
  }
}
#undef SERVER_FREE_SPANNING_VECTOR
#undef SERVER_FREE_SPANNING_ROWS

__declspec(naked) void __fastcall visit_spanning_005dd4a0(void *, void *, Word,
                                                          Word, Word, Word) {
  __asm {
    push ebp
    mov ebp, esp
    and esp, -8
    push ecx
    push ebx
    push esi
    mov esi, [ecx + 4]
    xor eax, eax
    push edi
    mov edx, [esi + 74h]
    test edx, edx
    jbe visit_done
    mov edi, [ebp + 0ch]
    mov edx, [ebp + 8]
  visit_frame:
    mov ebx, [ecx + 8]
    mov esi, [esi + 80h]
    mov ebx, [ebx + 80h]
    mov esi, [esi + eax*4]
    mov ebx, [ebx + eax*4]
    inc eax
    mov edi, [ebx + edi*8]
    mov [esi + edx*8], edi
    mov [esp + 0ch], esi
    mov esi, [ebp + 0ch]
    mov edi, [ebx + esi*8 + 4]
    mov ebx, [esp + 0ch]
    mov [ebx + edx*8 + 4], edi
    mov edi, [ecx + 8]
    mov ebx, [ecx + 4]
    mov edi, [edi + 84h]
    mov ebx, [ebx + 84h]
    mov edi, [edi + eax*4 - 4]
    mov ebx, [ebx + eax*4 - 4]
    mov esi, [edi + esi*8]
    mov [ebx + edx*8], esi
    mov esi, [ebp + 0ch]
    mov edi, [edi + esi*8 + 4]
    mov [ebx + edx*8 + 4], edi
    mov edi, [ecx + 8]
    mov edi, [edi + 88h]
    mov ebx, [edi + eax*4 - 4]
    mov edi, [ecx + 4]
    mov edi, [edi + 88h]
    mov esi, [ebx + esi*8]
    mov edi, [edi + eax*4 - 4]
    mov [edi + edx*8], esi
    mov [esp + 0ch], edi
    mov edi, [ebp + 0ch]
    mov esi, [ebx + edi*8 + 4]
    mov ebx, [esp + 0ch]
    mov [ebx + edx*8 + 4], esi
    mov esi, [ecx + 4]
    cmp eax, [esi + 74h]
    jb visit_frame
  visit_done:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret 10h
  }
}

__declspec(naked) void __fastcall spanning_coordinates_005dd570(void *, void *,
                                                                Word, float *) {
  __asm {
    mov edx, [ecx + 80h]
    mov eax, [esp + 4]
    push esi
    mov edx, [edx]
    fld qword ptr [edx + eax*8]
    mov edx, [esp + 0ch]
    fstp dword ptr [edx]
    mov esi, [ecx + 84h]
    mov esi, [esi]
    fld qword ptr [esi + eax*8]
    fstp dword ptr [edx + 4]
    mov ecx, [ecx + 88h]
    pop esi
    mov ecx, [ecx]
    fld qword ptr [ecx + eax*8]
    fstp dword ptr [edx + 8]
    ret 8
  }
}

__declspec(naked) void *__fastcall build_spanning_005dd5b0(void *, void *,
                                                           void *) {
  __asm {
    sub esp, 0ch
    push ebx
    push esi
    mov ebx, ecx
    call create_spanning_005d7f50
    mov esi, eax
    test esi, esi
    je build_done
    push ebp
    mov ebp, [esp + 1ch]
    push edi
    mov ecx, ebp
    mov eax, [ebp]
    call dword ptr [eax + 8]
    mov [esi + 70h], eax
    mov ecx, [ebx + 74h]
    mov [esi + 74h], ecx
    mov eax, [ebx + 78h]
    test eax, eax
    je build_columns
    mov eax, [ebx + 74h]
    lea edx, [esp + 20h]
    shl eax, 2
    push eax
    push edx
    call _memAlloc
    mov edx, [esp + 28h]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [esi + 78h], eax
    je build_columns
    mov eax, [ebx + 74h]
    xor edi, edi
    test eax, eax
    jbe build_columns
  build_child:
    mov eax, [ebx + 78h]
    mov ecx, [eax + edi*4]
    mov edx, [ecx]
    call dword ptr [edx + 18h]
    mov ecx, [esi + 78h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 78h]
    cmp dword ptr [edx + edi*4], 0
    je build_columns
    mov eax, [ebx + 74h]
    inc edi
    cmp edi, eax
    jb build_child
  build_columns:
    mov eax, [ebx + 74h]
    xor edi, edi
    test eax, eax
    jbe build_visit
  build_frame:
      // Stock stores through the current outer vectors without allocating them.
    mov eax, [esi + 70h]
    push eax
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 80h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 70h]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 84h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 70h]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 88h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 70h]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 90h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 70h]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 94h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 70h]
    push edx
    call allocate_vertex_channel_005d9b20
    mov ecx, [esi + 98h]
    add esp, 18h
    mov [ecx + edi*4], eax
    mov eax, [ebx + 74h]
    inc edi
    cmp edi, eax
    jb build_frame
  build_visit:
    mov edx, [ebp]
    lea eax, [esp + 10h]
    push eax
    mov ecx, ebp
    mov [esp + 18h], esi
    mov [esp + 1ch], ebx
    mov dword ptr [esp + 14h], offset spanning_visitor_table_006f7820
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

__declspec(naked) Word __fastcall spanning_count_005dd6e0(void *) {
  __asm { mov eax, [ecx + 70h] }
  __asm { ret }
}

__declspec(naked) void __fastcall describe_spanning_005ddbf0(void *, void *,
                                                             void *) {
  __asm {
    push esi
    push edi
    mov edi, [esp + 0ch]
    mov esi, ecx
    push esi
    push edi
    lea ecx, [esp + 14h]
    call begin_renderer_description_005d86a0
    mov eax, [esi + 70h]
    add edi, 4
    push eax
    push edi
    push offset spanning_vertex_format_00753b70
    call renderer_diagnostic_006c70b5
    mov ecx, [esi + 74h]
    push ecx
    push edi
    push offset spanning_frame_format_00753b88
    call renderer_diagnostic_006c70b5
    add esp, 18h
    lea ecx, [esp + 0ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    ret 4
  }
}

__declspec(naked) Word __fastcall query_spanning_005ddc40(void *, void *,
                                                          void *) {
  __asm {
    push ebx
    mov ebx, [esp + 8]
    push esi
    mov esi, ecx
    mov eax, [ebx]
    push edi
    push esi
    mov ecx, ebx
    call dword ptr [eax + 8]
    test eax, eax
    jne query_done
    mov ecx, [esi + 74h]
    xor edi, edi
    test ecx, ecx
    jbe query_done
  query_child:
    mov ecx, [esi + 78h]
    mov ecx, [ecx + edi*4]
    test ecx, ecx
    je query_next
    mov edx, [ecx]
    push ebx
    call dword ptr [edx + 10h]
    test eax, eax
    jne query_done
  query_next:
    mov ecx, [esi + 74h]
    inc edi
    cmp edi, ecx
    jb query_child
  query_done:
    pop edi
    pop esi
    pop ebx
    ret 4
  }
}

// Registers outside EAX at the exit are deliberately not normalized. The child
// output is at aligned SP+0x1c; weight/X use separate SP+0x20/+0x24 outputs.
#define SERVER_COPY_ROW_ALLOC(field, vertices, size, fail)                     \
  __asm mov size,                                                              \
      [esp + vertices] __asm push 4dh __asm push offset                        \
          morph_array_file_00754070 __asm push offset                          \
              morph_row_dimension_00754064 __asm shl size,                     \
      3 __asm push 10000h __asm push size __asm call                           \
          allocate_morph_array_00470c70 __asm mov ecx,                         \
      [esi + field] __asm add esp, 14h __asm mov[ecx + edi * 4],               \
      eax __asm mov edx, [esi + field] __asm cmp dword ptr[edx + edi * 4],     \
      0 __asm je fail
#define SERVER_COPY_ARRAY_ALLOC(field, fail)                                   \
  __asm mov eax, [ebx + 74h] __asm mov ecx,                                    \
      [ebx + 70h] __asm push 48h __asm push offset                             \
          morph_array_file_00754070 __asm push offset                          \
              morph_array_dimension_00754058 __asm lea edx,                    \
      [eax * 4] __asm push 10000h __asm push edx __asm mov[esp + 28h],         \
      ecx __asm mov[esp + 30h], eax __asm mov byte ptr[esp + 23h],             \
      1 __asm call allocate_morph_array_00470c70 __asm add esp,                \
      14h __asm mov[esi + field], eax __asm test eax, eax __asm je fail
#define SERVER_COPY_CELL_LOOP(field, source, loop, frame_next)                 \
  __asm xor eax, eax __asm test ecx, ecx __asm jle frame_next __asm loop       \
      : __asm mov ecx, [esp + source] __asm inc eax __asm mov edx,             \
        [ecx + edi * 4] __asm mov ecx, [esi + field] __asm mov ecx,            \
        [ecx + edi * 4] __asm mov ebx,                                         \
        [edx + eax * 8 - 8] __asm mov[ecx + eax * 8 - 8],                      \
        ebx __asm mov edx, [edx + eax * 8 - 4] __asm mov[ecx + eax * 8 - 4],   \
        edx __asm mov ecx, [esp + 14h] __asm cmp eax,                          \
        ecx __asm jl loop __asm mov ebx, [esp + 18h]
#define SERVER_COPY_COLUMN(field, frame, cell, frame_next, fail, status, done) \
  __asm mov ecx, [ebx + field] __asm test ecx, ecx __asm mov[esp + 24h],       \
      ecx __asm je done __asm test al,                                         \
      al __asm je done SERVER_COPY_ARRAY_ALLOC(field, fail) __asm mov eax,     \
      [esp + 1ch] __asm xor edi, edi __asm test eax,                           \
      eax __asm jle status __asm frame                                         \
      : SERVER_COPY_ROW_ALLOC(field, 14h, eax, fail) __asm mov ecx,            \
        [esp + 14h] SERVER_COPY_CELL_LOOP(field, 24h, cell,                    \
                                          frame_next) __asm frame_next         \
      : __asm mov eax, [esp + 1ch] __asm inc edi __asm cmp edi,                \
        eax __asm jl frame __asm jmp status __asm fail                         \
      : __asm mov byte ptr[esp + 0fh], 0 __asm status                          \
      : __asm mov al, [esp + 0fh] __asm mov byte ptr[esp + 0fh], al __asm done \
      :
#define SERVER_COPY_SHARED_COLUMN(field, done)                                 \
  __asm mov ecx, [ebx + field] __asm test ecx,                                 \
      ecx __asm je done __asm test al,                                         \
      al __asm je done __asm mov edx, [ebx + 70h] __asm mov eax,               \
      [ebx + 74h] __asm push edx __asm push eax __asm push ecx __asm lea ecx,  \
      [esi + field] __asm push ecx __asm call                                  \
          copy_morph_rows_005e43f0 __asm add esp,                              \
      10h __asm mov byte ptr[esp + 0fh], al __asm done                         \
      :

__declspec(naked) Word __fastcall copy_spanning_005dd6f0(void *, void *, void *,
                                                         void *) {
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
    mov ebx, ecx
    push eax
    push esi
    mov [esp + 20h], ebx
    call copy_renderer_object_data_005d8800
    test al, al
    mov [esp + 0fh], al
    je copy_done
    mov ecx, [ebx + 70h]
    mov [esi + 70h], ecx
    mov edx, [ebx + 74h]
    mov [esi + 74h], edx
    mov ecx, [ebx + 78h]
    test ecx, ecx
    je copy_weight
    mov eax, [ebx + 74h]
    shl eax, 2
    push eax
    lea eax, [esp + 20h]
    push eax
    call _memAlloc
    mov edx, [esp + 24h]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [esi + 78h], eax
    je child_failed
    mov eax, [ebx + 74h]
    xor edi, edi
    test eax, eax
    jbe child_status
  copy_child:
    mov ecx, [ebx + 78h]
    mov eax, [ebp + 0ch]
    push eax
    mov ecx, [ecx + edi*4]
    mov edx, [ecx]
    call dword ptr [edx + 14h]
    mov ecx, [esi + 78h]
    mov [ecx + edi*4], eax
    mov edx, [esi + 78h]
    cmp dword ptr [edx + edi*4], 0
    je child_failed
    mov eax, [ebx + 74h]
    inc edi
    cmp edi, eax
    jb copy_child
    jmp child_status
  child_failed:
    mov byte ptr [esp + 0fh], 0
  child_status:
    mov al, [esp + 0fh]
  copy_weight:
    mov ecx, [ebx + 7ch]
    test ecx, ecx
    mov [esp + 24h], ecx
    je copy_x
    test al, al
    je copy_x
    mov eax, [ebx + 70h]
    lea edx, [esp + 20h]
    mov [esp + 10h], eax
    mov eax, [ebx + 74h]
    mov [esp + 1ch], eax
    mov byte ptr [esp + 0fh], 1
    lea ecx, [eax*4]
    push ecx
    push edx
    call _memAlloc
    mov edx, [esp + 28h]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [esi + 7ch], eax
    je weight_failed
    mov eax, [esp + 1ch]
    xor edi, edi
    test eax, eax
    mov [esp + 14h], edi
    jle weight_status
  weight_frame:
  }
  SERVER_COPY_ROW_ALLOC(7ch, 10h, eax, weight_failed)
  __asm {
    mov ecx, [esp + 10h]
    xor eax, eax
    test ecx, ecx
    jle weight_next
  weight_cell:
    mov ecx, [esp + 24h]
    inc eax
    mov edx, [ecx + edi*4]
    mov ecx, [esi + 7ch]
    mov ecx, [ecx + edi*4]
    mov edi, [edx + eax*8 - 8]
    mov [ecx + eax*8 - 8], edi
    mov edx, [edx + eax*8 - 4]
    mov edi, [esp + 14h]
    mov [ecx + eax*8 - 4], edx
    mov ecx, [esp + 10h]
    cmp eax, ecx
    jl weight_cell
  weight_next:
    mov eax, [esp + 1ch]
    inc edi
    cmp edi, eax
    mov [esp + 14h], edi
    jl weight_frame
    jmp weight_status
  weight_failed:
    mov byte ptr [esp + 0fh], 0
  weight_status:
    mov al, [esp + 0fh]
    mov byte ptr [esp + 0fh], al
  copy_x:
    mov ecx, [ebx + 80h]
    test ecx, ecx
    mov [esp + 20h], ecx
    je copy_y
    test al, al
    je copy_y
    mov eax, [ebx + 74h]
    mov ecx, [ebx + 70h]
    mov [esp + 1ch], eax
    mov [esp + 14h], ecx
    lea edx, [eax*4]
    lea eax, [esp + 24h]
    push edx
    push eax
    mov byte ptr [esp + 17h], 1
    call _memAlloc
    mov edx, [esp + 2ch]
    add esp, 8
    neg eax
    sbb eax, eax
    and eax, edx
    test eax, eax
    mov [esi + 80h], eax
    je x_failed
    mov eax, [esp + 1ch]
    xor edi, edi
    test eax, eax
    jle x_status
  x_frame:
    mov ecx, [esp + 14h]
    push 4dh
    push offset morph_array_file_00754070
    push offset morph_row_dimension_00754064
    lea eax, [ecx*8]
    push 10000h
    push eax
    call allocate_morph_array_00470c70
    mov edx, [esi + 80h]
    add esp, 14h
    mov [edx + edi*4], eax
    mov eax, [esi + 80h]
    cmp dword ptr [eax + edi*4], 0
    je x_failed
    mov ecx, [esp + 14h]
  }
  SERVER_COPY_CELL_LOOP(80h, 20h, x_cell, x_frame_next)
  __asm {
  x_frame_next:
    mov eax, [esp + 1ch]
    inc edi
    cmp edi, eax
    jl x_frame
    jmp x_status
  x_failed:
    mov byte ptr [esp + 0fh], 0
  x_status:
    mov al, [esp + 0fh]
    mov byte ptr [esp + 0fh], al
  copy_y:
  }
  SERVER_COPY_COLUMN(84h, y_frame, y_cell, y_frame_next, y_failed, y_status,
                     copy_z)
  SERVER_COPY_COLUMN(88h, z_frame, z_cell, z_frame_next, z_failed, z_status,
                     copy_extra)
  SERVER_COPY_SHARED_COLUMN(8ch, copy_90)
  SERVER_COPY_SHARED_COLUMN(90h, copy_94)
  SERVER_COPY_SHARED_COLUMN(94h, copy_98)
  __asm {// 005DDBCA: the final column seeds the helper's aligned home with
         // the source column in ECX, not the destination field address.
    mov ecx, [ebx + 98h]
    test ecx, ecx
    je copy_done
    test al, al
    je copy_done
    mov edx, [ebx + 70h]
    mov eax, [ebx + 74h]
    push edx
    push eax
    add esi, 98h
    push ecx
    push esi
    call copy_morph_rows_005e43f0
    add esp, 10h
  copy_done:
    pop edi
    pop esi
    pop ebx
    mov esp, ebp
    pop ebp
    ret 8
  }
}
#undef SERVER_COPY_SHARED_COLUMN
#undef SERVER_COPY_COLUMN
#undef SERVER_COPY_CELL_LOOP
#undef SERVER_COPY_ARRAY_ALLOC
#undef SERVER_COPY_ROW_ALLOC

#define SERVER_SPANNING_OUTER(field, size)                                     \
  __asm mov size, [ebp + 74h] __asm lea eax, [ebp + field] __asm shl size,     \
      2 __asm push size __asm push eax __asm mov ecx,                          \
      esi __asm call Archive::transferPointerButNotData __asm test eax,        \
      eax __asm je archive_done
#define SERVER_SPANNING_ROW(field, next)                                       \
  __asm mov eax, [ebp + field] __asm test eax,                                 \
      eax __asm je next __asm mov ecx, [ebx] __asm lea edx,                    \
      [eax + edi * 4] __asm shl ecx,                                           \
      3 __asm push ecx __asm push edx __asm mov ecx,                           \
      esi __asm call Archive::transferPointer __asm test eax,                  \
      eax __asm je archive_done __asm next                                     \
      :

__declspec(naked) Word __fastcall archive_spanning_005e1d60(void *, void *,
                                                            Archive *) {
  __asm {
    push ecx
    push ebx
    push ebp
    push esi
    mov esi, [esp + 14h]
    push edi
    mov edi, ecx
    push esi
    mov [esp + 14h], edi
    call archive_vertex_list_005e06f0
    mov ebx, 1
    cmp eax, ebx
    jne archive_reject
    lea eax, [esp + 18h]
    push 4
    push eax
    mov ecx, esi
    mov [esp + 20h], ebx
    call Archive::transferBytes
    test eax, eax
    je archive_done
    mov eax, [esi + 5]
    test eax, eax
    jne spanning_counts
    cmp [esp + 18h], ebx
    jne archive_reject
  spanning_counts:
    lea ebx, [edi + 70h]
    push 4
    push ebx
    mov ecx, esi
    call Archive::transferBytes
    test eax, eax
    je archive_done
    lea ebp, [edi + 74h]
    push 4
    push ebp
    mov ecx, esi
    call Archive::transferBytes
    test eax, eax
    je archive_done
    cmp dword ptr [ebx], 4098h
    ja archive_reject
    mov ecx, [ebp]
    lea eax, [edi + 78h]
    shl ecx, 2
    push ecx
    push eax
    mov ecx, esi
    call Archive::transferPointerButNotData
    test eax, eax
    je archive_done
    mov eax, [edi + 78h]
    test eax, eax
    je weight_header
    mov eax, [ebp]
    xor edi, edi
    test eax, eax
    jbe children_finished
  archive_child:
    mov edx, [esp + 10h]
    mov eax, [edx + 78h]
    lea ecx, [eax + edi*4]
    push ecx
    mov ecx, esi
    call Archive::transferPersistentObject
    test eax, eax
    je archive_done
    mov eax, [ebp]
    inc edi
    cmp edi, eax
    jb archive_child
  children_finished:
    mov edi, [esp + 10h]
  weight_header:
    mov edx, [esp + 10h]
    lea ebp, [edi + 7ch]
    mov ecx, esi
    mov eax, [edx + 74h]
    shl eax, 2
    push eax
    push ebp
    call Archive::transferPointerButNotData
    test eax, eax
    je archive_done
    cmp dword ptr [ebp], 0
    je first_headers
    mov ecx, [esp + 10h]
    xor edi, edi
    lea eax, [ecx + 74h]
    mov ecx, [ecx + 74h]
    test ecx, ecx
    jbe first_headers
  archive_weight:
    mov edx, [ebx]
    mov eax, [ebp]
    shl edx, 3
    lea ecx, [eax + edi*4]
    push edx
    push ecx
    mov ecx, esi
    call Archive::transferPointer
    test eax, eax
    je archive_done
    mov edx, [esp + 10h]
    inc edi
    mov ecx, [edx + 74h]
    lea eax, [edx + 74h]
    cmp edi, ecx
    jb archive_weight
  first_headers:
    mov ebp, [esp + 10h]
  }
  SERVER_SPANNING_OUTER(80h, ecx)
  SERVER_SPANNING_OUTER(84h, edx)
  SERVER_SPANNING_OUTER(88h, ecx)
  SERVER_SPANNING_OUTER(8ch, edx)
  __asm {
    mov eax, [ebp + 74h]
    xor edi, edi
    test eax, eax
    jbe final_headers
  first_frame:
  }
  SERVER_SPANNING_ROW(80h, first_y)
  SERVER_SPANNING_ROW(84h, first_z)
  SERVER_SPANNING_ROW(88h, first_extra)
  SERVER_SPANNING_ROW(8ch, first_next)
  __asm {
    mov eax, [ebp + 74h]
    inc edi
    cmp edi, eax
    jb first_frame
  final_headers:
  }
  SERVER_SPANNING_OUTER(90h, ecx)
  SERVER_SPANNING_OUTER(94h, edx)
  __asm {
    mov eax, [esp + 10h]
    add ebp, 98h
    mov ecx, [eax + 74h]
    shl ecx, 2
    push ecx
    push ebp
    mov ecx, esi
    call Archive::transferPointerButNotData
    test eax, eax
    je archive_done
    mov ecx, [esp + 10h]
    xor edi, edi
    mov eax, [ecx + 74h]
    test eax, eax
    jbe archive_channels
  final_frame:
    mov eax, [ecx + 90h]
    test eax, eax
    je final_94
    mov edx, [ebx]
    lea eax, [eax + edi*4]
    shl edx, 3
    push edx
    push eax
    mov ecx, esi
    call Archive::transferPointer
    test eax, eax
    je archive_done
    mov ecx, [esp + 10h]
  final_94:
    mov eax, [ecx + 94h]
    test eax, eax
    je final_98
    mov ecx, [ebx]
    lea edx, [eax + edi*4]
    shl ecx, 3
    push ecx
    push edx
    mov ecx, esi
    call Archive::transferPointer
    test eax, eax
    je archive_done
    mov ecx, [esp + 10h]
  final_98:
    mov eax, [ebp]
    test eax, eax
    je final_next
    mov ecx, [ebx]
    lea edx, [eax + edi*4]
    shl ecx, 3
    push ecx
    push edx
    mov ecx, esi
    call Archive::transferPointer
    test eax, eax
    je archive_done
    mov ecx, [esp + 10h]
  final_next:
    mov eax, [ecx + 74h]
    inc edi
    cmp edi, eax
    jb final_frame
  archive_channels:
    mov eax, [ebx]
    add ecx, 0ch
    push eax
    push esi
    call archive_vertex_channels_005e0750
    dec eax
    neg eax
    sbb eax, eax
    inc eax
    jmp archive_done
  archive_reject:
    xor eax, eax
  archive_done:
    pop edi
    pop esi
    pop ebp
    pop ebx
    pop ecx
    ret 4
  }
}
#undef SERVER_SPANNING_ROW
#undef SERVER_SPANNING_OUTER

namespace {
const Methods state_morph_table_006f77d4{
    archive_state_morph_005e1cf0,        state_morph_class_005e3c60,
    delete_state_morph_005e3c70,         describe_model_morph_vertices_005dc2a0,
    query_renderer_object_005d87f0,      clone_state_morph_005dd150,
    build_model_morph_vertices_005db510, morph_vertices_coordinates_005db5f0,
    morph_vertices_count_005db5e0,
};
Delete const spanning_embedded_table_006f77f8[1]{
    delete_spanning_embedded_005e4540};
const Methods spanning_table_006f77fc{
    archive_spanning_005e1d60, spanning_class_005e3ca0,
    delete_spanning_005e3cb0,  describe_spanning_005ddbf0,
    query_spanning_005ddc40,   clone_spanning_005ddc80,
    build_spanning_005dd5b0,   spanning_coordinates_005dd570,
    spanning_count_005dd6e0,
};
Visit const spanning_visitor_table_006f7820[1]{visit_spanning_005dd4a0};
static_assert(sizeof(state_morph_table_006f77d4) == 0x24 &&
              sizeof(spanning_table_006f77fc) == 0x24 &&
              sizeof(spanning_embedded_table_006f77f8) == 4 &&
              sizeof(spanning_visitor_table_006f7820) == 4);

template <Word Address>
__forceinline PersistentLoadingInfo **
publish_descriptor(const char *name,
                   nr::physics::RtsPersistentFactory factory) {
  using nr::physics::ModelDescriptorRegistration;
  constexpr Word offset = Address - 0x00760000u;
  static_assert(Address >= 0x00760000u && (Address & 3u) == 0);
  static_assert(offset <= sizeof(server_zero_state_00760000) -
                              sizeof(ModelDescriptorRegistration));
  auto *const record = reinterpret_cast<ModelDescriptorRegistration *>(
      server_zero_state_00760000 + offset);
  record->name = name;
  record->factory = factory;
  auto *const head = core::LoadingHeadAccess::getHead();
  auto *const cell = static_cast<PersistentLoadingInfo *volatile *>(head);
  record->next = *cell;
  *cell = reinterpret_cast<PersistentLoadingInfo *>(record);
  return head;
}
} // namespace

__declspec(noinline) PersistentLoadingInfo **__cdecl
register_state_morph_005d7f20() {
  return publish_descriptor<0x00f6d408u>(state_morph_registration_name_00753818,
                                         create_state_morph_005d7ed0);
}
__declspec(noinline) PersistentLoadingInfo **__cdecl
register_spanning_005d7fa0() {
  return publish_descriptor<0x00f5d968u>(spanning_registration_name_00753838,
                                         create_spanning_005d7f50);
}
__declspec(naked) void __cdecl cpp_initializer_005d7f10() {
  __asm { jmp register_state_morph_005d7f20 }
}
__declspec(naked) void __cdecl cpp_initializer_005d7f90() {
  __asm { jmp register_spanning_005d7fa0 }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
