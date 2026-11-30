#include "renderer_clone_methods.h"
#include "renderer_triangle_base_server.h"
#include "server_renderer_vertex_list.h"

#include <cstddef>

#if !defined(_MSC_VER) || !defined(_M_IX86) ||                                 \
    !defined(NR2003_SERVER_FOREGROUND)
#error Server triangle descriptors require Server Win32 MSVC x86.
#endif

#pragma runtime_checks("", off)
namespace nr2003::server {

extern unsigned char server_zero_state_00760000[0x84f000];
void __cdecl pure_call_006c45d0();

namespace {

using Word = std::uint32_t;
struct Methods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
  void(__fastcall *visit)(void *, void *, void *);
};
struct Primitive {
  const Methods *methods;
  Word references;
  char *name;
  PersistentObject *vertices;
};
struct Triangle {
  Primitive base;
  Word count;
  Word *indices;
};
struct Registration {
  PersistentLoadingInfo *next;
  const char *name;
  void *(__cdecl *factory)();
};
static_assert(sizeof(Methods) == 0x1c && offsetof(Methods, clone) == 0x14 &&
              offsetof(Methods, visit) == 0x18);
static_assert(sizeof(Primitive) == 0x10 &&
              offsetof(Primitive, references) == 4 &&
              offsetof(Primitive, name) == 8 &&
              offsetof(Primitive, vertices) == 0xc);
static_assert(sizeof(Triangle) == 0x18 && offsetof(Triangle, count) == 0x10 &&
              offsetof(Triangle, indices) == 0x14);
static_assert(sizeof(Registration) == 0xc &&
              offsetof(Registration, name) == 4 &&
              offsetof(Registration, factory) == 8);

extern const Methods primitive_table_006f7824;
extern const Methods triangle_strip_table_006f7840;
extern const Methods triangle_fan_table_006f785c;
extern const Methods triangle_list_table_006f7878;

// Distinct stock data homes, including the repeated names and formats.
alignas(4) char strip_registry_00753858[20] = "TriStripDescriptor";
alignas(4) char fan_registry_0075386c[20] = "TriFanDescriptor";
alignas(4) char list_registry_00753880[20] = "TriListDescriptor";
alignas(4) char primitive_name_0075412c[28] = "PrimitiveGeometryDescriptor";
alignas(4) char strip_name_00754148[20] = "TriStripDescriptor";
alignas(4) char fan_name_0075415c[20] = "TriFanDescriptor";
alignas(4) char list_name_00754170[20] = "TriListDescriptor";
alignas(4) char strip_count_00753ba0[24] = "%snum_vertices = %d\n";
alignas(4) char fan_count_00753bb8[24] = "%snum_vertices = %d\n";
alignas(4) char list_count_00753bd0[24] = "%snum_vertices = %d\n";

enum : Word {
  strip_registration = 0x00f6d39cu - 0x00760000u,
  fan_registration = 0x00f5d950u - 0x00760000u,
  list_registration = 0x00f6d420u - 0x00760000u,
};
static_assert(strip_registration + sizeof(Registration) <=
              sizeof(server_zero_state_00760000));
static_assert(fan_registration + sizeof(Registration) <=
              sizeof(server_zero_state_00760000));
static_assert(list_registration + sizeof(Registration) <=
              sizeof(server_zero_state_00760000));

} // namespace

// As does stock, rely on the existing exact 005D8710 base leaving EDX intact.
__declspec(naked) void *__fastcall
initialize_renderer_node_base_005ddcd0(void *) {
  __asm {
    mov edx, ecx
    call initialize_renderer_object_005d8710
    mov dword ptr [edx + 0Ch], 0
    mov dword ptr [edx], offset primitive_table_006f7824
    mov eax, edx
    ret
  }
}

__declspec(naked) void __fastcall dispose_renderer_node_base_005ddd20(void *) {
  __asm {
    push esi
    mov esi, ecx
    mov eax, [esi + 0Ch]
    mov dword ptr [esi], offset primitive_table_006f7824
    push eax
    call PersistentObject::release
    add esp, 4
    mov dword ptr [esi + 0Ch], 0
    mov ecx, esi
    pop esi
    jmp dispose_renderer_object_005d8730
  }
}

