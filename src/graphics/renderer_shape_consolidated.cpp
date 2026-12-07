#include "../platform/msvc_alias.h"
#include "renderer_shape.h"

// === src/graphics/renderer_shape_lifetime.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x005d8d80. See docs/graphics.md.
void* __fastcall initialize_child_node_005d8d80(void* object) {
    initialize_renderer_object_005d8c00(object);
    *static_cast<void**>(object) = child_node_table_006f860c;
    return object;
}

// NR2003.exe 0x005d8d90. See docs/graphics.md.
void __fastcall dispose_child_node_005d8d90(void* object) {
    *static_cast<void**>(object) = child_node_table_006f860c;
    dispose_renderer_object_005d8c20(object);
}

// NR2003.exe 0x005e3b40. See docs/graphics.md.
void* __fastcall destroy_child_node_005e3b40(void* object, void*, std::uint32_t flags) {
    dispose_child_node_005d8d90(object);
    if ((flags & 1u) != 0 && object != nullptr) {
        _memFree(object);
    }
    return object;
}

// NR2003.exe 0x005df580. See docs/graphics.md.
void* __fastcall initialize_shape_descriptor_005df580(void* object) {
    initialize_child_node_005d8d80(object);
    auto* const shape = static_cast<RendererShapeDescriptor*>(object);
    shape->base.table = shape_descriptor_table_006f8900;
    shape->first_object = nullptr;
    shape->second_object = nullptr;
    return object;
}

// NR2003.exe 0x005df5a0. See docs/graphics.md.
void __fastcall dispose_shape_descriptor_005df5a0(void* object) {
    auto* const shape = static_cast<RendererShapeDescriptor*>(object);
    auto* const first = static_cast<PersistentObject*>(shape->first_object);
    shape->base.table = shape_descriptor_table_006f8900;
    PersistentObject::release(first);
    PersistentObject::release(static_cast<PersistentObject*>(shape->second_object));
    shape->first_object = nullptr;
    shape->second_object = nullptr;
    dispose_child_node_005d8d90(object);
}

// NR2003.exe 0x005e43f0. See docs/graphics.md.
void* __fastcall destroy_shape_descriptor_005e43f0(void* object, void*, std::uint32_t flags) {
    dispose_shape_descriptor_005df5a0(object);
    if ((flags & 1u) != 0 && object != nullptr) {
        _memFree(object);
    }
    return object;
}

// NR2003.exe 0x005d87f0. See docs/graphics.md.
void* __cdecl create_shape_descriptor_005d87f0() {
    void* allocation = nullptr;
    if (static_cast<int>(_memAlloc(&allocation, 0x14u)) != 0 && allocation != nullptr) {
        auto* const shape = initialize_shape_descriptor_005df580(allocation);
        if (shape != nullptr) {
            ++*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(shape) + 4);
        }
        return shape;
    }
    return nullptr;
}

}

// === src/graphics/renderer_shape_access.cpp ===
namespace nr2003::menus {

static const char child_node_name_text_00754ec4[] = "ChildNodeDescriptor";
static const char shape_descriptor_name_text_00755174[] = "ShapeDescriptor";

// NR2003.exe 005E3B30 returns the string at 00754EC4.
const char *__fastcall child_node_name_005e3b30(void *) {
  return child_node_name_text_00754ec4;
}

// NR2003.exe 005E43E0 returns the string at 00755174.
const char *__fastcall shape_descriptor_name_005e43e0(void *) {
  return shape_descriptor_name_text_00755174;
}

} // namespace nr2003::menus

// === src/graphics/renderer_shape_archive.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x005e0360. See docs/graphics.md.
std::uint32_t __fastcall archive_child_node_005e0360(void* object, void* edx, Archive* archive) {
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
    return 1;
}

// NR2003.exe 0x005e2fb0. See docs/graphics.md.
std::uint32_t __fastcall archive_shape_descriptor_005e2fb0(void* object, void* edx, Archive* archive) {
    if (archive_child_node_005e0360(object, edx, archive) != 1) {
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
    auto* const shape = static_cast<RendererShapeDescriptor*>(object);
    if (!archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(&shape->first_object))) {
        return 0;
    }
    return archive->transferPersistentObject(reinterpret_cast<PersistentObject**>(&shape->second_object)) != 0 ? 1u : 0u;
}

}

