#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>
#include <new>

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;

extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];
Byte __cdecl release_node_100073d0(void*);
void __fastcall retain_node_archive_1004a690(Byte*);
Byte __fastcall release_node_archive_1004a6a0(Byte*);
Byte __fastcall default_true_10005ef0(void*);
void __fastcall default_three_words_1001d570(void*, void*, Word, Word, Word);
void __fastcall default_two_words_10033440(void*, void*, Word, Word);
void* __cdecl acquire_dxg_resource_reader_10007060(void*, Word, Word);

namespace {
using MethodTable = const void* const*;
using AppCallback = void (__cdecl*)(const void*, Word);

struct AppNodeDescriptor {
    std::byte prefix[0x3c];
    std::int32_t callback;
    const void* payload;
    Word payload_size;
    void* child;
};

struct CompiledAppNode {
    MethodTable volatile methods;
    volatile Word references;
    MethodTable volatile archive;
    volatile Word flags;
    volatile Word bounds[6];
    volatile Byte bounds_valid;
    std::byte padding[3];
    volatile std::int32_t callback;
    void* volatile payload;
    volatile Word payload_size;
    void* volatile child;
};

NR_ASSERT_LAYOUT_32((sizeof(AppNodeDescriptor) == 0x4c && offsetof(AppNodeDescriptor, callback) == 0x3c &&
              offsetof(AppNodeDescriptor, payload) == 0x40 && offsetof(AppNodeDescriptor, payload_size) == 0x44 &&
              offsetof(AppNodeDescriptor, child) == 0x48), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledAppNode) == 0x3c && offsetof(CompiledAppNode, references) == 4 &&
              offsetof(CompiledAppNode, archive) == 8 && offsetof(CompiledAppNode, flags) == 0x0c &&
              offsetof(CompiledAppNode, bounds) == 0x10 && offsetof(CompiledAppNode, bounds_valid) == 0x28 &&
              offsetof(CompiledAppNode, callback) == 0x2c && offsetof(CompiledAppNode, payload) == 0x30 &&
              offsetof(CompiledAppNode, payload_size) == 0x34 && offsetof(CompiledAppNode, child) == 0x38), "");

struct AppNodeTables {
    const void* archive[2];
    const void* methods[18];
};
NR_ASSERT_LAYOUT_32((offsetof(AppNodeTables, methods) == 8 && sizeof(AppNodeTables) == 0x50), "");
extern const AppNodeTables app_node_tables;

AppCallback volatile app_callbacks[16];
char compiled_app_node_name[] = "CompiledAppNode";

template<class T>
T read_field(const void* object, std::size_t offset) {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}

template<unsigned Slot, class Result = void, class... Args>
Result call_child(void* child, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    const auto table = read_field<MethodTable>(child, 0);
    return reinterpret_cast<Method>(const_cast<void*>(table[Slot]))(child, args...);
}

void install_app_node_tables(CompiledAppNode* node) {
    node->methods = app_node_tables.methods;
    node->archive = app_node_tables.archive;
}

CompiledAppNode* initialize_app_node(CompiledAppNode* node) {
    node->references = 1;
    node->archive = dxg_abstract_archive_table_10097730;
    node->flags = 0;
    for (auto& coordinate : node->bounds) coordinate = 0;
    node->bounds_valid = 0;
    node->callback = -1;
    node->payload = nullptr;
    node->payload_size = 0;
    node->child = nullptr;
    install_app_node_tables(node);
    return node;
}

void destroy_app_node(CompiledAppNode* node) {
    auto* const payload = node->payload;
    install_app_node_tables(node);
    if (payload) {
        ::_memFree(payload);
        node->payload = nullptr;
    }
    release_node_100073d0(node->child);
    node->child = nullptr;
    node->methods = dxg_compiled_root_table_10097670;
}

const char* __fastcall app_node_name(void*) { return compiled_app_node_name; }

CompiledAppNode* __fastcall delete_app_node(CompiledAppNode* node, void*, Word flags) {
    destroy_app_node(node);
    if ((flags & 1u) && node) ::_memFree(node);
    return node;
}

CompiledAppNode* __fastcall finalize_app_node(CompiledAppNode* node) {
    if (auto* child = node->child) {
        child = call_child<2, void*>(child);
        node->child = child;
        if (!child) {
            release_node_100073d0(node);
            return nullptr;
        }
    }
    return node;
}

template<unsigned Slot>
void __fastcall forward_app_node(CompiledAppNode* node) {
    if (auto* const child = node->child) call_child<Slot>(child);
}

