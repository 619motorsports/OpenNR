#include "../platform/msvc_alias.h"
#include <cstdint>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)

void __cdecl _memFree(void *);
extern "C" std::int32_t __cdecl server_bgcar_alloc_005cf7f4(void **,
                                                            std::uint32_t);
extern "C" bool __cdecl renderer_callback_release_005cfa22(void *);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:_renderer_callback_release_005cfa22=?release@PersistentObject@@SA_NPAV1@@Z")

namespace nr2003::server {

extern void *renderer_00f5d8e4;
extern std::uint8_t server_zero_state_00760000[0x84f000];

void *__cdecl create_geometry_005d81a0();
void *__cdecl create_triangle_list_005d80b0();

namespace {

enum : unsigned {
  clone_scratch_offset = 0x00f5d978u - 0x00760000u,
  clone_reverse_offset = 0x00f6d454u - 0x00760000u,
  clone_count_offset = 0x00f6d458u - 0x00760000u,
};

// Server 005DE1C0.
void __fastcall set_triangle_list_coordinates_005de1c0(void *object, void *,
                                                       const void *source,
                                                       std::uint32_t count) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  auto *&buffer = *reinterpret_cast<void **>(bytes + 0x14);
  if (buffer != nullptr) {
    _memFree(buffer);
    buffer = nullptr;
  }
  *reinterpret_cast<std::uint32_t *>(bytes + 0x10) = count;
  if (count == 0) {
    return;
  }
  const std::uint32_t byte_count = count * 4u;
  void *allocation = nullptr;
  const std::int32_t allocated =
      server_bgcar_alloc_005cf7f4(&allocation, byte_count);
  void *const destination = allocated != 0 ? allocation : nullptr;
  buffer = destination;
  std::memcpy(destination, source, byte_count);
}

// Server 005E33D0. The visitor transforms three inputs before filtering the
// packet; accepted records append three words to stock shared scratch.
void __fastcall collect_renderer_clone_coordinates_005e33d0(void *visitor,
                                                            void *,
                                                            const void *input) {
  struct PacketEntry {
    std::uint32_t index;
    std::uint32_t values[3];
  };
  struct Packet {
    PacketEntry entries[3];
    std::uint32_t output[3];
  };
  NR_ASSERT_LAYOUT_32((sizeof(Packet) == 0x3c), "");

  Packet packet{};
  const auto *const words = static_cast<const std::uint32_t *>(input);
  auto *const visitor_slots = static_cast<void **>(visitor);
  void *const filter = visitor_slots[1];
  void *const source = visitor_slots[2];

  using FetchCoord =
      void(__thiscall *)(void *, std::uint32_t, std::uint32_t *);
  using FilterPacket = std::uint8_t(__thiscall *)(void *, Packet *);

  const bool reversed =
      server_zero_state_00760000[clone_reverse_offset] != 0;
  const std::uint32_t first = reversed ? words[2] : words[0];
  const std::uint32_t second = words[1];
  const std::uint32_t third = reversed ? words[0] : words[2];

  const std::uint32_t indices[3] = {first, second, third};
  for (unsigned i = 0; i != 3; ++i) {
    packet.entries[i].index = indices[i];
    const auto table = *static_cast<void ***>(source);
    reinterpret_cast<FetchCoord>(table[7])(source, indices[i],
                                           packet.entries[i].values);
  }

  const auto filter_table = *static_cast<void ***>(filter);
  if (reinterpret_cast<FilterPacket>(filter_table[5])(filter, &packet) != 0) {
    auto &count = *reinterpret_cast<std::uint32_t *>(
        server_zero_state_00760000 + clone_count_offset);
    auto *const scratch = reinterpret_cast<std::uint32_t *>(
        server_zero_state_00760000 + clone_scratch_offset);
    scratch[count++] = packet.output[0];
    scratch[count++] = packet.output[1];
    scratch[count++] = packet.output[2];
  }
}

decltype(&collect_renderer_clone_coordinates_005e33d0)
    const renderer_clone_visitor_table_006f79b0[] = {
        collect_renderer_clone_coordinates_005e33d0,
};

// Server 005E34B0. Preserve the order of node allocation, source visitation,
// link publication, coordinate copy, and final attribute cloning.
void __fastcall copy_renderer_clone_005e34b0(void *destination, void *,
                                             void *source,
                                             std::uint32_t filter) {
  struct CloneVisitor {
    const void *table;
    std::uint32_t filter;
    void *attribute;
  };
  auto *const source_words = static_cast<void **>(source);
  auto *const dest_words = static_cast<void **>(destination);
  CloneVisitor visitor{
      renderer_clone_visitor_table_006f79b0,
      filter,
      source_words[3],
  };

  auto &count = *reinterpret_cast<std::uint32_t *>(
      server_zero_state_00760000 + clone_count_offset);
  void *const scratch = server_zero_state_00760000 + clone_scratch_offset;

  using Visit = void(__thiscall *)(void *, CloneVisitor *);
  using CloneAttr = void *(__thiscall *)(void *, std::uint32_t);

  void *previous = nullptr;
  for (void *node = source_words[4]; node != nullptr;
       node = static_cast<void **>(node)[3]) {
    void *const tri = create_triangle_list_005d80b0();
    count = 0;
    const auto table = *static_cast<void ***>(node);
    reinterpret_cast<Visit>(table[6])(node, &visitor);
    if (previous == nullptr) {
      dest_words[4] = tri;
    } else {
      static_cast<void **>(previous)[3] = tri;
    }
    set_triangle_list_coordinates_005de1c0(tri, nullptr, scratch, count);
    previous = tri;
  }

  void *const attribute = source_words[3];
  const auto attr_table = *static_cast<void ***>(attribute);
  dest_words[3] = reinterpret_cast<CloneAttr>(attr_table[6])(attribute, filter);
}

// Server 005E3540.
void *__cdecl renderer_clone_callback_005e3540(void *source,
                                               std::uint32_t argument) {
  void *const clone = create_geometry_005d81a0();
  if (clone != nullptr) {
    copy_renderer_clone_005e34b0(clone, nullptr, source, argument);
  }
  return clone;
}

// Server 005E3570.
void __cdecl renderer_release_callback_005e3570(void *object) {
  if (object != nullptr) {
    renderer_callback_release_005cfa22(object);
  }
}

} // namespace

