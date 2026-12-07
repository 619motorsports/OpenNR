#include "../platform/msvc_alias.h"
#include "rendserv_descriptor_registry.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>

namespace nr::graphics {

extern "C" void __cdecl rendserv_noop_10004e10();
extern "C" std::uint8_t __fastcall rendserv_perspective_true_10004cd0(void*, void*);
extern "C" void __fastcall rendserv_control_retain_secondary_10014280(void*);
extern "C" bool __fastcall rendserv_control_release_secondary_10014290(void*);

namespace {

using Word = std::uint32_t;
using Table = const void* const*;

struct AppNodeDescriptor {
    std::byte prefix[0x3c];
    Word key_id;
    const void* key;
    Word key_size;
    void* child;
};

struct CompiledAppNode {
    RendservRefCounted ref;
    Table volatile archive;
    Word flags;
    Word bounds[6];
    std::uint8_t bounds_valid;
    std::byte padding[3];
    Word key_id;
    void* key;
    Word key_size;
    RendservRefCounted* child;
};

NR_ASSERT_LAYOUT_32((sizeof(AppNodeDescriptor) == 0x4c && offsetof(AppNodeDescriptor, key_id) == 0x3c &&
              offsetof(AppNodeDescriptor, key) == 0x40 && offsetof(AppNodeDescriptor, key_size) == 0x44 &&
              offsetof(AppNodeDescriptor, child) == 0x48), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledAppNode) == 0x3c && offsetof(CompiledAppNode, archive) == 8 &&
              offsetof(CompiledAppNode, flags) == 0x0c && offsetof(CompiledAppNode, bounds) == 0x10 &&
              offsetof(CompiledAppNode, bounds_valid) == 0x28 && offsetof(CompiledAppNode, key_id) == 0x2c &&
              offsetof(CompiledAppNode, key) == 0x30 && offsetof(CompiledAppNode, key_size) == 0x34 &&
              offsetof(CompiledAppNode, child) == 0x38), "");

extern const void* const app_node_tables_10034e38[14];
RendservDescriptorRegistration app_node_registration_10042ab8;

template<class T>
T read_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}

void* allocate(Word size) {
    void* storage = nullptr;
    return static_cast<int>(::_memAlloc(&storage, size)) != 0 ? storage : nullptr;
}

CompiledAppNode* initialize_10013e30(CompiledAppNode* node) {
    node->ref.references = 1;
    node->archive = rendserv_control_table_10034a70;
    node->flags = 0;
    for (auto& word : node->bounds) word = 0;
    node->bounds_valid = 0;
    node->key_id = 0xffffffffu;
    node->key = nullptr;
    node->key_size = 0;
    node->child = nullptr;
    node->ref.table = app_node_tables_10034e38 + 2;
    node->archive = app_node_tables_10034e38;
    return node;
}

void destroy_10013e80(CompiledAppNode* node) {
    auto* const key = node->key;
    node->ref.table = app_node_tables_10034e38 + 2;
    node->archive = app_node_tables_10034e38;
    if (key) {
        ::_memFree(key);
        node->key = nullptr;
    }
    rendserv_ref_release_10005260(node->child);
    node->child = nullptr;
    node->ref.table = rendserv_control_table_10034a00;
}

CompiledAppNode* __fastcall delete_100146d0(CompiledAppNode* node, void*, Word flags) {
    destroy_10013e80(node);
    if (flags & 1u) ::_memFree(node);
    return node;
}

const char* __fastcall name_10014670() { return "CompiledAppNode"; }

RendservRefCounted* __fastcall finalize_1000f3b0(CompiledAppNode* node) {
    if (auto* const child = node->child) {
        using Finalize = RendservRefCounted* (__thiscall*)(RendservRefCounted*);
        node->child = reinterpret_cast<Finalize>(const_cast<void*>(child->table[2]))(child);
        if (!node->child) {
            rendserv_ref_release_10005260(&node->ref);
            return nullptr;
        }
    }
    return &node->ref;
}

template<unsigned Slot>
void __fastcall forward_draw(CompiledAppNode* node) {
    if (auto* const child = node->child) {
        using Draw = void (__thiscall*)(RendservRefCounted*);
        reinterpret_cast<Draw>(const_cast<void*>(child->table[Slot]))(child);
    }
}

void __fastcall forward_setup_10014680(CompiledAppNode* node, void*, Word argument) {
    if (auto* const child = node->child) {
        using Setup = void (__thiscall*)(RendservRefCounted*, Word);
        reinterpret_cast<Setup>(const_cast<void*>(child->table[7]))(child, argument);
    }
}

void __fastcall noop_10013fa0(CompiledAppNode*) {}

const void* const app_node_tables_10034e38[14]{
    reinterpret_cast<const void*>(rendserv_control_retain_secondary_10014280),
    reinterpret_cast<const void*>(rendserv_control_release_secondary_10014290),
    reinterpret_cast<const void*>(name_10014670),
    reinterpret_cast<const void*>(delete_100146d0),
    reinterpret_cast<const void*>(finalize_1000f3b0),
    reinterpret_cast<const void*>(forward_draw<3>),
    reinterpret_cast<const void*>(forward_draw<4>),
    reinterpret_cast<const void*>(forward_draw<5>),
    reinterpret_cast<const void*>(forward_draw<6>),
    reinterpret_cast<const void*>(forward_setup_10014680),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_perspective_true_10004cd0),
    reinterpret_cast<const void*>(noop_10013fa0),
};

RendservRefCounted* __cdecl compile_app_node_10013ed0(void* descriptor) {
    auto* const storage = allocate(sizeof(CompiledAppNode));
    if (!storage) return nullptr;
    auto* const node = initialize_10013e30(::new (storage) CompiledAppNode);

    if (read_field<void*>(descriptor, offsetof(AppNodeDescriptor, child))) {
        const auto key_size = read_field<Word>(descriptor, offsetof(AppNodeDescriptor, key_size));
        node->key_id = read_field<Word>(descriptor, offsetof(AppNodeDescriptor, key_id));
        if (key_size && read_field<const void*>(descriptor, offsetof(AppNodeDescriptor, key))) {
            node->key_size = key_size;
            node->key = allocate(key_size);
            if (node->key) {
                const auto* const key = read_field<const void*>(descriptor, offsetof(AppNodeDescriptor, key));
                std::memcpy(node->key, key, node->key_size);
            }
        }

        node->child = rendserv_compile_descriptor_10005130(
            read_field<void*>(descriptor, offsetof(AppNodeDescriptor, child)));
        if (node->child) {
            node->flags |= read_field<Word>(node->child, offsetof(CompiledAppNode, flags));
            return &node->ref;
        }
    }
    rendserv_ref_release_10005260(&node->ref);
    return nullptr;
}

} // namespace

extern "C" void __cdecl rendserv_register_app_node_descriptor_100103a0() {
    rendserv_register_descriptor(&app_node_registration_10042ab8, "AppNodeDescriptor", compile_app_node_10013ed0);
}

} // namespace nr::graphics
