#include "../platform/msvc_alias.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {
using Word = std::uint32_t;
using Byte = std::uint8_t;

void __cdecl pure_call_10085c1c();
void __cdecl dxg_empty_exit_callback_10027a00();
extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const dxg_abstract_archive_table_10097730[2];

Byte __fastcall default_false_10005eb0(void*) { return 0; }
Byte __fastcall default_true_10005ef0(void*) { return 1; }
void __fastcall default_one_word_10027a10(void*, void*, Word) {}
void __fastcall default_two_words_10033440(void*, void*, Word, Word) {}
void __fastcall default_three_words_1001d570(void*, void*, Word, Word, Word) {}

void* __fastcall delete_compiled_base_100335f0(void* node, void*, Word flags) {
    const auto* const methods = dxg_compiled_root_table_10097670;
    std::memcpy(node, &methods, sizeof methods);
    if (flags & 1) _memFree(node);
    return node;
}

namespace {
using MethodTable = const void* const*;
struct Node {
    MethodTable methods;
    std::int32_t references;
    MethodTable archive;
    Word flags;
    Word bounds[6];
    Byte bounds_valid;
};
NR_ASSERT_LAYOUT_32((sizeof(Node) == 0x2c && offsetof(Node, bounds_valid) == 0x28), "");

extern const void* const empty_archive_1009a59c[3];

const char* __cdecl empty_node_name_10033840() { return "CompiledEmptyNode"; }
Node* __fastcall finalize_empty_node_10033830(Node* node) { return node; }

void* __fastcall delete_empty_node_10033850(Node* node, void*, Word flags) {
    node->archive = empty_archive_1009a59c;
    return delete_compiled_base_100335f0(node, nullptr, flags);
}

} // namespace

// Shared by both cache lookup paths and the compiled archive subobject.
Byte __cdecl release_node_100073d0(void* receiver) {
    if (!receiver) return 1;
    auto* const bytes = static_cast<Byte*>(receiver);
    Word references;
    std::memcpy(&references, bytes + 4, sizeof references);
    --references;
    std::memcpy(bytes + 4, &references, sizeof references);
    if (static_cast<std::int32_t>(references) > 0) return 0;
    MethodTable methods;
    std::memcpy(&methods, bytes, sizeof methods);
    using Delete = void* (__thiscall*)(void*, Word);
    reinterpret_cast<Delete>(const_cast<void*>(methods[1]))(receiver, 1);
    return 1;
}

void __fastcall retain_node_archive_1004a690(Byte* receiver) {
    Word references;
    std::memcpy(&references, receiver - 4, sizeof references);
    ++references;
    std::memcpy(receiver - 4, &references, sizeof references);
}
Byte __fastcall release_node_archive_1004a6a0(Byte* receiver) {
    return release_node_100073d0(receiver - 8);
}

const void* const dxg_compiled_root_table_10097670[2]{
    reinterpret_cast<const void*>(pure_call_10085c1c), reinterpret_cast<const void*>(delete_compiled_base_100335f0),
};
const void* const dxg_abstract_archive_table_10097730[2]{
    reinterpret_cast<const void*>(pure_call_10085c1c), reinterpret_cast<const void*>(pure_call_10085c1c),
};

namespace {
#define DXG_METHOD(fn) reinterpret_cast<const void*>(fn)
const void* const node_archive_100976e0[2]{DXG_METHOD(retain_node_archive_1004a690), DXG_METHOD(release_node_archive_1004a6a0)};
const void* const empty_archive_1009a59c[3]{
    DXG_METHOD(retain_node_archive_1004a690), DXG_METHOD(release_node_archive_1004a6a0), nullptr,
};
const void* const node_methods_100976e8[18]{
    DXG_METHOD(pure_call_10085c1c), DXG_METHOD(delete_compiled_base_100335f0), DXG_METHOD(pure_call_10085c1c),
    DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(default_false_10005eb0),
    DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00),
    DXG_METHOD(default_one_word_10027a10), DXG_METHOD(default_true_10005ef0),
    DXG_METHOD(pure_call_10085c1c), DXG_METHOD(default_three_words_1001d570), DXG_METHOD(default_two_words_10033440),
    DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00),
    DXG_METHOD(default_true_10005ef0), DXG_METHOD(dxg_empty_exit_callback_10027a00),
};
const void* const empty_methods_1009a5a8[18]{
    DXG_METHOD(empty_node_name_10033840), DXG_METHOD(delete_empty_node_10033850), DXG_METHOD(finalize_empty_node_10033830),
    DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(default_false_10005eb0),
    DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00),
    DXG_METHOD(default_one_word_10027a10), DXG_METHOD(default_false_10005eb0),
    DXG_METHOD(default_three_words_1001d570), DXG_METHOD(default_three_words_1001d570), DXG_METHOD(default_two_words_10033440),
    DXG_METHOD(dxg_empty_exit_callback_10027a00), DXG_METHOD(dxg_empty_exit_callback_10027a00),
    DXG_METHOD(default_true_10005ef0), DXG_METHOD(dxg_empty_exit_callback_10027a00),
};
#undef DXG_METHOD

void initialize_node_fields(Node& node) {
    node.references = 1;
    node.archive = dxg_abstract_archive_table_10097730;
    node.flags = 0;
    for (auto& coordinate : node.bounds) coordinate = 0;
    node.bounds_valid = 0;
}
}

// 10017710. Initialize only the live fields of a packed node base.
void* __fastcall construct_dxg_compiled_node_10017710(void* storage) {
    auto& node = *static_cast<Node*>(storage);
    initialize_node_fields(node);
    node.methods = node_methods_100976e8;
    node.archive = node_archive_100976e0;
    return &node;
}

// 10032C90 and 10032CF0 ignore both context words.
void* __cdecl build_dxg_descriptor_10032c90(void*, Word, Word) {
    void* storage;
    if (!_memAlloc(&storage, sizeof(Node)) || !storage) return nullptr;
    auto& node = *static_cast<Node*>(storage);
    initialize_node_fields(node);
    node.methods = empty_methods_1009a5a8;
    node.archive = empty_archive_1009a59c;
    node.flags = 8;
    return &node;
}

void* __cdecl build_dxg_alternate_10032cf0(void* source, Word) {
    return build_dxg_descriptor_10032c90(source, 0, 0);
}
}
