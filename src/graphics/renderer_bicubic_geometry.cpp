#include "physics/track_model_descriptor_startup.h"
#include "renderer_clone_methods.h"

#include <cstddef>
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error BiCubic and Geometry registration require the Win32 MSVC x86 ABI.
#endif

#pragma runtime_checks("", off)

extern "C" {
extern void *volatile model_descriptor_import_alloc;
extern void *volatile model_descriptor_import_free;
extern void *volatile model_descriptor_import_release;
extern void *volatile model_descriptor_import_head;
extern void *volatile model_descriptor_import_bytes;
#if defined(NR2003_SERVER_FOREGROUND)
extern void *volatile model_descriptor_import_object;
#endif
}
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_model_descriptor_import_alloc=__imp_?_memAlloc@@YA?AW4success@@PAPAXK@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_model_descriptor_import_free=__imp_?_memFree@@YAXPAX@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_model_descriptor_import_release=__imp_?release@PersistentObject@@SA_NPAV1@@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_model_descriptor_import_head=__imp_?getHead@PersistentLoadingInfo@@KAPAPAV1@XZ")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_model_descriptor_import_bytes=__imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z")

#if defined(NR2003_SERVER_FOREGROUND)
#include "renderer_triangle_base_server.h"
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_model_descriptor_import_object=__imp_?transferPersistentObject@Archive@@QAE?AW4success@@PAPAVPersistentObject@@@Z")
#define BC_CREATE create_bicubic_patch_005d8120
#define BC_CTOR initialize_bicubic_patch_005de330
#define BC_DISPOSE dispose_bicubic_patch_005de350
#define BC_COPY copy_bicubic_patch_data_005de360
#define BC_CLONE clone_bicubic_patch_005de3e0
#define BC_ARCHIVE archive_bicubic_patch_005e23f0
#define BC_ARCHIVE_FIRST archive_bicubic_words_005e2350
#define BC_ARCHIVE_PAIR archive_bicubic_pair_005e2370
#define BC_ARCHIVE_TAIL archive_bicubic_tail_005e23b0
#define BC_NAME bicubic_patch_name_005e3df0
#define BC_DELETE destroy_bicubic_patch_005e3e00
#define BC_REGISTER register_bicubic_patch_005d8170
#define BC_TABLE bicubic_patch_table_006f7894
#define BC_REG_NAME bicubic_patch_registration_name_00753894
#define BC_METHOD_NAME bicubic_patch_method_name_00754184
#define BC_BASE_CTOR initialize_renderer_node_base_005ddcd0
#define BC_BASE_DISPOSE dispose_renderer_node_base_005ddd20
#define BC_BASE_COPY copy_renderer_node_links_005ddd50
#define BC_BASE_ARCHIVE archive_renderer_node_base_005e2100
#define BC_BASE_DESCRIBE describe_renderer_object_005d87d0
#define BC_BASE_QUERY query_renderer_object_005d87f0
#define BC_BASE_VISIT visit_renderer_node_base_005e3ce0
#define BC_ARENA server_zero_state_00760000
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
enum : unsigned {
  bicubic_record_offset = 0x00f6d444u - 0x00760000u,
  geometry_record_offset = 0x00f6d3f0u - 0x00760000u,
};
#else
#define BC_CREATE create_bicubic_patch_005d8610
#define BC_CTOR initialize_bicubic_patch_005de820
#define BC_DISPOSE dispose_bicubic_patch_005de840
#define BC_COPY copy_bicubic_patch_data_005de850
#define BC_CLONE clone_bicubic_patch_005de8d0
#define BC_ARCHIVE archive_bicubic_patch_005e28e0
#define BC_ARCHIVE_FIRST archive_bicubic_words_005e2840
#define BC_ARCHIVE_PAIR archive_bicubic_pair_005e2860
#define BC_ARCHIVE_TAIL archive_bicubic_tail_005e28a0
#define BC_NAME bicubic_patch_name_005e42e0
#define BC_DELETE destroy_bicubic_patch_005e42f0
#define BC_REGISTER register_bicubic_patch_005d8660
#define BC_TABLE bicubic_patch_table_006f8894
#define BC_REG_NAME bicubic_patch_registration_name_0075482c
#define BC_METHOD_NAME bicubic_patch_method_name_0075511c
#define BC_BASE_CTOR initialize_renderer_node_base_005de1c0
#define BC_BASE_DISPOSE dispose_renderer_node_base_005de210
#define BC_BASE_COPY copy_renderer_node_links_005de240
#define BC_BASE_ARCHIVE archive_renderer_node_base_005e25f0
#define BC_BASE_DESCRIBE describe_renderer_object_005d8cc0
#define BC_BASE_QUERY query_renderer_object_005d8ce0
#define BC_BASE_VISIT renderer_node_base_visit_005e41d0
#define BC_ARENA nr2003::core::main_zero_state_00761000
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr2003::menus {
enum : unsigned { bicubic_record_offset = 0x00f6e3d4u - 0x00761000u };
#endif

using Word = std::uint32_t;
struct ModelDescriptorMethods {
  Word(__fastcall *archive)(void *, void *, Archive *);
  const char *(__fastcall *name)(void *);
  void *(__fastcall *destroy)(void *, void *, Word);
  void(__fastcall *describe)(void *, void *, void *);
  Word(__fastcall *query)(void *, void *, void *);
  void *(__fastcall *clone)(void *, void *, void *);
};
struct BiCubicPatchMethods {
  ModelDescriptorMethods primary;
  void(__fastcall *visit)(void *, void *, void *);
};
static_assert(sizeof(ModelDescriptorMethods) == 0x18);
static_assert(offsetof(ModelDescriptorMethods, archive) == 0x00);
static_assert(offsetof(ModelDescriptorMethods, name) == 0x04);
static_assert(offsetof(ModelDescriptorMethods, destroy) == 0x08);
static_assert(offsetof(ModelDescriptorMethods, describe) == 0x0c);
static_assert(offsetof(ModelDescriptorMethods, query) == 0x10);
static_assert(offsetof(ModelDescriptorMethods, clone) == 0x14);
static_assert(sizeof(BiCubicPatchMethods) == 0x1c);
static_assert(offsetof(BiCubicPatchMethods, visit) == 0x18);
static_assert(bicubic_record_offset +
                  sizeof(nr::physics::ModelDescriptorRegistration) <=
              sizeof(BC_ARENA));

alignas(4) char BC_REG_NAME[24] = "BiCubicPatchDescriptor";
alignas(4) char BC_METHOD_NAME[24] = "BiCubicPatchDescriptor";
extern const BiCubicPatchMethods BC_TABLE;

__declspec(naked) void *__fastcall BC_CTOR(void *) {
  __asm {
    push esi
    mov esi, ecx
    call BC_BASE_CTOR
    mov dword ptr [esi], offset BC_TABLE
    mov eax, esi
    pop esi
    ret
  }
}

__declspec(naked) void __fastcall BC_DISPOSE(void *) {
  __asm {
    mov dword ptr [ecx], offset BC_TABLE
    jmp BC_BASE_DISPOSE
  }
}

__declspec(naked) void *__cdecl BC_CREATE() {
  __asm {
    push ecx
    lea eax, [esp]
    push 80h
    push eax
    call dword ptr [model_descriptor_import_alloc]
    add esp, 8
    test eax, eax
    jz create_failed
    mov ecx, dword ptr [esp]
    test ecx, ecx
    jz create_failed
    call BC_CTOR
    test eax, eax
    jz create_done
    inc dword ptr [eax + 4]
  create_done:
    pop ecx
    ret
  create_failed:
    xor eax, eax
    pop ecx
    ret
  }
}

// Forward-copy the raw object representation without floating-point loads.
__declspec(naked) bool __fastcall BC_COPY(void *, void *, void *, void *) {
  __asm {
    mov eax, dword ptr [esp + 8]
    push ebx
    push ebp
    mov ebp, dword ptr [esp + 0ch]
    push eax
    push ebp
    mov ebx, ecx
    call BC_BASE_COPY
    test al, al
    je copy_done
    push esi
    push edi
    lea esi, [ebx + 10h]
    lea edi, [ebp + 10h]
    mov ecx, 10h
    rep movsd
    mov ecx, dword ptr [ebx + 50h]
    pop edi
    mov dword ptr [ebp + 50h], ecx
    mov edx, dword ptr [ebx + 54h]
    mov dword ptr [ebp + 54h], edx
    mov ecx, dword ptr [ebx + 58h]
    mov dword ptr [ebp + 58h], ecx
    mov edx, dword ptr [ebx + 5ch]
    lea ecx, [ebx + 60h]
    mov dword ptr [ebp + 5ch], edx
    lea edx, [ebp + 60h]
    add ebx, 70h
    mov esi, dword ptr [ecx]
    add ebp, 70h
    mov dword ptr [edx], esi
    mov esi, dword ptr [ecx + 4]
    mov dword ptr [edx + 4], esi
    mov esi, dword ptr [ecx + 8]
    mov dword ptr [edx + 8], esi
    pop esi
    mov ecx, dword ptr [ecx + 0ch]
    mov dword ptr [edx + 0ch], ecx
    mov edx, dword ptr [ebx]
    mov dword ptr [ebp], edx
    mov ecx, dword ptr [ebx + 4]
    mov dword ptr [ebp + 4], ecx
    mov edx, dword ptr [ebx + 8]
    mov dword ptr [ebp + 8], edx
    mov ecx, dword ptr [ebx + 0ch]
    mov dword ptr [ebp + 0ch], ecx
  copy_done:
    pop ebp
    pop ebx
    ret 8
  }
}

__declspec(naked) void *__fastcall BC_CLONE(void *, void *, void *) {
  __asm {
    push ebx
    push esi
    mov esi, dword ptr [esp + 0ch]
    mov ebx, ecx
    push ebx
    mov ecx, esi
    mov eax, dword ptr [esi]
    call dword ptr [eax + 0ch]
    test eax, eax
    jne clone_hit
    push edi
    call BC_CREATE
    mov edi, eax
    test edi, edi
    je clone_done
    push esi
    push edi
    mov ecx, ebx
    call BC_COPY
    test al, al
    push edi
    jne clone_insert
    call dword ptr [model_descriptor_import_release]
    add esp, 4
    xor edi, edi
    mov eax, edi
    pop edi
    pop esi
    pop ebx
    ret 4
  clone_insert:
    mov edx, dword ptr [esi]
    push ebx
    mov ecx, esi
    call dword ptr [edx + 8]
  clone_done:
    mov eax, edi
    pop edi
  clone_hit:
    pop esi
    pop ebx
    ret 4
  }
}

__declspec(naked) Word __fastcall BC_ARCHIVE_FIRST(void *, void *, Archive *,
                                                   Word *) {
  __asm {
    add ecx, 10h
    push 40h
    push ecx
    mov ecx, dword ptr [esp + 0ch]
    call dword ptr [model_descriptor_import_bytes]
    neg eax
    sbb eax, eax
    neg eax
    ret 8
  }
}

__declspec(naked) Word __fastcall BC_ARCHIVE_PAIR(void *, void *, Archive *,
                                                  Word *) {
  __asm {
    push esi
    mov esi, ecx
    push edi
    mov edi, dword ptr [esp + 0ch]
    lea eax, [esi + 50h]
    push 8
    push eax
    mov ecx, edi
    call dword ptr [model_descriptor_import_bytes]
    test eax, eax
    je transfer_failed
    add esi, 58h
    push 8
    push esi
    mov ecx, edi
    call dword ptr [model_descriptor_import_bytes]
    test eax, eax
    je transfer_failed
    pop edi
    mov eax, 1
    pop esi
    ret 8
  transfer_failed:
    pop edi
    xor eax, eax
    pop esi
    ret 8
  }
}

__declspec(naked) Word __fastcall BC_ARCHIVE_TAIL(void *, void *, Archive *,
                                                  Word *) {
  __asm {
    push esi
    mov esi, ecx
    push edi
    mov edi, dword ptr [esp + 0ch]
    lea eax, [esi + 60h]
    push 10h
    push eax
    mov ecx, edi
    call dword ptr [model_descriptor_import_bytes]
    test eax, eax
    je transfer_failed
    add esi, 70h
    push 10h
    push esi
    mov ecx, edi
    call dword ptr [model_descriptor_import_bytes]
    test eax, eax
    je transfer_failed
    pop edi
    mov eax, 1
    pop esi
    ret 8
  transfer_failed:
    pop edi
    xor eax, eax
    pop esi
    ret 8
  }
}

__declspec(naked) Word __fastcall BC_ARCHIVE(void *, void *, Archive *) {
  __asm {
    push esi
    mov esi, dword ptr [esp + 8]
    push edi
    push esi
    mov edi, ecx
    call BC_BASE_ARCHIVE
    test eax, eax
    je archive_failed
    lea eax, [esp + 0ch]
    push 4
    push eax
    mov ecx, esi
    mov dword ptr [esp + 14h], 1
    call dword ptr [model_descriptor_import_bytes]
    test eax, eax
    je archive_failed
    mov eax, dword ptr [esi + 5]
    test eax, eax
    jne archive_fields
    cmp dword ptr [esp + 0ch], 1
    jne archive_failed
  archive_fields:
    lea ecx, [esp + 0ch]
    push ecx
    push esi
    mov ecx, edi
    call BC_ARCHIVE_FIRST
    test eax, eax
    je archive_failed
    lea edx, [esp + 0ch]
    mov ecx, edi
    push edx
    push esi
    call BC_ARCHIVE_PAIR
    test eax, eax
    je archive_failed
    lea eax, [esp + 0ch]
    mov ecx, edi
    push eax
    push esi
    call BC_ARCHIVE_TAIL
    test eax, eax
    je archive_failed
    pop edi
    mov eax, 1
    pop esi
    ret 4
  archive_failed:
    pop edi
    xor eax, eax
    pop esi
    ret 4
  }
}

__declspec(naked) const char *__fastcall BC_NAME(void *) {
  __asm {
    mov eax, offset BC_METHOD_NAME
    ret
  }
}

__declspec(naked) void *__fastcall BC_DELETE(void *, void *, Word) {
  __asm {
    push esi
    mov esi, ecx
    call BC_DISPOSE
    test byte ptr [esp + 8], 1
    je destroy_done
    test esi, esi
    je destroy_done
    push esi
    call dword ptr [model_descriptor_import_free]
    add esp, 4
  destroy_done:
    mov eax, esi
    pop esi
    ret 4
  }
}

const BiCubicPatchMethods BC_TABLE{
    {BC_ARCHIVE, BC_NAME, BC_DELETE, BC_BASE_DESCRIBE, BC_BASE_QUERY, BC_CLONE},
    BC_BASE_VISIT,
};

__declspec(naked) PersistentLoadingInfo **__cdecl BC_REGISTER() {
  __asm {
    mov dword ptr [BC_ARENA + bicubic_record_offset + 4], offset BC_REG_NAME
    mov dword ptr [BC_ARENA + bicubic_record_offset + 8], offset BC_CREATE
    call dword ptr [model_descriptor_import_head]
    mov ecx, dword ptr [eax]
    mov dword ptr [BC_ARENA + bicubic_record_offset], ecx
    mov dword ptr [eax], offset BC_ARENA + bicubic_record_offset
    ret
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
__declspec(naked) void __cdecl cpp_initializer_005d8160() {
  __asm { jmp BC_REGISTER }
}

static_assert(geometry_record_offset +
                  sizeof(nr::physics::ModelDescriptorRegistration) <=
              sizeof(BC_ARENA));
alignas(4) char geometry_registration_name_007538ac[20] = "GeometryDescriptor";
alignas(4) char geometry_method_name_0075419c[20] = "GeometryDescriptor";
extern const ModelDescriptorMethods geometry_table_006f78b0;

__declspec(naked) void *__fastcall initialize_geometry_005de430(void *) {
  __asm {
    mov edx, ecx
    call initialize_renderer_object_005d8710
    xor eax, eax
    mov dword ptr [edx], offset geometry_table_006f78b0
    mov dword ptr [edx + 0ch], eax
    mov dword ptr [edx + 10h], eax
    mov eax, edx
    ret
  }
}

__declspec(naked) void __fastcall dispose_geometry_005de450(void *) {
  __asm {
    push esi
    mov esi, ecx
    mov eax, dword ptr [esi + 0ch]
    mov dword ptr [esi], offset geometry_table_006f78b0
    push eax
    call dword ptr [model_descriptor_import_release]
    mov ecx, dword ptr [esi + 10h]
    push ecx
    call dword ptr [model_descriptor_import_release]
    add esp, 8
    xor eax, eax
    mov dword ptr [esi + 0ch], eax
    mov dword ptr [esi + 10h], eax
    mov ecx, esi
    pop esi
    jmp dispose_renderer_object_005d8730
  }
}

__declspec(naked) void *__cdecl create_geometry_005d81a0() {
  __asm {
    push ecx
    lea eax, [esp]
    push 14h
    push eax
    call dword ptr [model_descriptor_import_alloc]
    add esp, 8
    test eax, eax
    jz create_failed
    mov ecx, dword ptr [esp]
    test ecx, ecx
    jz create_failed
    call initialize_geometry_005de430
    test eax, eax
    jz create_done
    inc dword ptr [eax + 4]
  create_done:
    pop ecx
    ret
  create_failed:
    xor eax, eax
    pop ecx
    ret
  }
}

__declspec(naked) bool __fastcall copy_geometry_data_005de480(void *, void *,
                                                              void *, void *) {
  __asm {
    push ebx
    push ebp
    mov ebp, dword ptr [esp + 0ch]
    push esi
    push edi
    mov edi, dword ptr [esp + 18h]
    push edi
    push ebp
    mov esi, ecx
    call copy_renderer_object_data_005d8800
    mov bl, al
    test bl, bl
    je copy_done
    mov ecx, dword ptr [esi + 0ch]
    test ecx, ecx
    je copy_second
    mov eax, dword ptr [ecx]
    push edi
    call dword ptr [eax + 14h]
    test eax, eax
    mov dword ptr [ebp + 0ch], eax
    jne copy_second
    xor bl, bl
  copy_second:
    mov ecx, dword ptr [esi + 10h]
    test ecx, ecx
    je copy_done
    test bl, bl
    je copy_done
    mov edx, dword ptr [ecx]
    push edi
    call dword ptr [edx + 14h]
    test eax, eax
    mov dword ptr [ebp + 10h], eax
    jne copy_done
    pop edi
    pop esi
    pop ebp
    xor al, al
    pop ebx
    ret 8
  copy_done:
    pop edi
    pop esi
    mov al, bl
    pop ebp
    pop ebx
    ret 8
  }
}

__declspec(naked) void __fastcall describe_geometry_005de4e0(void *, void *,
                                                             void *) {
  __asm {
    push esi
    push edi
    mov edi, dword ptr [esp + 0ch]
    mov esi, ecx
    push esi
    push edi
    lea ecx, [esp + 14h]
    call begin_renderer_description_005d86a0
    mov ecx, dword ptr [esi + 0ch]
    test ecx, ecx
    je describe_second
    mov eax, dword ptr [ecx]
    push edi
    call dword ptr [eax + 0ch]
  describe_second:
    mov esi, dword ptr [esi + 10h]
    test esi, esi
    je describe_done
  describe_next:
    mov edx, dword ptr [esi]
    push edi
    mov ecx, esi
    call dword ptr [edx + 0ch]
    mov esi, dword ptr [esi + 0ch]
    test esi, esi
    jne describe_next
  describe_done:
    lea ecx, [esp + 0ch]
    call end_renderer_description_005d86f0
    pop edi
    pop esi
    ret 4
  }
}

__declspec(naked) Word __fastcall query_geometry_005de530(void *, void *,
                                                          void *) {
  __asm {
    push esi
    push edi
    mov edi, dword ptr [esp + 0ch]
    mov esi, ecx
    push esi
    mov ecx, edi
    mov eax, dword ptr [edi]
    call dword ptr [eax + 8]
    test eax, eax
    jne query_done
    mov ecx, dword ptr [esi + 0ch]
    test ecx, ecx
    je query_second
    mov edx, dword ptr [ecx]
    push edi
    call dword ptr [edx + 10h]
    test eax, eax
    jne query_done
  query_second:
    mov esi, dword ptr [esi + 10h]
    test esi, esi
    je query_done
  query_next:
    test eax, eax
    jne query_done
    mov eax, dword ptr [esi]
    push edi
    mov ecx, esi
    call dword ptr [eax + 10h]
    mov esi, dword ptr [esi + 0ch]
    test esi, esi
    jne query_next
  query_done:
    pop edi
    pop esi
    ret 4
  }
}

__declspec(naked) void *__fastcall clone_geometry_005de580(void *, void *,
                                                           void *) {
  __asm {
    push ebx
    push esi
    mov esi, dword ptr [esp + 0ch]
    mov ebx, ecx
    push ebx
    mov ecx, esi
    mov eax, dword ptr [esi]
    call dword ptr [eax + 0ch]
    test eax, eax
    jne clone_hit
    push edi
    call create_geometry_005d81a0
    mov edi, eax
    test edi, edi
    je clone_done
    push esi
    push edi
    mov ecx, ebx
    call copy_geometry_data_005de480
    test al, al
    push edi
    jne clone_insert
    call dword ptr [model_descriptor_import_release]
    add esp, 4
    xor edi, edi
    mov eax, edi
    pop edi
    pop esi
    pop ebx
    ret 4
  clone_insert:
    mov edx, dword ptr [esi]
    push ebx
    mov ecx, esi
    call dword ptr [edx + 8]
  clone_done:
    mov eax, edi
    pop edi
  clone_hit:
    pop esi
    pop ebx
    ret 4
  }
}

__declspec(naked) Word __fastcall archive_geometry_005e2470(void *, void *,
                                                            Archive *) {
  __asm {
    push esi
    mov esi, dword ptr [esp + 8]
    push edi
    push esi
    mov edi, ecx
    call archive_renderer_object_005dfe10
    cmp eax, 1
    jne archive_failed
    lea eax, [esp + 0ch]
    push 4
    push eax
    mov ecx, esi
    mov dword ptr [esp + 14h], 1
    call dword ptr [model_descriptor_import_bytes]
    test eax, eax
    je archive_return
    mov eax, dword ptr [esi + 5]
    test eax, eax
    jne archive_fields
    cmp dword ptr [esp + 0ch], 1
    jne archive_failed
  archive_fields:
    lea ecx, [edi + 0ch]
    push ecx
    mov ecx, esi
    call dword ptr [model_descriptor_import_object]
    test eax, eax
    je archive_return
    add edi, 10h
    mov ecx, esi
    push edi
    call dword ptr [model_descriptor_import_object]
    neg eax
    sbb eax, eax
    pop edi
    neg eax
    pop esi
    ret 4
  archive_failed:
    pop edi
    xor eax, eax
    pop esi
    ret 4
  archive_return:
    pop edi
    pop esi
    ret 4
  }
}

__declspec(naked) const char *__fastcall geometry_name_005e3e30(void *) {
  __asm {
    mov eax, offset geometry_method_name_0075419c
    ret
  }
}

__declspec(naked) void *__fastcall destroy_geometry_005e3e40(void *, void *,
                                                             Word) {
  __asm {
    push esi
    mov esi, ecx
    call dispose_geometry_005de450
    test byte ptr [esp + 8], 1
    je destroy_done
    test esi, esi
    je destroy_done
    push esi
    call dword ptr [model_descriptor_import_free]
    add esp, 4
  destroy_done:
    mov eax, esi
    pop esi
    ret 4
  }
}

const ModelDescriptorMethods geometry_table_006f78b0{
    archive_geometry_005e2470, geometry_name_005e3e30,
    destroy_geometry_005e3e40, describe_geometry_005de4e0,
    query_geometry_005de530,   clone_geometry_005de580,
};

__declspec(naked) PersistentLoadingInfo **__cdecl register_geometry_005d81e0() {
  __asm {
    mov dword ptr [BC_ARENA + geometry_record_offset + 4], offset geometry_registration_name_007538ac
    mov dword ptr [BC_ARENA + geometry_record_offset + 8], offset create_geometry_005d81a0
    call dword ptr [model_descriptor_import_head]
    mov ecx, dword ptr [eax]
    mov dword ptr [BC_ARENA + geometry_record_offset], ecx
    mov dword ptr [eax], offset BC_ARENA + geometry_record_offset
    ret
  }
}

__declspec(naked) void __cdecl cpp_initializer_005d81d0() {
  __asm { jmp register_geometry_005d81e0 }
}
} // namespace nr2003::server
#else
} // namespace nr2003::menus
namespace nr2003::core {
__declspec(naked) void __cdecl cpp_initializer_005d8650() {
  __asm { jmp nr2003::menus::BC_REGISTER }
}
} // namespace nr2003::core
#endif
#pragma runtime_checks("", restore)
