#include "../physics/persistent_archive.h"
#include "../runtime/rts.h"
#include "config_crt_data.h"

#include <cstdint>

namespace nr2003::menus::config {
using nr::physics::PersistentArchiveFrame;
using nr::physics::PersistentArchiveNodeView;

char* __cdecl bounded_copy_00424900(char*, const char*, std::uint32_t);
void __cdecl pure_call_004249fe();
void __cdecl unused_exit_00402960();
std::int32_t __cdecl register_exit_00424a85(CrtInitializer);
void __fastcall release_archive_names_004027e0(PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
void __fastcall release_archive_ids_00402870(PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
extern std::uint8_t volatile config_archive_id_guard_004470b5;
extern std::uint8_t volatile config_archive_name_guard_004470b6;
extern std::uint32_t volatile config_random_seed_00446ce4[2];

namespace {
struct PersistentBase;
using DeletePersistent = PersistentBase* (__fastcall*)(PersistentBase*, void*, std::uint32_t);
struct PersistentTable {
    void (__cdecl* transfer)();
    void (__cdecl* class_name)();
    DeletePersistent deleting_destructor;
};
struct PersistentBase {
    PersistentTable const* volatile table;
    std::uint32_t volatile references;
};
struct LoadingRecord {
    ::PersistentLoadingInfo* next;
    const char* name;
    ::PersistentObject* (__cdecl* construct)();
};
struct ArchiveHashEntry { void* object; long key; ArchiveHashEntry* next; };
static_assert(sizeof(PersistentBase) == 8);
static_assert(sizeof(LoadingRecord) == 12);
static_assert(sizeof(ArchiveHashEntry) == 12);

PersistentBase* __fastcall delete_persistent_base_004010a0(PersistentBase*, void*, std::uint32_t);
PersistentTable const persistent_base_table_0042f2d0{pure_call_004249fe, pure_call_004249fe, delete_persistent_base_004010a0};

PersistentBase* __fastcall delete_persistent_base_004010a0(PersistentBase* object, void*, std::uint32_t flags) {
    object->table = &persistent_base_table_0042f2d0;
    if ((flags & 1u) != 0)
        ::_memFree(object);
    return object;
}

void initialize_tree(PersistentArchiveNodeView& tree) {
    tree.field_00 = 0;
    tree.field_04 = nullptr;
    tree.left = nullptr;
    tree.right = nullptr;
    tree.field_04 = &tree;
}

void register_tree_exit(std::uint8_t volatile& guard) {
    const auto flags = guard;
    if ((flags & 1u) == 0) {
        guard = flags | 1u;
        register_exit_00424a85(unused_exit_00402960);
    }
}

using ReleaseBranch = void (__fastcall*)(PersistentArchiveNodeView*, void*, PersistentArchiveNodeView*);
void release_tree(PersistentArchiveNodeView& tree, ReleaseBranch release, std::uint8_t volatile& guard) {
    if (auto* const root = tree.left) {
        if (auto* const child = root->left) release(&tree, nullptr, child);
        auto* const child = root->right;
        root->left = nullptr;
        if (child != nullptr) release(&tree, nullptr, child);
        root->right = nullptr;
        register_tree_exit(guard);
        register_tree_exit(guard);
        ::_memFree(root);
        const auto count = tree.field_00;
        tree.left = nullptr;
        tree.field_00 = count - 1;
    }
    tree.left = nullptr;
    tree.field_00 = 0;
}

std::uint32_t step_seed(std::uint32_t index) {
    const auto value = config_random_seed_00446ce4[index] * 1664525u + 1013904223u;
    config_random_seed_00446ce4[index] = value;
    return value;
}

long double natural_log(long double value) {
    long double ln2, result;
    __asm__ volatile("fldln2" : "=t"(ln2));
    __asm__ volatile("fyl2x" : "=t"(result) : "0"(value), "u"(ln2) : "st(1)");
    return result;
}

bool no_greater(long double value, long double bound) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(value), "u"(bound) : "st", "st(1)");
    return (status & 0x4100) != 0;
}
}

// Config 00401040 and 00401050.
extern "C" const char* __fastcall config_profile_filename_00401040(const char* object) {
    return object + 4;
}
extern "C" void __fastcall config_set_profile_filename_00401050(char* object, void*, const char* name) {
    bounded_copy_00424900(object + 4, name, 256);
}

// Config 00401070, 00401080, and 00401090.
extern "C" void* __fastcall config_construct_persistent_00401070(void* receiver) {
    auto* const object = static_cast<PersistentBase*>(receiver);
    object->references = 0;
    object->table = &persistent_base_table_0042f2d0;
    return object;
}
extern "C" void __fastcall config_add_persistent_ref_00401080(void* receiver) {
    ++static_cast<PersistentBase*>(receiver)->references;
}
extern "C" void __fastcall config_destroy_persistent_00401090(void* receiver) {
    static_cast<PersistentBase*>(receiver)->table = &persistent_base_table_0042f2d0;
}

// Config 004010C0. Insert the new record at the shared RTS head.
extern "C" ::PersistentLoadingInfo* __fastcall config_construct_loading_info_004010c0(
    ::PersistentLoadingInfo* object, void*, const char* name, ::PersistentObject* (__cdecl* construct)()) {
    auto* const record = reinterpret_cast<LoadingRecord*>(object);
    record->name = name;
    record->construct = construct;
    auto** const head = core::LoadingHeadAccess::getHead();
    auto* const previous = *head;
    *head = object;
    record->next = previous;
    return object;
}
extern "C" const char* __fastcall config_loading_name_004010f0(const ::PersistentLoadingInfo* object) {
    return reinterpret_cast<const LoadingRecord*>(object)->name;
}
using LoadingFactory = ::PersistentObject* (__cdecl*)();
extern "C" LoadingFactory __fastcall config_loading_factory_00401100(const ::PersistentLoadingInfo* object) {
    return reinterpret_cast<const LoadingRecord*>(object)->construct;
}
extern "C" void* __fastcall config_construct_hash_entry_00401110(
    void* receiver, void*, void* object, long key, void* next) {
    auto* const entry = static_cast<ArchiveHashEntry*>(receiver);
    entry->object = object;
    entry->key = key;
    entry->next = static_cast<ArchiveHashEntry*>(next);
    return entry;
}

// Config 00401130. Every empty bucket starts at word 1.
extern "C" PersistentArchiveFrame* __fastcall config_construct_archive_00401130(PersistentArchiveFrame* archive) {
    archive->field_0a = 1;
    archive->field_0b = 1;
    archive->file = nullptr;
    archive->field_04 = 0;
    archive->field_05 = 0;
    archive->close_required = 0;
    for (auto& bucket : archive->buckets) bucket = 1;
    archive->field_400f = 0;
    initialize_tree(archive->first_tree);
    archive->field_4023 = 0;
    initialize_tree(archive->second_tree);
    return archive;
}

// Config 004011A0. Close the archive, then release its two tree owners.
extern "C" void __fastcall config_destroy_archive_004011a0(PersistentArchiveFrame* archive) {
    if (archive->close_required != 0)
        reinterpret_cast<::Archive*>(archive)->CloseArchive();
    reinterpret_cast<::ArchiveHashTable*>(const_cast<std::uint32_t*>(archive->buckets))->freeTable();
    release_tree(archive->second_tree, release_archive_ids_00402870, config_archive_id_guard_004470b5);
    release_tree(archive->first_tree, release_archive_names_004027e0, config_archive_name_guard_004470b6);
}
extern "C" bool __fastcall config_archive_is_reading_00401290(const PersistentArchiveFrame* archive) {
    return archive->field_05 == 0;
}
extern "C" std::uint8_t __fastcall config_archive_get_mips_004012a0(const PersistentArchiveFrame* archive) {
    return archive->field_0a;
}
extern "C" void __fastcall config_archive_set_mips_004012b0(PersistentArchiveFrame* archive, void*, std::uint8_t on) {
    archive->field_0a = on;
}

// Config 004246A0. Out-of-range indices select seed zero.
void __cdecl config_seed_004246a0(std::int32_t seed, std::uint32_t index) {
    config_random_seed_00446ce4[index < 2 ? index : 0] = static_cast<std::uint32_t>(seed);
}
std::int32_t __cdecl config_random_int_004246c0(std::uint32_t index) {
    return static_cast<std::int32_t>(step_seed(index < 2 ? index : 0));
}

// Config 00424700 and 00424730. Round only the first uniform draw to binary64.
long double __cdecl config_random_uniform_00424700(std::uint32_t index) {
    const auto bits = static_cast<std::uint32_t>(config_random_int_004246c0(index));
    return static_cast<long double>((bits & 0x7ffffffeu) | 1u) * 0x1p-31L;
}
long double __cdecl config_random_normal_00424730(std::uint32_t index) {
    for (;;) {
        volatile double first = static_cast<double>(config_random_uniform_00424700(index));
        const auto second = config_random_uniform_00424700(index);
        const auto value = ((second - 0.5L) / first) * 0x1.b72cd3f387a1ap+0L;
        const auto square = value * value;
        const auto bound = 5.0L - first * 0x1.48b5e3c42c8cap+2L;
        if (no_greater(square, bound) || no_greater(square, -4.0L * natural_log(first)))
            return value;
    }
}
}