Byte __fastcall draw_app_node(CompiledAppNode* node) {
    auto* const child = node->child;
    return child ? call_child<5, Byte>(child) : Byte{0};
}

void __fastcall forward_app_argument(CompiledAppNode* node, void*, Word argument) {
    if (auto* const child = node->child) call_child<9>(child, argument);
}

// Forward the three stack words unchanged, including any float bit pattern.
void __fastcall forward_app_bounds(CompiledAppNode* node, void*, Word first, Word second, Word third) {
    if (auto* const child = node->child) call_child<11>(child, first, second, third);
}

Byte __fastcall test_app_node(CompiledAppNode* node) {
    auto* const child = node->child;
    return child ? call_child<16, Byte>(child) : Byte{1};
}

void dispatch_app_callback(std::int32_t index, const void* payload, Word size) {
    if (index < 0 || index >= 16) return;
    if (auto callback = app_callbacks[index]) callback(payload, size);
}

void __fastcall deliver_app_payload(CompiledAppNode* node) {
    const auto size = node->payload_size;
    const auto* const payload = node->payload;
    const auto index = node->callback;
    dispatch_app_callback(index, payload, size);
    forward_app_node<17>(node);
}

#define DXG_METHOD(method) reinterpret_cast<const void*>(method)
const AppNodeTables app_node_tables{
    {DXG_METHOD(retain_node_archive_1004a690), DXG_METHOD(release_node_archive_1004a6a0)},
    {DXG_METHOD(app_node_name), DXG_METHOD(delete_app_node), DXG_METHOD(finalize_app_node),
     DXG_METHOD(forward_app_node<3>), DXG_METHOD(forward_app_node<4>), DXG_METHOD(draw_app_node),
     DXG_METHOD(forward_app_node<6>), DXG_METHOD(forward_app_node<7>), DXG_METHOD(forward_app_node<8>),
     DXG_METHOD(forward_app_argument), DXG_METHOD(default_true_10005ef0), DXG_METHOD(forward_app_bounds),
     DXG_METHOD(default_three_words_1001d570), DXG_METHOD(default_two_words_10033440),
     DXG_METHOD(forward_app_node<14>), DXG_METHOD(forward_app_node<15>), DXG_METHOD(test_app_node),
     DXG_METHOD(deliver_app_payload)},
};
#undef DXG_METHOD

void copy_payload(void* destination, const void* source, Word size) {
    const auto words = size / sizeof(Word);
    __movsd(static_cast<unsigned long*>(destination), static_cast<const unsigned long*>(source), words);
    const auto remainder = words * sizeof(Word);
    __movsb(static_cast<Byte*>(destination) + remainder, static_cast<const Byte*>(source) + remainder,
            size % sizeof(Word));
}
} // namespace

void __fastcall set_dxg_app_callback_1005d750(void*, void*, std::int32_t index, AppCallback callback) {
    if (index >= 0 && index < 16) app_callbacks[index] = callback;
}

void* __cdecl build_dxg_descriptor_100276c0(void* descriptor, Word first, Word second) {
    void* storage;
    if (!::_memAlloc(&storage, sizeof(CompiledAppNode)) || !storage) return nullptr;
    auto* const node = initialize_app_node(::new (storage) CompiledAppNode);

    if (read_field<void*>(descriptor, offsetof(AppNodeDescriptor, child))) {
        const auto size = read_field<Word>(descriptor, offsetof(AppNodeDescriptor, payload_size));
        node->callback = read_field<std::int32_t>(descriptor, offsetof(AppNodeDescriptor, callback));
        constexpr auto payload_offset = offsetof(AppNodeDescriptor, payload);
        if (size && read_field<const void*>(descriptor, payload_offset)) {
            node->payload_size = size;
            void* allocation;
            auto* const payload = ::_memAlloc(&allocation, size) ? allocation : nullptr;
            node->payload = payload;
            if (payload) {
                const auto count = node->payload_size;
                copy_payload(payload, read_field<const void*>(descriptor, payload_offset), count);
            }
        }
        auto* const child = acquire_dxg_resource_reader_10007060(
            read_field<void*>(descriptor, offsetof(AppNodeDescriptor, child)), first, second);
        node->child = child;
        if (child) {
            const auto flags = read_field<Word>(child, offsetof(CompiledAppNode, flags));
            node->flags = node->flags | flags;
            return node;
        }
    }
    release_node_100073d0(node);
    return nullptr;
}

void* __cdecl build_dxg_alternate_10027790(void*, Word) { return nullptr; }
} // namespace nr::graphics
