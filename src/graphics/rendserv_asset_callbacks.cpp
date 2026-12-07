#include "../platform/msvc_alias.h"
#include "rendserv_control_services.h"
#include "rendserv_descriptor_registry.h"
#include "rendserv_renderer_state.h"
#include "../runtime/rts_startup.h"

#include <cstring>
#include <new>
#include <type_traits>

class RBNodeBase {
public:
    __declspec(dllimport) void __thiscall Remove(RBNodeBase*);
};

namespace nr::graphics {
extern "C" void __cdecl rendserv_pure_call_10029160();
extern "C" void __cdecl rendserv_noop_10004e10();
extern "C" void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
extern "C" void __fastcall rendserv_control_retain_secondary_10014280(void*);
extern "C" std::uint32_t __fastcall rendserv_zero_word_10004e00();
extern "C" void __fastcall rendserv_enable_clip_100061e0(RendservRenderer*);
using ExitCallback = void (__cdecl*)();
extern "C" ExitCallback __cdecl rendserv_append_exit_10029169(volatile ExitCallback);

namespace {
using Table = const void* const*;
using Word = std::uint32_t;
using Method = void (__thiscall*)(void*);
using Byte = unsigned char;

struct AssetName {
    Table volatile table;
    char* bytes;
};

struct CompiledTexture;
struct AssetEntry {
    AssetName name;
    CompiledTexture* volatile texture;
};

struct CacheEntry {
    char key[32];
    std::int32_t references;
};

struct TreeLinks {
    Word color;
    TreeLinks* parent;
    TreeLinks* left;
    TreeLinks* right;
};

template<class Entry>
struct Node {
    TreeLinks links;
    Entry entry;
};

template<class Entry>
struct Tree {
    Word count;
    TreeLinks end;
};

#pragma pack(push, 1)
struct CompiledTexture {
    RendservRefCounted root;
    Table volatile secondary;
    volatile Word word_0c;
    RendservControlEmbedded fields;
    RendservRefCounted inner;
    Table volatile image;
    volatile Word words_38[4];
    char* volatile cache_key;
    volatile Byte byte_4c;
    volatile Word word_4d, word_51;
    std::byte untouched_55[12];
    volatile Word word_61, word_65;
    char* volatile filename;
};
#pragma pack(pop)

struct TextureImageInput {
    std::byte prefix[8];
    const char* volatile filename;
    std::byte fields_0c[0xc];
    void* volatile compiled_view;
};

struct TextureDescriptorInput {
    std::byte prefix[0xc];
    TextureImageInput* volatile image;
};

NR_ASSERT_LAYOUT_32((sizeof(AssetName) == 8 && sizeof(AssetEntry) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(TreeLinks) == 0x10 && offsetof(Tree<AssetEntry>, end) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(Node<AssetEntry>) == 0x1c && sizeof(Node<CacheEntry>) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(Node<AssetEntry>, entry) == 0x10 && offsetof(AssetEntry, texture) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(Node<CacheEntry>, entry) == 0x10 && offsetof(CacheEntry, references) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTexture, root) == 0), "");
NR_ASSERT_LAYOUT_32((sizeof(CompiledTexture) == 0x6d && offsetof(CompiledTexture, image) == 0x34), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTexture, inner) == 0x2c && offsetof(CompiledTexture, secondary) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTexture, cache_key) == 0x48 && offsetof(CompiledTexture, word_4d) == 0x4d), "");
NR_ASSERT_LAYOUT_32((offsetof(CompiledTexture, word_61) == 0x61 && offsetof(CompiledTexture, filename) == 0x69), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureImageInput, filename) == 8), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureImageInput, compiled_view) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(TextureDescriptorInput, image) == 0xc), "");

extern const void* const name_table_100352a0[1];
extern const void* const image_table_100352a4[10];
extern const void* const inner_table_100352cc[1];
extern const void* const secondary_table_100352d0[2];
extern const void* const compiled_table_100352d8[8];
extern const void* const image_base_table_100352f8[10];

