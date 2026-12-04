#include "graphics/renderer_shape.h"
#include "physics/track_model_descriptor_startup.h"
#include "physics/track_model_grouping_node.h"
#include "runtime/main_loading_head.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Progressive descriptors require the MSVC x86 ABI.
#endif

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
#define PROG_IMAGE(main, server) server
namespace nr2003::server {
extern unsigned char server_zero_state_00760000[0x84f000];
#else
#define PROG_IMAGE(main, server) main
namespace nr2003::core {
extern unsigned char main_zero_state_00761000[0x84f000];
using menus::archive_child_node_005e0360;
using menus::archive_renderer_object_005e0300;
using menus::begin_renderer_description_005d8b90;
using menus::copy_renderer_object_data_005d8cf0;
using menus::dispose_child_node_005d8d90;
using menus::dispose_renderer_object_005d8c20;
using menus::end_renderer_description_005d8be0;
using menus::initialize_child_node_005d8d80;
using menus::initialize_renderer_object_005d8c00;
using menus::renderer_diagnostic_006c75a5;
#endif

namespace {
#define PROG_MOD_TABLE                                                         \
  PROG_IMAGE(progressive_modification_table_006f8960,                          \
             progressive_modification_table_006f7960)
#define PROG_MESH_TABLE                                                        \
  PROG_IMAGE(progressive_mesh_table_006f8978, progressive_mesh_table_006f7978)
#define PROG_MOD_CTOR                                                          \
  PROG_IMAGE(construct_modification_005dfc80, construct_modification_005df790)
#define PROG_MESH_CTOR                                                         \
  PROG_IMAGE(construct_mesh_005dffb0, construct_mesh_005dfac0)
#define PROG_MOD_DTOR                                                          \
  PROG_IMAGE(dispose_modification_005dfcb0, dispose_modification_005df7c0)
#define PROG_MESH_DTOR PROG_IMAGE(dispose_mesh_005dffe0, dispose_mesh_005dfaf0)
#define PROG_MOD_COPY                                                          \
  PROG_IMAGE(copy_modification_005dfd20, copy_modification_005df830)
#define PROG_MESH_COPY PROG_IMAGE(copy_mesh_005e0070, copy_mesh_005dfb80)
#define PROG_MOD_FACTORY                                                       \
  PROG_IMAGE(create_modification_005d89b0, create_modification_005d84c0)
#define PROG_MESH_FACTORY PROG_IMAGE(create_mesh_005d8a20, create_mesh_005d8530)
#define PROG_ALLOC_VERTEX                                                      \
  PROG_IMAGE(allocate_vertex_changes_005dfe30, allocate_vertex_changes_005df940)
#define PROG_ALLOC_TRI                                                         \
  PROG_IMAGE(allocate_triangle_changes_005dfe60,                               \
             allocate_triangle_changes_005df970)
#define PROG_ALLOC_CHANGES                                                     \
  PROG_IMAGE(allocate_mesh_changes_005e0280, allocate_mesh_changes_005dfd90)
#define PROG_COPY_BASE                                                         \
  PROG_IMAGE(copy_renderer_object_data_005d8cf0,                               \
             copy_renderer_object_data_005d8800)
#define PROG_BEGIN                                                             \
  PROG_IMAGE(begin_renderer_description_005d8b90,                              \
             begin_renderer_description_005d86a0)
#define PROG_END                                                               \
  PROG_IMAGE(end_renderer_description_005d8be0,                                \
             end_renderer_description_005d86f0)
#define PROG_DIAGNOSTIC                                                        \
  PROG_IMAGE(renderer_diagnostic_006c75a5, renderer_diagnostic_006c70b5)

using Word = std::uint32_t;
struct Methods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *, void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *visit)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
extern const Methods PROG_MOD_TABLE, PROG_MESH_TABLE;
struct Header {
  const Methods *methods;
  Word refs;
  char *label;
};
struct Modification {
  Header header;
  Word vertex_delta, vertex_count;
  void *vertex_changes;
  PersistentObject *vertices;
  Word triangle_delta, triangle_count;
  void *triangle_changes;
  PersistentObject *triangles;
};
struct Mesh {
  Header header;
  PersistentObject *vertices;
  PersistentObject *indices;
  PersistentObject *triangles;
  Word active_vertices, active_triangles;
  std::int32_t change_count;
  PersistentObject **changes;
};
static_assert(sizeof(Word) == sizeof(void *) && sizeof(Methods) == 0x18);
static_assert(sizeof(Header) == 0x0c && offsetof(Header, refs) == 4);
static_assert(sizeof(Modification) == 0x2c &&
              offsetof(Modification, vertex_changes) == 0x14 &&
              offsetof(Modification, triangle_changes) == 0x24 &&
              offsetof(Modification, triangles) == 0x28);
static_assert(sizeof(Mesh) == 0x28 && offsetof(Mesh, triangles) == 0x14 &&
              offsetof(Mesh, change_count) == 0x20 &&
              offsetof(Mesh, changes) == 0x24);

#define PROG_MOD_REG_NAME                                                      \
  PROG_IMAGE(modification_registration_name_007548d8,                          \
             modification_registration_name_00753940)
#define PROG_MESH_REG_NAME                                                     \
  PROG_IMAGE(mesh_registration_name_007548fc, mesh_registration_name_00753964)
#define PROG_MOD_CLASS_NAME                                                    \
  PROG_IMAGE(modification_class_name_007551c8, modification_class_name_00754230)
#define PROG_MESH_CLASS_NAME                                                   \
  PROG_IMAGE(mesh_class_name_007551ec, mesh_class_name_00754254)
#define PROG_VERTEX_DELTA_FORMAT                                               \
  PROG_IMAGE(vertex_delta_format_00754dbc, vertex_delta_format_00753e24)
#define PROG_MODIFIED_VERTICES_FORMAT                                          \
  PROG_IMAGE(modified_vertices_format_00754dd8,                                \
             modified_vertices_format_00753e40)
#define PROG_TRIANGLE_DELTA_FORMAT                                             \
  PROG_IMAGE(triangle_delta_format_00754df8, triangle_delta_format_00753e60)
#define PROG_MODIFIED_TRIANGLES_FORMAT                                         \
  PROG_IMAGE(modified_triangles_format_00754e10,                               \
             modified_triangles_format_00753e78)
#define PROG_ACTIVE_VERTICES_FORMAT                                            \
  PROG_IMAGE(active_vertices_format_00754e2c, active_vertices_format_00753e94)
#define PROG_ACTIVE_TRIANGLES_FORMAT                                           \
  PROG_IMAGE(active_triangles_format_00754e48, active_triangles_format_00753eb0)
#define PROG_CHANGES_FORMAT                                                    \
  PROG_IMAGE(changes_format_00754e68, changes_format_00753ed0)

char PROG_MOD_REG_NAME[34] = "ProgressiveModificationDescriptor";
char PROG_MESH_REG_NAME[26] = "ProgressiveMeshDescriptor";
char PROG_MOD_CLASS_NAME[34] = "ProgressiveModificationDescriptor";
char PROG_MESH_CLASS_NAME[26] = "ProgressiveMeshDescriptor";
char PROG_VERTEX_DELTA_FORMAT[28] = "%schange_num_vertices = %d\n";
char PROG_MODIFIED_VERTICES_FORMAT[30] = "%snum_modified_vertices = %d\n";
char PROG_TRIANGLE_DELTA_FORMAT[24] = "%schange_num_tris = %d\n";
char PROG_MODIFIED_TRIANGLES_FORMAT[26] = "%snum_modified_tris = %d\n";
char PROG_ACTIVE_VERTICES_FORMAT[28] = "%snum_active_vertices = %d\n";
char PROG_ACTIVE_TRIANGLES_FORMAT[29] = "%snum_active_triangles = %d\n";
char PROG_CHANGES_FORMAT[20] = "%snum_changes = %d\n";

// Modification keeps self in EDX across the RendererObject constructor.
__declspec(naked) void *__fastcall PROG_MOD_CTOR(void *) {
  __asm {
        mov edx, ecx
        call PROG_IMAGE(initialize_renderer_object_005d8c00, initialize_renderer_object_005d8710)
#if defined(NR2003_SERVER_FOREGROUND)
    // Unlike Main's naked provider, the current Server base is C++.
    // Restore its stock EDX carrier from its guaranteed EAX return.
        mov edx, eax
#endif
        xor eax, eax
        mov dword ptr [edx], offset PROG_MOD_TABLE
        mov [edx+0Ch], eax
        mov [edx+10h], eax
        mov [edx+14h], eax
        mov [edx+18h], eax
        mov [edx+1Ch], eax
        mov [edx+20h], eax
        mov [edx+24h], eax
        mov [edx+28h], eax
        mov eax, edx
        ret
  }
}
// Retain ChildNode's EDX through to the factory's copy caller.
__declspec(naked) void *__fastcall PROG_MESH_CTOR(void *) {
  __asm {
        push esi
        mov esi, ecx
        call PROG_IMAGE(initialize_child_node_005d8d80, initialize_child_node_005d8890)
        xor eax, eax
        mov dword ptr [esi], offset PROG_MESH_TABLE
        mov [esi+0Ch], eax
        mov [esi+10h], eax
        mov [esi+14h], eax
        mov [esi+18h], eax
        mov [esi+1Ch], eax
        mov [esi+20h], eax
        mov [esi+24h], eax
        mov eax, esi
        pop esi
        ret
  }
}

// The factory's first push is both the allocator output and the incoming ECX
// spill. Do not clear it, add a substitute allocation, or reload EDX.
#define PROG_FACTORY(name, construct, bytes)                                   \
  __declspec(naked) void *__cdecl name() {                                     \
    __asm push ecx __asm lea eax,                                              \
        [esp] __asm push bytes __asm push eax __asm call _memAlloc __asm add   \
            esp,                                                               \
        8 __asm test eax,                                                      \
        eax __asm jz failed __asm mov ecx, [esp] __asm test ecx,               \
        ecx __asm jz failed __asm call construct __asm test eax,               \
        eax __asm jz done __asm inc dword ptr[eax + 4] __asm done              \
        : __asm pop ecx __asm ret __asm failed                                 \
        : __asm xor eax, eax __asm pop ecx __asm ret                           \
  }
PROG_FACTORY(PROG_MOD_FACTORY, PROG_MOD_CTOR, 2Ch)
PROG_FACTORY(PROG_MESH_FACTORY, PROG_MESH_CTOR, 28h)
#undef PROG_FACTORY

__declspec(noinline) void __fastcall PROG_MOD_DTOR(void *object) {
  auto *const self = static_cast<volatile Modification *>(object);
  auto *const first = self->vertex_changes;
  self->header.methods = &PROG_MOD_TABLE;
  if (first)
    _memFree(first);
  PersistentObject::release(self->vertices);
  if (auto *const second = self->triangle_changes)
    _memFree(second);
  PersistentObject::release(self->triangles);
  self->vertex_delta = 0;
  self->vertex_count = 0;
  self->vertex_changes = nullptr;
  self->vertices = nullptr;
  self->triangle_delta = 0;
  self->triangle_count = 0;
  self->triangle_changes = nullptr;
  self->triangles = nullptr;
  PROG_IMAGE(dispose_renderer_object_005d8c20,
             dispose_renderer_object_005d8730)(object);
}

__declspec(noinline) void __fastcall PROG_MESH_DTOR(void *object) {
  auto *const self = static_cast<volatile Mesh *>(object);
  auto *const first = self->vertices;
  self->header.methods = &PROG_MESH_TABLE;
  PersistentObject::release(first);
  PersistentObject::release(self->indices);
  PersistentObject::release(self->triangles);
  if (self->changes != nullptr) {
    for (std::int32_t i = 0; i < self->change_count; ++i)
      PersistentObject::release(
          static_cast<PersistentObject *volatile *>(self->changes)[i]);
  }
  if (auto *const changes = self->changes)
    _memFree(changes);
  self->vertices = nullptr;
  self->indices = nullptr;
  self->triangles = nullptr;
  self->change_count = 0;
  self->changes = nullptr;
  self->active_vertices = 0;
  self->active_triangles = 0;
  PROG_IMAGE(dispose_child_node_005d8d90, dispose_child_node_005d88a0)(object);
}

void *__fastcall PROG_IMAGE(delete_modification_005e44f0,
                            delete_modification_005e4000)(void *object, void *,
                                                          volatile Word flags) {
  PROG_MOD_DTOR(object);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}
void *__fastcall PROG_IMAGE(delete_mesh_005e4530,
                            delete_mesh_005e4040)(void *object, void *,
                                                  volatile Word flags) {
  PROG_MESH_DTOR(object);
  if ((reinterpret_cast<const volatile std::uint8_t &>(flags) & 1u) && object)
    _memFree(object);
  return object;
}

#pragma pack(push, 1)
struct ArchiveMode {
  unsigned char prefix[5];
  volatile Word mode;
};
#pragma pack(pop)
static_assert(offsetof(ArchiveMode, mode) == 5);

__declspec(noinline) Word __fastcall
PROG_IMAGE(archive_modification_005e33a0,
           archive_modification_005e2eb0)(void *object, void *edx,
                                          Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (PROG_IMAGE(archive_renderer_object_005e0300,
                 archive_renderer_object_005dfe10)(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (reinterpret_cast<const ArchiveMode *>(archive)->mode == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  auto *const self = static_cast<Modification *>(object);
  if (!archive->transferBytes(&self->vertex_delta, 4))
    return 0;
  if (!archive->transferBytes(&self->vertex_count, 4))
    return 0;
  if (!archive->transferPointer(
          &self->vertex_changes,
          static_cast<volatile Modification *>(self)->vertex_count * 4u))
    return 0;
  if (!archive->transferPersistentObject(&self->vertices))
    return 0;
  if (!archive->transferBytes(&self->triangle_delta, 4))
    return 0;
  if (!archive->transferBytes(&self->triangle_count, 4))
    return 0;
  if (!archive->transferPointer(
          &self->triangle_changes,
          static_cast<volatile Modification *>(self)->triangle_count * 4u))
    return 0;
  return archive->transferPersistentObject(&self->triangles) != 0;
}

__declspec(noinline) Word __fastcall
PROG_IMAGE(archive_mesh_005e34b0,
           archive_mesh_005e2fc0)(void *object, void *edx,
                                  Archive *volatile archive_home) {
  auto *const archive = archive_home;
  if (PROG_IMAGE(archive_child_node_005e0360,
                 archive_child_node_005dfe70)(object, edx, archive) != 1)
    return 0;
  archive_home = reinterpret_cast<Archive *>(1u);
  if (!archive->transferBytes(const_cast<Archive **>(&archive_home), 4))
    return 0;
  if (reinterpret_cast<const ArchiveMode *>(archive)->mode == 0 &&
      reinterpret_cast<std::uintptr_t>(archive_home) != 1u)
    return 0;
  auto *const self = static_cast<Mesh *>(object);
  auto *const live = static_cast<volatile Mesh *>(self);
  if (!archive->transferPersistentObject(&self->vertices))
    return 0;
  if (!archive->transferPersistentObject(&self->indices))
    return 0;
  if (!archive->transferPersistentObject(&self->triangles))
    return 0;
  if (!archive->transferBytes(&self->active_vertices, 4))
    return 0;
  if (!archive->transferBytes(&self->active_triangles, 4))
    return 0;
  if (!archive->transferBytes(&self->change_count, 4))
    return 0;
  if (!archive->transferPointerButNotData(
          reinterpret_cast<void **>(&self->changes),
          static_cast<Word>(live->change_count) * 4u))
    return 0;
  if (live->changes != nullptr) {
    for (std::int32_t i = 0; i < live->change_count; ++i)
      if (!archive->transferPersistentObject(live->changes + i))
        return 0;
  }
  return 1;
}

const char *__fastcall PROG_IMAGE(name_modification_005e44e0,
                                  name_modification_005e3ff0)(void *, void *) {
  return PROG_MOD_CLASS_NAME;
}
const char *__fastcall PROG_IMAGE(name_mesh_005e4520,
                                  name_mesh_005e4030)(void *, void *) {
  return PROG_MESH_CLASS_NAME;
}

using Table = void *const volatile *;
using Describe = void(__fastcall *)(void *, void *, void *);

Table description_table(PersistentObject *child) {
  return *reinterpret_cast<Table volatile *>(child);
}
void *description_indent(void *context) {
  return static_cast<unsigned char *>(context) + 4;
}

void describe_with_table(PersistentObject *child, void *context) {
  if (child != nullptr) {
    const auto table = description_table(child);
    reinterpret_cast<Describe>(table[3])(child, const_cast<void **>(table),
                                         context);
  }
}

__declspec(noinline) void __fastcall
PROG_IMAGE(describe_modification_005dfe90,
           describe_modification_005df9a0)(void *object, void *edx,
                                           void *volatile description_home) {
  auto *const context = description_home;
  auto *const state = const_cast<void **>(&description_home);
  auto *const self = static_cast<volatile Modification *>(object);
  PROG_BEGIN(state, edx, context, object);
  auto *const indent = static_cast<const char *>(description_indent(context));
  PROG_DIAGNOSTIC(PROG_VERTEX_DELTA_FORMAT, indent,
                  static_cast<std::int32_t>(self->vertex_delta));
  PROG_DIAGNOSTIC(PROG_MODIFIED_VERTICES_FORMAT, indent,
                  static_cast<std::int32_t>(self->vertex_count));
  describe_with_table(self->vertices, context);
  PROG_DIAGNOSTIC(PROG_TRIANGLE_DELTA_FORMAT, indent,
                  static_cast<std::int32_t>(self->triangle_delta));
  PROG_DIAGNOSTIC(PROG_MODIFIED_TRIANGLES_FORMAT, indent,
                  static_cast<std::int32_t>(self->triangle_count));
  describe_with_table(self->triangles, context);
  PROG_END(state);
}

__declspec(naked) void __fastcall
PROG_IMAGE(describe_mesh_005e0160, describe_mesh_005dfc70)(void *, void *,
                                                           void *) {
  __asm {
        push esi
        push edi
        mov edi, [esp+0Ch]
        mov esi, ecx
        push esi
        push edi
        lea ecx, [esp+14h]
        call PROG_BEGIN
        mov ecx, [esi+0Ch]
        test ecx, ecx
        jz mesh_second
        mov eax, [ecx]
        push edi
        call dword ptr [eax+0Ch]
    mesh_second:
        mov ecx, [esi+10h]
        test ecx, ecx
        jz mesh_third
        mov edx, [ecx]
        push edi
        call dword ptr [edx+0Ch]
    mesh_third:
        mov ecx, [esi+14h]
        test ecx, ecx
        jz mesh_diagnostics
        mov eax, [ecx]
        push edi
        call dword ptr [eax+0Ch]
    mesh_diagnostics:
        mov ecx, [esi+18h]
        add edi, 4
        push ecx
        push edi
        push offset PROG_ACTIVE_VERTICES_FORMAT
        call PROG_DIAGNOSTIC
        mov edx, [esi+1Ch]
        push edx
        push edi
        push offset PROG_ACTIVE_TRIANGLES_FORMAT
        call PROG_DIAGNOSTIC
        mov eax, [esi+20h]
        push eax
        push edi
        push offset PROG_CHANGES_FORMAT
        call PROG_DIAGNOSTIC
        add esp, 24h
        lea ecx, [esp+0Ch]
        call PROG_END
        pop edi
        pop esi
        ret 4
  }
}

// Full EAX is returned even on a short-circuit; alternating call targets
// either replace EDX with the fresh table or carry the previous callback EDX.
__declspec(naked) Word __fastcall
PROG_IMAGE(visit_modification_005dff20,
           visit_modification_005dfa30)(void *, void *, void *) {
  __asm {
        push esi
        push edi
        mov edi, [esp+0Ch]
        mov esi, ecx
        push esi
        mov ecx, edi
        mov eax, [edi]
        call dword ptr [eax+8]
        test eax, eax
        jnz done
        mov ecx, [esi+18h]
        test ecx, ecx
        jz second
        mov edx, [ecx]
        push edi
        call dword ptr [edx+10h]
        test eax, eax
        jnz done
    second:
        mov ecx, [esi+28h]
        test ecx, ecx
        jz done
        mov eax, [ecx]
        push edi
        call dword ptr [eax+10h]
    done:
        pop edi
        pop esi
        ret 4
  }
}
__declspec(naked) Word __fastcall
PROG_IMAGE(visit_mesh_005e01e0, visit_mesh_005dfcf0)(void *, void *, void *) {
  __asm {
        push esi
        mov esi, [esp+8]
        push edi
        mov edi, ecx
        mov eax, [esi]
        push edi
        mov ecx, esi
        call dword ptr [eax+8]
        test eax, eax
        jnz done
        mov ecx, [edi+0Ch]
        test ecx, ecx
        jz second
        mov edx, [ecx]
        push esi
        call dword ptr [edx+10h]
        test eax, eax
        jnz done
    second:
        mov ecx, [edi+10h]
        test ecx, ecx
        jz third
        mov eax, [ecx]
        push esi
        call dword ptr [eax+10h]
        test eax, eax
        jnz done
    third:
        mov ecx, [edi+14h]
        test ecx, ecx
        jz done
        mov edx, [ecx]
        push esi
        call dword ptr [edx+10h]
    done:
        pop edi
        pop esi
        ret 4
  }
}

#define PROG_ALLOC_ARRAY(name)                                                 \
  __declspec(noinline) void *__cdecl name(Word volatile count_home) {          \
    const auto bytes = count_home * 4u;                                        \
    const auto ok = _memAlloc(                                                 \
        reinterpret_cast<void **>(const_cast<Word *>(&count_home)), bytes);    \
    const auto allocation = count_home;                                        \
    return ok ? reinterpret_cast<void *>(allocation) : nullptr;                \
  }
PROG_ALLOC_ARRAY(PROG_ALLOC_VERTEX)
PROG_ALLOC_ARRAY(PROG_ALLOC_TRI)
PROG_ALLOC_ARRAY(PROG_ALLOC_CHANGES)
#undef PROG_ALLOC_ARRAY

// Copy routines modify only the low return byte where the stock does. They
// pass the native EDX value to virtual child copies (which are not all alike).
__declspec(naked) bool __fastcall PROG_MOD_COPY(void *, void *, void *,
                                                void *) {
  __asm {
        mov eax, [esp+8]
        push ebx
        mov ebx, [esp+8]
        push ebp
        push eax
        push ebx
        mov ebp, ecx
        call PROG_COPY_BASE
        test al, al
        mov byte ptr [esp+0Ch], al
        jz done
        mov ecx, [ebp+0Ch]
        push esi
        mov [ebx+0Ch], ecx
        mov edx, [ebp+10h]
        mov [ebx+10h], edx
        mov ecx, [ebp+1Ch]
        mov [ebx+1Ch], ecx
        mov edx, [ebp+20h]
        mov [ebx+20h], edx
        mov ecx, [ebp+14h]
        test ecx, ecx
        push edi
        jz first_object
        push dword ptr [ebp+10h]
        call PROG_ALLOC_VERTEX
        add esp, 4
        mov [ebx+14h], eax
        test eax, eax
        jz no_vertices
        mov edx, [ebp+10h]
        mov esi, [ebp+14h]
        shl edx, 2
        mov ecx, edx
        mov edi, eax
        shr ecx, 2
        rep movsd
        jmp restore_first
    no_vertices:
        mov byte ptr [esp+14h], 0
    restore_first:
        mov al, [esp+14h]
    first_object:
        mov ecx, [ebp+18h]
        test ecx, ecx
        jz second_buffer
        test al, al
        jz second_buffer
        mov edx, [esp+18h]
        mov eax, [ecx]
        push edx
        call dword ptr [eax+14h]
        test eax, eax
        mov [ebx+18h], eax
        jnz restore_object
        mov byte ptr [esp+14h], al
    restore_object:
        mov al, [esp+14h]
    second_buffer:
        mov ecx, [ebp+24h]
        test ecx, ecx
        jz second_object
        test al, al
        jz second_object
        push dword ptr [ebp+20h]
        call PROG_ALLOC_TRI
        add esp, 4
        mov [ebx+24h], eax
        test eax, eax
        jz no_triangles
        mov edx, [ebp+20h]
        mov esi, [ebp+24h]
        shl edx, 2
        mov ecx, edx
        mov edi, eax
        shr ecx, 2
        rep movsd
        jmp restore_second
    no_triangles:
        mov byte ptr [esp+14h], 0
    restore_second:
        mov al, [esp+14h]
    second_object:
        mov ebp, [ebp+28h]
        pop edi
        test ebp, ebp
        pop esi
        jz done
        test al, al
        jz done
        mov ecx, [esp+10h]
        mov eax, [ebp]
        push ecx
        mov ecx, ebp
        call dword ptr [eax+14h]
        test eax, eax
        mov [ebx+28h], eax
        jnz copied
        xor al, al
        jmp done
    copied:
        mov al, [esp+0Ch]
    done:
        pop ebp
        pop ebx
        ret 8
  }
}

__declspec(naked) bool __fastcall PROG_MESH_COPY(void *, void *, void *,
                                                 void *) {
  __asm {
        push ebx
        mov ebx, [esp+0Ch]
        push ebp
        push esi
        push edi
        mov edi, [esp+14h]
        push ebx
        push edi
        mov ebp, ecx
        call PROG_COPY_BASE
        test al, al
        mov byte ptr [esp+18h], al
        jz done
        mov ecx, [ebp+18h]
        mov [edi+18h], ecx
        mov edx, [ebp+1Ch]
        mov [edi+1Ch], edx
        mov ecx, [ebp+20h]
        mov [edi+20h], ecx
        mov ecx, [ebp+0Ch]
        test ecx, ecx
        jz second
        mov edx, [ecx]
        push ebx
        call dword ptr [edx+14h]
        test eax, eax
        mov [edi+0Ch], eax
        jnz restore_first
        mov byte ptr [esp+18h], al
    restore_first:
        mov al, [esp+18h]
    second:
        mov ecx, [ebp+10h]
        test ecx, ecx
        jz third
        test al, al
        jz third
        mov eax, [ecx]
        push ebx
        call dword ptr [eax+14h]
        test eax, eax
        mov [edi+10h], eax
        jnz restore_second
        mov byte ptr [esp+18h], al
    restore_second:
        mov al, [esp+18h]
    third:
        mov ecx, [ebp+14h]
        test ecx, ecx
        jz changes
        test al, al
        jz changes
        mov edx, [ecx]
        push ebx
        call dword ptr [edx+14h]
        test eax, eax
        mov [edi+14h], eax
        jnz restore_third
        mov byte ptr [esp+18h], al
    restore_third:
        mov al, [esp+18h]
    changes:
        mov ecx, [ebp+24h]
        test ecx, ecx
        jz done
        test al, al
        jz done
        push dword ptr [ebp+20h]
        call PROG_ALLOC_CHANGES
        add esp, 4
        mov [edi+24h], eax
        test eax, eax
        jz failed
        mov eax, [ebp+20h]
        xor esi, esi
        test eax, eax
        jle copied
    copy_change:
        mov ecx, [ebp+24h]
        push ebx
        mov ecx, [ecx+esi*4]
        mov edx, [ecx]
        call dword ptr [edx+14h]
        mov ecx, [edi+24h]
        mov [ecx+esi*4], eax
        mov edx, [edi+24h]
        cmp dword ptr [edx+esi*4], 0
        jz failed
        mov eax, [ebp+20h]
        inc esi
        cmp esi, eax
        jl copy_change
    copied:
        mov al, [esp+18h]
    done:
        pop edi
        pop esi
        pop ebp
        pop ebx
        ret 8
    failed:
        xor al, al
        jmp done
  }
}

// On a hit preserve lookup EAX directly; on a miss pass the factory's EDX to
// the copy provider and test its AL, not all of EAX. Reload the insert table.
#define PROG_CLONE(name, factory, copy)                                        \
  __declspec(naked) void *__fastcall name(void *, void *, void *){             \
    __asm push ebx __asm push esi __asm mov esi,                               \
    [esp + 0Ch] __asm mov ebx,                                                 \
    ecx __asm push ebx __asm mov ecx,                                          \
    esi __asm mov eax,                                                         \
    [esi] __asm call dword ptr[eax + 0Ch] __asm test eax,                      \
    eax __asm jnz done __asm push edi __asm call factory __asm mov edi,        \
    eax __asm test edi,                                                        \
    edi __asm jz created __asm push esi __asm push edi __asm mov ecx,          \
    ebx __asm call copy __asm test al,                                         \
    al __asm push edi __asm jnz insert_copy __asm call                         \
        PersistentObject::release __asm add esp,                               \
    4 __asm xor edi,                                                           \
    edi __asm jmp created __asm insert_copy : __asm mov edx,                   \
    [esi] __asm push ebx __asm mov ecx,                                        \
    esi __asm call dword ptr[edx + 8] __asm created : __asm mov eax,           \
    edi __asm pop edi __asm done : __asm pop esi __asm pop ebx __asm ret 4     \
  }
PROG_CLONE(PROG_IMAGE(clone_modification_005dff60, clone_modification_005dfa70),
           PROG_MOD_FACTORY, PROG_MOD_COPY)
PROG_CLONE(PROG_IMAGE(clone_mesh_005e0230, clone_mesh_005dfd40),
           PROG_MESH_FACTORY, PROG_MESH_COPY)
#undef PROG_CLONE

const Methods PROG_MOD_TABLE{
    PROG_IMAGE(archive_modification_005e33a0, archive_modification_005e2eb0),
    PROG_IMAGE(name_modification_005e44e0, name_modification_005e3ff0),
    PROG_IMAGE(delete_modification_005e44f0, delete_modification_005e4000),
    PROG_IMAGE(describe_modification_005dfe90, describe_modification_005df9a0),
    PROG_IMAGE(visit_modification_005dff20, visit_modification_005dfa30),
    PROG_IMAGE(clone_modification_005dff60, clone_modification_005dfa70),
};
const Methods PROG_MESH_TABLE{
    PROG_IMAGE(archive_mesh_005e34b0, archive_mesh_005e2fc0),
    PROG_IMAGE(name_mesh_005e4520, name_mesh_005e4030),
    PROG_IMAGE(delete_mesh_005e4530, delete_mesh_005e4040),
    PROG_IMAGE(describe_mesh_005e0160, describe_mesh_005dfc70),
    PROG_IMAGE(visit_mesh_005e01e0, visit_mesh_005dfcf0),
    PROG_IMAGE(clone_mesh_005e0230, clone_mesh_005dfd40),
};

using nr::physics::ModelDescriptorRegistration;
using nr::physics::RtsPersistentFactory;

#define PROG_REGISTER_MOD                                                      \
  PROG_IMAGE(register_modification_005d89f0, register_modification_005d8500)
#define PROG_REGISTER_MESH                                                     \
  PROG_IMAGE(register_mesh_005d8a60, register_mesh_005d8570)

__forceinline void **register_descriptor(unsigned char *storage,
                                         const char *name,
                                         RtsPersistentFactory factory) {
  auto &record = *reinterpret_cast<ModelDescriptorRegistration *>(storage);
  record.name = name;
  record.factory = factory;
#if defined(NR2003_SERVER_FOREGROUND)
  auto **const head =
      reinterpret_cast<void **>(core::LoadingHeadAccess::getHead());
#else
  auto **const head = loading_info_head_005cfcea();
#endif
  auto *const head_word = static_cast<void *volatile *>(head);
  record.next = *head_word;
  *head_word = &record;
  return head;
}

__declspec(noinline) void **__cdecl PROG_REGISTER_MOD() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const cell = server_zero_state_00760000 + (0x00f6d3c0u - 0x00760000u);
#else
  auto *const cell = main_zero_state_00761000 + (0x00f6e350u - 0x00761000u);
#endif
  return register_descriptor(cell, PROG_MOD_REG_NAME, PROG_MOD_FACTORY);
}
__declspec(noinline) void **__cdecl PROG_REGISTER_MESH() {
#if defined(NR2003_SERVER_FOREGROUND)
  auto *const cell = server_zero_state_00760000 + (0x00f5d920u - 0x00760000u);
#else
  auto *const cell = main_zero_state_00761000 + (0x00f5e8b0u - 0x00761000u);
#endif
  return register_descriptor(cell, PROG_MESH_REG_NAME, PROG_MESH_FACTORY);
}
} // namespace

__declspec(naked) void __cdecl PROG_IMAGE(cpp_initializer_005d89e0,
                                          cpp_initializer_005d84f0)() {
  __asm { jmp PROG_REGISTER_MOD }
}
__declspec(naked) void __cdecl PROG_IMAGE(cpp_initializer_005d8a50,
                                          cpp_initializer_005d8560)() {
  __asm { jmp PROG_REGISTER_MESH }
}
} // namespace nr2003::<image>
#pragma runtime_checks("", restore)
