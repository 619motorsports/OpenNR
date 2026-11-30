#include "server_renderer_vertex_lists_internal.h"

#include "physics/track_model_descriptor_startup.h"
#include "renderer_clone_methods.h"
#include "runtime/rts.h"
#include "server_renderer_vertex_channels.h"

#pragma runtime_checks("", off)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl normalize_track_vector_005f6580(float *);

namespace {
using namespace vertex_lists_detail;
using nr::physics::ModelDescriptorRegistration;
using nr2003::core::LoadingHeadAccess;
enum : U { plain_registration = 0x80d3fc, region_registration = 0x80d3b4 };
static_assert(offsetof(ModelDescriptorRegistration, next) == 0);
static_assert(plain_registration + sizeof(ModelDescriptorRegistration) <
              sizeof(server_zero_state_00760000));
static_assert(region_registration + sizeof(ModelDescriptorRegistration) <
              sizeof(server_zero_state_00760000));
char plain_registration_name_007537a0[] = "PlainVertexListDescriptor";
char plain_class_name_00754008[] = "PlainVertexListDescriptor";
char region_registration_name_007537bc[] = "RegionMorphVertexListDescriptor";
char region_class_name_007540ac[] = "RegionMorphVertexListDescriptor";
char plain_count_text_00753b28[] = "%snum_vertices = %d\n";

using ArchiveSlot = U(__fastcall *)(void *, void *, Archive *);
using NameSlot = const char *(__fastcall *)(void *);
using DeleteSlot = void *(__fastcall *)(void *, void *, U);
using DescribeSlot = void(__fastcall *)(void *, void *, void *);
using GraphSlot = void *(__fastcall *)(void *, void *, void *);
using CoordinatesSlot = void(__fastcall *)(void *, void *, U, float *);
using CountSlot = U(__fastcall *)(void *);
using VisitorSlot = void(__fastcall *)(void *, void *, U, U, U, U);
struct Methods {
  ArchiveSlot archive;
  NameSlot name;
  DeleteSlot destroy;
  DescribeSlot describe;
  decltype(&query_renderer_object_005d87f0) query;
  GraphSlot clone;
  GraphSlot build;
  CoordinatesSlot coordinates;
  CountSlot count;
};
static_assert(sizeof(Methods) == 9 * 4);
extern const Methods plain_table_006f7718;
extern const Methods region_table_006f7788;
extern const DeleteSlot plain_secondary_006f7714[1];
extern const DeleteSlot region_secondary_006f7784[1];
extern const VisitorSlot plain_visitor_006f773c[1];
extern const VisitorSlot region_visitor_006f77ac[1];

void free_if_present(U value) {
  if (value)
    _memFree(pointer(value));
}
void __fastcall dispose_plain_vertices_005da580(void *object) {
  const auto first = word(object, 0x74);
  word(object) = address(&plain_table_006f7718);
  word(object, 0xc) = address(plain_secondary_006f7714);
  free_if_present(first);
  for (U offset = 0x78; offset != 0x90; offset += 4)
    free_if_present(word(object, offset));
  for (U offset = 0x70; offset != 0x90; offset += 4)
    word(object, offset) = 0;
  dispose_vertex_channels_005d9bf0(add(object, 0xc));
  dispose_vertex_list_005d9b80(object);
}
void __fastcall dispose_region_morph_005dc3a0(void *object) {
  const auto first = word(object, 0x74);
  word(object) = address(&region_table_006f7788);
  word(object, 0xc) = address(region_secondary_006f7784);
  free_if_present(first);
  for (U offset = 0x78; offset != 0x94; offset += 4)
    free_if_present(word(object, offset));
  const auto records = word(object, 0x98);
  if (records) {
    const auto allocation = records - 4u;
    const auto count = word(pointer(allocation));
    auto cursor = records + count * record_size;
    if (static_cast<std::int32_t>(count - 1u) >= 0) {
      auto remaining = count;
      do {
        cursor -= record_size;
        dispose_region_morph_record_005e3a20(pointer(cursor));
      } while (--remaining);
    }
    free_if_present(allocation);
  }
  for (U offset = 0x74; offset != 0x94; offset += 4)
    word(object, offset) = 0;
  word(object, 0x98) = 0;
  word(object, 0x70) = 0;
  word(object, 0x94) = 0;
  dispose_vertex_channels_005d9bf0(add(object, 0xc));
  dispose_vertex_list_005d9b80(object);
}

// Channels preserves EDX; the allocator/graph ABI observes that residue.
__declspec(naked) void *__fastcall initialize_plain_vertices_005da530(void *) {
  __asm {
        push esi
        mov esi, ecx
        call initialize_vertex_list_005d9b10
        lea edx, [esi+0ch]
        mov ecx, edx
        call initialize_vertex_channels_005d9b90
        xor eax, eax
        mov dword ptr [esi], offset plain_table_006f7718
        mov [esi+70h], eax
        mov [esi+74h], eax
        mov [esi+78h], eax
        mov [esi+7ch], eax
        mov [esi+80h], eax
        mov [esi+84h], eax
        mov [esi+88h], eax
        mov [esi+8ch], eax
        mov eax, esi
        mov dword ptr [edx], offset plain_secondary_006f7714
        pop esi
        ret
  }
}

__declspec(naked) void *__cdecl create_plain_vertices_005d7cd0() {
  __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 90h
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ failed
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ failed
        CALL initialize_plain_vertices_005da530
        TEST EAX,EAX
        JZ done
        INC dword ptr [EAX + 04h]
    done:
        POP ECX
        RET
    failed:
        XOR EAX,EAX
        POP ECX
        RET
  }
}