// === src/graphics/renderer_shape_graph.cpp ===
namespace nr2003::menus {

// NR2003.exe 0x005df630. See docs/graphics.md.
void __fastcall describe_shape_descriptor_005df630(void* object, void* edx, void* context) {
    void* scope = nullptr;
    begin_renderer_description_005d8b90(&scope, edx, context, object);
    const auto* const shape = static_cast<const RendererShapeDescriptor*>(object);
    using DescribeChild = void(__thiscall*)(void*, void*);
    if (shape->first_object != nullptr) {
        const auto table = *static_cast<void***>(shape->first_object);
        reinterpret_cast<DescribeChild>(table[3])(shape->first_object, context);
    }
    if (shape->second_object != nullptr) {
        const auto table = *static_cast<void***>(shape->second_object);
        reinterpret_cast<DescribeChild>(table[3])(shape->second_object, context);
    }
    end_renderer_description_005d8be0(&scope);
}

// Main 005DF670..005DF6A6, 55 bytes. Keep both callback result words and the outgoing EDX chain.
#pragma optimize("", off)
__declspec(noinline) std::uint32_t __fastcall query_shape_descriptor_005df670(
    void* object, void* inherited_edx, void* context) {
    using Query = std::uint64_t (__fastcall*)(void*, void*, void*);
    union QueryPacket {
        std::uint64_t registers;
        struct { std::uint32_t eax, edx; } words;
    };
    auto* const graph = context;
    auto* const input = static_cast<volatile std::uint32_t*>(object);
    const auto graph_table = *static_cast<volatile std::uint32_t*>(graph);
    const auto query_graph = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(graph_table)[2]);
    QueryPacket packet;
    packet.registers = query_graph(graph, inherited_edx, object);
    auto result = packet.words.eax;
    auto live_edx = packet.words.edx;
    for (std::uint32_t index = 0; result == 0 && index != 2; ++index) {
        const auto child = input[0x0c / 4 + index];
        if (child != 0) {
            const auto table = *reinterpret_cast<volatile std::uint32_t*>(child);
            const auto query = reinterpret_cast<Query>(reinterpret_cast<volatile std::uint32_t*>(table)[4]);
            const auto argument_edx = (index & 1) == 0 ? table : live_edx;
            packet.registers = query(reinterpret_cast<void*>(child), reinterpret_cast<void*>(argument_edx), graph);
            result = packet.words.eax;
            live_edx = packet.words.edx;
        }
    }
    // shortcut: EDX depends on this compiler tail.
    // Recheck the maps after compiler or flag changes.
    packet.words.eax = result;
    packet.words.edx = live_edx;
    return static_cast<std::uint32_t>(*static_cast<volatile std::uint64_t*>(&packet.registers));
}
#pragma optimize("", on)

// NR2003.exe 0x005df6b0. See docs/graphics.md.
void* __fastcall copy_shape_descriptor_graph_005df6b0(void* object, void*, void* graph) {
    using Lookup = void*(__thiscall*)(void*, void*);
    using Insert = void(__thiscall*)(void*, void*, void*);
    const auto lookup_table = *static_cast<void***>(graph);
    if (void* const existing = reinterpret_cast<Lookup>(lookup_table[3])(graph, object)) {
        return existing;
    }
    void* const copy = create_shape_descriptor_005d87f0();
    if (copy == nullptr) {
        return nullptr;
    }
    if (!copy_shape_descriptor_data_005df5d0(object, nullptr, copy, graph)) {
        PersistentObject::release(static_cast<PersistentObject*>(copy));
        return nullptr;
    }
    const auto insert_table = *static_cast<void***>(graph);
    reinterpret_cast<Insert>(insert_table[2])(graph, object, copy);
    return copy;
}

// NR2003.exe 0x005df5d0. See docs/graphics.md.
bool __fastcall copy_shape_descriptor_data_005df5d0(void* source, void* edx, void* destination, void* graph) {
    bool ok = copy_renderer_object_data_005d8cf0(source, edx, destination, graph);
    if (!ok) {
        return false;
    }
    const auto* const input = static_cast<const RendererShapeDescriptor*>(source);
    auto* const output = static_cast<RendererShapeDescriptor*>(destination);
    using CloneChild = void*(__thiscall*)(void*, void*);
    if (input->first_object != nullptr) {
        const auto table = *static_cast<void***>(input->first_object);
        output->first_object = reinterpret_cast<CloneChild>(table[5])(input->first_object, graph);
        if (output->first_object == nullptr) {
            ok = false;
        }
    }
    if (input->second_object != nullptr && ok) {
        const auto table = *static_cast<void***>(input->second_object);
        output->second_object = reinterpret_cast<CloneChild>(table[5])(input->second_object, graph);
        if (output->second_object == nullptr) {
            ok = false;
        }
    }
    return ok;
}

}
#pragma optimize("", on)

// === src/graphics/renderer_shape_tables.cpp ===
namespace nr2003::menus {

// Original table order. See docs/graphics.md.
void* child_node_table_006f860c[6] = {
    reinterpret_cast<void*>(archive_child_node_005e0360),
    reinterpret_cast<void*>(child_node_name_005e3b30),
    reinterpret_cast<void*>(destroy_child_node_005e3b40),
    reinterpret_cast<void*>(describe_renderer_object_005d8cc0),
    reinterpret_cast<void*>(query_renderer_object_005d8ce0),
    reinterpret_cast<void*>(pure_call_006c4ac0)
};
void* shape_descriptor_table_006f8900[6] = {
    reinterpret_cast<void*>(archive_shape_descriptor_005e2fb0),
    reinterpret_cast<void*>(shape_descriptor_name_005e43e0),
    reinterpret_cast<void*>(destroy_shape_descriptor_005e43f0),
    reinterpret_cast<void*>(describe_shape_descriptor_005df630),
    reinterpret_cast<void*>(query_shape_descriptor_005df670),
    reinterpret_cast<void*>(copy_shape_descriptor_graph_005df6b0)
};

NR_ASSERT_LAYOUT_32((sizeof(child_node_table_006f860c) == 24), "");
NR_ASSERT_LAYOUT_32((sizeof(shape_descriptor_table_006f8900) == 24), "");

}