Tree<AssetEntry> names_10042c90{0, {0, &names_10042c90.end, nullptr, nullptr}};
Tree<CacheEntry> cache_10042c58{0, {0, &cache_10042c58.end, nullptr, nullptr}};
RendservDescriptorRegistration texture_descriptor_10042c7c{};
volatile Byte exit_flags_10042c6c;
volatile Byte name_node_guard_100572fe, cache_node_guard_100572fd;
volatile Byte name_exit_guard_1005729d, name_copy_exit_guard_1005729e;

void register_exit_100291e7(ExitCallback callback) { rendserv_append_exit_10029169(callback); }

void register_once(volatile Byte& guard) {
    const auto value = guard;
    if ((value & 1) == 0) {
        guard = static_cast<Byte>(value | 1);
        register_exit_100291e7(rendserv_noop_10004e10);
    }
}

void init_name_1001b020(AssetName& key) {
    key.bytes = nullptr;
    key.table = name_table_100352a0;
}

void copy_string(char* destination, const char* source) {
    char byte;
    do {
        byte = *source++;
        *destination++ = byte;
    } while (byte != '\0');
}

bool copy_name_1001b050(AssetName& key, const char* name) {
    const auto size = std::strlen(name) + 1;
    void* home = const_cast<char*>(name);
    const auto status = static_cast<int>(::_memAlloc(&home, size));
    key.bytes = status != 0 ? static_cast<char*>(home) : nullptr;
    if (key.bytes == nullptr) return false;
    copy_string(key.bytes, name);
    return true;
}

bool copy_input_name_1001b030(AssetName& key, const TextureImageInput& source) {
    return copy_name_1001b050(key, source.filename);
}

void copy_key_1001b180(AssetName& key, const AssetName& source) {
    const auto* const name = source.bytes;
    init_name_1001b020(key);
    copy_name_1001b050(key, name);
}

void destroy_name_1001b0f0(AssetName& key) {
    auto* const bytes = key.bytes;
    key.table = name_table_100352a0;
    if (bytes != nullptr) ::_memFree(bytes);
    key.bytes = nullptr;
}

// 10033990. The locale selector at 10043004 has no writer or address escape in this PE.
Byte fold_ascii(Byte value) {
    return value >= 'A' && value <= 'Z' ? static_cast<Byte>(value + ('a' - 'A')) : value;
}

bool name_less_1001b0d0(const AssetName& left, const AssetName& right) {
    auto* a = reinterpret_cast<const Byte*>(left.bytes);
    auto* b = reinterpret_cast<const Byte*>(right.bytes);
    for (;;) {
        const auto x = fold_ascii(*a++);
        const auto y = fold_ascii(*b++);
        if (x != y) return x < y;
        if (x == 0) return false;
    }
}

template<class Entry>
Entry& entry(TreeLinks* links) {
    return reinterpret_cast<Node<Entry>*>(links)->entry;
}

// 1001B2D0 and 1001B660. Children are null; end is the embedded header, not a node.
template<class Entry, class Key, class Less>
TreeLinks* find(Tree<Entry>& tree, const Key& key, Less less) {
    TreeLinks* candidate = nullptr;
    for (auto* current = tree.end.left; current != nullptr;) {
        if (less(entry<Entry>(current), key)) {
            current = current->right;
        } else {
            candidate = current;
            current = current->left;
        }
    }
    if (candidate != nullptr && !less(key, entry<Entry>(candidate))) return candidate;
    return &tree.end;
}

TreeLinks* find_texture(Tree<AssetEntry>& tree, const AssetName& name) {
    if (tree.count == 0) return &tree.end;
    auto* const root = tree.end.left;
    AssetEntry key;
    copy_key_1001b180(key.name, name);
    key.texture = entry<AssetEntry>(root).texture;
    auto* const found = find(tree, key, [](const AssetEntry& a, const AssetEntry& b) {
        return name_less_1001b0d0(a.name, b.name);
    });
    destroy_name_1001b0f0(key.name);
    return found;
}

void rotate_left(TreeLinks& node) {
    auto* const next = node.right;
    node.right = next->left;
    if (node.right != nullptr) node.right->parent = &node;
    auto* const parent = node.parent;
    next->parent = parent;
    (parent->left == &node ? parent->left : parent->right) = next;
    next->left = &node;
    node.parent = next;
}