const char *__fastcall plain_name_005e3920(void *) {
  return plain_class_name_00754008;
}
U __fastcall plain_count_005da830(void *object) { return word(object, 0x70); }
void *__fastcall delete_plain_vertices_005e3930(void *object, void *,
                                                U volatile flags) {
  dispose_plain_vertices_005da580(object);
  if ((*reinterpret_cast<volatile unsigned char *>(&flags) & 1u) && object)
    _memFree(object);
  return object;
}
__declspec(naked) void *__fastcall delete_plain_secondary_005e4520(void *,
                                                                   void *, U) {
  __asm {
        sub ecx, 0ch
        jmp delete_plain_vertices_005e3930
  }
}

__declspec(naked) void __fastcall
plain_coordinates_005da840(void *, void *, std::uint32_t, float *) {
  __asm {
        MOV EAX,dword ptr [ESP + 04h]
        MOV EDX,dword ptr [ECX + 074h]
        PUSH ESI
        FLD double ptr [EDX + EAX*08h]
        MOV EDX,dword ptr [ESP + 0ch]
        FSTP float ptr [EDX]
        MOV ESI,dword ptr [ECX + 078h]
        FLD double ptr [ESI + EAX*08h]
        FSTP float ptr [EDX + 04h]
        MOV ECX,dword ptr [ECX + 07ch]
        POP ESI
        FLD double ptr [ECX + EAX*08h]
        FSTP float ptr [EDX + 08h]
        RET 08h
  }
}

// Channels preserves EDX; the allocator/graph ABI observes that residue.
__declspec(naked) void *__fastcall initialize_region_morph_005dc340(void *) {
  __asm {
        push esi
        mov esi, ecx
        call initialize_vertex_list_005d9b10
        lea edx, [esi+0ch]
        mov ecx, edx
        call initialize_vertex_channels_005d9b90
        xor eax, eax
        mov dword ptr [esi], offset region_table_006f7788
        mov [esi+70h], eax
        mov [esi+74h], eax
        mov [esi+78h], eax
        mov [esi+7ch], eax
        mov [esi+80h], eax
        mov [esi+84h], eax
        mov [esi+88h], eax
        mov [esi+8ch], eax
        mov [esi+90h], eax
        mov [esi+94h], eax
        mov [esi+98h], eax
        mov eax, esi
        mov dword ptr [edx], offset region_secondary_006f7784
        pop esi
        ret
  }
}

__declspec(naked) void *__cdecl create_region_morph_005d7d50() {
  __asm {
        PUSH ECX
        LEA EAX,[ESP]
        PUSH 9ch
        PUSH EAX
        CALL _memAlloc
        ADD ESP,08h
        TEST EAX,EAX
        JZ failed
        MOV ECX,dword ptr [ESP]
        TEST ECX,ECX
        JZ failed
        CALL initialize_region_morph_005dc340
        TEST EAX,EAX
        JZ done
        INC dword ptr [EAX + 04h]
    done:
        POP ECX
        RET
    failed:
        XOR EAX,EAX
        POP ECX
        RET
  }
}

