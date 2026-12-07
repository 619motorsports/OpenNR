#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "renderer_clone_methods.h"
#include <intrin.h>
#include "renderer_clone.h"
#include "runtime/rts.h"
#include "core/crt_startup.h"

// === src/graphics/renderer_clone_copy.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x006f89b0 contains one visitor method.
static void* renderer_clone_visitor_table_006f89b0[1] = {
    reinterpret_cast<void*>(collect_renderer_clone_coordinates_005e38c0)
};

// NR2003.exe 0x005e38c0. See docs/graphics.md.
void __fastcall collect_renderer_clone_coordinates_005e38c0(void* visitor, void*, const void* input) {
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
    const auto* const words = static_cast<const std::uint32_t*>(input);
    auto* const visitor_slots = static_cast<void**>(visitor);
    void* const filter = visitor_slots[1];
    void* const source = visitor_slots[2];

    using FetchCoord = void(__thiscall*)(void*, std::uint32_t, std::uint32_t*);
    using FilterPacket = std::uint8_t(__thiscall*)(void*, Packet*);

    const bool reversed = renderer_clone_reverse_00f6e3e4 != 0;
    const std::uint32_t indices[3] = {
        reversed ? words[2] : words[0],
        words[1],
        reversed ? words[0] : words[2],
    };

    for (unsigned i = 0; i != 3; ++i) {
        packet.entries[i].index = indices[i];
        const auto table = *static_cast<void***>(source);
        reinterpret_cast<FetchCoord>(table[7])(source, indices[i], packet.entries[i].values);
    }

    const auto filter_table = *static_cast<void***>(filter);
    if (reinterpret_cast<FilterPacket>(filter_table[5])(filter, &packet) != 0) {
        std::uint32_t count = renderer_clone_count_00f6e3e8;
        auto* const scratch = &renderer_clone_scratch_00f5e908;
        scratch[count++] = packet.output[0];
        scratch[count++] = packet.output[1];
        scratch[count++] = packet.output[2];
        renderer_clone_count_00f6e3e8 = count;
    }
}

// NR2003.exe 0x005e39a0. See docs/graphics.md.
void __fastcall copy_renderer_clone_005e39a0(void* destination, void*, void* source, std::uint32_t filter) {
    struct CloneVisitor {
        const void* table;
        std::uint32_t filter;
        void* attribute;
    };
    auto* const source_words = static_cast<void**>(source);
    auto* const dest_words = static_cast<void**>(destination);
    CloneVisitor visitor{
        renderer_clone_visitor_table_006f89b0,
        filter,
        source_words[3],
    };

    using Visit = void(__thiscall*)(void*, CloneVisitor*);
    using CloneAttr = void*(__thiscall*)(void*, std::uint32_t);

    void* previous = nullptr;
    for (void* node = source_words[4]; node != nullptr; node = static_cast<void**>(node)[3]) {
        void* const tri = create_renderer_clone_node_005d85a0();
        renderer_clone_count_00f6e3e8 = 0;
        const auto table = *static_cast<void***>(node);
        reinterpret_cast<Visit>(table[6])(node, &visitor);
        if (previous == nullptr) {
            dest_words[4] = tri;
        } else {
            static_cast<void**>(previous)[3] = tri;
        }
        set_renderer_clone_coordinates_005de6b0(
            tri, nullptr, &renderer_clone_scratch_00f5e908, renderer_clone_count_00f6e3e8);
        previous = tri;
    }

    void* const attribute = source_words[3];
    const auto attr_table = *static_cast<void***>(attribute);
    dest_words[3] = reinterpret_cast<CloneAttr>(attr_table[6])(attribute, filter);
}

}

// === src/graphics/renderer_clone_lifetime.cpp ===
namespace nr2003::menus {

using nr2003::core::crt_message_exit_006c6708;

static const char renderer_object_name_text_00754eb4[] = "NodeDescriptor";
static const char renderer_node_base_name_text_007550c4[] =
    "PrimitiveGeometryDescriptor";
static const char renderer_node_name_text_00755108[] = "TriListDescriptor";
static const char renderer_clone_name_text_00755134[] = "GeometryDescriptor";

// NR2003.exe 0x005d8c20.
void __fastcall dispose_renderer_object_005d8c20(void *object) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  auto *&name = *reinterpret_cast<void **>(bytes + 8);
  *static_cast<void **>(object) = renderer_object_table_006f85f4;
  if (name != nullptr) {
    _memFree(name);
  }
  name = nullptr;
  *static_cast<void **>(object) = persistent_object_table_006e97e4;
}