// Preserve incoming EDX for the object copy. Only AL is the copy result.
__declspec(naked) bool __fastcall
copy_renderer_node_links_005ddd50(void *, void *, void *, void *) {
  __asm {
    push ebx
    push ebp
    mov ebp, [esp + 0Ch]
    push esi
    push edi
    mov edi, [esp + 18h]
    push edi
    push ebp
    mov esi, ecx
    call copy_renderer_object_data_005d8800
    mov bl, al
    test bl, bl
    jz finished
    mov ecx, [esi + 0Ch]
    test ecx, ecx
    jz finished
    mov eax, [ecx]
    push edi
    call dword ptr [eax + 14h]
    test eax, eax
    mov [ebp + 0Ch], eax
    jnz finished
    pop edi
    pop esi
    pop ebp
    xor al, al
    pop ebx
    ret 8
  finished:
    pop edi
    pop esi
    mov al, bl
    pop ebp
    pop ebx
    ret 8
  }
}

__declspec(naked) Word __fastcall
archive_renderer_node_base_005e2100(void *, void *, Archive *) {
  __asm {
    push esi
    mov esi, [esp + 8]
    push edi
    push esi
    mov edi, ecx
    call archive_renderer_object_005dfe10
    cmp eax, 1
    je transfer_version
    pop edi
    xor eax, eax
    pop esi
    ret 4
  transfer_version:
    lea eax, [esp + 0Ch]
    push 4
    push eax
    mov ecx, esi
    mov dword ptr [esp + 14h], 1
    call Archive::transferBytes
    test eax, eax
    jnz check_version
    pop edi
    pop esi
    ret 4
  check_version:
    mov eax, [esi + 5]
    test eax, eax
    jnz transfer_vertices
    cmp dword ptr [esp + 0Ch], 1
    je transfer_vertices
    pop edi
    xor eax, eax
    pop esi
    ret 4
  transfer_vertices:
    add edi, 0Ch
    mov ecx, esi
    push edi
    call Archive::transferPersistentObject
    neg eax
    sbb eax, eax
    pop edi
    neg eax
    pop esi
    ret 4
  }
}

__declspec(naked) void __fastcall
visit_renderer_node_base_005e3ce0(void *, void *, void *) {
  __asm { ret 4 }
}

