#include "../platform/msvc_alias.h"
#include "../runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr::graphics {

using RendservExitCallback = void (__cdecl*)();

// These two routines use the render server's own CRT state.
extern "C" RendservExitCallback __cdecl rendserv_append_exit_10029169(RendservExitCallback);
extern "C" void __cdecl rendserv_crt_fatal_10029ee0(int);

// rendserv.dll 10029160. Several base tables share this pure-call entry.
extern "C" void __cdecl rendserv_pure_call_10029160() {
    rendserv_crt_fatal_10029ee0(25);
}

extern "C" void __cdecl rendserv_noop_10004e10() {}

namespace {
struct PersistentObjectView;
using PureCall = void (__cdecl*)();
using DeletingDestructor = PersistentObjectView* (__fastcall*)(
    PersistentObjectView*, void*, std::uint32_t);

struct PersistentTable {
    PureCall transfer;
    PureCall class_name;
    DeletingDestructor destroy;
};

struct PersistentObjectView {
    const PersistentTable* volatile table;
    volatile std::uint32_t references;
};

using LoadingFactory = ::PersistentObject* (__cdecl*)();
struct LoadingRecord {
    ::PersistentLoadingInfo* next;
    const char* name;
    LoadingFactory factory;
};

struct ArchiveHashEntryView {
    void* object;
    long key;
    ArchiveHashEntryView* next;
};

#pragma pack(push, 1)
struct TreeNode {
    std::uint32_t color_or_tag;
    TreeNode* parent;
    TreeNode* volatile left;
    TreeNode* volatile right;
};

struct ClassTree {
    volatile std::uint32_t count;
    TreeNode sentinel;
};

struct ArchiveView {
    PapyFile* file;
    std::uint8_t owns_file;
    std::uint32_t direction;
    std::uint8_t close_required;
    std::uint8_t must_load_mips;
    std::uint32_t next_identifier;
    ArchiveHashEntryView* buckets[0x1000];
    ClassTree names;
    ClassTree identifiers;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(long) == 4 && sizeof(success) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(PersistentTable) == 12 && offsetof(PersistentTable, destroy) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(PersistentObjectView) == 8 && offsetof(PersistentObjectView, references) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(LoadingRecord) == 12 && offsetof(LoadingRecord, name) == 4 &&
              offsetof(LoadingRecord, factory) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveHashEntryView) == 12 && offsetof(ArchiveHashEntryView, key) == 4 &&
              offsetof(ArchiveHashEntryView, next) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(TreeNode) == 0x10 && offsetof(TreeNode, parent) == 4 &&
              offsetof(TreeNode, left) == 8 && offsetof(TreeNode, right) == 12), "");
NR_ASSERT_LAYOUT_32((sizeof(ClassTree) == 0x14 && offsetof(ClassTree, sentinel) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(ArchiveView, owns_file) == 4 && offsetof(ArchiveView, direction) == 5 &&
              offsetof(ArchiveView, close_required) == 9 && offsetof(ArchiveView, must_load_mips) == 0xa &&
              offsetof(ArchiveView, next_identifier) == 0xb && offsetof(ArchiveView, buckets) == 0xf &&
              offsetof(ArchiveView, names) == 0x400f && offsetof(ArchiveView, identifiers) == 0x4023 &&
              sizeof(ArchiveView) == 0x4037), "");

PersistentObjectView* __fastcall delete_persistent_10001050(
    PersistentObjectView*, void*, std::uint32_t);

const PersistentTable persistent_table_100341e4{
    rendserv_pure_call_10029160, rendserv_pure_call_10029160, delete_persistent_10001050,
};

PersistentObjectView* __fastcall delete_persistent_10001050(
    PersistentObjectView* object, void*, std::uint32_t flags) {
    object->table = &persistent_table_100341e4;
    if ((flags & 1u) != 0)
        ::_memFree(object);
    return object;
}

volatile std::uint8_t identifier_exit_guard_10057595;
volatile std::uint8_t name_exit_guard_10057596;

int __cdecl register_exit_100291e7(RendservExitCallback callback) {
    return rendserv_append_exit_10029169(callback) != nullptr ? 0 : -1;
}

void register_tree_exit(volatile std::uint8_t& guard, std::uint8_t observed) {
    if ((observed & 1u) != 0)
        return;
    guard = static_cast<std::uint8_t>(observed | 1u);
    register_exit_100291e7(rendserv_noop_10004e10);
}

void initialize_tree(ClassTree& tree) {
    tree.count = 0;
    tree.sentinel.color_or_tag = 0;
    tree.sentinel.parent = &tree.sentinel;
    tree.sentinel.left = nullptr;
    tree.sentinel.right = nullptr;
}

