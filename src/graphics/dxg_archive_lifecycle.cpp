#include "../platform/msvc_alias.h"
#include "ogl_archive_close.h"
#include "ogl_archive_free_table.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {

void __cdecl pure_call_10085c1c();
std::int32_t __cdecl dxg_crt_atexit_10085ca3(void (__cdecl*)());
void __cdecl dxg_empty_exit_callback_10027a00();

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using LoadingFactory = PersistentObject* (__cdecl*)();

struct PersistentRecord;
struct PersistentTable {
    void (__cdecl* transfer)();
    void (__cdecl* class_name)();
    PersistentRecord* (__fastcall* destroy)(PersistentRecord*, void*, Word);
};
struct PersistentRecord {
    const PersistentTable* volatile table;
    volatile Word references;
};
struct LoadingRecord {
    PersistentLoadingInfo* volatile next;
    const char* volatile name;
    LoadingFactory volatile factory;
};
struct ArchiveHashEntry {
    void* object;
    long key;
    ArchiveHashEntry* next;
};

#pragma pack(push, 1)
struct TreeNode {
    Word tag;
    TreeNode* parent;
    TreeNode* volatile left;
    TreeNode* volatile right;
};
struct ClassTree {
    volatile Word count;
    TreeNode sentinel;
};
struct ArchiveRecord {
    PapyFile* file;
    Byte owns_file;
    Word direction;
    Byte close_required;
    Byte must_load_mips;
    Word next_identifier;
    ArchiveHashEntry* buckets[0x1000];
    ClassTree names;
    ClassTree identifiers;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(long) == 4 && sizeof(success) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(PersistentTable) == 0xc && offsetof(PersistentTable, destroy) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(PersistentRecord) == 8 && offsetof(PersistentRecord, references) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(LoadingRecord) == 0xc && offsetof(LoadingRecord, name) == 4 &&
              offsetof(LoadingRecord, factory) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveHashEntry) == 0xc && offsetof(ArchiveHashEntry, key) == 4 &&
              offsetof(ArchiveHashEntry, next) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(TreeNode) == 0x10 && offsetof(TreeNode, parent) == 4 &&
              offsetof(TreeNode, left) == 8 && offsetof(TreeNode, right) == 0xc), "");
NR_ASSERT_LAYOUT_32((sizeof(ClassTree) == 0x14 && offsetof(ClassTree, sentinel) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveRecord) == 0x4037 && offsetof(ArchiveRecord, owns_file) == 4 &&
              offsetof(ArchiveRecord, direction) == 5 && offsetof(ArchiveRecord, close_required) == 9 &&
              offsetof(ArchiveRecord, must_load_mips) == 0xa && offsetof(ArchiveRecord, next_identifier) == 0xb &&
              offsetof(ArchiveRecord, buckets) == 0xf && offsetof(ArchiveRecord, names) == 0x400f &&
              offsetof(ArchiveRecord, identifiers) == 0x4023), "");

PersistentRecord* __fastcall delete_persistent_10001070(PersistentRecord*, void*, Word);

// The three HIGHLOW relocations end at 1009522C, before the float at 10095230.
const PersistentTable persistent_table_10095224{
    pure_call_10085c1c, pure_call_10085c1c, delete_persistent_10001070,
};

PersistentRecord* __fastcall delete_persistent_10001070(PersistentRecord* object, void*, Word flags) {
    object->table = &persistent_table_10095224;
    if (flags & 1u)
        ::_memFree(object);
    return object;
}

volatile Byte identifier_pool_guard_100e1535;
volatile Byte name_pool_guard_100e1536;
// The native code only uses the two pool addresses as identities here.
alignas(32) Byte identifier_pool_100e14e0;
alignas(32) Byte name_pool_100e1500;

void register_pool_exit(volatile Byte& guard, Byte observed) {
    if (!(observed & 1u)) {
        guard = static_cast<Byte>(observed | 1u);
        dxg_crt_atexit_10085ca3(dxg_empty_exit_callback_10027a00);
    }
}

void initialize_tree(ClassTree& tree) {
    tree.count = 0;
    tree.sentinel.tag = 0;
    tree.sentinel.parent = nullptr;
    tree.sentinel.left = nullptr;
    tree.sentinel.right = nullptr;
    tree.sentinel.parent = &tree.sentinel;
}

// 10003FD0 and 10004060 use the same traversal with separate guards.
void release_branch(ClassTree& tree, TreeNode* node, volatile Byte& guard);

void release_children(ClassTree& tree, TreeNode* node, volatile Byte& guard) {
    if (auto* const left = node->left)
        release_branch(tree, left, guard);
    auto* const right = node->right;
    node->left = nullptr;
    if (right != nullptr)
        release_branch(tree, right, guard);
}

void release_branch(ClassTree& tree, TreeNode* node, volatile Byte& guard) {
    if (node == nullptr)
        return;
    release_children(tree, node, guard);
    const auto observed = guard;
    node->right = nullptr;
    if (!(observed & 1u)) {
        register_pool_exit(guard, observed);
        register_pool_exit(guard, guard);
    }
    ::_memFree(node);
    tree.count = tree.count - 1u;
}