namespace {

// clang-format off
#define TRI_CTOR(fn, table)                                                     \
  __declspec(naked) void *__fastcall fn(void *) {                               \
    __asm push esi                                                              \
    __asm mov esi, ecx                                                          \
    __asm call initialize_renderer_node_base_005ddcd0                            \
    __asm xor eax, eax                                                          \
    __asm mov dword ptr [esi], offset table                                      \
    __asm mov [esi + 10h], eax                                                   \
    __asm mov [esi + 14h], eax                                                   \
    __asm mov eax, esi                                                          \
    __asm pop esi                                                               \
    __asm ret                                                                   \
  }
TRI_CTOR(initialize_triangle_strip_005ddda0, triangle_strip_table_006f7840)
TRI_CTOR(initialize_triangle_fan_005ddf70, triangle_fan_table_006f785c)
TRI_CTOR(initialize_triangle_list_005de110, triangle_list_table_006f7878)
#undef TRI_CTOR
// clang-format on

// clang-format off
#define TRI_FACTORY(fn, ctor)                                                   \
  __declspec(naked) void *__cdecl fn() {                                        \
    __asm push ecx                                                              \
    __asm lea eax, [esp]                                                         \
    __asm push 18h                                                              \
    __asm push eax                                                              \
    __asm call _memAlloc                                                        \
    __asm add esp, 8                                                            \
    __asm test eax, eax                                                         \
    __asm jz no_allocation                                                      \
    __asm mov ecx, [esp]                                                         \
    __asm test ecx, ecx                                                         \
    __asm jz no_allocation                                                      \
    __asm call ctor                                                             \
    __asm test eax, eax                                                         \
    __asm jz created                                                            \
    __asm inc dword ptr [eax + 4]                                                \
    __asm created:                                                              \
    __asm pop ecx                                                               \
    __asm ret                                                                   \
    __asm no_allocation:                                                        \
    __asm xor eax, eax                                                          \
    __asm pop ecx                                                               \
    __asm ret                                                                   \
  }
TRI_FACTORY(create_triangle_strip_005d7fd0, initialize_triangle_strip_005ddda0)
TRI_FACTORY(create_triangle_fan_005d8040, initialize_triangle_fan_005ddf70)
TRI_FACTORY(create_triangle_list_005d80b0, initialize_triangle_list_005de110)
#undef TRI_FACTORY
// clang-format on

// clang-format off
#define TRI_DISPOSE(fn, table)                                                  \
  __declspec(naked) void __fastcall fn(void *) {                                \
    __asm push esi                                                              \
    __asm mov esi, ecx                                                          \
    __asm mov eax, [esi + 14h]                                                   \
    __asm mov dword ptr [esi], offset table                                      \
    __asm test eax, eax                                                         \
    __asm jz clear_fields                                                       \
    __asm push eax                                                              \
    __asm call _memFree                                                         \
    __asm add esp, 4                                                            \
    __asm clear_fields:                                                        \
    __asm mov dword ptr [esi + 14h], 0                                           \
    __asm mov dword ptr [esi + 10h], 0                                           \
    __asm mov ecx, esi                                                          \
    __asm pop esi                                                               \
    __asm jmp dispose_renderer_node_base_005ddd20                               \
  }
TRI_DISPOSE(dispose_triangle_strip_005dddc0, triangle_strip_table_006f7840)
TRI_DISPOSE(dispose_triangle_fan_005ddf90, triangle_fan_table_006f785c)
TRI_DISPOSE(dispose_triangle_list_005de130, triangle_list_table_006f7878)
#undef TRI_DISPOSE
// clang-format on

// clang-format off
#define NODE_DELETE(fn, dispose)                                                \
  __declspec(naked) void *__fastcall fn(void *, void *, Word) {                 \
    __asm push esi                                                              \
    __asm mov esi, ecx                                                          \
    __asm call dispose                                                          \
    __asm test byte ptr [esp + 8], 1                                             \
    __asm jz deleted                                                            \
    __asm test esi, esi                                                         \
    __asm jz deleted                                                            \
    __asm push esi                                                              \
    __asm call _memFree                                                         \
    __asm add esp, 4                                                            \
    __asm deleted:                                                              \
    __asm mov eax, esi                                                          \
    __asm pop esi                                                               \
    __asm ret 4                                                                 \
  }
NODE_DELETE(destroy_renderer_node_base_005e3d00, dispose_renderer_node_base_005ddd20)
NODE_DELETE(destroy_triangle_strip_005e3d40, dispose_triangle_strip_005dddc0)
NODE_DELETE(destroy_triangle_fan_005e3d80, dispose_triangle_fan_005ddf90)
NODE_DELETE(destroy_triangle_list_005e3dc0, dispose_triangle_list_005de130)
#undef NODE_DELETE
// clang-format on

// clang-format off
#define NODE_NAME(fn, literal)                                                  \
  __declspec(naked) const char *__fastcall fn(void *) {                        \
    __asm mov eax, offset literal                                               \
    __asm ret                                                                   \
  }
NODE_NAME(renderer_node_base_name_005e3cf0, primitive_name_0075412c)
NODE_NAME(triangle_strip_name_005e3d30, strip_name_00754148)
NODE_NAME(triangle_fan_name_005e3d70, fan_name_0075415c)
NODE_NAME(triangle_list_name_005e3db0, list_name_00754170)
#undef NODE_NAME
// clang-format on

// The stack argument is reused as this archive layer's version out home. The
// signed upper bound intentionally admits negative counts; scale wraps in ECX.
// clang-format off
#define TRI_ARCHIVE(fn)                                                         \
  __declspec(naked) Word __fastcall fn(void *, void *, Archive *) {             \
    __asm push ebx                                                              \
    __asm push esi                                                              \
    __asm mov esi, [esp + 0Ch]                                                   \
    __asm push edi                                                              \
    __asm push esi                                                              \
    __asm mov ebx, ecx                                                          \
    __asm call archive_renderer_node_base_005e2100                              \
    __asm mov edi, 1                                                            \
    __asm cmp eax, edi                                                          \
    __asm je transfer_version                                                   \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm xor eax, eax                                                          \
    __asm pop ebx                                                               \
    __asm ret 4                                                                 \
    __asm transfer_version:                                                     \
    __asm lea eax, [esp + 10h]                                                   \
    __asm push 4                                                                \
    __asm push eax                                                              \
    __asm mov ecx, esi                                                          \
    __asm mov [esp + 18h], edi                                                   \
    __asm call Archive::transferBytes                                          \
    __asm test eax, eax                                                         \
    __asm jz transfer_failed                                                    \
    __asm mov eax, [esi + 5]                                                     \
    __asm test eax, eax                                                         \
    __asm jnz transfer_count                                                    \
    __asm cmp [esp + 10h], edi                                                   \
    __asm je transfer_count                                                     \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm xor eax, eax                                                          \
    __asm pop ebx                                                               \
    __asm ret 4                                                                 \
    __asm transfer_count:                                                       \
    __asm lea edi, [ebx + 10h]                                                   \
    __asm push 4                                                                \
    __asm push edi                                                              \
    __asm mov ecx, esi                                                          \
    __asm call Archive::transferBytes                                          \
    __asm test eax, eax                                                         \
    __asm jz transfer_failed                                                    \
    __asm mov edi, [edi]                                                         \
    __asm cmp edi, 4098h                                                         \
    __asm jle transfer_indices                                                  \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm xor eax, eax                                                          \
    __asm pop ebx                                                               \
    __asm ret 4                                                                 \
    __asm transfer_indices:                                                     \
    __asm lea ecx, [edi * 4]                                                     \
    __asm add ebx, 14h                                                           \
    __asm push ecx                                                              \
    __asm push ebx                                                              \
    __asm mov ecx, esi                                                          \
    __asm call Archive::transferPointer                                        \
    __asm neg eax                                                               \
    __asm sbb eax, eax                                                          \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm pop ebx                                                               \
    __asm neg eax                                                               \
    __asm ret 4                                                                 \
    __asm transfer_failed:                                                      \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm pop ebx                                                               \
    __asm ret 4                                                                 \
  }
TRI_ARCHIVE(archive_triangle_strip_005e2170)
TRI_ARCHIVE(archive_triangle_fan_005e2210)
TRI_ARCHIVE(archive_triangle_list_005e22b0)
#undef TRI_ARCHIVE
// clang-format on

// Keep the context argument's scope home and the captured context distinct.
// clang-format off
#define TRI_DESCRIBE(fn, format)                                                \
  __declspec(naked) void __fastcall fn(void *, void *, void *) {               \
    __asm push esi                                                              \
    __asm push edi                                                              \
    __asm mov edi, [esp + 0Ch]                                                   \
    __asm mov esi, ecx                                                          \
    __asm push esi                                                              \
    __asm push edi                                                              \
    __asm lea ecx, [esp + 14h]                                                   \
    __asm call begin_renderer_description_005d86a0                              \
    __asm mov eax, [esi + 10h]                                                   \
    __asm add edi, 4                                                            \
    __asm push eax                                                              \
    __asm push edi                                                              \
    __asm push offset format                                                    \
    __asm call renderer_diagnostic_006c70b5                                     \
    __asm add esp, 0Ch                                                           \
    __asm lea ecx, [esp + 0Ch]                                                   \
    __asm call end_renderer_description_005d86f0                                \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm ret 4                                                                 \
  }
TRI_DESCRIBE(describe_triangle_strip_005ddee0, strip_count_00753ba0)
TRI_DESCRIBE(describe_triangle_fan_005de080, fan_count_00753bb8)
TRI_DESCRIBE(describe_triangle_list_005de2a0, list_count_00753bd0)
#undef TRI_DESCRIBE
// clang-format on

// Copy the base first; null source pointers do not clear the corresponding
// destination fields. Store even a failed allocation before testing it.
// clang-format off
#define TRI_COPY(fn)                                                            \
  __declspec(naked) bool __fastcall fn(void *, void *, void *, void *) {        \
    __asm mov eax, [esp + 8]                                                     \
    __asm push ebx                                                              \
    __asm push esi                                                              \
    __asm push edi                                                              \
    __asm mov edi, [esp + 10h]                                                   \
    __asm push eax                                                              \
    __asm push edi                                                              \
    __asm mov esi, ecx                                                          \
    __asm call copy_renderer_node_links_005ddd50                                 \
    __asm mov bl, al                                                            \
    __asm test bl, bl                                                           \
    __asm jz finished                                                           \
    __asm mov ecx, [esi + 10h]                                                   \
    __asm mov [edi + 10h], ecx                                                   \
    __asm mov eax, [esi + 14h]                                                   \
    __asm test eax, eax                                                         \
    __asm jz finished                                                           \
    __asm mov edx, [esi + 10h]                                                   \
    __asm push edx                                                              \
    __asm call allocate_vertex_indices_005ddcf0                                  \
    __asm add esp, 4                                                            \
    __asm mov [edi + 14h], eax                                                   \
    __asm test eax, eax                                                         \
    __asm jz allocation_failed                                                  \
    __asm mov ecx, [esi + 10h]                                                   \
    __asm mov esi, [esi + 14h]                                                   \
    __asm shl ecx, 2                                                            \
    __asm mov edi, eax                                                          \
    __asm mov eax, ecx                                                          \
    __asm shr ecx, 2                                                            \
    __asm rep movsd                                                             \
    __asm mov ecx, eax                                                          \
    __asm and ecx, 3                                                            \
    __asm rep movsb                                                             \
    __asm finished:                                                             \
    __asm pop edi                                                               \
    __asm mov al, bl                                                            \
    __asm pop esi                                                               \
    __asm pop ebx                                                               \
    __asm ret 8                                                                 \
    __asm allocation_failed:                                                    \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm xor al, al                                                             \
    __asm pop ebx                                                               \
    __asm ret 8                                                                 \
  }
TRI_COPY(copy_triangle_strip_data_005dde70)
TRI_COPY(copy_triangle_fan_data_005de010)
TRI_COPY(copy_triangle_list_data_005de230)
#undef TRI_COPY
// clang-format on

// The graph hits return both callback result registers unchanged. A newly
// owned object is released on copy failure and inserted only on success.
// clang-format off
#define TRI_CLONE(fn, factory, copy)                                            \
  __declspec(naked) void *__fastcall fn(void *, void *, void *) {               \
    __asm push ebx                                                              \
    __asm push esi                                                              \
    __asm mov esi, [esp + 0Ch]                                                   \
    __asm mov ebx, ecx                                                          \
    __asm push ebx                                                              \
    __asm mov ecx, esi                                                          \
    __asm mov eax, [esi]                                                         \
    __asm call dword ptr [eax + 0Ch]                                             \
    __asm test eax, eax                                                         \
    __asm jnz graph_hit                                                         \
    __asm push edi                                                              \
    __asm call factory                                                          \
    __asm mov edi, eax                                                          \
    __asm test edi, edi                                                         \
    __asm jz return_created                                                     \
    __asm push esi                                                              \
    __asm push edi                                                              \
    __asm mov ecx, ebx                                                          \
    __asm call copy                                                             \
    __asm test al, al                                                           \
    __asm push edi                                                              \
    __asm jnz graph_insert                                                      \
    __asm call PersistentObject::release                                       \
    __asm add esp, 4                                                            \
    __asm xor edi, edi                                                          \
    __asm mov eax, edi                                                          \
    __asm pop edi                                                               \
    __asm pop esi                                                               \
    __asm pop ebx                                                               \
    __asm ret 4                                                                 \
    __asm graph_insert:                                                         \
    __asm mov edx, [esi]                                                         \
    __asm push ebx                                                              \
    __asm mov ecx, esi                                                          \
    __asm call dword ptr [edx + 8]                                               \
    __asm return_created:                                                       \
    __asm mov eax, edi                                                          \
    __asm pop edi                                                               \
    __asm graph_hit:                                                            \
    __asm pop esi                                                               \
    __asm pop ebx                                                               \
    __asm ret 4                                                                 \
  }
TRI_CLONE(clone_triangle_strip_005ddf20, create_triangle_strip_005d7fd0, copy_triangle_strip_data_005dde70)
TRI_CLONE(clone_triangle_fan_005de0c0, create_triangle_fan_005d8040, copy_triangle_fan_data_005de010)
TRI_CLONE(clone_triangle_list_005de2e0, create_triangle_list_005d80b0, copy_triangle_list_data_005de230)
#undef TRI_CLONE
// clang-format on

// The callback gets a stack scratch triangle, not a pointer into the indices.
__declspec(naked) void __fastcall visit_triangle_strip_005dddf0(void *, void *,
                                                                void *) {
  __asm {
    mov eax, [ecx + 10h]
    sub esp, 10h
    sub eax, 2
    push ebx
    push esi
    mov esi, [ecx + 14h]
    push edi
    test eax, eax
    mov edi, 1
    mov ebx, 2
    jle done
    push ebp
    mov ebp, [esp + 24h]
    mov [esp + 10h], eax
  next:
    dec edi
    mov eax, [esi]
    xor edi, 1
    inc edi
    dec ebx
    xor ebx, 1
    inc ebx
    mov ecx, [esi + ebx * 4]
    cmp eax, ecx
    je advance
    mov edx, [esi + edi * 4]
    cmp eax, edx
    je advance
    cmp edx, ecx
    je advance
    mov edx, [ebp]
    mov [esp + 14h], eax
    mov eax, [esi + edi * 4]
    mov [esp + 18h], eax
    mov ecx, [esi + ebx * 4]
    lea eax, [esp + 14h]
    mov [esp + 1Ch], ecx
    push eax
    mov ecx, ebp
    call dword ptr [edx]
  advance:
    mov eax, [esp + 10h]
    add esi, 4
    dec eax
    mov [esp + 10h], eax
    jnz next
    pop ebp
  done:
    pop edi
    pop esi
    pop ebx
    add esp, 10h
    ret 4
  }
}

__declspec(naked) void __fastcall visit_triangle_fan_005ddfc0(void *, void *,
                                                              void *) {
  __asm {
    sub esp, 0Ch
    push ebx
    mov ebx, ecx
    mov eax, [ebx + 10h]
    mov ecx, [ebx + 14h]
    sub eax, 2
    test eax, eax
    jle done
    push ebp
    push esi
    push edi
    mov edi, [esp + 20h]
    lea esi, [ecx + 8]
    mov ebp, eax
  next:
    mov eax, [ebx + 14h]
    mov ecx, [eax]
    mov [esp + 10h], ecx
    mov edx, [esi - 4]
    mov [esp + 14h], edx
    mov eax, [esi]
    mov edx, [edi]
    mov [esp + 18h], eax
    lea eax, [esp + 10h]
    mov ecx, edi
    push eax
    call dword ptr [edx]
    add esi, 4
    dec ebp
    jnz next
    pop edi
    pop esi
    pop ebp
  done:
    pop ebx
    add esp, 0Ch
    ret 4
  }
}

__declspec(naked) void __fastcall visit_triangle_list_005de160(void *, void *,
                                                               void *) {
  __asm {
    mov edx, [ecx + 10h]
    mov eax, 55555556h
    imul edx
    mov eax, edx
    sub esp, 0Ch
    shr eax, 1Fh
    add edx, eax
    push esi
    mov esi, [ecx + 14h]
    test edx, edx
    jle done
    push ebx
    push edi
    mov edi, [esp + 1Ch]
    mov ebx, edx
  next:
    mov ecx, [esi]
    mov [esp + 0Ch], ecx
    mov edx, [esi + 4]
    mov [esp + 10h], edx
    mov eax, [esi + 8]
    mov edx, [edi]
    mov [esp + 14h], eax
    lea eax, [esp + 0Ch]
    mov ecx, edi
    push eax
    call dword ptr [edx]
    add esi, 0Ch
    dec ebx
    jnz next
    pop edi
    pop ebx
  done:
    pop esi
    add esp, 0Ch
    ret 4
  }
}

const Methods primitive_table_006f7824{
    archive_renderer_node_base_005e2100,
    renderer_node_base_name_005e3cf0,
    destroy_renderer_node_base_005e3d00,
    describe_renderer_object_005d87d0,
    query_renderer_object_005d87f0,
    reinterpret_cast<decltype(Methods::clone)>(pure_call_006c45d0),
    visit_renderer_node_base_005e3ce0,
};
const Methods triangle_strip_table_006f7840{
    archive_triangle_strip_005e2170, triangle_strip_name_005e3d30,
    destroy_triangle_strip_005e3d40, describe_triangle_strip_005ddee0,
    query_renderer_object_005d87f0,  clone_triangle_strip_005ddf20,
    visit_triangle_strip_005dddf0,
};
const Methods triangle_fan_table_006f785c{
    archive_triangle_fan_005e2210,  triangle_fan_name_005e3d70,
    destroy_triangle_fan_005e3d80,  describe_triangle_fan_005de080,
    query_renderer_object_005d87f0, clone_triangle_fan_005de0c0,
    visit_triangle_fan_005ddfc0,
};
const Methods triangle_list_table_006f7878{
    archive_triangle_list_005e22b0, triangle_list_name_005e3db0,
    destroy_triangle_list_005e3dc0, describe_triangle_list_005de2a0,
    query_renderer_object_005d87f0, clone_triangle_list_005de2e0,
    visit_triangle_list_005de160,
};

// The registered node's next field and ECX get the old head, then the head is
// published; EAX remains the head address, and getHead's EDX remains intact.
// clang-format off
#define TRI_REGISTER(fn, name, factory, home)                                  \
  __declspec(naked) void __cdecl fn() {                                        \
    __asm mov dword ptr [server_zero_state_00760000 + home + 4], offset name     \
    __asm mov dword ptr [server_zero_state_00760000 + home + 8], offset factory  \
    __asm call nr2003::core::LoadingHeadAccess::getHead                          \
    __asm mov ecx, [eax]                                                         \
    __asm mov dword ptr [server_zero_state_00760000 + home], ecx                 \
    __asm mov dword ptr [eax], offset server_zero_state_00760000 + home          \
    __asm ret                                                                   \
  }
TRI_REGISTER(register_triangle_strip_005d8010, strip_registry_00753858, create_triangle_strip_005d7fd0, strip_registration)
TRI_REGISTER(register_triangle_fan_005d8080, fan_registry_0075386c, create_triangle_fan_005d8040, fan_registration)
TRI_REGISTER(register_triangle_list_005d80f0, list_registry_00753880, create_triangle_list_005d80b0, list_registration)
#undef TRI_REGISTER
// clang-format on

} // namespace

__declspec(naked) void __cdecl cpp_initializer_005d8000() {
  __asm { jmp register_triangle_strip_005d8010 }
}
__declspec(naked) void __cdecl cpp_initializer_005d8070() {
  __asm { jmp register_triangle_fan_005d8080 }
}
__declspec(naked) void __cdecl cpp_initializer_005d80e0() {
  __asm { jmp register_triangle_list_005d80f0 }
}

} // namespace nr2003::server
#pragma runtime_checks("", restore)
