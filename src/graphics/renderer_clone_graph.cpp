#include "main_renderer.h"
#include "renderer_clone_methods.h"
#include <intrin.h>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

static const char renderer_description_start_0075493c[] = "%s%s<%s>\n";
static const char renderer_description_open_00754948[] = "%s{\n";
static const char renderer_description_close_00754950[] = "%s}\n";
static const char renderer_description_count_00754b68[] =
    "%snum_vertices = %d\n";

// Main 005D8B90..005D8BD8. ECX is the state home; pass incoming EDX to name.
__declspec(naked) void *__fastcall
begin_renderer_description_005d8b90(void *, void *, void *, void *) {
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
        push offset renderer_description_start_0075493c
        call renderer_diagnostic_006c75a5
        mov ecx, [esi]
        add ecx, 4
        push ecx
        push offset renderer_description_open_00754948
        call renderer_diagnostic_006c75a5
        mov ecx, [esi]
        add esp, 18h
        call increase_renderer_indent_005ed8c0
        mov eax, esi
        pop edi
        pop esi
        pop ebx
        ret 8
  }
}

// Main 005D8BE0..005D8BFE. Reload the state after decrementing indent.
__declspec(naked) void __fastcall end_renderer_description_005d8be0(void *) {
  __asm {
        push esi
        mov esi, ecx
        mov ecx, [esi]
        call decrease_renderer_indent_005ed8f0
        mov eax, [esi]
        add eax, 4
        push eax
        push offset renderer_description_close_00754950
        call renderer_diagnostic_006c75a5
        add esp, 8
        pop esi
        ret
  }
}

// Main 005ED8C0..005ED8E4. Preserve live EDX, including at the cap.
__declspec(naked) void __fastcall increase_renderer_indent_005ed8c0(void *) {
  __asm {
        mov eax, [ecx + 104h]
        cmp eax, 0FFh
        jae increase_done
        mov byte ptr [eax + ecx + 4], 9
        mov eax, [ecx + 104h]
        inc eax
        mov [ecx + 104h], eax
        mov byte ptr [eax + ecx + 4], 0
    increase_done:
        ret
  }
}

// Main 005ED8F0..005ED906.
__declspec(naked) void __fastcall decrease_renderer_indent_005ed8f0(void *) {
  __asm {
        mov eax, [ecx + 104h]
        test eax, eax
        jbe decrease_done
        dec eax
        mov [ecx + 104h], eax
        mov byte ptr [eax + ecx + 4], 0
    decrease_done:
        ret
  }
}

__declspec(naked) void __fastcall
describe_renderer_object_005d8cc0(void *, void *, void *) {
  __asm {
    mov eax, dword ptr [esp + 4]
    push ecx
    push eax
    lea ecx, [esp + 0ch]
    call begin_renderer_description_005d8b90
    lea ecx, [esp + 4]
    call end_renderer_description_005d8be0
    ret 4
  }
}

__declspec(naked) std::uint32_t __fastcall
query_renderer_object_005d8ce0(void *, void *, void *) {
  __asm {
    mov eax, ecx
    mov ecx, dword ptr [esp + 4]
    mov dword ptr [esp + 4], eax
    mov edx, dword ptr [ecx]
    jmp dword ptr [edx + 8]
  }
}

// Main 005DE790..005DE7C5. Read the count after begin and retain the captured
// context for the diagnostic.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall
describe_renderer_node_005de790(void *object, void *inherited_edx, void *) {
  using Word = std::uint32_t;
  const Word address = reinterpret_cast<Word>(object);
  auto *const home =
      static_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word context = *home;
  begin_renderer_description_005d8b90(const_cast<Word *>(home), inherited_edx,
                                      reinterpret_cast<void *>(context),
                                      object);
  const Word count = *reinterpret_cast<const volatile Word *>(address + 0x10u);
  renderer_diagnostic_006c75a5(renderer_description_count_00754b68,
                               reinterpret_cast<const char *>(context + 4u),
                               count);
  end_renderer_description_005d8be0(const_cast<Word *>(home));
}
#pragma runtime_checks("", restore)