const char *__fastcall region_name_005e39e0(void *) {
  return region_class_name_007540ac;
}
U __fastcall region_count_005dc6c0(void *object) { return word(object, 0x70); }
void *__fastcall delete_region_morph_005e39f0(void *object, void *,
                                              U volatile flags) {
  dispose_region_morph_005dc3a0(object);
  if ((*reinterpret_cast<volatile unsigned char *>(&flags) & 1u) && object)
    _memFree(object);
  return object;
}
__declspec(naked) void *__fastcall delete_region_secondary_005e4530(void *,
                                                                    void *, U) {
  __asm {
        sub ecx, 0ch
        jmp delete_region_morph_005e39f0
  }
}

__declspec(naked) void __fastcall
region_coordinates_005dc6d0(void *, void *, std::uint32_t, float *) {
  __asm {
        MOV EAX,dword ptr [ESP + 04h]
        MOV EDX,dword ptr [ECX + 074h]
        PUSH ESI
        FLD double ptr [EDX + EAX*08h]
        MOV EDX,dword ptr [ESP + 0ch]
        FSTP float ptr [EDX]
        MOV ESI,dword ptr [ECX + 078h]
        FLD double ptr [ESI + EAX*08h]
        FSTP float ptr [EDX + 04h]
        MOV ECX,dword ptr [ECX + 07ch]
        POP ESI
        FLD double ptr [ECX + EAX*08h]
        FSTP float ptr [EDX + 08h]
        RET 08h
  }
}

__declspec(naked) void __fastcall
visit_plain_vertices_005da650(void *, void *, std::uint32_t, std::uint32_t,
                              std::uint32_t, std::uint32_t) {
  __asm {
        PUSH EBP
        MOV EBP,ESP
        AND ESP,0fffffff8h
        SUB ESP,040h
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV EDI,dword ptr [EBP + 0ch]
        MOV EAX,dword ptr [ESI + 08h]
        MOV ECX,dword ptr [EAX + 074h]
        MOV EDX,dword ptr [EAX + 078h]
        MOV EAX,dword ptr [EAX + 07ch]
        FLD double ptr [ECX + EDI*08h]
        FSTP float ptr [ESP + 018h]
        FLD double ptr [EDX + EDI*08h]
        FSTP float ptr [ESP + 01ch]
        FLD double ptr [EAX + EDI*08h]
        MOV EDI,dword ptr [EBP + 010h]
        FSTP float ptr [ESP + 020h]
        FLD double ptr [ECX + EDI*08h]
        FLD double ptr [EDX + EDI*08h]
        FLD double ptr [EAX + EDI*08h]
        MOV EDI,dword ptr [EBP + 014h]
        FSTP float ptr [ESP + 038h]
        FLD double ptr [ECX + EDI*08h]
        FLD double ptr [EDX + EDI*08h]
        FSTP float ptr [ESP + 028h]
        FLD double ptr [EAX + EDI*08h]
        LEA EAX,[ESP + 024h]
        FSTP float ptr [ESP + 02ch]
        FLD st(2)
        FSUB float ptr [ESP + 018h]
        PUSH EAX
        FSTP float ptr [ESP + 010h]
        FLD st(1)
        FSUB float ptr [ESP + 020h]
        FSTP float ptr [ESP + 014h]
        FLD float ptr [ESP + 03ch]
        FSUB float ptr [ESP + 024h]
        FSTP float ptr [ESP + 018h]
        FSUB st(0),st(2)
        FSTP float ptr [ESP + 040h]
        FLD float ptr [ESP + 02ch]
        FSUB st(0),st(1)
        FSTP st(2)
        FSTP st(0)
        FLD float ptr [ESP + 030h]
        FSUB float ptr [ESP + 03ch]
        FLD float ptr [ESP + 014h]
        FMUL float ptr [ESP + 040h]
        FLD st(2)
        FMUL float ptr [ESP + 010h]
        FSUBP st(1), st(0)
        FSTP float ptr [ESP + 030h]
        FXCH st(1)
        FMUL float ptr [ESP + 018h]
        FLD st(1)
        FMUL float ptr [ESP + 014h]
        FSUBP st(1), st(0)
        FSTP float ptr [ESP + 028h]
        FMUL float ptr [ESP + 010h]
        FLD float ptr [ESP + 018h]
        FMUL float ptr [ESP + 040h]
        FSUBP st(1), st(0)
        FSTP float ptr [ESP + 02ch]
        CALL normalize_track_vector_005f6580
        MOV ECX,dword ptr [ESI + 04h]
        MOV EAX,dword ptr [EBP + 08h]
        FLD float ptr [ESP + 01ch]
        MOV EDX,dword ptr [ECX + 074h]
        ADD ESP,04h
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        FLD float ptr [ESP + 01ch]
        MOV EDX,dword ptr [ECX + 078h]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        FLD float ptr [ESP + 020h]
        MOV EDX,dword ptr [ECX + 07ch]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        FLD float ptr [ESP + 024h]
        MOV EDX,dword ptr [ECX + 084h]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        POP EDI
        FLD float ptr [ESP + 024h]
        MOV EDX,dword ptr [ECX + 088h]
        FSTP double ptr [EDX + EAX*08h]
        MOV ECX,dword ptr [ESI + 04h]
        POP ESI
        FLD float ptr [ESP + 024h]
        MOV EDX,dword ptr [ECX + 08ch]
        FSTP double ptr [EDX + EAX*08h]
        MOV ESP,EBP
        POP EBP
        RET 010h
  }
}