// NR2003.exe 0x005de210.
void __fastcall dispose_renderer_node_base_005de210(void *object) {
  auto *const bytes = static_cast<std::uint8_t *>(object);
  auto *&next = *reinterpret_cast<PersistentObject **>(bytes + 0x0c);
  *static_cast<void **>(object) = renderer_node_base_table_006f8824;
  PersistentObject::release(next);
  next = nullptr;
  dispose_renderer_object_005d8c20(object);
}

// Main 005DE620..005DE64E, 47 bytes. Clear coordinates before the count and
// base cleanup.
__declspec(noinline) void __fastcall
dispose_renderer_node_005de620(void *object) {
  auto *const words = static_cast<volatile std::uint32_t *>(object);
  const auto coordinates = words[0x14 / 4];
  words[0] = nr::platform::ptr_to_u32(renderer_node_table_006f8878);
  if (coordinates != 0)
    _memFree(reinterpret_cast<void *>(coordinates));
  words[0x14 / 4] = 0;
  words[0x10 / 4] = 0;
  dispose_renderer_node_base_005de210(object);
}

// Main 005DE940..005DE96D, 46 bytes. The second reference read follows the
// first release.
__declspec(noinline) void __fastcall
dispose_renderer_clone_005de940(void *object) {
  auto *const words = static_cast<volatile std::uint32_t *>(object);
  auto *const first = reinterpret_cast<PersistentObject *>(words[0x0c / 4]);
  words[0] = nr::platform::ptr_to_u32(renderer_clone_table_006f88b0);
  PersistentObject::release(first);
  PersistentObject::release(
      reinterpret_cast<PersistentObject *>(words[0x10 / 4]));
  words[0x0c / 4] = 0;
  words[0x10 / 4] = 0;
  dispose_renderer_object_005d8c20(object);
}
#pragma optimize("", on)