void rotate_right(TreeLinks& node) {
    auto* const next = node.left;
    node.left = next->right;
    if (node.left != nullptr) node.left->parent = &node;
    auto* const parent = node.parent;
    next->parent = parent;
    (parent->left == &node ? parent->left : parent->right) = next;
    next->right = &node;
    node.parent = next;
}

void restore_insert_colors(TreeLinks& end, TreeLinks* node) {
    node->color = 1;
    while (node->parent != &end && node->parent->color == 1) {
        auto* parent = node->parent;
        auto* const grandparent = parent->parent;
        const bool on_left = parent == grandparent->left;
        auto* const uncle = on_left ? grandparent->right : grandparent->left;
        if (uncle != nullptr && uncle->color == 1) {
            parent->color = 0;
            uncle->color = 0;
            grandparent->color = 1;
            node = grandparent;
            continue;
        }
        if (node == (on_left ? parent->right : parent->left)) {
            node = parent;
            if (on_left) rotate_left(*node); else rotate_right(*node);
            parent = node->parent;
        }
        parent->color = 0;
        grandparent->color = 1;
        if (on_left) rotate_right(*grandparent); else rotate_left(*grandparent);
    }
    end.left->color = 0;
}

// 1001B330 and 1001B6D0 have the same insertion and rotation bodies.
// A tie takes the right branch. The native code does not suppress duplicates here.
template<class Entry, class Init, class Less>
TreeLinks* insert(Tree<Entry>& tree, const Entry& key, volatile Byte& guard, Init init, Less less) {
    register_once(guard);
    void* home = nullptr;
    if (static_cast<int>(::_memAlloc(&home, sizeof(Node<Entry>))) == 0 || home == nullptr)
        return &tree.end;
    auto* const node = ::new (home) Node<Entry>;
    node->links = {0, nullptr, nullptr, nullptr};
    init(node->entry, key);
    auto* parent = &tree.end;
    bool on_left = true;
    for (auto* current = tree.end.left; current != nullptr;) {
        parent = current;
        on_left = less(key, entry<Entry>(current));
        current = on_left ? current->left : current->right;
    }
    node->links.parent = parent;
    (on_left ? parent->left : parent->right) = &node->links;
    restore_insert_colors(tree.end, &node->links);
    ++tree.count;
    return &node->links;
}

TreeLinks* insert_texture(Tree<AssetEntry>& tree, const AssetEntry& key) {
    return insert(tree, key, name_node_guard_100572fe,
        [](AssetEntry& dst, const AssetEntry& src) {
            copy_key_1001b180(dst.name, src.name);
            dst.texture = src.texture;
        },
        [](const AssetEntry& a, const AssetEntry& b) { return name_less_1001b0d0(a.name, b.name); });
}

bool cache_key_less(const char* a, const char* b) {
    return a == b || std::strncmp(a, b, sizeof(CacheEntry::key)) < 0;
}

bool cache_less(const CacheEntry& a, const CacheEntry& b) {
    return cache_key_less(a.key, b.key);
}

TreeLinks* insert_cache_entry(Tree<CacheEntry>& tree, const CacheEntry& key) {
    return insert(tree, key, cache_node_guard_100572fd,
        [](CacheEntry& dst, const CacheEntry& src) {
            rendserv_copy_cache_key_10029540(dst.key, src.key);
            dst.references = src.references;
        },
        cache_less);
}

TreeLinks* next_node(TreeLinks* node) {
    if (auto* next = node->right) {
        while (next->left != nullptr) next = next->left;
        return next;
    }
    auto* parent = node->parent;
    while (node == parent->right) {
        node = parent;
        parent = parent->parent;
    }
    return parent;
}

void destroy_entry(AssetEntry& key) { destroy_name_1001b0f0(key.name); }
void destroy_entry(CacheEntry&) {} // 1001B910 and 1001BAB0 free no key storage.

