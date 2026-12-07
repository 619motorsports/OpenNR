#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {

std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __cdecl dxg_empty_exit_callback_10027a00();
std::int32_t __cdecl dxg_crt_compare_case_10087be0(const char*, const char*);
std::uint32_t __fastcall refresh_dxg_texture_1003c4b0(void*);
void __fastcall dxg_release_texture_upload_1003c640(void*);
std::uint32_t __fastcall shrink_dxg_texture_1003d680(void*);
struct DeviceConfig;
extern volatile DeviceConfig dxg_device_config_100b6138;
extern volatile std::uint32_t dxg_texture_bytes_100b9c70;
extern volatile std::uint32_t dxg_texture_priority_100b9c7c;
extern void* volatile dxg_scene_render_state_100aaf3c;
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, std::uint32_t, std::uint32_t);
std::uint32_t __fastcall dxg_upload_scene_texture_1003c0b0(void*, void*, const void*, std::uint8_t);
std::uint32_t __cdecl reduce_dxg_texture_budget_1003d4c0();
void __fastcall scan_dxg_image_alpha_10001690(const void*, void*, std::uint8_t*, std::uint8_t*);
std::uint8_t __cdecl release_node_100073d0(void*);
std::uint8_t __fastcall default_false_10005eb0(void*);
std::uint8_t __fastcall default_true_10005ef0(void*);
void __fastcall default_one_word_10027a10(void*, void*, std::uint32_t);
void __fastcall default_two_words_10033440(void*, void*, std::uint32_t, std::uint32_t);
void __fastcall default_three_words_1001d570(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
extern const void* const dxg_compiled_root_table_10097670[2];
extern const void* const inner_base_1009795c[1];
extern volatile std::uint32_t dxg_d3d_textures_100b7c28[];
alignas(4) volatile std::uint32_t dxg_warmup_quad_100b61b0[32];

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using ExitCallback = void (__cdecl*)();

struct TreeLinks {
    volatile Word tag;
    TreeLinks* volatile parent;
    TreeLinks* volatile left;
    TreeLinks* volatile right;
};

struct StartupTree {
    volatile Word count;
    TreeLinks sentinel;

    template<volatile Byte& PoolGuard, bool OwnsKey>
    void free_branch(TreeLinks* node);

    template<volatile Byte& PoolGuard, bool OwnsKey>
    void free_children(TreeLinks* node);
};

struct StringKey;
struct StringKeyTable {
    StringKey* (__fastcall* destroy)(StringKey*, void*, Word);
};
struct StringKey {
    const StringKeyTable* volatile table;
    char* volatile text;
};
struct StringKeyNode {
    TreeLinks links;
    StringKey key;
    void* volatile value;
};

NR_ASSERT_LAYOUT_32((sizeof(TreeLinks) == 0x10 && offsetof(TreeLinks, parent) == 4 &&
              offsetof(TreeLinks, left) == 8 && offsetof(TreeLinks, right) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(StartupTree) == 0x14 && offsetof(StartupTree, sentinel) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(StringKeyTable) == 4 && sizeof(StringKey) == 8 &&
              offsetof(StringKey, text) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(StringKeyNode) == 0x1c && offsetof(StringKeyNode, key) == 0x10 &&
              offsetof(StringKeyNode, value) == 0x18), "");

StartupTree tree_100b5cb4;
StartupTree tree_100b6b5c;
StartupTree tree_100b6c28;
StartupTree tree_100b9c28;
StartupTree tree_100b9c3c;
volatile Byte exit_guard_100b5cc8;
volatile Byte exit_guard_100b6af0;
volatile Byte exit_guard_100b6c10;
volatile Byte exit_guard_100b7c00;
volatile Byte pool_guard_100dc495;
volatile Byte pool_guard_100dc33a;
volatile Byte pool_guard_100dc315;
volatile Byte pool_guard_100dc1fd;

StringKey* __fastcall delete_string_key_1003e890(StringKey*, void*, Word);
const StringKeyTable string_key_table_1009a840{delete_string_key_1003e890};

// 1003E700 / 1003E730 / 1003E860. Each copy owns separate RTS storage.
void initialize_string_key_1003e700(StringKey& key) {
    key.text = nullptr;
    key.table = &string_key_table_1009a840;
}

bool copy_string_key_text_1003e730(StringKey& key, const char* text) {
    void* storage;
    const auto size = static_cast<unsigned long>(std::strlen(text) + 1);
    key.text = ::_memAlloc(&storage, size) != 0 ? static_cast<char*>(storage) : nullptr;
    auto* destination = key.text;
    if (!destination) return false;
    char byte;
    do {
        byte = *text++;
        *destination++ = byte;
    } while (byte);
    return true;
}

void copy_string_key_1003e860(StringKey& destination, const StringKey& source) {
    const auto* text = source.text;
    initialize_string_key_1003e700(destination);
    copy_string_key_text_1003e730(destination, text);
}

// 1003E7D0 frees the copied key text, not the value at node +0x18.
void destroy_string_key_1003e7d0(StringKey& key) {
    auto* const text = key.text;
    key.table = &string_key_table_1009a840;
    if (text)
        ::_memFree(text);
    key.text = nullptr;
}

StringKey* __fastcall delete_string_key_1003e890(StringKey* key, void*, Word flags) {
    destroy_string_key_1003e7d0(*key);
    if (flags & 1u)
        ::_memFree(key);
    return key;
}

// 100282C0 returns the sentinel, not the leftmost node.
TreeLinks* texture_tree_end_100282c0(StartupTree& tree) {
    return &tree.sentinel;
}

// 1003F300 first finds the lower bound, then compares in the opposite order.
TreeLinks* find_texture_key_1003f300(StartupTree& tree, const StringKey& key) {
    TreeLinks* candidate = nullptr;
    const auto text = [](const TreeLinks* node) {
        return reinterpret_cast<const StringKeyNode*>(node)->key.text;
    };
    for (auto* node = tree.sentinel.left; node;) {
        if (dxg_crt_compare_case_10087be0(text(node), key.text) < 0) {
            node = node->right;
        } else {
            candidate = node;
            node = node->left;
        }
    }
    if (candidate && dxg_crt_compare_case_10087be0(key.text, text(candidate)) >= 0)
        return candidate;
    return &tree.sentinel;
}

TreeLinks* find_registered_texture(StartupTree& tree, const StringKey& key) {
    if (!tree.count) return texture_tree_end_100282c0(tree);
    auto* const root = reinterpret_cast<StringKeyNode*>(tree.sentinel.left);
    struct { StringKey key; void* volatile value; } query;
    copy_string_key_1003e860(query.key, key);
    query.value = root->value;
    auto* const match = find_texture_key_1003f300(tree, query.key);
    destroy_string_key_1003e7d0(query.key);
    return match;
}

void register_pool_exit(volatile Byte& guard, Byte observed) {
    guard = static_cast<Byte>(observed | 1u);
    dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
}

template<volatile Byte& PoolGuard>
void check_pool_exit() {
    const auto observed = PoolGuard;
    if (!(observed & 1u))
        register_pool_exit(PoolGuard, observed);
}

template<volatile Byte& PoolGuard, bool OwnsKey>
void StartupTree::free_children(TreeLinks* node) {
    if (auto* const left = node->left)
        free_branch<PoolGuard, OwnsKey>(left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right)
        free_branch<PoolGuard, OwnsKey>(right);
}

// 100190A0, 10033B30, 10038080 and 1003F6A0 recurse with the tree in ECX.
template<volatile Byte& PoolGuard, bool OwnsKey>
void StartupTree::free_branch(TreeLinks* node) {
    if (!node)
        return;
    free_children<PoolGuard, OwnsKey>(node);
    const auto observed = PoolGuard;
    node->right = nullptr;
    if (!(observed & 1u)) {
        register_pool_exit(PoolGuard, observed);
        if constexpr (!OwnsKey)
            check_pool_exit<PoolGuard>();
    }
    if constexpr (OwnsKey) {
        destroy_string_key_1003e7d0(reinterpret_cast<StringKeyNode*>(node)->key);
        check_pool_exit<PoolGuard>();
    }
    ::_memFree(node);
    count = count - 1u;
}

template<volatile Byte& PoolGuard, bool OwnsKey = false>
void destroy_tree(StartupTree& tree, volatile Byte& exit_guard, Byte mask) {
    const auto observed = exit_guard;
    if (observed & mask)
        return;

    auto* const root = tree.sentinel.left;
    exit_guard = static_cast<Byte>(observed | mask);
    if (root) {
        tree.free_children<PoolGuard, OwnsKey>(root);
        root->right = nullptr;
        check_pool_exit<PoolGuard>();
        if constexpr (OwnsKey)
            destroy_string_key_1003e7d0(reinterpret_cast<StringKeyNode*>(root)->key);
        check_pool_exit<PoolGuard>();
        ::_memFree(root);
    }
    tree.sentinel.left = nullptr;
    tree.count = 0;
}

void __cdecl destroy_tree_100177e0() { destroy_tree<pool_guard_100dc495>(tree_100b5cb4, exit_guard_100b5cc8, 1); }
void __cdecl destroy_tree_10029ed0() { destroy_tree<pool_guard_100dc33a>(tree_100b6b5c, exit_guard_100b6af0, 1); }
void __cdecl destroy_tree_10034910() { destroy_tree<pool_guard_100dc315>(tree_100b6c28, exit_guard_100b6c10, 1); }
void __cdecl destroy_tree_1003bbd0() { destroy_tree<pool_guard_100dc1fd, true>(tree_100b9c28, exit_guard_100b7c00, 1); }
void __cdecl destroy_tree_1003bcc0() { destroy_tree<pool_guard_100dc1fd, true>(tree_100b9c3c, exit_guard_100b7c00, 2); }

void initialize_tree(StartupTree& tree, ExitCallback destroy) {
    tree.sentinel.parent = &tree.sentinel;
    tree.count = 0;
    tree.sentinel.tag = 0;
    tree.sentinel.left = nullptr;
    tree.sentinel.right = nullptr;
    dxg_crt_atexit_10085ca3(destroy);
}
} // namespace

