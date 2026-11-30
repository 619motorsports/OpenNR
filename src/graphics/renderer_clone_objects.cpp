#include "renderer_clone_methods.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
extern "C" {
extern void *volatile renderer_object_import_free;
extern void *volatile renderer_object_import_bytes;
extern void *volatile renderer_object_import_string;
}
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_renderer_object_import_free=__imp_?_memFree@@YAXPAX@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_renderer_object_import_bytes=__imp_?transferBytes@Archive@@QAE?AW4success@@PAXI@Z")
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_renderer_object_import_string=__imp_?transferString@Archive@@QAE?AW4success@@PAPAD@Z")

namespace nr2003::server {

extern const void *const persistent_object_table_006e87e4[3];
void __cdecl pure_call_006c45d0();

namespace {
const char renderer_description_start_007539a4[] = "%s%s<%s>\n";
const char renderer_description_open_007539b0[] = "%s{\n";
const char renderer_description_close_007539b8[] = "%s}\n";
const char renderer_object_name_text_00753f1c[] = "NodeDescriptor";

__declspec(naked) void __fastcall increase_renderer_indent_005ed3d0(void *) {
  __asm {
    mov eax, [ecx + 104h]
    cmp eax, 0FFh
    jae done
    mov byte ptr [eax + ecx + 4], 9
    mov eax, [ecx + 104h]
    inc eax
    mov [ecx + 104h], eax
    mov byte ptr [eax + ecx + 4], 0
  done:
    ret
  }
}

__declspec(naked) void __fastcall decrease_renderer_indent_005ed400(void *) {
  __asm {
    mov eax, [ecx + 104h]
    test eax, eax
    jbe done
    dec eax
    mov [ecx + 104h], eax
    mov byte ptr [eax + ecx + 4], 0
  done:
    ret
  }
}

__declspec(naked) void *__fastcall
destroy_renderer_object_005e3610(void *, void *, std::uint32_t) {
  __asm {
    push esi
    mov esi, ecx
    call dispose_renderer_object_005d8730
    test byte ptr [esp + 8], 1
    jz deleted
    test esi, esi
    jz deleted
    push esi
    call dword ptr [renderer_object_import_free]
    add esp, 4
  deleted:
    mov eax, esi
    pop esi
    ret 4
  }
}

} // namespace

__declspec(naked) void *__fastcall
begin_renderer_description_005d86a0(void *, void *, void *, void *) {
  __asm {
    mov eax, [esp + 4]
    push ebx
    push esi
    mov esi, ecx
    mov ecx, [esp + 10h]
    lea ebx, [eax + 4]
    mov [esi], eax
    push edi
    mov eax, [ecx]
    mov edi, [ecx + 8]
    call dword ptr [eax + 4]
    push eax
    push edi
    push ebx
  }
  // Clang's MS assembler crashes on a symbolic push immediate.
  __asm__ volatile("pushl $%c0" : : "i"(renderer_description_start_007539a4));
  __asm {
    call renderer_diagnostic_006c70b5
    mov ecx, [esi]
    add ecx, 4
    push ecx
  }
  __asm__ volatile("pushl $%c0" : : "i"(renderer_description_open_007539b0));
  __asm {
    call renderer_diagnostic_006c70b5
    mov ecx, [esi]
    add esp, 18h
    call increase_renderer_indent_005ed3d0
    mov eax, esi
    pop edi
    pop esi
    pop ebx
    ret 8
  }
}

__declspec(naked) void __fastcall end_renderer_description_005d86f0(void *) {
  __asm {
    push esi
    mov esi, ecx
    mov ecx, [esi]
    call decrease_renderer_indent_005ed400
    mov eax, [esi]
    add eax, 4
    push eax
  }
  __asm__ volatile("pushl $%c0" : : "i"(renderer_description_close_007539b8));
  __asm {
    call renderer_diagnostic_006c70b5
    add esp, 8
    pop esi
    ret
  }
}

__declspec(naked) const char *__fastcall renderer_object_name_005e3600(void *) {
  __asm {
    mov eax, offset renderer_object_name_text_00753f1c
    ret
  }
}

// Server 006F75F4: archive, name, deleting destructor, describe, query, pure.
const void *const renderer_object_table_006f75f4[6] = {
    reinterpret_cast<const void *>(archive_renderer_object_005dfe10),
    reinterpret_cast<const void *>(renderer_object_name_005e3600),
    reinterpret_cast<const void *>(destroy_renderer_object_005e3610),
    reinterpret_cast<const void *>(describe_renderer_object_005d87d0),
    reinterpret_cast<const void *>(query_renderer_object_005d87f0),
    reinterpret_cast<const void *>(pure_call_006c45d0),
};

__declspec(naked) void *__fastcall initialize_renderer_object_005d8710(void *) {
  __asm {
    mov eax, ecx
    xor ecx, ecx
    mov dword ptr [eax + 4], ecx
    mov dword ptr [eax + 8], ecx
    mov dword ptr [eax], offset renderer_object_table_006f75f4
    ret
  }
}

__declspec(naked) void __fastcall dispose_renderer_object_005d8730(void *) {
  __asm {
    push esi
    mov esi, ecx
    mov eax, [esi + 8]
    mov dword ptr [esi], offset renderer_object_table_006f75f4
    test eax, eax
    jz clear_name
    push eax
    call dword ptr [renderer_object_import_free]
    add esp, 4
  clear_name:
    mov dword ptr [esi + 8], 0
    mov dword ptr [esi], offset persistent_object_table_006e87e4
    pop esi
    ret
  }
}

__declspec(naked) void __fastcall
describe_renderer_object_005d87d0(void *, void *, void *) {
  __asm {
    mov eax, [esp + 4]
    push ecx
    push eax
    lea ecx, [esp + 0Ch]
    call begin_renderer_description_005d86a0
    lea ecx, [esp + 4]
    call end_renderer_description_005d86f0
    ret 4
  }
}

__declspec(naked) std::uint32_t __fastcall
query_renderer_object_005d87f0(void *, void *, void *) {
  __asm {
    mov eax, ecx
    mov ecx, [esp + 4]
    mov [esp + 4], eax
    mov edx, [ecx]
    jmp dword ptr [edx + 8]
  }
}

__declspec(naked) std::uint32_t __fastcall
archive_renderer_object_005dfe10(void *, void *, Archive *) {
  __asm {
    push ecx
    push esi
    mov esi, [esp + 0Ch]
    push edi
    lea eax, [esp + 8]
    mov edi, ecx
    push 4
    push eax
    mov ecx, esi
    mov dword ptr [esp + 10h], 1
    call dword ptr [renderer_object_import_bytes]
    test eax, eax
    jnz check_version
    pop edi
    pop esi
    pop ecx
    ret 4
  check_version:
    mov eax, [esi + 5]
    test eax, eax
    jnz transfer_name
    cmp dword ptr [esp + 8], 1
    je transfer_name
    pop edi
    xor eax, eax
    pop esi
    pop ecx
    ret 4
  transfer_name:
    add edi, 8
    mov ecx, esi
    push edi
    call dword ptr [renderer_object_import_string]
    neg eax
    sbb eax, eax
    pop edi
    neg eax
    pop esi
    pop ecx
    ret 4
  }
}

namespace {
// Clang cannot address a dllimport symbol from the naked copy routine.
__declspec(noinline) success __cdecl allocate_node_name(void **out,
                                                        unsigned long size) {
  [[clang::musttail]] return _memAlloc(out, size);
}
} // namespace

// 005D8800. The caller consumes AL and can forward the rest of EAX and EDX.
__declspec(naked) bool __fastcall
copy_renderer_object_data_005d8800(void *, void *, void *, void *) {
  __asm {
        push ecx
        push ebx
        push esi
        mov esi, ecx
        push edi
        mov bl, 1
        mov edi, [esi + 8]
        test edi, edi
        jz copy_ok
        or ecx, 0ffffffffh
        xor eax, eax
        repne scasb
        not ecx
        lea eax, [esp + 0Ch]
        push ecx
        push eax
        call allocate_node_name
        mov edx, [esp + 14h]
        mov ecx, [esp + 1Ch]
        add esp, 8
        neg eax
        sbb eax, eax
        and eax, edx
        test eax, eax
        mov [ecx + 8], eax
        jz copy_failed
        mov edx, [esi + 8]
    copy_byte:
        mov cl, byte ptr [edx]
        inc edx
        mov byte ptr [eax], cl
        inc eax
        test cl, cl
        jnz copy_byte
    copy_ok:
        pop edi
        mov al, bl
        pop esi
        pop ebx
        pop ecx
        ret 8
    copy_failed:
        pop edi
        pop esi
        xor al, al
        pop ebx
        pop ecx
        ret 8
  }
}

} // namespace nr2003::server
#else
namespace nr2003::menus {

// NR2003.exe 0x005d8c00. See docs/graphics.md.
// Main child-node and vertex-list constructors keep their object live in EDX.
__declspec(naked) void __fastcall initialize_renderer_object_005d8c00(void *) {
  __asm {
        mov eax,ecx
        xor ecx,ecx
        mov dword ptr [eax + 04h],ecx
        mov dword ptr [eax + 08h],ecx
        mov dword ptr [eax],offset renderer_object_table_006f85f4
        ret
  }
}

#pragma optimize("", off)
__declspec(naked) void *__fastcall
initialize_renderer_node_base_005de1c0(void *) {
  __asm {
    mov edx, ecx
    call initialize_renderer_object_005d8c00
    mov dword ptr [edx + 0ch], 0
    mov dword ptr [edx], offset renderer_node_base_table_006f8824
    mov eax, edx
    ret
  }
}

// Main 005DE600..005DE619, 26 bytes. Publish the node table before clearing
// count and coordinates.
__declspec(noinline) void *__fastcall
initialize_renderer_node_005de600(void *object) {
  initialize_renderer_node_base_005de1c0(object);
  auto *const words = static_cast<volatile std::uint32_t *>(object);
  words[0] = reinterpret_cast<std::uint32_t>(renderer_node_table_006f8878);
  words[0x10 / 4] = 0;
  words[0x14 / 4] = 0;
  return object;
}

// Main 005DE920..005DE937, 24 bytes. Publish the clone table before clearing
// both references.
__declspec(noinline) void *__fastcall
initialize_renderer_clone_005de920(void *object) {
  initialize_renderer_object_005d8c00(object);
  auto *const words = static_cast<volatile std::uint32_t *>(object);
  words[0] = reinterpret_cast<std::uint32_t>(renderer_clone_table_006f88b0);
  words[0x0c / 4] = 0;
  words[0x10 / 4] = 0;
  return object;
}
#pragma optimize("", on)

// NR2003.exe 0x005d85a0. See docs/graphics.md.
__declspec(naked) void *__cdecl create_renderer_clone_node_005d85a0() {
  __asm {
        push ecx
        lea eax,[esp]
        push 018h
        push eax
        call _memAlloc
        add esp,08h
        test eax,eax
        jz loc_005d85ca
        mov ecx,dword ptr [esp]
        test ecx,ecx
        jz loc_005d85ca
        call initialize_renderer_node_005de600
        test eax,eax
        jz loc_005d85c8
        inc dword ptr [eax + 04h]
    loc_005d85c8:
        pop ecx
        ret
    loc_005d85ca:
        xor eax,eax
        pop ecx
        ret
  }
}

// Main 005DE6B0..005DE712, 99 bytes. Allocation overwrites the original count
// argument.
#pragma optimize("", off)
__declspec(noinline) void __fastcall
set_renderer_clone_coordinates_005de6b0(void *object, void *, const void *,
                                        std::uint32_t) {
  using Word = std::uint32_t;
  const auto *homes =
      reinterpret_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const words = static_cast<volatile Word *>(object);
  const auto previous = words[0x14 / 4];
  if (previous != 0) {
    _memFree(reinterpret_cast<void *>(previous));
    words[0x14 / 4] = 0;
  }
  const auto count = homes[1];
  words[0x10 / 4] = count;
  if (count == 0)
    return;
  const auto status = _memAlloc(
      reinterpret_cast<void **>(const_cast<Word *>(homes + 1)), count << 2u);
  const Word bytes = words[0x10 / 4] << 2u;
  const auto candidate = homes[1];
  Word destination = status != 0 ? candidate : 0;
  words[0x14 / 4] = destination;
  Word source = homes[0];
  // Keep forward word access for overlapping buffers.
  for (Word remaining = bytes >> 2u; remaining != 0; --remaining) {
    const auto value = *reinterpret_cast<const volatile Word *>(source);
    *reinterpret_cast<volatile Word *>(destination) = value;
    source += 4u;
    destination += 4u;
  }
}
#pragma optimize("", on)

} // namespace nr2003::menus
#endif