// 1001B570 and 1001B910 use the same RTS red-black removal import.
template<class Entry>
TreeLinks* erase(Tree<Entry>& tree, TreeLinks* node, volatile Byte& guard) {
    if (tree.count == 0) return &tree.end;
    auto* const next = next_node(node);
    --tree.count;
    reinterpret_cast<RBNodeBase*>(&tree.end)->Remove(reinterpret_cast<RBNodeBase*>(node));
    node->left = nullptr;
    node->right = nullptr;
    node->parent = nullptr;
    register_once(guard);
    destroy_entry(entry<Entry>(node));
    register_once(guard);
    ::_memFree(node);
    return next;
}

// 1001BA10 and 1001BAB0 delete nodes postorder without releasing the texture.
template<class Entry>
void clear_branch(Tree<Entry>& tree, TreeLinks* node, volatile Byte& guard) {
    if (node == nullptr) return;
    clear_branch(tree, node->left, guard);
    auto* const right = node->right;
    node->left = nullptr;
    clear_branch(tree, right, guard);
    node->right = nullptr;
    if constexpr (std::is_same_v<Entry, AssetEntry>) register_once(guard);
    destroy_entry(entry<Entry>(node));
    register_once(guard);
    if constexpr (std::is_same_v<Entry, CacheEntry>) register_once(guard);
    ::_memFree(node);
    --tree.count;
}

template<class Entry>
void clear_tree(Tree<Entry>& tree, volatile Byte& guard, Byte flag) {
    const auto flags = exit_flags_10042c6c;
    if (flags & flag) return;
    exit_flags_10042c6c = static_cast<Byte>(flags | flag);
    if (auto* const root = tree.end.left) {
        clear_branch(tree, root->left, guard);
        root->left = nullptr;
        clear_branch(tree, root->right, guard);
        root->right = nullptr;
        register_once(guard);
        destroy_entry(entry<Entry>(root));
        register_once(guard);
        ::_memFree(root);
    }
    tree.end.left = nullptr;
    tree.count = 0;
}

void __cdecl clear_names_1001a970() { clear_tree(names_10042c90, name_node_guard_100572fe, 1); }
void __cdecl clear_cache_1001aa60() { clear_tree(cache_10042c58, cache_node_guard_100572fd, 2); }

// 1001AE20. The allocation used for lookup is separate from the stored filename.
void destroy_texture_1001ae20(CompiledTexture& texture) {
    texture.root.table = compiled_table_100352d8;
    texture.secondary = secondary_table_100352d0;
    texture.inner.table = inner_table_100352cc;
    texture.image = image_table_100352a4;

    AssetName name;
    init_name_1001b020(name);
    if (copy_name_1001b050(name, texture.filename)) {
        auto& names = names_10042c90;
        if (auto* const node = find_texture(names, name); node != &names.end)
            erase(names, node, name_node_guard_100572fe);

        if (auto* const key = texture.cache_key) {
            CacheEntry probe;
            rendserv_copy_cache_key_10029540(probe.key, key);
            auto& cache = cache_10042c58;
            auto* node = &cache.end;
            if (cache.count != 0) {
                probe.references = entry<CacheEntry>(cache.end.left).references;
                node = static_cast<TreeLinks*>(rendserv_find_cache_node_1001b660(&cache, probe.key));
            }
            if (node != &cache.end) {
                const auto count = entry<CacheEntry>(node).references;
                erase(cache, node, cache_node_guard_100572fd);
                if (count > 1) {
                    probe.references = count - 1;
                    insert_cache_entry(cache, probe);
                }
            }
            if (auto* const saved = texture.cache_key) ::_memFree(saved);
            texture.cache_key = nullptr;
        }
        if (auto* const filename = texture.filename) ::_memFree(filename);
        texture.filename = nullptr;
    }
    destroy_name_1001b0f0(name);
    texture.inner.table = rendserv_control_table_10034b54;
    texture.root.table = rendserv_control_table_10034a00;
}