void* __cdecl dxg_named_resource_tree_100b6c28() { return &tree_100b6c28; }

void __cdecl check_dxg_named_resource_pool_exit_10038140() {
    check_pool_exit<pool_guard_100dc315>();
}

void* __cdecl dxg_material_cache_100b6b5c() { return &tree_100b6b5c; }

void __cdecl check_dxg_material_pool_exit_10033be0() {
    check_pool_exit<pool_guard_100dc33a>();
}

// 1003DB40. Keep the original key alive until after the retain and optional refresh.
std::uint32_t __fastcall lookup_dxg_texture_1003db40(DxgRenderer*, void*, void** output,
                                                   const char* name, Byte restore) {
    StringKey key;
    initialize_string_key_1003e700(key);
    if (!copy_string_key_text_1003e730(key, name)) {
        destroy_string_key_1003e7d0(key);
        return 0;
    }

    auto& tree = tree_100b9c28;
    auto* const match = find_registered_texture(tree, key);
    if (match == &tree.sentinel) {
        *output = nullptr;
        destroy_string_key_1003e7d0(key);
        return 0;
    }

    const auto* node = reinterpret_cast<const StringKeyNode*>(match);
    auto* const value = static_cast<Byte*>(node->value);
    auto* const receiver = value ? value + 0x34 : nullptr;
    using Retain = void (__thiscall*)(void*);
    auto* const table = *reinterpret_cast<Retain const* volatile const*>(receiver);
    *output = receiver;
    table[0](receiver);

    Word result = 1;
    if (restore) {
        static_cast<volatile Byte*>(node->value)[0x8b] = 1;
        static_cast<volatile Byte*>(node->value)[0x8a] = 1;
        auto* const record = static_cast<Byte*>(node->value);
        std::int32_t levels;
        std::memcpy(&levels, record + 0x74, sizeof levels);
        if (levels <= 0) result = refresh_dxg_texture_1003c4b0(record);
    }
    destroy_string_key_1003e7d0(key);
    return result;
}