// NR2003.exe 0x005de7d0. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) void *__fastcall
copy_renderer_node_graph_005de7d0(void *object, void *inherited_edx,
                                  void *volatile context_home) {
  auto *const graph = context_home;
  using Lookup = std::uint64_t(__fastcall *)(void *, void *, void *);
  using Create = std::uint64_t(__fastcall *)(void *, void *);
  using Insert = void(__fastcall *)(void *, void *, void *, void *);
  union CopyPacket {
    std::uint64_t registers;
    struct {
      std::uint32_t eax, edx;
    } words;
  } packet;
  const auto lookup_table = *static_cast<volatile std::uint32_t *>(graph);
  const auto lookup = reinterpret_cast<Lookup>(
      reinterpret_cast<volatile std::uint32_t *>(lookup_table)[3]);
  // shortcut: These EAX/EDX carriers require the checked MSVC x86 maps; recheck
  // compiler and flag changes.
  packet.registers = lookup(graph, inherited_edx, object);
  if (packet.words.eax != 0)
    return reinterpret_cast<void *>(packet.words.eax);
  // The verified allocator overwrites the factory's initial ECX output
  // candidate before success.
  packet.registers =
      reinterpret_cast<Create>(&create_renderer_clone_node_005d85a0)(
          nullptr, reinterpret_cast<void *>(packet.words.edx));
  auto *const copy = reinterpret_cast<void *>(packet.words.eax);
  if (copy == nullptr)
    return nullptr;
  if (!copy_renderer_node_data_005de720(
          object, reinterpret_cast<void *>(packet.words.edx), copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto insert_table = *static_cast<volatile std::uint32_t *>(graph);
  const auto insert = reinterpret_cast<Insert>(
      reinterpret_cast<volatile std::uint32_t *>(insert_table)[2]);
  insert(graph, reinterpret_cast<void *>(insert_table), object, copy);
  return copy;
}
#pragma optimize("", on)

// Main 005DE650..005DE6A1. Capture coordinates before the count gate and reload
// the visitor table for each packet.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall
visit_renderer_node_005de650(void *object, void *, void *) {
  using Word = std::uint32_t;
  const Word address = reinterpret_cast<Word>(object);
  auto remaining =
      *reinterpret_cast<const volatile std::int32_t *>(address + 0x10u) / 3;
  Word coordinates = *reinterpret_cast<const volatile Word *>(address + 0x14u);
  if (remaining <= 0)
    return;
  const auto *home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word visitor = *home;
  volatile Word packet[3];
  using Visit = void(__fastcall *)(void *, void *, const void *);
  do {
    packet[0] = *reinterpret_cast<const volatile Word *>(coordinates);
    packet[1] = *reinterpret_cast<const volatile Word *>(coordinates + 4u);
    const Word last =
        *reinterpret_cast<const volatile Word *>(coordinates + 8u);
    const Word table = *reinterpret_cast<const volatile Word *>(visitor);
    packet[2] = last;
    const Word target = *reinterpret_cast<const volatile Word *>(table);
    reinterpret_cast<Visit>(target)(reinterpret_cast<void *>(visitor),
                                    reinterpret_cast<void *>(table),
                                    const_cast<Word *>(packet));
    coordinates += 12u;
  } while (--remaining != 0);
}
#pragma runtime_checks("", restore)

// Main 005DE9D0..005DEA13. The original context home remains the live
// description state.
__declspec(naked) void __fastcall
describe_renderer_clone_005de9d0(void *, void *, void *) {
  __asm {
        push esi
        push edi
        mov edi, [esp + 0Ch]
        mov esi, ecx
        push esi
        push edi
        lea ecx, [esp + 14h]
        call begin_renderer_description_005d8b90
        mov ecx, [esi + 0Ch]
        test ecx, ecx
        jz clone_list
        mov eax, [ecx]
        push edi
        call dword ptr [eax + 0Ch]
    clone_list:
        mov esi, [esi + 10h]
        test esi, esi
        jz clone_end
    clone_member:
        mov edx, [esi]
        push edi
        mov ecx, esi
        call dword ptr [edx + 0Ch]
        mov esi, [esi + 0Ch]
        test esi, esi
        jnz clone_member
    clone_end:
        lea ecx, [esp + 0Ch]
        call end_renderer_description_005d8be0
        pop edi
        pop esi
        ret 4
  }
}

// Main 005DEA20..005DEA63, 68 bytes. Read each next link even after a
// successful query.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall
query_renderer_clone_005dea20(void *object, void *inherited_edx,
                              void *context) {
  using Query = std::uint64_t(__fastcall *)(void *, void *, void *);
  union QueryPacket {
    std::uint64_t registers;
    struct {
      std::uint32_t eax, edx;
    } words;
  };
  auto *const graph = context;
  auto *const input = static_cast<volatile std::uint32_t *>(object);
  const auto graph_table = *static_cast<volatile std::uint32_t *>(graph);
  const auto query_graph = reinterpret_cast<Query>(
      reinterpret_cast<volatile std::uint32_t *>(graph_table)[2]);
  QueryPacket packet;
  packet.registers = query_graph(graph, inherited_edx, object);
  auto result = packet.words.eax;
  auto live_edx = packet.words.edx;
  if (result == 0) {
    const auto child = input[0x0c / 4];
    if (child != 0) {
      const auto table = *reinterpret_cast<volatile std::uint32_t *>(child);
      const auto query = reinterpret_cast<Query>(
          reinterpret_cast<volatile std::uint32_t *>(table)[4]);
      packet.registers = query(reinterpret_cast<void *>(child),
                               reinterpret_cast<void *>(table), graph);
      result = packet.words.eax;
      live_edx = packet.words.edx;
    }
    if (result == 0) {
      auto node = input[0x10 / 4];
      while (node != 0 && result == 0) {
        const auto table = *reinterpret_cast<volatile std::uint32_t *>(node);
        const auto query = reinterpret_cast<Query>(
            reinterpret_cast<volatile std::uint32_t *>(table)[4]);
        packet.registers = query(reinterpret_cast<void *>(node),
                                 reinterpret_cast<void *>(live_edx), graph);
        result = packet.words.eax;
        live_edx = packet.words.edx;
        node = *reinterpret_cast<volatile std::uint32_t *>(node + 0x0cu);
      }
    }
  }
  // shortcut: EDX depends on this compiler tail.
  // Recheck the maps after compiler or flag changes.
  packet.words.edx = live_edx;
  packet.words.eax = result;
  return static_cast<std::uint32_t>(
      *static_cast<volatile std::uint64_t *>(&packet.registers));
}
#pragma optimize("", on)

// NR2003.exe 0x005dea70. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) void *__fastcall
copy_renderer_clone_graph_005dea70(void *object, void *inherited_edx,
                                   void *volatile context_home) {
  auto *const graph = context_home;
  using Lookup = std::uint64_t(__fastcall *)(void *, void *, void *);
  using Create = std::uint64_t(__fastcall *)(void *, void *);
  using Insert = void(__fastcall *)(void *, void *, void *, void *);
  union CopyPacket {
    std::uint64_t registers;
    struct {
      std::uint32_t eax, edx;
    } words;
  } packet;
  const auto lookup_table = *static_cast<volatile std::uint32_t *>(graph);
  const auto lookup = reinterpret_cast<Lookup>(
      reinterpret_cast<volatile std::uint32_t *>(lookup_table)[3]);
  // shortcut: These EAX/EDX carriers require the checked MSVC x86 maps; recheck
  // compiler and flag changes.
  packet.registers = lookup(graph, inherited_edx, object);
  if (packet.words.eax != 0)
    return reinterpret_cast<void *>(packet.words.eax);
  // The verified allocator overwrites the factory's initial ECX output
  // candidate before success.
  packet.registers = reinterpret_cast<Create>(&create_renderer_clone_005d8690)(
      nullptr, reinterpret_cast<void *>(packet.words.edx));
  auto *const copy = reinterpret_cast<void *>(packet.words.eax);
  if (copy == nullptr)
    return nullptr;
  if (!copy_renderer_clone_links_005de970(
          object, reinterpret_cast<void *>(packet.words.edx), copy, graph)) {
    PersistentObject::release(static_cast<PersistentObject *>(copy));
    return nullptr;
  }
  const auto insert_table = *static_cast<volatile std::uint32_t *>(graph);
  const auto insert = reinterpret_cast<Insert>(
      reinterpret_cast<volatile std::uint32_t *>(insert_table)[2]);
  insert(graph, reinterpret_cast<void *>(insert_table), object, copy);
  return copy;
}
#pragma optimize("", on)

// NR2003.exe 0x005de970. See docs/graphics.md.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall
copy_renderer_clone_links_005de970(void *object, void *inherited_edx,
                                   void *volatile destination_home,
                                   void *volatile context_home) {
  auto *const destination = destination_home;
  auto *const graph = context_home;
  auto *const input = static_cast<volatile RendererCloneObject *>(object);
  auto *const output = static_cast<volatile RendererCloneObject *>(destination);
  using CopyBase = std::uint64_t(__fastcall *)(void *, void *, void *, void *);
  union CopyPacket {
    std::uint64_t registers;
    struct {
      std::uint32_t eax, edx;
    } words;
  } packet;
  // shortcut: The checked MSVC x86 carrier captures EDX; recheck after flag or
  // compiler changes.
  packet.registers =
      reinterpret_cast<CopyBase>(&copy_renderer_object_data_005d8cf0)(
          object, inherited_edx, destination, graph);
  auto copied = *reinterpret_cast<const volatile bool *>(&packet.words.eax);
  if (copied) {
    auto *const attribute = input->attribute;
    using CopyChild = void *(__fastcall *)(void *, void *, void *);
    if (attribute != nullptr) {
      auto *const table = *reinterpret_cast<void **volatile *>(attribute);
      const auto copy_attribute =
          reinterpret_cast<CopyChild>(static_cast<void *volatile *>(table)[5]);
      auto *const value = copy_attribute(
          attribute, reinterpret_cast<void *>(packet.words.edx), graph);
      output->attribute = value;
      if (value == nullptr)
        copied = false;
    }
    auto *const nodes = input->nodes;
    if (nodes != nullptr && copied) {
      auto *const table = *reinterpret_cast<void **volatile *>(nodes);
      const auto copy_nodes =
          reinterpret_cast<CopyChild>(static_cast<void *volatile *>(table)[5]);
      auto *const value = copy_nodes(nodes, table, graph);
      output->nodes = static_cast<RendererCloneNode *>(value);
      if (value == nullptr)
        return false;
    }
  }
  return copied;
}
#pragma optimize("", on)

// Main 005DE720..005DE782, 99 bytes. Reload coordinates after allocation and
// copy forward DWORDs.
#pragma optimize("", off)
__declspec(noinline) bool __fastcall
copy_renderer_node_data_005de720(void *object, void *inherited_edx,
                                 void *volatile destination_home,
                                 void *volatile context_home) {
  auto *const graph = context_home;
  auto *const destination = destination_home;
  auto *const input = static_cast<volatile RendererCloneNode *>(object);
  auto *const output = static_cast<volatile RendererCloneNode *>(destination);
  const auto copied = copy_renderer_node_links_005de240(object, inherited_edx,
                                                        destination, graph);
  if (!copied)
    return false;
  output->count = input->count;
  if (input->coordinates != nullptr) {
    auto *const allocated = static_cast<std::uint32_t *>(
        allocate_renderer_coordinates_005de1e0(input->count));
    output->coordinates = allocated;
    if (allocated == nullptr)
      return false;
    auto remaining = (input->count * 4u) / 4u;
    auto *from =
        static_cast<const volatile std::uint32_t *>(input->coordinates);
    auto *to = static_cast<volatile std::uint32_t *>(allocated);
    while (remaining-- != 0)
      *to++ = *from++;
  }
  return copied;
}
#pragma optimize("", on)

// NR2003.exe 0x005d8cf0. See docs/graphics.md.
__declspec(naked) bool __fastcall
copy_renderer_object_data_005d8cf0(void *, void *, void *, void *) {
  __asm {
        PUSH ECX
        PUSH EBX
        PUSH ESI
        MOV ESI,ECX
        PUSH EDI
        MOV BL,01h
        MOV EDI,dword ptr [ESI + 08h]
        TEST EDI,EDI
        JZ loc_005d8d38
        OR ECX,0ffffffffh
        XOR EAX,EAX
        repne scasb
        NOT ECX
        LEA EAX,[ESP + 0ch]
        PUSH ECX
        PUSH EAX
        CALL _memAlloc
        MOV EDX,dword ptr [ESP + 014h]
        MOV ECX,dword ptr [ESP + 01ch]
        ADD ESP,08h
        NEG EAX
        SBB EAX,EAX
        AND EAX,EDX
        TEST EAX,EAX
        MOV dword ptr [ECX + 08h],EAX
        JZ loc_005d8d41
        MOV EDX,dword ptr [ESI + 08h]
    loc_005d8d2e:
        MOV CL,byte ptr [EDX]
        INC EDX
        MOV byte ptr [EAX],CL
        INC EAX
        TEST CL,CL
        JNZ loc_005d8d2e
    loc_005d8d38:
        POP EDI
        MOV AL,BL
        POP ESI
        POP EBX
        POP ECX
        RET 08h
    loc_005d8d41:
        POP EDI
        POP ESI
        XOR AL,AL
        POP EBX
        POP ECX
        RET 08h
  }
}

__declspec(naked) bool __fastcall
copy_renderer_node_links_005de240(void *, void *, void *, void *) {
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
    call copy_renderer_object_data_005d8cf0
    mov bl, al
    test bl, bl
    je copy_done
    mov ecx, dword ptr [esi + 0ch]
    test ecx, ecx
    je copy_done
    mov eax, dword ptr [ecx]
    push edi
    call dword ptr [eax + 14h]
    test eax, eax
    mov dword ptr [ebp + 0ch], eax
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

// Main 005DE1E0..005DE203, 36 bytes. Reuse the incoming count home as the
// allocation output.
#pragma optimize("", off)
__declspec(noinline) void *__cdecl
allocate_renderer_coordinates_005de1e0(std::uint32_t) {
  auto *const home =
      static_cast<std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  const auto count = *static_cast<volatile std::uint32_t *>(home);
  const auto status = _memAlloc(reinterpret_cast<void **>(home), count * 4u);
  const auto output = *static_cast<volatile std::uint32_t *>(home);
  return status != 0 ? reinterpret_cast<void *>(output) : nullptr;
}
#pragma optimize("", on)

} // namespace nr2003::menus