template <auto access_pool>
void release_tree(ClassTree& tree, volatile Byte& guard) {
    if (auto* const root = tree.sentinel.left) {
        release_children(tree, root, guard);
        root->right = nullptr;
        access_pool();
        access_pool();
        ::_memFree(root);
        const auto count = tree.count;
        tree.sentinel.left = nullptr;
        tree.count = count - 1u;
    }
    tree.sentinel.left = nullptr;
    tree.count = 0;
}

Word receiver_word(const void* receiver, std::size_t offset) {
    Word value;
    std::memcpy(&value, static_cast<const std::byte*>(receiver) + offset, sizeof(value));
    return value;
}
} // namespace

void* __cdecl dxg_archive_name_pool_100040f0() {
    register_pool_exit(name_pool_guard_100e1536, name_pool_guard_100e1536);
    return &name_pool_100e1500;
}

void* __cdecl dxg_archive_identifier_pool_10004120() {
    register_pool_exit(identifier_pool_guard_100e1535, identifier_pool_guard_100e1535);
    return &identifier_pool_100e14e0;
}

// ECX carries this. An unused EDX parameter leaves explicit arguments on the
// stack and preserves thiscall cleanup. Constructors return this in EAX.
extern "C" void* __fastcall dxg_construct_persistent_10001040(void* receiver) {
    auto* const object = static_cast<PersistentRecord*>(receiver);
    object->references = 0;
    object->table = &persistent_table_10095224;
    return receiver;
}

extern "C" void __fastcall dxg_add_persistent_ref_10001050(void* receiver) {
    auto& references = static_cast<PersistentRecord*>(receiver)->references;
    references = references + 1u;
}

extern "C" void __fastcall dxg_destroy_persistent_10001060(void* receiver) {
    static_cast<PersistentRecord*>(receiver)->table = &persistent_table_10095224;
}

extern "C" PersistentLoadingInfo* __fastcall dxg_construct_loading_info_10001090(
    PersistentLoadingInfo* receiver, void*, const char* name, LoadingFactory factory) {
    auto* const record = reinterpret_cast<LoadingRecord*>(receiver);
    record->name = name;
    record->factory = factory;
    auto* const head = nr2003::core::LoadingHeadAccess::getHead();
    auto* const previous = *head;
    *head = receiver;
    record->next = previous;
    return receiver;
}

// ProfileValue::FileID and ::SectionName share these two stock entry points.
extern "C" std::uint32_t __fastcall dxg_get_loading_class_name_100010c0(const void* receiver) {
    return receiver_word(receiver, offsetof(LoadingRecord, name));
}

extern "C" std::uint32_t __fastcall dxg_get_loading_constructor_100010d0(const void* receiver) {
    return receiver_word(receiver, offsetof(LoadingRecord, factory));
}

extern "C" void* __fastcall dxg_construct_archive_hash_entry_100010e0(
    void* receiver, void*, void* object, long key, void* next) {
    auto* const entry = static_cast<ArchiveHashEntry*>(receiver);
    entry->object = object;
    entry->key = key;
    entry->next = static_cast<ArchiveHashEntry*>(next);
    return receiver;
}

extern "C" void* __fastcall dxg_construct_archive_10001100(void* receiver) {
    auto* const archive = static_cast<ArchiveRecord*>(receiver);
    archive->must_load_mips = 1;
    archive->next_identifier = 1;
    archive->file = nullptr;
    archive->owns_file = 0;
    archive->direction = 0;
    archive->close_required = 0;
    for (auto& bucket : archive->buckets)
        bucket = nullptr;
    initialize_tree(archive->names);
    initialize_tree(archive->identifiers);
    return receiver;
}

extern "C" void __fastcall dxg_destroy_archive_10001170(void* receiver) {
    auto* const archive = static_cast<ArchiveRecord*>(receiver);
    if (archive->close_required != 0)
        ::ogl_archive_close_import(receiver);
    ::ogl_archive_free_table_import(archive->buckets);
    release_tree<dxg_archive_identifier_pool_10004120>(archive->identifiers, identifier_pool_guard_100e1535);
    release_tree<dxg_archive_name_pool_100040f0>(archive->names, name_pool_guard_100e1536);
}

extern "C" std::uint32_t __fastcall dxg_archive_is_reading_10001260(const void* receiver) {
    return static_cast<const ArchiveRecord*>(receiver)->direction == 0;
}

// The stock bool getter and setter copy the byte without normalizing it.
extern "C" std::uint8_t __fastcall dxg_archive_get_mips_10001270(const void* receiver) {
    return static_cast<const ArchiveRecord*>(receiver)->must_load_mips;
}

extern "C" void __fastcall dxg_archive_set_mips_10001280(void* receiver, void*, std::uint8_t value) {
    static_cast<ArchiveRecord*>(receiver)->must_load_mips = value;
}

} // namespace nr::graphics
