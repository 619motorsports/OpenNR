#include "../platform/msvc_alias.h"
#include "ogl_archive_profile_exports.h"

#include "ogl_archive_close.h"
#include "ogl_archive_free_table.h"
#include "ogl_compiled_state.h"
#include "ogl_crt_error.h"
#include "ogl_crt_format.h"
#include "ogl_crt_input.h"
#include "ogl_loading_head.h"
#include "ogl_profile_export_leaves.h"
#include "ogl_texture_interface.h"
#include "profile_format_address.h"

#include <cstddef>

namespace nr::graphics {

extern "C" {
__declspec(dllimport) void __fastcall ogl_rts_profile_initialize(
    void*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
__declspec(dllimport) void __fastcall ogl_rts_profile_uninitialize(void*);
__declspec(dllimport) void __fastcall ogl_rts_profile_destroy(void*);
}
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_profile_initialize@32=__imp_?Initialize@ProfileValue@@UAEXHQBD00W4SaveOption@1@1@Z")
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_profile_uninitialize@4=__imp_?Uninitialize@ProfileValue@@UAEXXZ")
#pragma comment(linker, "/alternatename:__imp_@ogl_rts_profile_destroy@4=__imp_??1ProfileValue@@UAE@XZ")

std::uint8_t ogl_profile_format_address_10070d4c[]{'%', 'd', 0, 0};

namespace {

struct PersistentRecord;
struct PersistentTable {
    void (__cdecl* transfer)();
    void (__cdecl* class_name)();
    PersistentRecord* (__fastcall* destroying)(PersistentRecord*, void*, std::uint32_t);
};
struct PersistentRecord {
    const PersistentTable* table;
    std::uint32_t references;
};
struct LoadingRecord {
    ::PersistentLoadingInfo* next;
    const char* name;
    OglLoadingFactory factory;
};
struct ArchiveHashEntry {
    void* object;
    long key;
    ArchiveHashEntry* next;
};

#pragma pack(push, 1)
struct TreeNode {
    std::uint32_t tag;
    TreeNode* parent;
    TreeNode* volatile left;
    TreeNode* volatile right;
};
struct ClassTree {
    volatile std::uint32_t count;
    TreeNode sentinel;
};
struct ArchiveRecord {
    PapyFile* file;
    std::uint8_t owns_file;
    std::uint32_t direction;
    std::uint8_t close_required;
    std::uint8_t must_load_mips;
    std::uint32_t next_identifier;
    ArchiveHashEntry* buckets[0x1000];
    ClassTree names;
    ClassTree identifiers;
};
struct ProfileRecord {
    const void* const* table;
    std::int32_t file_id;
    const char* section;
    const char* key;
    const char* comment;
    std::int32_t value_option;
    std::int32_t default_option;
    std::uint8_t found_in_file;
    std::uint8_t found_on_command_line;
    ProfileRecord* next;
};
struct BoolProfileRecord {
    ProfileRecord base;
    volatile std::uint8_t* volatile destination;
    volatile std::uint8_t default_value;
    volatile std::uint8_t parsed_value;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(void*) == 4 && sizeof(long) == 4), "");
NR_ASSERT_LAYOUT_32((sizeof(PersistentTable) == 0xc && sizeof(PersistentRecord) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(LoadingRecord) == 0xc && offsetof(LoadingRecord, factory) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveHashEntry) == 0xc && offsetof(ArchiveHashEntry, next) == 8), "");
NR_ASSERT_LAYOUT_32((sizeof(ClassTree) == 0x14 && offsetof(ClassTree, sentinel) == 4 &&
              offsetof(TreeNode, parent) == 4 && offsetof(TreeNode, left) == 8 &&
              offsetof(TreeNode, right) == 0xc), "");
NR_ASSERT_LAYOUT_32((offsetof(ArchiveRecord, direction) == 5 && offsetof(ArchiveRecord, close_required) == 9 &&
              offsetof(ArchiveRecord, must_load_mips) == 0xa && offsetof(ArchiveRecord, next_identifier) == 0xb &&
              offsetof(ArchiveRecord, buckets) == 0xf && offsetof(ArchiveRecord, names) == 0x400f &&
              offsetof(ArchiveRecord, identifiers) == 0x4023 && sizeof(ArchiveRecord) == 0x4037), "");
NR_ASSERT_LAYOUT_32((sizeof(ProfileRecord) == 0x22 && offsetof(ProfileRecord, section) == 8 &&
              offsetof(ProfileRecord, found_in_file) == 0x1c && offsetof(ProfileRecord, next) == 0x1e), "");
NR_ASSERT_LAYOUT_32((sizeof(BoolProfileRecord) == 0x28 && offsetof(BoolProfileRecord, destination) == 0x22 &&
              offsetof(BoolProfileRecord, default_value) == 0x26 && offsetof(BoolProfileRecord, parsed_value) == 0x27), "");

PersistentRecord* __fastcall delete_persistent_10001050(PersistentRecord*, void*, std::uint32_t);
const PersistentTable persistent_table_100653c4{
    ogl_purecall_1005954c, ogl_purecall_1005954c, delete_persistent_10001050,
};

PersistentRecord* __fastcall delete_persistent_10001050(
    PersistentRecord* self, void*, std::uint32_t flags) {
    ogl_destroy_persistent_10001040(self);
    if ((flags & 1u) != 0)
        ogl_mem_free_10057d08(self);
    return self;
}

void* __fastcall delete_profile_100155e0(void* self, void*, std::uint32_t flags) {
    ogl_rts_profile_destroy(self);
    if ((flags & 1u) != 0 && self != nullptr)
        ogl_mem_free_10057d08(self);
    return self;
}

void __fastcall initialize_profile_base_10057dda(void* self, void*, std::int32_t file_id,
    const char* section, const char* key, const char* comment,
    std::int32_t value_option, std::int32_t default_option) {
    ogl_rts_profile_initialize(self, nullptr, file_id, section, key, comment, value_option, default_option);
}

void __fastcall uninitialize_profile_base_10057dd4(void* self) {
    ogl_rts_profile_uninitialize(self);
}

const void* const profile_table_100659a4[]{
    reinterpret_cast<const void*>(delete_profile_100155e0),
    reinterpret_cast<const void*>(initialize_profile_base_10057dda),
    reinterpret_cast<const void*>(uninitialize_profile_base_10057dd4),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_profile_SetFoundInFile_10015560),
    reinterpret_cast<const void*>(ogl_profile_SetFoundOnCommandLine_10015570),
};