__declspec(naked) void __fastcall visit_region_morph_005dc4d0(void *, void *, U,
                                                              U, U, U) {
  __asm {
        mov eax, [esp+8]
        mov edx, [esp+4]
        push ebx
        push esi
        mov esi, [ecx+8]
        push edi
        mov edi, [ecx+4]
        mov esi, [esi+74h]
        mov edi, [edi+74h]
        mov ebx, [esi+eax*8]
        mov [edi+edx*8], ebx
        mov esi, [esi+eax*8+4]
        mov [edi+edx*8+4], esi
        mov esi, [ecx+8]
        mov edi, [ecx+4]
        mov esi, [esi+78h]
        mov edi, [edi+78h]
        mov ebx, [esi+eax*8]
        mov [edi+edx*8], ebx
        mov esi, [esi+eax*8+4]
        mov [edi+edx*8+4], esi
        mov esi, [ecx+8]
        mov ecx, [ecx+4]
        mov esi, [esi+7ch]
        mov ecx, [ecx+7ch]
        mov edi, [esi+eax*8]
        mov [ecx+edx*8], edi
        pop edi
        mov eax, [esi+eax*8+4]
        pop esi
        mov [ecx+edx*8+4], eax
        pop ebx
        ret 10h
  }
}

__declspec(naked) void __fastcall
describe_plain_vertices_005daab0(void *, void *, void *) {
  __asm {
        PUSH ESI
        PUSH EDI
        MOV EDI,dword ptr [ESP + 0ch]
        MOV ESI,ECX
        PUSH ESI
        PUSH EDI
        LEA ECX,[ESP + 014h]
        CALL begin_renderer_description_005d86a0
        MOV EAX,dword ptr [ESI + 070h]
        ADD EDI,04h
        PUSH EAX
        PUSH EDI
        PUSH offset plain_count_text_00753b28
        CALL renderer_diagnostic_registers_006c70b5
        ADD ESP,0ch
        LEA ECX,[ESP + 0ch]
        CALL end_renderer_description_005d86f0
        POP EDI
        POP ESI
        RET 04h
  }
}

__declspec(naked) void __fastcall describe_region_morph_005dcb90(void *, void *,
                                                                 void *) {
  __asm {
        mov eax, [esp+4]
        push ecx
        push eax
        lea ecx, [esp+0ch]
        call begin_renderer_description_005d86a0
        lea ecx, [esp+4]
        call end_renderer_description_005d86f0
        ret 4
  }
}

