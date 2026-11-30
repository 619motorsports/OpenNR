#include "server_renderer_vertex_list.h"

#include "renderer_clone_methods.h"
#include "runtime/rts.h"

#pragma runtime_checks("", off)
namespace nr2003::server {
void __cdecl pure_call_006c45d0();

namespace {
using U = std::uint32_t;
char vertex_list_class_00753ff0[] = "VertexListDescriptor";

const char *__fastcall vertex_list_name_005e38b0(void *) {
  return vertex_list_class_00753ff0;
}

void *__fastcall delete_vertex_list_005e38c0(void *object, void *,
                                             U volatile flags) {
  dispose_vertex_list_005d9b80(object);
  if ((*reinterpret_cast<volatile unsigned char *>(&flags) & 1u) && object)
    _memFree(object);
  return object;
}

__declspec(naked) void *__fastcall build_vertex_list_005e3880(void *, void *,
                                                              void *) {
  __asm {
        xor eax, eax
        ret 4
  }
}

__declspec(naked) void __fastcall read_vertex_list_005e3890(void *, void *, U,
                                                            float *) {
  __asm { ret 8 }
}

__declspec(naked) U __fastcall count_vertex_list_005e38a0(void *) {
  __asm {
        xor eax, eax
        ret
  }
}

const struct {
  decltype(&archive_vertex_list_005e06f0) archive;
  decltype(&vertex_list_name_005e38b0) name;
  decltype(&delete_vertex_list_005e38c0) destroy;
  decltype(&describe_renderer_object_005d87d0) describe;
  decltype(&query_renderer_object_005d87f0) query;
  decltype(&pure_call_006c45d0) pure;
  decltype(&build_vertex_list_005e3880) build;
  decltype(&read_vertex_list_005e3890) coordinates;
  decltype(&count_vertex_list_005e38a0) count;
} vertex_list_table_006f76ec{
    archive_vertex_list_005e06f0,   vertex_list_name_005e38b0,
    delete_vertex_list_005e38c0,    describe_renderer_object_005d87d0,
    query_renderer_object_005d87f0, pure_call_006c45d0,
    build_vertex_list_005e3880,     read_vertex_list_005e3890,
    count_vertex_list_005e38a0,
};
static_assert(sizeof(vertex_list_table_006f76ec) == 9 * 4);
} // namespace

__declspec(naked) void *__fastcall initialize_vertex_list_005d9b10(void *) {
  __asm {
        mov edx, ecx
        call initialize_renderer_object_005d8710
        mov dword ptr [edx], offset vertex_list_table_006f76ec
        mov eax, edx
        ret
  }
}

__declspec(naked) void __fastcall dispose_vertex_list_005d9b80(void *) {
  __asm {
        mov dword ptr [ecx], offset vertex_list_table_006f76ec
        jmp dispose_renderer_object_005d8730
  }
}

// The allocator owns the actual incoming count word as its output.
__declspec(naked) void *__cdecl allocate_vertex_channel_005d9b20(U) {
  __asm {
        mov eax, [esp+4]
        lea edx, [esp+4]
        lea ecx, [eax*8]
        push ecx
        push edx
        call _memAlloc
        mov ecx, [esp+0ch]
        add esp, 8
        neg eax
        sbb eax, eax
        and eax, ecx
        ret
  }
}

__declspec(naked) void *__cdecl allocate_vertex_indices_005ddcf0(U) {
  __asm {
        mov eax, [esp+4]
        lea edx, [esp+4]
        lea ecx, [eax*4]
        push ecx
        push edx
        call _memAlloc
        mov ecx, [esp+0ch]
        add esp, 8
        neg eax
        sbb eax, eax
        and eax, ecx
        ret
  }
}

__declspec(naked) std::uint32_t __fastcall
archive_vertex_list_005e06f0(void *, void *, Archive *) {
  __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 08h]
        PUSH ESI
        CALL archive_renderer_object_005dfe10
        CMP EAX,01h
        JZ version
        XOR EAX,EAX
        POP ESI
        RET 04h
    version:
        LEA EAX,[ESP + 08h]
        PUSH 04h
        PUSH EAX
        MOV ECX,ESI
        MOV dword ptr [ESP + 010h],01h
        CALL Archive::transferBytes
        TEST EAX,EAX
        JNZ mode
        POP ESI
        RET 04h
    mode:
        MOV EAX,dword ptr [ESI + 05h]
        TEST EAX,EAX
        JNZ version_accepted
        CMP dword ptr [ESP + 08h],01h
        JZ version_accepted
        XOR EAX,EAX
        POP ESI
        RET 04h
    version_accepted:
        MOV EAX,01h
        POP ESI
        RET 04h
  }
}
} // namespace nr2003::server
#pragma runtime_checks("", restore)