// 10003f90 and 10004020 use the same postorder cleanup with separate guards.
void release_branch(ClassTree& tree, TreeNode* node, volatile std::uint8_t& guard) {
    if (auto* const left = node->left)
        release_branch(tree, left, guard);
    auto* const right = node->right;
    node->left = nullptr;
    if (right != nullptr)
        release_branch(tree, right, guard);
    const auto observed = guard;
    node->right = nullptr;
    if ((observed & 1u) == 0) {
        register_tree_exit(guard, observed);
        register_tree_exit(guard, guard);
    }
    ::_memFree(node);
    tree.count = tree.count - 1u;
}

// The root stays in the sentinel until after RTS frees it.
void release_tree(ClassTree& tree, volatile std::uint8_t& guard) {
    if (auto* const root = tree.sentinel.left) {
        if (auto* const left = root->left)
            release_branch(tree, left, guard);
        auto* const right = root->right;
        root->left = nullptr;
        if (right != nullptr)
            release_branch(tree, right, guard);
        root->right = nullptr;
        register_tree_exit(guard, guard);
        register_tree_exit(guard, guard);
        ::_memFree(root);
        const auto count = tree.count;
        tree.sentinel.left = nullptr;
        tree.count = count - 1u;
    }
    tree.sentinel.left = nullptr;
    tree.count = 0;
}

std::uint32_t receiver_word(const void* object, std::size_t offset) {
    std::uint32_t value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof(value));
    return value;
}
} // namespace

// The fastcall entries use ECX for the stock this pointer. The unused EDX
// argument leaves the remaining arguments and stack cleanup in thiscall form.
extern "C" void* __fastcall rendserv_construct_persistent_10001020(void* receiver) {
    auto* const object = static_cast<PersistentObjectView*>(receiver);
    object->references = 0;
    object->table = &persistent_table_100341e4;
    return object;
}

extern "C" void __fastcall rendserv_add_persistent_ref_10001030(void* receiver) {
    auto& references = static_cast<PersistentObjectView*>(receiver)->references;
    references = references + 1u;
}

extern "C" void __fastcall rendserv_destroy_persistent_10001040(void* receiver) {
    static_cast<PersistentObjectView*>(receiver)->table = &persistent_table_100341e4;
}

extern "C" ::PersistentLoadingInfo* __fastcall rendserv_construct_loading_info_10001070(
    ::PersistentLoadingInfo* object, void*, const char* name, LoadingFactory factory) {
    auto* const record = reinterpret_cast<LoadingRecord*>(object);
    record->name = name;
    record->factory = factory;
    auto** const head = nr2003::core::LoadingHeadAccess::getHead();
    auto* const previous = *head;
    *head = object;
    record->next = previous;
    return object;
}

extern "C" void* __fastcall rendserv_construct_archive_hash_entry_100010a0(
    void* receiver, void*, void* object, long key, void* next) {
    auto* const entry = static_cast<ArchiveHashEntryView*>(receiver);
    entry->object = object;
    entry->key = key;
    entry->next = static_cast<ArchiveHashEntryView*>(next);
    return entry;
}

extern "C" void* __fastcall rendserv_construct_archive_100010c0(void* receiver) {
    auto* const archive = static_cast<ArchiveView*>(receiver);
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
    return archive;
}

extern "C" void __fastcall rendserv_destroy_archive_10001130(void* receiver) {
    auto* const archive = static_cast<ArchiveView*>(receiver);
    if (archive->close_required != 0)
        reinterpret_cast<::Archive*>(receiver)->CloseArchive();
    reinterpret_cast<::ArchiveHashTable*>(archive->buckets)->freeTable();
    release_tree(archive->identifiers, identifier_exit_guard_10057595);
    release_tree(archive->names, name_exit_guard_10057596);
}

extern "C" bool __fastcall rendserv_archive_is_reading_10001220(const void* receiver) {
    return static_cast<const ArchiveView*>(receiver)->direction == 0;
}

// The stock bool getter and setter move the original byte without normalizing it.
extern "C" std::uint8_t __fastcall rendserv_archive_get_mips_10001230(const void* receiver) {
    return static_cast<const ArchiveView*>(receiver)->must_load_mips;
}

extern "C" void __fastcall rendserv_archive_set_mips_10001240(void* receiver, void*, std::uint8_t value) {
    static_cast<ArchiveView*>(receiver)->must_load_mips = value;
}

// Both pairs of stock exports share a body. Return the original EAX word for
// getClassName / FileID and getConstructor / SectionName, respectively.
extern "C" std::uint32_t __fastcall rendserv_get_loading_class_name_10023650(const void* receiver) {
    return receiver_word(receiver, offsetof(LoadingRecord, name));
}

extern "C" std::uint32_t __fastcall rendserv_get_loading_constructor_10005c10(const void* receiver) {
    return receiver_word(receiver, offsetof(LoadingRecord, factory));
}
} // namespace nr::graphics