__declspec(naked) void *__fastcall clone_plain_vertices_005daaf0(void *, void *,
                                                                 void *) {
  __asm {
        push ebx
        push esi
        mov esi, [esp+0ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, [esi]
        call dword ptr [eax+0ch]
        test eax, eax
        jne hit
        push edi
        call create_plain_vertices_005d7cd0
        mov edi, eax
        test edi, edi
        je done
        push esi
        push edi
        mov ecx, ebx
        call copy_plain_vertices_data_005da870
        test al, al
        push edi
        jne insert
        call PersistentObject::release
        add esp, 4
        xor edi, edi
        jmp done
    insert:
        mov edx, [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx+8]
    done:
        mov eax, edi
        pop edi
    hit:
        pop esi
        pop ebx
        ret 4
  }
}

__declspec(naked) void *__fastcall clone_region_morph_005dcf10(void *, void *,
                                                               void *) {
  __asm {
        push ebx
        push esi
        mov esi, [esp+0ch]
        mov ebx, ecx
        push ebx
        mov ecx, esi
        mov eax, [esi]
        call dword ptr [eax+0ch]
        test eax, eax
        jne hit
        push edi
        call create_region_morph_005d7d50
        mov edi, eax
        test edi, edi
        je done
        push esi
        push edi
        mov ecx, ebx
        call copy_region_morph_data_005dcbb0
        test al, al
        push edi
        jne insert
        call PersistentObject::release
        add esp, 4
        xor edi, edi
        jmp done
    insert:
        mov edx, [esi]
        push ebx
        mov ecx, esi
        call dword ptr [edx+8]
    done:
        mov eax, edi
        pop edi
    hit:
        pop esi
        pop ebx
        ret 4
  }
}

__declspec(naked) void *__fastcall build_plain_vertices_005da790(void *, void *,
                                                                 void *) {
  __asm {
        SUB ESP,0ch
        PUSH EBX
        PUSH ESI
        MOV EBX,ECX
        CALL create_plain_vertices_005d7cd0
        MOV ESI,EAX
        TEST ESI,ESI
        JZ done
        PUSH EDI
        MOV EDI,dword ptr [ESP + 01ch]
        MOV ECX,EDI
        MOV EAX,dword ptr [EDI]
        CALL dword ptr [EAX + 08h]
        PUSH EAX
        MOV dword ptr [ESI + 070h],EAX
        CALL allocate_vertex_channel_005d9b20
        MOV ECX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 074h],EAX
        PUSH ECX
        CALL allocate_vertex_channel_005d9b20
        MOV EDX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 078h],EAX
        PUSH EDX
        CALL allocate_vertex_channel_005d9b20
        MOV dword ptr [ESI + 07ch],EAX
        MOV EAX,dword ptr [ESI + 070h]
        PUSH EAX
        CALL allocate_vertex_channel_005d9b20
        MOV ECX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 084h],EAX
        PUSH ECX
        CALL allocate_vertex_channel_005d9b20
        MOV EDX,dword ptr [ESI + 070h]
        MOV dword ptr [ESI + 088h],EAX
        PUSH EDX
        CALL allocate_vertex_channel_005d9b20
        ADD ESP,018h
        LEA ECX,[ESP + 0ch]
        MOV dword ptr [ESI + 08ch],EAX
        MOV EAX,dword ptr [EDI]
        PUSH ECX
        MOV ECX,EDI
        MOV dword ptr [ESP + 014h],ESI
        MOV dword ptr [ESP + 018h],EBX
        MOV dword ptr [ESP + 010h],offset plain_visitor_006f773c
        CALL dword ptr [EAX + 0ch]
        POP EDI
    done:
        MOV EAX,ESI
        POP ESI
        POP EBX
        ADD ESP,0ch
        RET 04h
  }
}