namespace {

template<class T>
T budget_field(const volatile void* pointer, unsigned offset) {
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
    return reinterpret_cast<const volatile Cell*>(static_cast<const volatile Byte*>(pointer) + offset)->value;
}

TreeLinks* texture_leftmost(TreeLinks* root) {
    while (auto* left = root->left) root = left;
    return root;
}

TreeLinks* texture_successor(TreeLinks* node) {
    if (auto* right = node->right) return texture_leftmost(right);
    auto* parent = node->parent;
    while (parent->right == node) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

TreeLinks* first_texture(StartupTree& tree) {
    auto* const root = tree.sentinel.left;
    return root ? texture_leftmost(root) : &tree.sentinel;
}

void* texture_record(TreeLinks* node) {
    return reinterpret_cast<StringKeyNode*>(node)->value;
}

void rotate_texture_link(TreeLinks* node, bool leftward) {
    auto* const pivot = leftward ? node->right : node->left;
    auto* const moved = leftward ? pivot->left : pivot->right;
    (leftward ? node->right : node->left) = moved;
    if (moved) moved->parent = node;
    auto* const parent = node->parent;
    pivot->parent = parent;
    (node == parent->left ? parent->left : parent->right) = pivot;
    (leftward ? pivot->left : pivot->right) = node;
    node->parent = pivot;
}

// 1003F360 inserts equal keys on the right. Each tree owns its key, not the texture.
TreeLinks* insert_texture(StartupTree& tree, const StringKey& key, void* record) {
    check_pool_exit<pool_guard_100dc1fd>();
    void* storage = nullptr;
    if (!::_memAlloc(&storage, sizeof(StringKeyNode)) || !storage) return &tree.sentinel;
    auto* const entry = static_cast<StringKeyNode*>(storage);
    auto* node = &entry->links;
    node->tag = 0;
    node->parent = nullptr;
    node->left = nullptr;
    node->right = nullptr;
    copy_string_key_1003e860(entry->key, key);
    entry->value = record;

    auto* parent = &tree.sentinel;
    bool left = true;
    for (auto* cursor = parent->left; cursor;) {
        parent = cursor;
        left = dxg_crt_compare_case_10087be0(key.text, reinterpret_cast<StringKeyNode*>(cursor)->key.text) < 0;
        cursor = left ? cursor->left : cursor->right;
    }
    node->parent = parent;
    (left ? parent->left : parent->right) = node;
    node->tag = 1;
    while ((parent = node->parent) != &tree.sentinel && parent->tag == 1) {
        auto* grand = parent->parent;
        const bool parent_left = parent == grand->left;
        auto* const uncle = parent_left ? grand->right : grand->left;
        if (uncle && uncle->tag == 1) {
            parent->tag = 0;
            uncle->tag = 0;
            grand->tag = 1;
            node = grand;
            continue;
        }
        if (node == (parent_left ? parent->right : parent->left)) {
            node = parent;
            rotate_texture_link(node, parent_left);
            parent = node->parent;
            grand = parent->parent;
        }
        parent->tag = 0;
        grand->tag = 1;
        rotate_texture_link(grand, !parent_left);
        break;
    }
    tree.sentinel.left->tag = 0;
    tree.count = tree.count + 1;
    return &entry->links;
}

// 1003F5A0 discards the borrowed row without dropping a texture reference.
void remove_texture(StartupTree& tree, const StringKey& key) {
    auto* const row = find_registered_texture(tree, key);
    if (row == &tree.sentinel) return;
    tree.count = tree.count - 1;
    reinterpret_cast<RBNodeBase*>(&tree.sentinel)->Remove(reinterpret_cast<RBNodeBase*>(row));
    row->left = nullptr;
    row->right = nullptr;
    row->parent = nullptr;
    check_pool_exit<pool_guard_100dc1fd>();
    destroy_string_key_1003e7d0(reinterpret_cast<StringKeyNode*>(row)->key);
    check_pool_exit<pool_guard_100dc1fd>();
    ::_memFree(row);
}

using SlotTable = const void* const*;
constexpr unsigned texture_view = 0x34;
extern const void* const texture_root_1009a878[18];
extern const void* const texture_archive_1009a870[2];
extern const void* const texture_inner_1009a86c[1];
extern const void* const texture_view_1009a844[10];
volatile Word texture_budget_latch_100b9c78;

template<class T>
void set_texture_field(void* record, unsigned offset, T value) {
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
    reinterpret_cast<volatile Cell*>(static_cast<Byte*>(record) + offset)->value = value;
}

void set_texture_tables(Byte* record) {
    set_texture_field<SlotTable>(record, 0, texture_root_1009a878);
    set_texture_field<SlotTable>(record, 8, texture_archive_1009a870);
    set_texture_field<SlotTable>(record, 0x2c, texture_inner_1009a86c);
    set_texture_field<SlotTable>(record, texture_view, texture_view_1009a844);
}

// 1003E8C0 leaves the size and upload fields untouched until a texture is made.
Byte* construct_texture_record(Byte* record) {
    set_texture_field(record, 4, Word{1});
    std::memset(record + 0x0c, 0, 0x1d);
    set_texture_field(record, 0x30, Word{2});
    std::memset(record + 0x38, 0, 0x28);
    std::memset(record + 0x74, 0, 0x18);
    set_texture_field(record, 0x8e, Word{0xffffffff});
    set_texture_field(record, 0x92, Word{0});
    record[0xbe] = 0;
    set_texture_tables(record);
    return record;
}

bool copy_record_name(Byte* record, unsigned offset, const char* name) {
    void* storage;
    auto* const out = ::_memAlloc(&storage, static_cast<unsigned long>(std::strlen(name) + 1)) != 0
        ? static_cast<char*>(storage) : nullptr;
    set_texture_field(record, offset, out);
    if (!out) return false;
    auto* dest = out;
    char value;
    do { *dest++ = value = *name++; } while (value);
    return true;
}

// 1003BEE0 copies the source names before deciding whether to upload.
Word mount_texture_record(Byte* record, const void* descriptor, Byte restore) {
    auto* renderer = dxg_active_renderer_100b5aa0;
    using CanDefer = Byte (__thiscall*)(DxgRenderer*);
    if (!budget_field<CanDefer>(budget_field<SlotTable>(renderer, 0), 0x104)(renderer)) restore = 1;
    if (!copy_record_name(record, 0x50, budget_field<const char*>(descriptor, 8))) return 0;
    if (auto* const name = budget_field<const char*>(descriptor, 0x10))
        if (!copy_record_name(record, 0x54, name)) return 0;
    if (auto* const dir = budget_field<const char*>(descriptor, 0x14))
        if (!copy_record_name(record, 0x58, dir)) return 0;

    set_texture_field(record, 0x5c, budget_field<Word>(descriptor, 0x0c));
    const auto* const image = budget_field<const void*>(budget_field<const void*>(descriptor, 0x30), 0);
    const auto format = budget_field<Word>(image, 0);
    record[0x88] = record[0x89] = 0;
    set_texture_field(record, 0x6c, format);
    if (format == 4 || format == 5 || format == 12) {
        record[0x88] = 1;
    } else if (format < 3 || format > 16 || format == 7 || format == 10 || format == 11) {
        scan_dxg_image_alpha_10001690(image, nullptr, &record[0x88], &record[0x89]);
    }
    record[0x89] = budget_field<Word>(descriptor, 0x2c) != 0;
    record[0x8a] |= restore;
    record[0x8b] |= restore;
    if (!record[0x8b]) reinterpret_cast<volatile Byte*>(dxg_active_renderer_100b5aa0)[0x33] = 1;
    set_texture_field(record, 0x74, Word{0});
    return restore && budget_field<std::int32_t>(descriptor, 0x28) > 0
        ? dxg_upload_scene_texture_1003c0b0(record, nullptr, descriptor, restore) : 1;
}

// 1003DD30 removes both names, then drops the D3D table and object references.
void* __fastcall delete_texture_record_1003e9f0(Byte* record, void*, Word flags) {
    set_texture_tables(record);
    StringKey key;
    initialize_string_key_1003e700(key);
    if (copy_string_key_text_1003e730(key, budget_field<const char*>(record, 0x50))) {
        remove_texture(tree_100b9c28, key);
        remove_texture(tree_100b9c3c, key);
        const Word record_bytes = budget_field<Word>(record, 0x84);
        const Word remaining = dxg_texture_bytes_100b9c70 >= record_bytes
            ? dxg_texture_bytes_100b9c70 - record_bytes : 0u;
        dxg_texture_bytes_100b9c70 = remaining;
        if (remaining < 4000000u) texture_budget_latch_100b9c78 = 0;
        for (unsigned offset : {0x50u, 0x54u, 0x58u})
            if (auto* const name = budget_field<void*>(record, offset)) ::_memFree(name);

        using Release = Word (__stdcall*)(void*);
        const auto release = [](void* texture) {
            budget_field<Release>(budget_field<SlotTable>(texture, 0), 8)(texture);
        };
        const auto index = budget_field<Word>(record, 0x8e);
        if (index != 0xffffffff) {
            release(reinterpret_cast<void*>(dxg_d3d_textures_100b7c28[index]));
            dxg_d3d_textures_100b7c28[budget_field<Word>(record, 0x8e)] = 0;
            if (auto* const texture = budget_field<void*>(record, 0x92)) release(texture);
            set_texture_field(record, 0x92, Word{0});
        }
        set_texture_field(record, 0x8e, Word{0xffffffff});
    }
    destroy_string_key_1003e7d0(key);
    set_texture_field<SlotTable>(record, 0x2c, inner_base_1009795c);
    set_texture_field<SlotTable>(record, 0, dxg_compiled_root_table_10097670);
    if (flags & 1u) ::_memFree(record);
    return record;
}

void* __fastcall delete_texture_inner_1003f7a0(Byte* receiver, void*, Word flags) {
    return delete_texture_record_1003e9f0(receiver - 0x2c, nullptr, flags);
}
void __fastcall retain_texture_archive_1004a690(Byte* receiver) {
    set_texture_field(receiver - 4, 0, budget_field<Word>(receiver - 4, 0) + 1);
}
Byte __fastcall release_texture_archive_1003e980(Byte* receiver) {
    release_node_100073d0(receiver - 8);
    return 0;
}
void __fastcall retain_texture_view_1003f7b0(Byte* receiver) {
    retain_texture_archive_1004a690(receiver - 0x2c);
}
Byte __fastcall release_texture_view_1003f7c0(Byte* receiver) {
    return release_texture_archive_1003e980(receiver - 0x2c);
}
Word __fastcall texture_zero_10006060(void*) { return 0; }
Word __fastcall texture_width_1003e990(Byte* receiver) { return budget_field<Word>(receiver, 0x2c); }
Word __fastcall texture_height_1003e9a0(Byte* receiver) { return budget_field<Word>(receiver, 0x30); }
Word __fastcall texture_zero_1003df10(void*, void*, Word, Word, Word, Word, Word, Word, Word) { return 0; }
Word __fastcall texture_zero_1003df30(void*, void*, Word, Word, Word, Word, Word, Word, Word, Word) { return 0; }
const char* __fastcall texture_type_1003e9e0(void*) { return "CompiledTexture"; }
void* __fastcall texture_identity_10019fb0(void* receiver) { return receiver; }
void __fastcall deactivate_texture_1003e9b0(Byte* record) { if (!record[0x8b]) record[0x8a] = 0; }
void __fastcall activate_texture_1003e9d0(Byte* record) { record[0x8a] = 1; }

#define TEXTURE_SLOT(fn) reinterpret_cast<const void*>(fn)
const void* const texture_view_1009a844[10]{
    TEXTURE_SLOT(retain_texture_view_1003f7b0), TEXTURE_SLOT(release_texture_view_1003f7c0),
    TEXTURE_SLOT(texture_zero_10006060), TEXTURE_SLOT(texture_zero_10006060),
    TEXTURE_SLOT(texture_width_1003e990), TEXTURE_SLOT(texture_height_1003e9a0),
    TEXTURE_SLOT(texture_zero_1003df30), TEXTURE_SLOT(texture_zero_1003df10),
    TEXTURE_SLOT(texture_zero_1003df30), TEXTURE_SLOT(texture_zero_1003df10)
};
const void* const texture_inner_1009a86c[1]{TEXTURE_SLOT(delete_texture_inner_1003f7a0)};
const void* const texture_archive_1009a870[2]{
    TEXTURE_SLOT(retain_texture_archive_1004a690), TEXTURE_SLOT(release_texture_archive_1003e980)
};
const void* const texture_root_1009a878[18]{
    TEXTURE_SLOT(texture_type_1003e9e0), TEXTURE_SLOT(delete_texture_record_1003e9f0),
    TEXTURE_SLOT(texture_identity_10019fb0), TEXTURE_SLOT(dxg_empty_exit_callback_10027a00),
    TEXTURE_SLOT(dxg_empty_exit_callback_10027a00), TEXTURE_SLOT(default_false_10005eb0),
    TEXTURE_SLOT(dxg_empty_exit_callback_10027a00), TEXTURE_SLOT(dxg_empty_exit_callback_10027a00),
    TEXTURE_SLOT(dxg_empty_exit_callback_10027a00), TEXTURE_SLOT(default_one_word_10027a10),
    TEXTURE_SLOT(default_true_10005ef0), TEXTURE_SLOT(default_three_words_1001d570),
    TEXTURE_SLOT(default_three_words_1001d570), TEXTURE_SLOT(default_two_words_10033440),
    TEXTURE_SLOT(deactivate_texture_1003e9b0), TEXTURE_SLOT(activate_texture_1003e9d0),
    TEXTURE_SLOT(default_true_10005ef0), TEXTURE_SLOT(dxg_empty_exit_callback_10027a00)
};
#undef TEXTURE_SLOT

// 1003E510 / 1003E600 visit the three fixed branches, then the instance list.
void visit_scene_textures(void* scene, bool activate) {
    using Notify = void (__thiscall*)(void*);
    constexpr unsigned branch_offsets[]{0x23fc1, 0x23fc5, 0x23fcd};
    for (unsigned offset : branch_offsets) {
        if (auto* const branch = budget_field<void*>(scene, offset)) {
            auto* const child = budget_field<void*>(branch, 0x4ac);
            budget_field<Notify>(budget_field<const void*>(child, 0), activate ? 0x3c : 0x38)(child);
        }
    }
    auto* const end = static_cast<Byte*>(scene) + 0x24056;
    for (auto* link = budget_field<void*>(end, 4); link != end; link = budget_field<void*>(link, 4)) {
        auto* const child = budget_field<void*>(link, 8);
        budget_field<Notify>(budget_field<const void*>(child, 0), activate ? 0x4c : 0x48)(child);
    }

    if (activate && budget_field<std::int32_t>(&dxg_device_config_100b6138, 0x54) <= 0) return;
    auto& tree = tree_100b9c3c;
    for (auto* node = first_texture(tree); node != &tree.sentinel; node = texture_successor(node)) {
        auto* const record = static_cast<volatile Byte*>(texture_record(node));
        if (!record[0x8b]) record[0x8a] = static_cast<Byte>(activate);
    }
}

bool can_shrink_texture(const void* record) {
    return budget_field<std::int32_t>(record, 0x74) > 3 &&
           budget_field<std::int32_t>(record, 0x60) > 4 &&
           budget_field<std::int32_t>(record, 0x64) > 4;
}

long double texture_priority(const void* record) {
    const auto bias = budget_field<std::int32_t>(record, 0x7c);
    return static_cast<long double>(bias) + budget_field<float>(record, 0x78);
}

float budget_priority() {
    return __builtin_bit_cast(float, static_cast<Word>(dxg_texture_priority_100b9c7c));
}

void set_budget_priority(float value) {
    dxg_texture_priority_100b9c7c = __builtin_bit_cast(Word, value);
}

} // namespace

// 1003D8F0 creates or retains a compiled texture and resets the receiver after publication.
Word __fastcall bind_dxg_texture_1003d8f0(DxgRenderer* renderer, void*, void** output,
                                         const void* descriptor, Byte restore) {
    StringKey key;
    initialize_string_key_1003e700(key);
    if (!copy_string_key_text_1003e730(key, budget_field<const char*>(descriptor, 8))) {
        destroy_string_key_1003e7d0(key);
        return 0;
    }
    auto& tree = tree_100b9c28;
    auto* const match = find_registered_texture(tree, key);
    bool success = true;
    const auto trim_budget = [] {
        if (!reinterpret_cast<const volatile Byte*>(dxg_active_renderer_100b5aa0)[0x31])
            reduce_dxg_texture_budget_1003d4c0();
    };
    if (match != &tree.sentinel) {
        auto* const record = static_cast<Byte*>(texture_record(match));
        auto* const receiver = record + texture_view;
        using Retain = void (__thiscall*)(void*);
        const auto retain = budget_field<Retain>(budget_field<SlotTable>(receiver, 0), 0);
        *output = receiver;
        retain(receiver);
        if (restore && !static_cast<volatile Byte*>(texture_record(match))[0x8b]) {
            static_cast<volatile Byte*>(texture_record(match))[0x8b] = 1;
            static_cast<volatile Byte*>(texture_record(match))[0x8a] = 1;
            auto* const live = texture_record(match);
            if (budget_field<std::int32_t>(live, 0x74) <= 0 &&
                dxg_upload_scene_texture_1003c0b0(live, nullptr, descriptor, 1) == 1) trim_budget();
        }
    } else {
        void* storage;
        auto* record = ::_memAlloc(&storage, 0xbful) != 0 && storage
            ? construct_texture_record(static_cast<Byte*>(storage)) : nullptr;
        if (!record || mount_texture_record(record, descriptor, restore) != 1) {
            success = false;
        } else {
            StringKey copy;
            copy_string_key_1003e860(copy, key);
            auto* const inserted = insert_texture(tree, copy, record);
            destroy_string_key_1003e7d0(copy);
            if (inserted == &tree.sentinel) {
                release_node_100073d0(record);
                success = false;
            } else {
                if (!std::strstr(budget_field<const char*>(descriptor, 8), ".cup.car")) {
                    copy_string_key_1003e860(copy, key);
                    insert_texture(tree_100b9c3c, copy, record);
                    destroy_string_key_1003e7d0(copy);
                }
                *output = record + texture_view;
                trim_budget();
            }
        }
        if (!success) *output = nullptr;
    }
    reset_dxg_renderer_states_10009a30(renderer);
    destroy_string_key_1003e7d0(key);
    return success;
}

// 1003E3A0. Keep hard-retained textures and reload all active ones, even after a failure.
Word __fastcall reconcile_dxg_resource_textures_1003e3a0(DxgRenderer* renderer, void*, void* scene, Byte force) {
    auto& dirty = reinterpret_cast<volatile Byte*>(renderer)[0x33];
    if (!scene) {
        if (!dirty) dirty = 1;
        return 1;
    }
    if (!force && !dirty) return 1;

    auto& tree = tree_100b9c28;
    for (auto* node = first_texture(tree); node != &tree.sentinel; node = texture_successor(node))
        static_cast<volatile Byte*>(texture_record(node))[0x8a] = 1;

    visit_scene_textures(scene, false);
    visit_scene_textures(scene, true);

    for (auto* node = first_texture(tree); node != &tree.sentinel; node = texture_successor(node)) {
        auto* const record = static_cast<volatile Byte*>(texture_record(node));
        if (!record[0x8b] && !record[0x8a] && budget_field<std::int32_t>(record, 0x74) > 0)
            dxg_release_texture_upload_1003c640(const_cast<Byte*>(record));
    }

    Word result = 1;
    for (auto* node = first_texture(tree); node != &tree.sentinel; node = texture_successor(node)) {
        auto* const record = static_cast<volatile Byte*>(texture_record(node));
        if ((record[0x8b] || record[0x8a]) && budget_field<std::int32_t>(record, 0x74) <= 0 &&
            !refresh_dxg_texture_1003c4b0(const_cast<Byte*>(record))) result = 0;
    }
    dirty = 0;
    return result;
}

// 1003D4C0. Each pass chooses a cutoff, then tries every eligible texture below it.
Word __cdecl reduce_dxg_texture_budget_1003d4c0() {
    const auto limit = *budget_field<volatile Word*>(&dxg_device_config_100b6138, 0x60);
    if (dxg_texture_bytes_100b9c70 <= limit) return 1;
    auto* const renderer = dxg_active_renderer_100b5aa0;
    using Flush = void (__thiscall*)(DxgRenderer*);
    budget_field<Flush>(budget_field<const void*>(renderer, 0), 0x180)(renderer);

    bool changed = true;
    while (dxg_texture_bytes_100b9c70 > limit) {
        if (!changed) return 0;
        const float saved_priority = budget_priority();
        const auto* const end = &tree_100b9c28.sentinel;
        auto* first = first_texture(tree_100b9c28);
        set_budget_priority(1000.0f);
        bool found_candidate = false;
        for (auto* row = first; row != end; row = texture_successor(row)) {
            const auto* const record = reinterpret_cast<const StringKeyNode*>(row)->value;
            volatile float priority = static_cast<float>(texture_priority(record));
            if (can_shrink_texture(record) && priority < budget_priority()) {
                set_budget_priority(priority);
                found_candidate = true;
            }
        }
        if (!found_candidate) {
            set_budget_priority(saved_priority);
            return 0;
        }

        const auto cutoff = static_cast<long double>(budget_priority()) + 0.0001f;
        first = first_texture(tree_100b9c28);
        changed = false;
        set_budget_priority(static_cast<float>(cutoff));
        for (auto* row = first; row != end; row = texture_successor(row)) {
            auto* const record = reinterpret_cast<const StringKeyNode*>(row)->value;
            if (can_shrink_texture(record) && texture_priority(record) < budget_priority() &&
                shrink_dxg_texture_1003d680(record) == 1) changed = true;
        }
        if (!changed) {
            set_budget_priority(saved_priority);
            return 0;
        }
    }
    return 1;
}

namespace {
template<class... Args>
void warm_frame(unsigned slot, Args... args) {
    using Method = std::int32_t (__thiscall*)(void*, Args...);
    auto* const frame = dxg_scene_render_state_100aaf3c;
    budget_field<Method>(budget_field<const void*>(frame, 0), slot)(frame, args...);
}

// 100209F0 sets the frame state before walking the texture tree.
void prepare_warmup_100209f0() {
    reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
    set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, 1);
    constexpr Word frame_states[][2]{
        {7, 0}, {0x17, 8}, {0xe, 0}, {0x2f, 0}, {0x18, 1}, {0x19, 7}, {0x1d, 0},
        {0x1a, 1}, {0x1c, 0}, {0x28, 0}, {8, 3}, {9, 2}, {0xf, 0}, {0x1b, 0}
    };
    for (const auto& state : frame_states) warm_frame(8, state[0], state[1]);
    constexpr Word stage_defaults[]{2, 2, 0, 2, 2, 0};
    for (Word i = 0; i < 6; ++i) warm_frame(0xc, 0, i + 1, stage_defaults[i]);
    for (Word i = 0; i < 4; ++i)
        warm_frame(0xc, 0, i + 0x10, budget_field<Word>(&dxg_device_config_100b6138, 0x1c + i * 4));
    warm_frame(8, Word{0x89}, Word{0});
}

void* warmup_device(DxgRenderer* renderer) {
    auto* const context = budget_field<void*>(renderer, 0x96a4);
    return context ? budget_field<void*>(context, 0x32) : nullptr;
}

void draw_texture_warmup(void* record) {
    dxg_scene_apply_record_1003bd90(record, nullptr, 0, 0);
    volatile float coordinate = 0x1.99999ap-5f;
    long double live = coordinate;
    do {
        auto* renderer = dxg_active_renderer_100b5aa0;
        const auto word = __builtin_bit_cast(Word, static_cast<float>(live));
        auto& quad = dxg_warmup_quad_100b61b0;
        quad[14] = word;
        quad[22] = word;
        quad[23] = word;
        quad[31] = word;
        constexpr Word quad_format = 0x1c4;
        if (budget_field<Word>(renderer, 0x35) != quad_format) {
            auto* const target = renderer;
            auto* const device = warmup_device(renderer);
            using SetFormat = std::int32_t (__stdcall*)(void*, Word);
            budget_field<SetFormat>(budget_field<const void*>(device, 0), 0x130)(device, quad_format);
            renderer = dxg_active_renderer_100b5aa0;
            struct [[gnu::packed, gnu::may_alias]] Format { Word value; };
            reinterpret_cast<volatile Format*>(reinterpret_cast<Byte*>(target) + 0x35)->value = quad_format;
        }
        auto* const device = warmup_device(renderer);
        using Draw = std::int32_t (__stdcall*)(void*, Word, Word, const volatile Word*, Word);
        budget_field<Draw>(budget_field<const void*>(device, 0), 0x120)(device, 6, 2, dxg_warmup_quad_100b61b0, 32);
        live = static_cast<long double>(coordinate) + 0x1.99999ap-3f;
        coordinate = static_cast<float>(live);
    } while (live < 1.0L);
}
}

