#include "../platform/ptr32.h"
#include "main_renderer.h"
#include "renderer_clone_methods.h"
#include <cstring>
#include <intrin.h>

namespace nr2003::menus {

static const char renderer_description_start_0075493c[] = "%s%s<%s>\n";
static const char renderer_description_open_00754948[] = "%s{\n";
static const char renderer_description_close_00754950[] = "%s}\n";
static const char renderer_description_count_00754b68[] =
    "%snum_vertices = %d\n";

// Main 005D8B90..005D8BD8.
void *__fastcall begin_renderer_description_005d8b90(void *scope, void *,
                                                     void *state,
                                                     void *object) {
  *static_cast<void **>(scope) = state;
  using GetName = const char *(__thiscall *)(void *);
  const auto table = *static_cast<void ***>(object);
  const char *const name = *reinterpret_cast<const char *const *>(
      static_cast<const std::uint8_t *>(object) + 8);
  const char *const type_name = reinterpret_cast<GetName>(table[1])(object);
  renderer_diagnostic_006c75a5(renderer_description_start_0075493c,
                               static_cast<const char *>(state) + 4, name,
                               type_name);
  renderer_diagnostic_006c75a5(
      renderer_description_open_00754948,
      static_cast<const char *>(*static_cast<void **>(scope)) + 4);
  increase_renderer_indent_005ed8c0(*static_cast<void **>(scope));
  return scope;
}

// Main 005D8BE0..005D8BFE.
void __fastcall end_renderer_description_005d8be0(void *scope) {
  decrease_renderer_indent_005ed8f0(*static_cast<void **>(scope));
  renderer_diagnostic_006c75a5(
      renderer_description_close_00754950,
      static_cast<const char *>(*static_cast<void **>(scope)) + 4);
}

// Main 005ED8C0..005ED8E4.
void __fastcall increase_renderer_indent_005ed8c0(void *state) {
  auto *const bytes = static_cast<std::uint8_t *>(state);
  auto &depth = *reinterpret_cast<std::uint32_t *>(bytes + 0x104);
  if (depth < 0xffu) {
    bytes[depth + 4] = '\t';
    ++depth;
    bytes[depth + 4] = '\0';
  }
}

// Main 005ED8F0..005ED906.
void __fastcall decrease_renderer_indent_005ed8f0(void *state) {
  auto *const bytes = static_cast<std::uint8_t *>(state);
  auto &depth = *reinterpret_cast<std::uint32_t *>(bytes + 0x104);
  if (depth > 0u) {
    --depth;
    bytes[depth + 4] = '\0';
  }
}

// Main 005D8CC0.
void __fastcall describe_renderer_object_005d8cc0(void *object, void *edx,
                                                  void *state) {
  void *scope = nullptr;
  begin_renderer_description_005d8b90(&scope, edx, state, object);
  end_renderer_description_005d8be0(&scope);
}

// Main 005D8CE0.
std::uint32_t __fastcall query_renderer_object_005d8ce0(void *object, void *,
                                                        void *graph) {
  using Query = std::uint32_t(__thiscall *)(void *, void *);
  const auto table = *static_cast<void ***>(graph);
  return reinterpret_cast<Query>(table[2])(graph, object);
}

// Main 005DE790..005DE7C5. Read the count after begin and retain the captured
// context for the diagnostic.
#pragma runtime_checks("", off)
__declspec(noinline) void __fastcall
describe_renderer_node_005de790(void *object, void *inherited_edx, void *) {
  using Word = std::uint32_t;
  const Word address = nr::platform::ptr_to_u32(object);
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
  const Word address = nr::platform::ptr_to_u32(object);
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

// Main 005DE9D0..005DEA13.
void __fastcall describe_renderer_clone_005de9d0(void *object, void *edx,
                                                 void *state) {
  void *scope = nullptr;
  begin_renderer_description_005d8b90(&scope, edx, state, object);
  using Describe = void(__thiscall *)(void *, void *);
  auto *const clone = static_cast<RendererCloneObject *>(object);
  if (clone->attribute != nullptr) {
    const auto table = *static_cast<void ***>(clone->attribute);
    reinterpret_cast<Describe>(table[3])(clone->attribute, state);
  }
  for (auto *node = clone->nodes; node != nullptr;
       node = static_cast<RendererCloneNode *>(node->next)) {
    const auto table = *reinterpret_cast<void ***>(node);
    reinterpret_cast<Describe>(table[3])(node, state);
  }
  end_renderer_description_005d8be0(&scope);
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
bool __fastcall copy_renderer_object_data_005d8cf0(void *source, void *,
                                                   void *destination, void *) {
  const char *const name = *reinterpret_cast<const char *const *>(
      static_cast<const std::uint8_t *>(source) + 8);
  if (name == nullptr) {
    return true;
  }
  const std::size_t length = std::strlen(name) + 1;
  void *allocation = nullptr;
  const bool allocated = static_cast<int>(_memAlloc(&allocation, length)) != 0;
  char *const copy = allocated ? static_cast<char *>(allocation) : nullptr;
  *reinterpret_cast<char **>(static_cast<std::uint8_t *>(destination) + 8) =
      copy;
  if (copy == nullptr) {
    return false;
  }
  std::memcpy(copy, name, length);
  return true;
}

// NR2003.exe 0x005de240.
bool __fastcall copy_renderer_node_links_005de240(void *source, void *edx,
                                                  void *destination,
                                                  void *graph) {
  if (!copy_renderer_object_data_005d8cf0(source, edx, destination, graph)) {
    return false;
  }
  void *const next = *reinterpret_cast<void *const *>(
      static_cast<const std::uint8_t *>(source) + 0x0c);
  if (next == nullptr) {
    return true;
  }
  using CloneChild = void *(__thiscall *)(void *, void *);
  const auto table = *static_cast<void ***>(next);
  void *const cloned = reinterpret_cast<CloneChild>(table[5])(next, graph);
  *reinterpret_cast<void **>(static_cast<std::uint8_t *>(destination) + 0x0c) =
      cloned;
  return cloned != nullptr;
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