volatile std::uint8_t identifier_exit_guard_10194195;
volatile std::uint8_t name_exit_guard_10194196;

void initialize_tree(ClassTree& tree) {
    tree.count = 0;
    tree.sentinel.tag = 0;
    tree.sentinel.parent = nullptr;
    tree.sentinel.left = nullptr;
    tree.sentinel.right = nullptr;
    tree.sentinel.parent = &tree.sentinel;
}

void register_tree_exit(volatile std::uint8_t& guard, std::uint8_t observed) {
    if ((observed & 1u) == 0) {
        guard = static_cast<std::uint8_t>(observed | 1u);
        register_ogl_exit_callback_100595d3(ogl_shared_exit_callback_10057a30);
    }
}

// 10003F90 and 10004020 recurse over the same node layout with separate guards.
void release_branch(ClassTree& tree, TreeNode* node, volatile std::uint8_t& guard);

void release_children(ClassTree& tree, TreeNode* node, volatile std::uint8_t& guard) {
    if (auto* const left = node->left)
        release_branch(tree, left, guard);
    auto* const right = node->right;
    node->left = nullptr;
    if (right != nullptr)
        release_branch(tree, right, guard);
}

void release_branch(ClassTree& tree, TreeNode* node, volatile std::uint8_t& guard) {
    release_children(tree, node, guard);
    const auto observed = guard;
    node->right = nullptr;
    if ((observed & 1u) == 0) {
        register_tree_exit(guard, observed);
        register_tree_exit(guard, guard);
    }
    ogl_mem_free_10057d08(node);
    tree.count = tree.count - 1u;
}

void release_tree(ClassTree& tree, volatile std::uint8_t& guard) {
    if (auto* const root = tree.sentinel.left) {
        release_children(tree, root, guard);
        root->right = nullptr;
        register_tree_exit(guard, guard);
        register_tree_exit(guard, guard);
        ogl_mem_free_10057d08(root);
        const auto count = tree.count;
        tree.sentinel.left = nullptr;
        tree.count = count - 1u;
    }
    tree.sentinel.left = nullptr;
    tree.count = 0;
}

const char* format_profile_byte(char* output, std::uint8_t value) {
    const auto* const format = static_cast<const char*>(ogl_profile_format_address_10015d60(value));
    format_ogl_effect_name_10059e2e(output, format, static_cast<int>(value));
    return output;
}

} // namespace

extern "C" void* __fastcall ogl_construct_archive_100010c0(void* self) {
    auto* const archive = static_cast<ArchiveRecord*>(self);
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
    return self;
}

extern "C" void* __fastcall ogl_construct_archive_hash_entry_100010a0(
    void* self, void*, void* object, long key, void* next) {
    auto* const entry = static_cast<ArchiveHashEntry*>(self);
    entry->object = object;
    entry->key = key;
    entry->next = static_cast<ArchiveHashEntry*>(next);
    return self;
}