// 1000BC2B forwards to 100201D0 with the published device configuration.
void __fastcall warm_dxg_renderer_textures_1000bc2b(DxgRenderer*) {
    constexpr struct { unsigned offset; Word value; } quad_seed[]{
        {0x00, 0}, {0x04, 0}, {0x20, 0x41800000}, {0x24, 0},
        {0x40, 0x41800000}, {0x44, 0x41800000}, {0x60, 0}, {0x64, 0x41800000},
        {0x18, 0}, {0x1c, 0}, {0x3c, 0}, {0x78, 0}
    };
    for (const auto& cell : quad_seed) dxg_warmup_quad_100b61b0[cell.offset / 4] = cell.value;
    prepare_warmup_100209f0();

    const auto* const end = &tree_100b9c28.sentinel;
    for (auto* row = first_texture(tree_100b9c28); row != end;) {
        auto* const next = texture_successor(row);
        auto* const record = reinterpret_cast<const StringKeyNode*>(row)->value;
        if (budget_field<Byte>(record, 0x8a) && budget_field<std::int32_t>(record, 0x74) > 0)
            draw_texture_warmup(record);
        row = next;
    }
    reset_dxg_renderer_states_10009a30(dxg_active_renderer_100b5aa0);
}

// 10018F60 / 10018FE0. The record caller discards the returned successor.
void __cdecl erase_dxg_texture_name_10018f60(const char* name) {
    auto& tree = tree_100b5cb4;
    if (!tree.count) return;
    const auto key = [](const TreeLinks* node) {
        return reinterpret_cast<const char*>(node + 1);
    };
    TreeLinks* match = nullptr;
    for (auto* node = tree.sentinel.left; node;) {
        if (std::strncmp(key(node), name, 256) < 0) {
            node = node->right;
        } else {
            match = node;
            node = node->left;
        }
    }
    if (!match || std::strncmp(name, key(match), 256) < 0) return;
    tree.count = tree.count - 1;
    reinterpret_cast<RBNodeBase*>(&tree.sentinel)->Remove(reinterpret_cast<RBNodeBase*>(match));
    const auto observed = pool_guard_100dc495;
    match->left = nullptr;
    match->right = nullptr;
    match->parent = nullptr;
    if (!(observed & 1u)) {
        register_pool_exit(pool_guard_100dc495, observed);
        check_pool_exit<pool_guard_100dc495>();
    }
    ::_memFree(match);
}

void __cdecl dxg_cpp_init_10017790() { initialize_tree(tree_100b5cb4, destroy_tree_100177e0); }
void __cdecl dxg_cpp_init_10029e80() { initialize_tree(tree_100b6b5c, destroy_tree_10029ed0); }
void __cdecl dxg_cpp_init_100348c0() { initialize_tree(tree_100b6c28, destroy_tree_10034910); }
void __cdecl dxg_cpp_init_1003bb80() { initialize_tree(tree_100b9c28, destroy_tree_1003bbd0); }
void __cdecl dxg_cpp_init_1003bc70() { initialize_tree(tree_100b9c3c, destroy_tree_1003bcc0); }

} // namespace nr::graphics