__declspec(naked) void *__fastcall build_region_morph_005dc530(void *, void *,
                                                               void *) {
  __asm {
        sub esp, 10h
        push ebx
        push ebp
        push esi
        push edi
        mov ebp, ecx
        call create_region_morph_005d7d50
        mov esi, eax
        xor edi, edi
        cmp esi, edi
        jz finished
        mov ebx, [esp+24h]
        mov ecx, ebx
        mov eax, [ebx]
        call dword ptr [eax+8]
        push eax
        mov [esi+70h], eax
        call allocate_vertex_channel_005d9b20
        mov ecx, [esi+70h]
        mov [esi+74h], eax
        push ecx
        call allocate_vertex_channel_005d9b20
        mov edx, [esi+70h]
        mov [esi+78h], eax
        push edx
        call allocate_vertex_channel_005d9b20
        mov [esi+7ch], eax
        mov eax, [esi+70h]
        push eax
        call allocate_vertex_channel_005d9b20
        mov ecx, [esi+70h]
        mov [esi+84h], eax
        push ecx
        call allocate_vertex_channel_005d9b20
        mov edx, [esi+70h]
        mov [esi+88h], eax
        push edx
        call allocate_vertex_channel_005d9b20
        add esp, 18h
        lea ecx, [esp+14h]
        mov [esi+8ch], eax
        mov eax, [ebx]
        push ecx
        mov ecx, ebx
        mov [esp+1ch], esi
        mov [esp+20h], ebp
        mov dword ptr [esp+18h], offset region_visitor_006f77ac
        call dword ptr [eax+0ch]
      // B+10 is the physical allocation out home. Return to B before callbacks.
        mov [esi+94h], edi
        mov ebx, [ebp+94h]
        cmp ebx, edi
        jle finished
        imul edx, ebx, 34h
        add edx, 4
        lea eax, [esp+10h]
        push edx
        push eax
        call _memAlloc
        add esp, 8
        test eax, eax
        jz empty_allocation
        mov eax, [esp+10h]
        test eax, eax
        jz empty_allocation
        push ebx
        push eax
        call initialize_records
        add esp, 8
        jmp publish_records
    empty_allocation:
        xor eax, eax
    publish_records:
        mov [esi+98h], eax
        test eax, eax
        jz finished
        xor ebx, ebx
        cmp dword ptr [ebp+94h], 0
        jle finished
    remap_next:
        mov ecx, [ebp+98h]
        mov eax, [esp+24h]
        add ecx, edi
        push eax
        push ecx
        mov ecx, [esi+98h]
        add ecx, edi
        call remap_region_record_005dc700
        cmp eax, 1
        jne remap_failed
        mov eax, [esi+94h]
        add edi, 34h
        inc eax
        inc ebx
        mov [esi+94h], eax
        mov eax, [ebp+94h]
        cmp ebx, eax
        jl remap_next
    finished:
        mov eax, esi
        jmp restore_build
    remap_failed:
        push esi
        call PersistentObject::release
        add esp, 4
        xor eax, eax
    restore_build:
        pop edi
        pop esi
        pop ebp
        pop ebx
        add esp, 10h
        ret 4
  }
}

const DeleteSlot plain_secondary_006f7714[1] = {
    delete_plain_secondary_005e4520};
const DeleteSlot region_secondary_006f7784[1] = {
    delete_region_secondary_005e4530};
const VisitorSlot plain_visitor_006f773c[1] = {visit_plain_vertices_005da650};
const VisitorSlot region_visitor_006f77ac[1] = {visit_region_morph_005dc4d0};
const Methods plain_table_006f7718{
    archive_plain_vertices_005e0d00,
    plain_name_005e3920,
    delete_plain_vertices_005e3930,
    describe_plain_vertices_005daab0,
    query_renderer_object_005d87f0,
    clone_plain_vertices_005daaf0,
    build_plain_vertices_005da790,
    plain_coordinates_005da840,
    plain_count_005da830,
};
const Methods region_table_006f7788{
    archive_region_morph_005e0e60,  region_name_005e39e0,
    delete_region_morph_005e39f0,   describe_region_morph_005dcb90,
    query_renderer_object_005d87f0, clone_region_morph_005dcf10,
    build_region_morph_005dc530,    region_coordinates_005dc6d0,
    region_count_005dc6c0,
};

__declspec(naked) PersistentLoadingInfo **__cdecl
register_plain_vertices_005d7d20() {
  __asm {
        mov dword ptr [server_zero_state_00760000+plain_registration+4], offset plain_registration_name_007537a0
        mov dword ptr [server_zero_state_00760000+plain_registration+8], offset create_plain_vertices_005d7cd0
        call LoadingHeadAccess::getHead
        mov ecx, [eax]
        mov dword ptr [server_zero_state_00760000+plain_registration], ecx
        mov dword ptr [eax], offset server_zero_state_00760000 + plain_registration
        ret
  }
}

__declspec(naked) PersistentLoadingInfo **__cdecl
register_region_morph_005d7da0() {
  __asm {
        mov dword ptr [server_zero_state_00760000+region_registration+4], offset region_registration_name_007537bc
        mov dword ptr [server_zero_state_00760000+region_registration+8], offset create_region_morph_005d7d50
        call LoadingHeadAccess::getHead
        mov ecx, [eax]
        mov dword ptr [server_zero_state_00760000+region_registration], ecx
        mov dword ptr [eax], offset server_zero_state_00760000 + region_registration
        ret
  }
}

} // namespace

__declspec(naked) void __cdecl cpp_initializer_005d7d10() {
  __asm {
        jmp register_plain_vertices_005d7d20
  }
}

__declspec(naked) void __cdecl cpp_initializer_005d7d90() {
  __asm {
        jmp register_region_morph_005d7da0
  }
}

} // namespace nr2003::server
#pragma runtime_checks("", restore)