CompiledTexture* construct_texture_1001b1e0(void* memory) {
    auto* const texture = ::new (memory) CompiledTexture;
    texture->root.references = 1;
    texture->secondary = rendserv_control_table_10034a70;
    texture->word_0c = 0;
    for (auto& word : texture->fields.words) word = 0;
    texture->fields.flag = 0;
    texture->inner.references = 2;
    texture->inner.table = rendserv_control_table_10034b54;
    texture->image = image_base_table_100352f8;
    for (auto& word : texture->words_38) word = 0;
    texture->cache_key = nullptr;
    texture->byte_4c = 0;
    texture->word_61 = 0;
    texture->word_65 = 0;
    texture->filename = nullptr;
    texture->root.table = compiled_table_100352d8;
    texture->secondary = secondary_table_100352d0;
    texture->inner.table = inner_table_100352cc;
    texture->image = image_table_100352a4;
    return texture;
}

void __fastcall retain_name_view_1001bbe0(void* view) {
    rendserv_control_retain_secondary_10014280(static_cast<std::byte*>(view) - 0x2c);
}

bool __fastcall release_texture_1001b260(void* secondary) {
    auto* const root = reinterpret_cast<RendservRefCounted*>(static_cast<std::byte*>(secondary) - 8);
    rendserv_ref_release_10005260(root);
    return false;
}

bool __fastcall release_name_view_1001bbf0(void* view) {
    return release_texture_1001b260(static_cast<std::byte*>(view) - 0x2c);
}

void* __fastcall delete_texture_1001b290(CompiledTexture* texture, void*, Word flags) {
    destroy_texture_1001ae20(*texture);
    if (flags & 1u) ::_memFree(texture);
    return texture;
}

void* __fastcall delete_inner_1001bbd0(void* inner, void*, Word flags) {
    return delete_texture_1001b290(
        reinterpret_cast<CompiledTexture*>(static_cast<std::byte*>(inner) - 0x2c), nullptr, flags);
}

void* __fastcall delete_name_1001b1b0(AssetName* name, void*, Word flags) {
    destroy_name_1001b0f0(*name);
    if (flags & 1u) ::_memFree(name);
    return name;
}

const char* __fastcall texture_type_1001b280() { return "CompiledTexture"; }
void* __fastcall texture_self_1000f3a0(void* texture) { return texture; }
Word __fastcall image_word_1001b270(void* image) {
    auto* const texture = reinterpret_cast<CompiledTexture*>(static_cast<std::byte*>(image) - 0x34);
    return texture->word_4d;
}
Word __fastcall image_word_10004d80(void* image) {
    auto* const texture = reinterpret_cast<CompiledTexture*>(static_cast<std::byte*>(image) - 0x34);
    return texture->word_51;
}
Word __fastcall image_fail7_1001afd0(void*, void*, Word, Word, Word, Word, Word, Word, Word) { return 0; }
Word __fastcall image_fail7_1001afe0(void*, void*, Word, Word, Word, Word, Word, Word, Word) { return 0; }
Word __fastcall image_fail8_1001aff0(void*, void*, Word, Word, Word, Word, Word, Word, Word, Word) { return 0; }
Word __fastcall image_fail8_1001b000(void*, void*, Word, Word, Word, Word, Word, Word, Word, Word) { return 0; }

#define ENTRY(fn) reinterpret_cast<const void*>(&fn)
const void* const name_table_100352a0[1]{ENTRY(delete_name_1001b1b0)};
const void* const image_table_100352a4[10]{
    ENTRY(retain_name_view_1001bbe0), ENTRY(release_name_view_1001bbf0),
    ENTRY(rendserv_zero_word_10004e00), ENTRY(rendserv_zero_word_10004e00),
    ENTRY(image_word_1001b270), ENTRY(image_word_10004d80),
    ENTRY(image_fail8_1001aff0), ENTRY(image_fail7_1001afd0),
    ENTRY(image_fail8_1001b000), ENTRY(image_fail7_1001afe0),
};
const void* const inner_table_100352cc[1]{ENTRY(delete_inner_1001bbd0)};
const void* const secondary_table_100352d0[2]{
    ENTRY(rendserv_control_retain_secondary_10014280), ENTRY(release_texture_1001b260),
};
const void* const compiled_table_100352d8[8]{
    ENTRY(texture_type_1001b280), ENTRY(delete_texture_1001b290), ENTRY(texture_self_1000f3a0),
    ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_noop_10004e10),
    ENTRY(rendserv_noop_10004e10), ENTRY(rendserv_ignore_word_10026f50),
};
const void* const image_base_table_100352f8[10]{
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_pure_call_10029160),
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_pure_call_10029160),
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_pure_call_10029160),
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_pure_call_10029160),
    ENTRY(rendserv_pure_call_10029160), ENTRY(rendserv_pure_call_10029160),
};
#undef ENTRY