// Server 005D4D90.
void __cdecl register_renderer_clone_005d4d90() {
  using Register =
      void(__thiscall *)(void *, void *(__cdecl *)(void *, std::uint32_t));
  const auto table = *static_cast<void ***>(renderer_00f5d8e4);
  reinterpret_cast<Register>(table[0x1f4 / 4])(
      renderer_00f5d8e4, renderer_clone_callback_005e3540);
}

// Server 005D4DB0.
void __cdecl register_renderer_release_005d4db0() {
  using Register = void(__thiscall *)(void *, void(__cdecl *)(void *));
  const auto table = *static_cast<void ***>(renderer_00f5d8e4);
  reinterpret_cast<Register>(table[0x1f8 / 4])(
      renderer_00f5d8e4, renderer_release_callback_005e3570);
}

} // namespace nr2003::server

#else

#include "main_renderer.h"
#include "menus/bff_input.h"
#include "renderer_clone.h"
#include "runtime/rts.h"

namespace nr2003::menus {

// NR2003.exe 0x005d8690. See docs/graphics.md.
void *__cdecl create_renderer_clone_005d8690() {
  void *allocation = nullptr;
  if (static_cast<int>(::_memAlloc(&allocation, 20)) != 0 &&
      allocation != nullptr) {
    auto clone = initialize_renderer_clone_005de920(allocation);
    if (clone != nullptr)
      ++*reinterpret_cast<std::uint32_t *>(static_cast<std::uint8_t *>(clone) +
                                           4);
    return clone;
  }
  return nullptr;
}

// NR2003.exe 0x005e3a30. See docs/graphics.md.
void *__cdecl renderer_clone_callback_005e3a30(void *source,
                                               std::uint32_t argument) {
  auto clone = create_renderer_clone_005d8690();
  if (clone != nullptr)
    copy_renderer_clone_005e39a0(clone, nullptr, source, argument);
  return clone;
}

// NR2003.exe 0x005e3a60. See docs/graphics.md.
void __cdecl renderer_release_callback_005e3a60(void *object) {
  if (object != nullptr)
    ::PersistentObject::release(static_cast<::PersistentObject *>(object));
}

// NR2003.exe 0x005d5280. See docs/graphics.md.
void __cdecl register_renderer_clone_005d5280() {
  using Register =
      void(__thiscall *)(void *, void *(__cdecl *)(void *, std::uint32_t));
  const auto table = *static_cast<void ***>(renderer_00f5e874);
  reinterpret_cast<Register>(table[0x1f4 / 4])(
      renderer_00f5e874, renderer_clone_callback_005e3a30);
}

// NR2003.exe 0x005d52a0. See docs/graphics.md.
void __cdecl register_renderer_release_005d52a0() {
  using Register = void(__thiscall *)(void *, void(__cdecl *)(void *));
  const auto table = *static_cast<void ***>(renderer_00f5e874);
  reinterpret_cast<Register>(table[0x1f8 / 4])(
      renderer_00f5e874, renderer_release_callback_005e3a60);
}

} // namespace nr2003::menus

#endif