// NR2003.exe 0x005e3b00. See docs/graphics.md.
void *__fastcall destroy_renderer_object_005e3b00(void *object, void *,
                                                  std::uint32_t flags) {
  dispose_renderer_object_005d8c20(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

// NR2003.exe 0x005e41f0. See docs/graphics.md.
void *__fastcall destroy_renderer_node_base_005e41f0(void *object, void *,
                                                     std::uint32_t flags) {
  dispose_renderer_node_base_005de210(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

// NR2003.exe 0x005e42b0. See docs/graphics.md.
void *__fastcall destroy_renderer_node_005e42b0(void *object, void *,
                                                std::uint32_t flags) {
  dispose_renderer_node_005de620(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

// NR2003.exe 0x005e4330. See docs/graphics.md.
void *__fastcall destroy_renderer_clone_005e4330(void *object, void *,
                                                 std::uint32_t flags) {
  dispose_renderer_clone_005de940(object);
  if ((flags & 1u) != 0 && object != nullptr) {
    _memFree(object);
  }
  return object;
}

// NR2003.exe 0x005e3af0. See docs/graphics.md.
const char *__fastcall renderer_object_name_005e3af0(void *) {
  return renderer_object_name_text_00754eb4;
}

// NR2003.exe 0x005e41e0. See docs/graphics.md.
const char *__fastcall renderer_node_base_name_005e41e0(void *) {
  return renderer_node_base_name_text_007550c4;
}

// NR2003.exe 0x005e42a0. See docs/graphics.md.
const char *__fastcall renderer_node_name_005e42a0(void *) {
  return renderer_node_name_text_00755108;
}

// NR2003.exe 0x005e4320. See docs/graphics.md.
const char *__fastcall renderer_clone_name_005e4320(void *) {
  return renderer_clone_name_text_00755134;
}

// NR2003.exe 0x005e41d0. See docs/graphics.md.
void __fastcall renderer_node_base_visit_005e41d0(void *, void *, void *) {}

// NR2003.exe 0x006c4ac0. See docs/graphics.md.
void __cdecl pure_call_006c4ac0() { crt_message_exit_006c6708(0x19); }

} // namespace nr2003::menus

// === src/graphics/renderer_clone_archive.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x005e0300. See docs/graphics.md.
std::uint32_t __fastcall archive_renderer_object_005e0300(void* object, void*, Archive* archive) {
    std::uint32_t version = 1;
    if (!archive->transferBytes(&version, 4)) {
        return 0;
    }
    const auto mode = *reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(archive) + 5);
    if (mode == 0 && version != 1) {
        return 0;
    }
    auto* const name = reinterpret_cast<char**>(static_cast<std::uint8_t*>(object) + 8);
    return archive->transferString(name) != 0 ? 1u : 0u;
}

// NR2003.exe 0x005e25f0. See docs/graphics.md.
std::uint32_t __fastcall archive_renderer_node_base_005e25f0(void* object, void* edx, Archive* archive) {
    if (archive_renderer_object_005e0300(object, edx, archive) != 1) {
        return 0;
    }
    std::uint32_t version = 1;
    if (!archive->transferBytes(&version, 4)) {
        return 0;
    }
    const auto mode = *reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(archive) + 5);
    if (mode == 0 && version != 1) {
        return 0;
    }
    auto* const next = reinterpret_cast<PersistentObject**>(static_cast<std::uint8_t*>(object) + 0x0c);
    return archive->transferPersistentObject(next) != 0 ? 1u : 0u;
}

// NR2003.exe 0x005e27a0. See docs/graphics.md.
std::uint32_t __fastcall archive_renderer_node_005e27a0(void* object, void* edx, Archive* archive) {
    if (archive_renderer_node_base_005e25f0(object, edx, archive) != 1) {
        return 0;
    }
    std::uint32_t version = 1;
    if (!archive->transferBytes(&version, 4)) {
        return 0;
    }
    const auto mode = *reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(archive) + 5);
    if (mode == 0 && version != 1) {
        return 0;
    }
    auto* const count = reinterpret_cast<std::int32_t*>(static_cast<std::uint8_t*>(object) + 0x10);
    if (!archive->transferBytes(count, 4)) {
        return 0;
    }
    if (*count > 0x4098) {
        return 0;
    }
    auto* const coordinates = reinterpret_cast<void**>(static_cast<std::uint8_t*>(object) + 0x14);
    return archive->transferPointer(coordinates, static_cast<std::uint32_t>(*count) * 4u) != 0 ? 1u : 0u;
}

// NR2003.exe 0x005e2960. See docs/graphics.md.
std::uint32_t __fastcall archive_renderer_clone_005e2960(void* object, void* edx, Archive* archive) {
    if (archive_renderer_object_005e0300(object, edx, archive) != 1) {
        return 0;
    }
    std::uint32_t version = 1;
    if (!archive->transferBytes(&version, 4)) {
        return 0;
    }
    const auto mode = *reinterpret_cast<const std::uint32_t*>(
        reinterpret_cast<const std::uint8_t*>(archive) + 5);
    if (mode == 0 && version != 1) {
        return 0;
    }
    auto* const first = reinterpret_cast<PersistentObject**>(static_cast<std::uint8_t*>(object) + 0x0c);
    if (!archive->transferPersistentObject(first)) {
        return 0;
    }
    auto* const second = reinterpret_cast<PersistentObject**>(static_cast<std::uint8_t*>(object) + 0x10);
    return archive->transferPersistentObject(second) != 0 ? 1u : 0u;
}

}

// === src/graphics/renderer_clone_tables.cpp ===
namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* renderer_object_table_006f85f4[6] = {
    reinterpret_cast<void*>(archive_renderer_object_005e0300),
    reinterpret_cast<void*>(renderer_object_name_005e3af0),
    reinterpret_cast<void*>(destroy_renderer_object_005e3b00),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0)
};
void* renderer_node_base_table_006f8824[7] = {
    reinterpret_cast<void*>(archive_renderer_node_base_005e25f0),
    reinterpret_cast<void*>(renderer_node_base_name_005e41e0),
    reinterpret_cast<void*>(destroy_renderer_node_base_005e41f0),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0),
    reinterpret_cast<void*>(renderer_node_base_visit_005e41d0)
};
void* renderer_node_table_006f8878[7] = {
    reinterpret_cast<void*>(archive_renderer_node_005e27a0),
    reinterpret_cast<void*>(renderer_node_name_005e42a0),
    reinterpret_cast<void*>(destroy_renderer_node_005e42b0),
    reinterpret_cast<void*>(describe_renderer_node_005de790),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(copy_renderer_node_graph_005de7d0),
    reinterpret_cast<void*>(visit_renderer_node_005de650)
};
void* renderer_clone_table_006f88b0[6] = {
    reinterpret_cast<void*>(archive_renderer_clone_005e2960),
    reinterpret_cast<void*>(renderer_clone_name_005e4320),
    reinterpret_cast<void*>(destroy_renderer_clone_005e4330),
    reinterpret_cast<void*>(describe_renderer_clone_005de9d0),
    reinterpret_cast<void*>(query_renderer_clone_005dea20),
    reinterpret_cast<void*>(copy_renderer_clone_graph_005dea70)
};

NR_ASSERT_LAYOUT_32((sizeof(renderer_object_table_006f85f4) == 24), "");
NR_ASSERT_LAYOUT_32((sizeof(renderer_node_base_table_006f8824) == 28), "");
NR_ASSERT_LAYOUT_32((sizeof(renderer_node_table_006f8878) == 28), "");
NR_ASSERT_LAYOUT_32((sizeof(renderer_clone_table_006f88b0) == 24), "");

}