extern "C" ::PersistentLoadingInfo* __fastcall ogl_construct_loading_info_10001070(
    ::PersistentLoadingInfo* self, void*, const char* name, OglLoadingFactory factory) {
    auto* const record = reinterpret_cast<LoadingRecord*>(self);
    record->name = name;
    record->factory = factory;
    auto** const head = reinterpret_cast<::PersistentLoadingInfo**>(ogl_loading_info_head_10057d14());
    auto* const previous = *head;
    *head = self;
    record->next = previous;
    return self;
}

extern "C" void* __fastcall ogl_construct_persistent_10001020(void* self) {
    auto* const object = static_cast<PersistentRecord*>(self);
    object->references = 0;
    object->table = &persistent_table_100653c4;
    return self;
}

extern "C" void* __fastcall ogl_construct_profile_10015540(void* self) {
    auto* const profile = static_cast<ProfileRecord*>(self);
    profile->section = nullptr;
    profile->key = nullptr;
    profile->comment = nullptr;
    profile->found_in_file = 0;
    profile->found_on_command_line = 0;
    profile->next = nullptr;
    profile->table = profile_table_100659a4;
    return self;
}

extern "C" void __fastcall ogl_destroy_archive_10001130(void* self) {
    auto* const archive = static_cast<ArchiveRecord*>(self);
    if (archive->close_required != 0)
        ogl_archive_close_10057d20(self);
    ogl_archive_free_table_10057d1a(archive->buckets);
    release_tree(archive->identifiers, identifier_exit_guard_10194195);
    release_tree(archive->names, name_exit_guard_10194196);
}

extern "C" void __fastcall ogl_destroy_persistent_10001040(void* self) {
    static_cast<PersistentRecord*>(self)->table = &persistent_table_100653c4;
}

extern "C" const char* __fastcall ogl_bool_profile_default_string_10015d70(
    void* self, void*, char* output, std::uint32_t capacity) {
    if (capacity < 20u)
        return nullptr;
    return format_profile_byte(output, static_cast<BoolProfileRecord*>(self)->default_value);
}

extern "C" void __fastcall ogl_bool_profile_initialize_10015c60(
    void* self, void*, std::int32_t file_id, const char* section, const char* key,
    const char* comment, volatile std::uint8_t* destination,
    std::int32_t value_option, std::int32_t default_option) {
    ogl_rts_profile_initialize(self, nullptr, file_id, section, key, comment, value_option, default_option);
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    profile->default_value = *destination;
    profile->destination = destination;
    profile->parsed_value = profile->default_value;
}

extern "C" const char* __fastcall ogl_bool_profile_parsed_string_10015db0(
    void* self, void*, char* output, std::uint32_t capacity) {
    if (capacity < 20u)
        return nullptr;
    return format_profile_byte(output, static_cast<BoolProfileRecord*>(self)->parsed_value);
}

extern "C" void __fastcall ogl_bool_profile_reset_default_10015cb0(void* self) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    profile->default_value = *profile->destination;
}

extern "C" void __fastcall ogl_bool_profile_restore_default_10015cd0(void* self) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    auto* const destination = profile->destination;
    *destination = profile->default_value;
}

extern "C" void __fastcall ogl_program_profile_set_file_name_1000b350(void* self, void*, const char* name) {
    ogl_strncpy_10059c00(static_cast<char*>(self) + 4, name, 0x100);
}

extern "C" void __fastcall ogl_bool_profile_set_value_10015610(
    void* self, void*, char* input, std::uint8_t remember_parsed) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    std::int32_t value;
    const auto assignments = ogl_scan_string_10059ea7(
        input, reinterpret_cast<const char*>(ogl_profile_format_address_10070d4c), &value);
    auto* const destination = profile->destination;
    *destination = assignments == 1 ? static_cast<std::uint8_t>(value != 0) : profile->default_value;
    if (remember_parsed != 0)
        profile->parsed_value = *destination;
}

extern "C" std::uint32_t __fastcall ogl_bool_profile_equals_default_10015cf0(void* self) {
    auto* const profile = static_cast<BoolProfileRecord*>(self);
    const auto value = *profile->destination;
    return value == profile->default_value;
}

extern "C" const char* __fastcall ogl_bool_profile_value_string_10015d20(
    void* self, void*, char* output, std::uint32_t capacity) {
    if (capacity < 20u)
        return nullptr;
    return format_profile_byte(output, *static_cast<BoolProfileRecord*>(self)->destination);
}

extern "C" void __fastcall ogl_add_persistent_ref_10001030(void* self) {
    ++static_cast<PersistentRecord*>(self)->references;
}

extern "C" std::uint32_t __fastcall ogl_archive_is_reading_10001220(void* self) {
    return static_cast<const ArchiveRecord*>(self)->direction == 0;
}

} // namespace nr::graphics