void publish_retained_image(void* volatile* output, TreeLinks* node) {
    auto* const texture = entry<AssetEntry>(node).texture;
    auto* const image = texture != nullptr ? &texture->image : nullptr;
    const auto table = *image;
    auto* const receiver = const_cast<Table*>(image);
    *output = receiver;
    reinterpret_cast<Method>(const_cast<void*>(table[0]))(receiver);
}

CompiledTexture* texture_from_image(void* image) {
    if (image == nullptr) return nullptr;
    return reinterpret_cast<CompiledTexture*>(
        reinterpret_cast<std::uintptr_t>(image) - offsetof(CompiledTexture, image));
}
} // namespace

extern "C" void __fastcall rendserv_notify_active_100061c0(RendservRenderer* renderer) {
    reinterpret_cast<Method>(const_cast<void*>(renderer->table[96]))(renderer);
    rendserv_enable_clip_100061e0(rendserv_active_renderer_10042244);
}

extern "C" void __cdecl rendserv_copy_cache_key_10029540(char* destination, const char* source) {
    constexpr std::size_t size = sizeof(CacheEntry::key);
    std::size_t i = 0;
    for (; i < size; ++i) {
        if ((destination[i] = source[i]) == '\0') break;
    }
    if (i < size) std::memset(destination + i + 1, 0, size - i - 1);
}

extern "C" void* __cdecl rendserv_find_cache_node_1001b660(void* tree, const char* key) {
    auto child = [](const void* base, std::size_t offset) {
        unsigned char* pointer;
        std::memcpy(&pointer, static_cast<const unsigned char*>(base) + offset, sizeof pointer);
        return pointer;
    };
    const char* candidateKey = nullptr;
    unsigned char* candidate = nullptr;
    for (auto* node = child(tree, 0xc); node != nullptr;) {
        const auto* name = reinterpret_cast<const char*>(node + 0x10);
        if (cache_key_less(name, key)) node = child(node, 0xc);
        else {
            candidate = node;
            candidateKey = name;
            node = child(node, 8);
        }
    }
    if (candidate && !cache_key_less(key, candidateKey)) return candidate;
    return static_cast<unsigned char*>(tree) + 4;
}

extern "C" void __cdecl rendserv_asset_init_1001a920() {
    names_10042c90 = {0, {0, &names_10042c90.end, nullptr, nullptr}};
    register_exit_100291e7(clear_names_1001a970);
}

extern "C" void __cdecl rendserv_asset_cache_init_1001aa10() {
    cache_10042c58 = {0, {0, &cache_10042c58.end, nullptr, nullptr}};
    register_exit_100291e7(clear_cache_1001aa60);
}

extern "C" void __cdecl rendserv_asset_key_init_1001b120() {
    const auto first = name_exit_guard_1005729d;
    if ((first & 1) == 0) name_exit_guard_1005729d = static_cast<Byte>(first | 1);
    register_exit_100291e7(rendserv_noop_10004e10);
    const auto second = name_copy_exit_guard_1005729e;
    if ((second & 1) == 0) name_copy_exit_guard_1005729e = static_cast<Byte>(second | 1);
    register_exit_100291e7(rendserv_noop_10004e10);
}

extern "C" void __fastcall rendserv_asset_notify_1001ab10(RendservRenderer*, void*, Word, Word) {}
extern "C" float __fastcall rendserv_asset_time_1001ab20(RendservRenderer*, void*) { return 0.0f; }
extern "C" Word __fastcall rendserv_asset_validate_1001b010(RendservRenderer*, void*, Word, Word) { return 1; }

