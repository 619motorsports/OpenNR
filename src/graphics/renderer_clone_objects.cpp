#include "../platform/ptr32.h"
#include "renderer_clone_methods.h"
#include <cstring>
#include <intrin.h>
#include "renderer_clone.h"
#include "runtime/rts.h"
#include "core/crt_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

extern const void *const persistent_object_table_006e87e4[3];
void __cdecl pure_call_006c45d0();

namespace {
const char renderer_description_start_007539a4[] = "%s%s<%s>\n";
const char renderer_description_open_007539b0[] = "%s{\n";
const char renderer_description_close_007539b8[] = "%s}\n";
const char renderer_object_name_text_00753f1c[] = "NodeDescriptor";

// Server 005ED3D0.
void __fastcall increase_renderer_indent_005ed3d0(void *state) {
  auto *const bytes = static_cast<std::uint8_t *>(state);
  auto &depth = *reinterpret_cast<std::uint32_t *>(bytes + 0x104);
  if (depth < 0xffu) {
    bytes[depth + 4] = '\t';
    ++depth;
    bytes[depth + 4] = '\0';
  }
}

// Server 005ED400.
void __fastcall decrease_renderer_indent_005ed400(void *state) {
  auto *const bytes = static_cast<std::uint8_t *>(state);
  auto &depth = *reinterpret_cast<std::uint32_t *>(bytes + 0x104);
  if (depth > 0u) {
    --depth;
    bytes[depth + 4] = '\0';
  }
}

// Server 005E3610.
void *__fastcall destroy_renderer_object_005e3610(void *object, void *,
                                                  std::uint32_t flags) {
  dispose_renderer_object_005d8730(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

} // namespace

// Server 005D86A0.
void *__fastcall begin_renderer_description_005d86a0(void *scope, void *,
                                                     void *state,
                                                     void *object) {
  *static_cast<void **>(scope) = state;
  using GetName = const char *(__thiscall *)(void *);
  const auto table = *static_cast<void ***>(object);
  const char *const name = *reinterpret_cast<const char *const *>(
      static_cast<const std::uint8_t *>(object) + 8);
  const char *const type_name = reinterpret_cast<GetName>(table[1])(object);
  renderer_diagnostic_006c70b5(renderer_description_start_007539a4,
                               static_cast<const char *>(state) + 4, name,
                               type_name);
  renderer_diagnostic_006c70b5(
      renderer_description_open_007539b0,
      static_cast<const char *>(*static_cast<void **>(scope)) + 4);
  increase_renderer_indent_005ed3d0(*static_cast<void **>(scope));
  return scope;
}

// Server 005D86F0.
void __fastcall end_renderer_description_005d86f0(void *scope) {
  decrease_renderer_indent_005ed400(*static_cast<void **>(scope));
  renderer_diagnostic_006c70b5(
      renderer_description_close_007539b8,
      static_cast<const char *>(*static_cast<void **>(scope)) + 4);
}

// Server 005E3600.
const char *__fastcall renderer_object_name_005e3600(void *) {
  return renderer_object_name_text_00753f1c;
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

// Server 005D8710.
void *__fastcall initialize_renderer_object_005d8710(void *object) {
  auto *const words = static_cast<std::uint32_t *>(object);
  words[1] = 0;
  words[2] = 0;
  *static_cast<const void **>(object) = renderer_object_table_006f75f4;
  return object;
}

// Server 005D8730.
void __fastcall dispose_renderer_object_005d8730(void *object) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  auto *&name = *reinterpret_cast<void **>(bytes + 8);
  *static_cast<const void **>(object) = renderer_object_table_006f75f4;
  if (name != nullptr) {
    _memFree(name);
  }
  name = nullptr;
  *static_cast<const void **>(object) = persistent_object_table_006e87e4;
}

// Server 005D87D0.
void __fastcall describe_renderer_object_005d87d0(void *object, void *edx,
                                                  void *state) {
  void *scope = nullptr;
  begin_renderer_description_005d86a0(&scope, edx, state, object);
  end_renderer_description_005d86f0(&scope);
}

// Server 005D87F0.
std::uint32_t __fastcall query_renderer_object_005d87f0(void *object, void *,
                                                        void *graph) {
  using Query = std::uint32_t(__thiscall *)(void *, void *);
  const auto table = *static_cast<void ***>(graph);
  return reinterpret_cast<Query>(table[2])(graph, object);
}

// Server 005DFE10.
std::uint32_t __fastcall archive_renderer_object_005dfe10(void *object, void *,
                                                          Archive *archive) {
  std::uint32_t version = 1;
  if (!archive->transferBytes(&version, 4)) {
    return 0;
  }
  const auto mode = *reinterpret_cast<const std::uint32_t *>(
      reinterpret_cast<const std::uint8_t *>(archive) + 5);
  if (mode == 0 && version != 1) {
    return 0;
  }
  auto *const name =
      reinterpret_cast<char **>(static_cast<std::uint8_t *>(object) + 8);
  return archive->transferString(name) != 0 ? 1u : 0u;
}

// Server 005D8800.
bool __fastcall copy_renderer_object_data_005d8800(void *source, void *,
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

} // namespace nr2003::server
#else
namespace nr2003::menus {

// NR2003.exe 0x005d8c00. See docs/graphics.md.
void __fastcall initialize_renderer_object_005d8c00(void *object) {
  auto *const words = static_cast<std::uint32_t *>(object);
  words[1] = 0;
  words[2] = 0;
  *static_cast<void **>(object) = renderer_object_table_006f85f4;
}

// NR2003.exe 0x005de1c0.
void *__fastcall initialize_renderer_node_base_005de1c0(void *object) {
  initialize_renderer_object_005d8c00(object);
  auto *const words = static_cast<std::uint32_t *>(object);
  words[3] = 0;
  *static_cast<void **>(object) = renderer_node_base_table_006f8824;
  return object;
}

// Main 005DE600..005DE619, 26 bytes. Publish the node table before clearing
// count and coordinates.
__declspec(noinline) void *__fastcall
initialize_renderer_node_005de600(void *object) {
  initialize_renderer_node_base_005de1c0(object);
  auto *const words = static_cast<volatile std::uint32_t *>(object);
  words[0] = nr::platform::ptr_to_u32(renderer_node_table_006f8878);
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
  words[0] = nr::platform::ptr_to_u32(renderer_clone_table_006f88b0);
  words[0x0c / 4] = 0;
  words[0x10 / 4] = 0;
  return object;
}

// NR2003.exe 0x005d85a0. See docs/graphics.md.
void *__cdecl create_renderer_clone_node_005d85a0() {
  void *allocation = nullptr;
  if (static_cast<int>(_memAlloc(&allocation, 0x18u)) != 0 &&
      allocation != nullptr) {
    void *const node = initialize_renderer_node_005de600(allocation);
    if (node != nullptr) {
      ++*reinterpret_cast<std::uint32_t *>(static_cast<std::uint8_t *>(node) +
                                           4);
    }
    return node;
  }
  return nullptr;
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
#pragma optimize("", on)