extern "C" Word __fastcall rendserv_asset_acquire_1001ab30(
    RendservRenderer* renderer, void*, void** output, const void* input, Word) {
    auto* const out = static_cast<void* volatile*>(output);
    const auto& source = *static_cast<const TextureImageInput*>(input);
    AssetName name;
    init_name_1001b020(name);
    if (!copy_input_name_1001b030(name, source)) {
        destroy_name_1001b0f0(name);
        return 0;
    }

    auto& names = names_10042c90;
    if (auto* const found = find_texture(names, name); found != &names.end) {
        publish_retained_image(out, found);
        rendserv_notify_active_100061c0(renderer);
        destroy_name_1001b0f0(name);
        return 1;
    }

    void* home = const_cast<void*>(input);
    if (static_cast<int>(::_memAlloc(&home, sizeof(CompiledTexture))) != 0 && home != nullptr) {
        auto* const texture = construct_texture_1001b1e0(home);
        const auto size = std::strlen(source.filename) + 1;
        void* filename;
        const auto status = static_cast<int>(::_memAlloc(&filename, size));
        auto* const owned = status != 0 ? static_cast<char*>(filename) : nullptr;
        texture->filename = owned;
        if (owned == nullptr) {
            // At 1001AC4A stock skips both output clearing and texture release.
            destroy_name_1001b0f0(name);
            return 0;
        }
        copy_string(owned, source.filename);

        AssetEntry key;
        copy_key_1001b180(key.name, name);
        key.texture = texture;
        auto* const inserted = insert_texture(names, key);
        destroy_name_1001b0f0(key.name);
        if (inserted != &names.end) {
            *out = const_cast<Table*>(&texture->image);
            rendserv_notify_active_100061c0(renderer);
            destroy_name_1001b0f0(name);
            return 1;
        }
        rendserv_ref_release_10005260(&texture->root);
    }
    *out = nullptr;
    rendserv_notify_active_100061c0(renderer);
    destroy_name_1001b0f0(name);
    return 0;
}

extern "C" Word __fastcall rendserv_asset_lookup_1001ad00(
    RendservRenderer*, void*, void** output, const char* filename, Word) {
    auto* const out = static_cast<void* volatile*>(output);
    AssetName name;
    init_name_1001b020(name);
    if (!copy_name_1001b050(name, filename)) {
        destroy_name_1001b0f0(name);
        return 0;
    }
    auto& names = names_10042c90;
    auto* const found = find_texture(names, name);
    if (found == &names.end) *out = nullptr;
    else publish_retained_image(out, found);
    destroy_name_1001b0f0(name);
    return found != &names.end ? 1u : 0u;
}

extern "C" RendservRefCounted* __cdecl rendserv_compile_texture_descriptor_1001adc0(
    void* volatile descriptor_home) {
    auto* const image = static_cast<const TextureDescriptorInput*>(descriptor_home)->image;
    if (auto* const texture = texture_from_image(image->compiled_view)) {
        const auto table = texture->secondary;
        auto* const receiver = const_cast<Table*>(&texture->secondary);
        reinterpret_cast<Method>(const_cast<void*>(table[0]))(receiver);
        return &texture->root;
    }

    using AcquireImage = Word (__thiscall*)(RendservRenderer*, void**, const void*, Word);
    auto* const renderer = rendserv_active_renderer_10042244;
    const auto acquire = reinterpret_cast<AcquireImage>(const_cast<void*>(renderer->table[61]));
    // 1001ADF2 uses the descriptor argument as the output cell, not image+0x18.
    if (acquire(renderer, const_cast<void**>(&descriptor_home), image, 1) != 1) return nullptr;
    return reinterpret_cast<RendservRefCounted*>(texture_from_image(descriptor_home));
}

extern "C" RendservRefCounted* __cdecl rendserv_texture_descriptor_factory_1001b170(void* descriptor) {
    return rendserv_compile_texture_descriptor_1001adc0(descriptor);
}

extern "C" void __cdecl rendserv_register_texture_descriptor_1001a8f0() {
    rendserv_register_descriptor(&texture_descriptor_10042c7c, "TextureDescriptor",
                                 rendserv_texture_descriptor_factory_1001b170);
}

// Startup cell 10038220 points here.
extern "C" void __cdecl rendserv_texture_descriptor_init_1001a8e0() {
    rendserv_register_texture_descriptor_1001a8f0();
}
} // namespace nr::graphics
