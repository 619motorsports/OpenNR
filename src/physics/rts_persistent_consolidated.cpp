#include "rts_persistent_archive_lifecycle.h"
#include "rts_archive_hash_insert.h"
#include "rts_persistent_fields.h"
#include "rts_tree_lifecycle.h"
#include "rts_startup_providers.h"
#include "rts_profile.h"
#include <intrin.h>
#include "rts_persistent_transfer.h"
#include "rts_archive_transfer_data.h"
#include "rts_profile_native_error.h"

// === src/physics/rts_persistent_archive_lifecycle.cpp ===
namespace nr::physics {
using namespace persistent_detail;
namespace {
volatile std::uint8_t& byte(void* object, std::uint32_t offset) {
    return *reinterpret_cast<volatile std::uint8_t*>(add(object, offset));
}
RtsArchiveClassTree* classes(void* object, std::uint32_t offset) {
    return reinterpret_cast<RtsArchiveClassTree*>(add(object, offset));
}
void free_identified_records(void* archive, std::uint32_t* first_output, bool open) {
    auto* tree = classes(archive, 0x4023);
    auto* sentinel = add(tree, 4);
    auto* root = pointer(word(tree, 12));
    void* current;
    if (root != nullptr) {
        current = rts_profile_leftmost_node_100024a0(root);
        word(first_output) = address(current);
    } else {
        tree->end_10002890(first_output);
        current = pointer(word(first_output));
    }
    while (current != sentinel) {
        auto* value = pointer(word(current, 20));
        if (value != nullptr) rts_memory_free_1000c5b0(value);
        auto count = word(tree);
        if (count != 0) {
            if (open) {
                rts_profile_next_node_100024c0(current);
                count = word(tree);
            }
            word(tree) = count - 1u;
            reinterpret_cast<RtsProfileOpaque*>(sentinel)->remove_node_10012af0(current);
            word(current, 8) = 0;
            word(current, 12) = 0;
            word(current, 4) = 0;
            persistent_id_pool_10002c20();
            persistent_id_pool_10002c20();
            rts_memory_free_1000c5b0(current);
        }
        current = pointer(word(tree, 12));
        if (current == nullptr) current = sentinel;
        else {
            auto* left = pointer(word(current, 8));
            while (left != nullptr) {
                current = left;
                left = pointer(word(current, 8));
            }
        }
    }
}
}

// RTS 10001910. A hash entry holds the object, identifier, and next entry.
void* __fastcall rts_archive_hash_entry_construct_10001910(
    void* entry, void*, void* object, std::int32_t identifier, void* next) {
    word(entry) = address(object);
    word(entry, 4) = static_cast<std::uint32_t>(identifier);
    word(entry, 8) = address(next);
    return entry;
}

// RTS 10001A90, 10001AA0, and 10001AB0.
std::uint32_t __fastcall rts_archive_is_reading_10001a90(void* archive, void*) {
    return word(archive, 5) == 0;
}

std::uint8_t __fastcall rts_archive_must_load_mips_10001aa0(void* archive, void*) {
    return byte(archive, 10);
}

std::uint8_t __fastcall rts_archive_set_must_load_mips_10001ab0(
    void* archive, void*, std::uint8_t value) {
    byte(archive, 10) = value;
    return value;
}

void* __thiscall RtsArchiveLifecycle::construct_10001930() {
    byte(this, 10) = 1;
    word(this, 11) = 1;
    word(this) = 0;
    byte(this, 4) = 0;
    word(this, 5) = 0;
    byte(this, 9) = 0;
    for (std::uint32_t index = 0; index != 0x1000; ++index) word(this, 15u + index * 4u) = 0;
    word(this, 0x400f) = 0;
    word(this, 0x4013) = 0;
    word(this, 0x4017) = 0;
    word(this, 0x401b) = 0;
    word(this, 0x401f) = 0;
    word(this, 0x4017) = address(this) + 0x4013u;
    word(this, 0x4023) = 0;
    word(this, 0x4027) = 0;
    word(this, 0x402b) = 0;
    word(this, 0x402f) = 0;
    word(this, 0x4033) = 0;
    word(this, 0x402b) = address(this) + 0x4027u;
    return this;
}

// Open uses the actual public file word as its first-node output packet.
#pragma optimize("", off)
std::uint32_t __thiscall RtsArchiveLifecycle::open_file_10001bc0(void* volatile file, std::uint32_t mode) {
    auto* captured_file = file;
    const auto captured_mode = mode;
    word(this, 5) = captured_mode;
    word(this) = address(captured_file);
    byte(this, 9) = 1;
    word(this, 11) = 1;
    reinterpret_cast<RtsArchiveHashView*>(add(this, 15))->free_table_100022f0();
    auto* names = classes(this, 0x400f);
    names->free_names_10002800(pointer(word(names, 12)));
    word(names, 12) = 0;
    free_identified_records(this, reinterpret_cast<std::uint32_t*>(const_cast<void**>(&file)), true);
    return 1;
}
#pragma optimize("", on)

std::uint32_t __thiscall RtsArchiveLifecycle::close_10001cb0() {
    if (byte(this, 9) != 0) {
        if (byte(this, 4) != 0) rts_profile_close_file_10005bf0(pointer(word(this)));
        byte(this, 9) = 0;
        byte(this, 4) = 0;
    }
    reinterpret_cast<RtsArchiveHashView*>(add(this, 15))->free_table_100022f0();
    auto* names = classes(this, 0x400f);
    names->free_names_10002800(pointer(word(names, 12)));
    word(names, 12) = 0;
    std::uint32_t first = address(this);
    free_identified_records(this, &first, false);
    return 1;
}

void __thiscall RtsArchiveLifecycle::destroy_100019a0() {
    if (byte(this, 9) != 0) close_10001cb0();
    reinterpret_cast<RtsArchiveHashView*>(add(this, 15))->free_table_100022f0();
    auto* identifiers = classes(this, 0x4023);
    auto* root = pointer(word(identifiers, 12));
    if (root != nullptr) {
        auto* left = pointer(word(root, 8));
        if (left != nullptr) identifiers->free_identifiers_10002b30(left);
        auto* right = pointer(word(root, 12));
        word(root, 8) = 0;
        if (right != nullptr) identifiers->free_identifiers_10002b30(right);
        word(root, 12) = 0;
        persistent_id_pool_10002c20();
        persistent_id_pool_10002c20();
        rts_memory_free_1000c5b0(root);
        const auto count = word(identifiers);
        word(identifiers, 12) = 0;
        word(identifiers) = count - 1u;
    }
    word(identifiers, 12) = 0;
    word(identifiers) = 0;
    auto* names = classes(this, 0x400f);
    root = pointer(word(names, 12));
    if (root != nullptr) {
        auto* left = pointer(word(root, 8));
        if (left != nullptr) names->free_names_10002800(left);
        auto* right = pointer(word(root, 12));
        word(root, 8) = 0;
        if (right != nullptr) names->free_names_10002800(right);
        word(root, 12) = 0;
        persistent_name_pool_10002bf0();
        const auto guard = *reinterpret_cast<volatile std::uint8_t*>(persistent_name_pool_guard_10058ff6);
        if ((guard & 1u) == 0) {
            *reinterpret_cast<volatile std::uint8_t*>(persistent_name_pool_guard_10058ff6) = guard | 1u;
            rts_register_exit_100167b9(persistent_name_pool_exit_10002c60);
        }
        rts_memory_free_1000c5b0(root);
        const auto count = word(names);
        word(names, 12) = 0;
        word(names) = count - 1u;
    }
    word(names, 12) = 0;
    word(names) = 0;
}
}
#pragma optimize("", on)

// === src/physics/rts_persistent_release.cpp ===
namespace nr::physics {

void* __fastcall rts_persistent_delete_100018a0(void*, void*, std::uint8_t);

extern const void* const rts_persistent_base_table_100251dc[3] = {
    reinterpret_cast<const void*>(&rts_profile_purecall_10016732),
    reinterpret_cast<const void*>(&rts_profile_purecall_10016732),
    reinterpret_cast<const void*>(&rts_persistent_delete_100018a0),
};

// RTS 10001870, 10001880, 10001890, and deleting destructor at 100018A0.
void* __fastcall rts_persistent_construct_10001870(void* object, void*) {
    persistent_detail::word(object, 4) = 0;
    persistent_detail::word(object) = persistent_detail::address(rts_persistent_base_table_100251dc);
    return object;
}

void __fastcall rts_persistent_add_ref_10001880(void* object, void*) {
    auto& count = persistent_detail::word(object, 4);
    count = count + 1u;
}

void __fastcall rts_persistent_destroy_10001890(void* object, void*) {
    persistent_detail::word(object) = persistent_detail::address(rts_persistent_base_table_100251dc);
}

void* __fastcall rts_persistent_delete_100018a0(void* object, void*, std::uint8_t flags) {
    rts_persistent_destroy_10001890(object, nullptr);
    if (flags & 1) rts_memory_free_1000c5b0(object);
    return object;
}

// RTS 10001AD0: the exported bool result occupies AL.
bool __cdecl release_persistent_10001ad0(void*) {
    using namespace persistent_detail;
    const auto* home = static_cast<volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto* const object = pointer(home[0]);
    if (object == nullptr)
        return true;
    const auto remaining = word(object, 4) - 1u;
    word(object, 4) = remaining;
    if (remaining != 0)
        return false;
    const auto table = word(object);
    const auto destroy = word(pointer(table), 8);
    reinterpret_cast<void* (__thiscall*)(void*, std::uint32_t)>(destroy)(object, 1u);
    return true;
}
}

// === src/physics/rts_persistent_transfer.cpp ===
namespace nr::physics {
namespace {

template <typename T>
T& field(void* base, std::size_t offset) {
    return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(base) + offset);
}

template <typename Fn>
Fn vtable_slot(void* object, std::size_t byte_offset) {
    const auto* vtable = *reinterpret_cast<const std::uint8_t* const*>(object);
    return *reinterpret_cast<const Fn*>(vtable + byte_offset);
}

struct PersistentIdEntry {
    std::uint32_t id;
    char* name;
};

struct PersistentNameEntry {
    char name[32];
    std::uint32_t id;
};

}

// rts.dll 10002000, 622 bytes.
extern "C" std::uint32_t __fastcall rts_archive_transfer_persistent_10002000(
    void* archive, void*, void** object_ptr) {
    using SerializeFn = std::uint32_t (__thiscall*)(void*, void*);
    using ClassNameFn = char* (__thiscall*)(void*);

    if (field<std::uint32_t>(archive, 0x05) == 0) {
        *object_ptr = nullptr;
        std::uint32_t obj_id = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &obj_id, 4) != 1) {
            return 0;
        }
        if (obj_id == 0) {
            return 1;
        }

        void* existing = find_archive_pointer_10001da0(
            archive, nullptr, static_cast<std::int32_t>(obj_id));
        *object_ptr = existing;
        if (existing != nullptr) {
            ++field<std::uint32_t>(existing, 4);
            return 1;
        }

        std::uint32_t class_id = 0;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &class_id, 4) != 1) {
            return 0;
        }

        auto* id_tree = reinterpret_cast<RtsPersistentIdTree*>(
            static_cast<std::uint8_t*>(archive) + 0x4023);
        std::uint32_t node_addr = 0;
        if (field<std::uint32_t>(id_tree, 0) != 0) {
            PersistentIdEntry query{class_id, nullptr};
            std::uint32_t found = 0;
            node_addr = *id_tree->find_100028a0(&found, &query);
        } else {
            id_tree->end_10002500(&node_addr);
        }

        const std::uintptr_t id_sentinel = reinterpret_cast<std::uintptr_t>(archive) + 0x4027;
        char* class_name = nullptr;
        if (node_addr != id_sentinel) {
            class_name = *reinterpret_cast<char**>(static_cast<std::uintptr_t>(node_addr) + 0x14);
        } else {
            if (rts_archive_transfer_string_10001e60(archive, nullptr, &class_name) != 1) {
                return 0;
            }
            PersistentIdEntry entry{class_id, class_name};
            std::uint32_t inserted = 0;
            id_tree->insert_100028f0(&inserted, &entry);
        }

        void* instance = instantiate_persistent_10001b00(class_name);
        *object_ptr = instance;
        if (instance == nullptr) {
            return 0;
        }
        if (publish_archive_identifier_10001de0(
                archive, nullptr, static_cast<std::int32_t>(obj_id), instance) != 1) {
            return 0;
        }
        return vtable_slot<SerializeFn>(instance, 0)(instance, archive);
    }

    if (object_ptr == nullptr || *object_ptr == nullptr) {
        std::uint32_t zero = 0;
        return rts_archive_transfer_bytes_10001e20(archive, nullptr, &zero, 4) == 1 ? 1u : 0u;
    }

    void* obj = *object_ptr;
    std::uint32_t obj_id = find_archive_identifier_10001dc0(archive, nullptr, obj);
    if (obj_id != 0) {
        return rts_archive_transfer_bytes_10001e20(archive, nullptr, &obj_id, 4) == 1 ? 1u : 0u;
    }

    obj_id = field<std::uint32_t>(archive, 0x0b);
    field<std::uint32_t>(archive, 0x0b) = obj_id + 1;
    if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &obj_id, 4) != 1) {
        return 0;
    }

    char* class_name = vtable_slot<ClassNameFn>(obj, 4)(obj);
    char name_buf[32]{};
    rts_strncpy(name_buf, class_name, 32);

    auto* name_tree = reinterpret_cast<RtsPersistentNameTree*>(
        static_cast<std::uint8_t*>(archive) + 0x400f);
    std::uint32_t node_addr = 0;
    if (field<std::uint32_t>(name_tree, 0) != 0) {
        PersistentNameEntry query{};
        rts_strncpy(query.name, name_buf, 32);
        std::uint32_t found = 0;
        node_addr = *name_tree->find_10002510(&found, &query);
    } else {
        name_tree->end_100024f0(&node_addr);
    }

    const std::uintptr_t name_sentinel = reinterpret_cast<std::uintptr_t>(archive) + 0x4013;
    if (node_addr == name_sentinel) {
        std::uint32_t class_id = field<std::uint32_t>(archive, 0x0b);
        field<std::uint32_t>(archive, 0x0b) = class_id + 1;
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &class_id, 4) != 1) {
            return 0;
        }
        if (rts_archive_transfer_string_10001e60(archive, nullptr, &class_name) != 1) {
            return 0;
        }
        PersistentNameEntry entry{};
        rts_strncpy(entry.name, name_buf, 32);
        entry.id = class_id;
        std::uint32_t inserted = 0;
        name_tree->insert_10002580(&inserted, &entry);
    } else {
        std::uint32_t class_id = *reinterpret_cast<std::uint32_t*>(
            static_cast<std::uintptr_t>(node_addr) + 0x30);
        if (rts_archive_transfer_bytes_10001e20(archive, nullptr, &class_id, 4) != 1) {
            return 0;
        }
    }

    if (publish_archive_pointer_10001e00(
            archive, nullptr, static_cast<std::int32_t>(obj_id), obj) != 1) {
        return 0;
    }
    return vtable_slot<SerializeFn>(obj, 0)(obj, archive);
}

}

// === src/physics/rts_persistent_class_insert.cpp ===
namespace nr::physics {
namespace {

struct RbNode {
    std::uint32_t color;
    RbNode* parent;
    RbNode* left;
    RbNode* right;
};

struct RbTreeHeader {
    std::uint32_t count;
    RbNode sentinel; // sentinel.left is the tree root (offset +0x0c)
};

void rb_rotate_left(RbNode* node) {
    RbNode* pivot = node->right;
    node->right = pivot->left;
    if (pivot->left != nullptr) {
        pivot->left->parent = node;
    }
    pivot->parent = node->parent;
    if (node == node->parent->left) {
        node->parent->left = pivot;
    } else {
        node->parent->right = pivot;
    }
    pivot->left = node;
    node->parent = pivot;
}

void rb_rotate_right(RbNode* node) {
    RbNode* pivot = node->left;
    node->left = pivot->right;
    if (pivot->right != nullptr) {
        pivot->right->parent = node;
    }
    pivot->parent = node->parent;
    if (node == node->parent->left) {
        node->parent->left = pivot;
    } else {
        node->parent->right = pivot;
    }
    pivot->right = node;
    node->parent = pivot;
}

void rb_rebalance(RbNode* sentinel, RbNode* node) {
    node->color = 1;
    while (node->parent != sentinel && node->parent->color == 1) {
        RbNode* parent = node->parent;
        RbNode* grandparent = parent->parent;
        if (parent == grandparent->left) {
            RbNode* uncle = grandparent->right;
            if (uncle != nullptr && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                grandparent->color = 1;
                node = grandparent;
            } else {
                if (node == parent->right) {
                    node = parent;
                    rb_rotate_left(node);
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                rb_rotate_right(node->parent->parent);
            }
        } else {
            RbNode* uncle = grandparent->left;
            if (uncle != nullptr && uncle->color == 1) {
                parent->color = 0;
                uncle->color = 0;
                grandparent->color = 1;
                node = grandparent;
            } else {
                if (node == parent->left) {
                    node = parent;
                    rb_rotate_right(node);
                }
                node->parent->color = 0;
                node->parent->parent->color = 1;
                rb_rotate_left(node->parent->parent);
            }
        }
    }
    sentinel->left->color = 0;
}

}

// RTS 10002580: 568 bytes.
std::uint32_t* __thiscall RtsPersistentNameTree::insert_10002580(std::uint32_t* output, const void* value) {
    auto* tree = reinterpret_cast<RbTreeHeader*>(this);
    auto* pool = static_cast<std::uint8_t*>(persistent_name_pool_10002bf0());
    void* raw_node = reinterpret_cast<RtsProfileOpaque*>(pool + 0x34)->allocate_node_100027c0(
        0x34, 1, rts_profile_node_name_1002b190);
    if (raw_node == nullptr) {
        *output = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&tree->sentinel));
        return output;
    }

    reinterpret_cast<RtsProfileOpaque*>(raw_node)->construct_tree_100027f0();
    auto* node = static_cast<RbNode*>(raw_node);
    reinterpret_cast<RtsPersistentNamePair*>(static_cast<std::uint8_t*>(raw_node) + 0x10)->copy_10002bc0(value);

    RbNode* parent = &tree->sentinel;
    RbNode* current = tree->sentinel.left;
    bool insert_left = true;
    while (current != nullptr) {
        parent = current;
        void* current_key = reinterpret_cast<std::uint8_t*>(current) + 0x10;
        if (reinterpret_cast<RtsPersistentNamePair*>(const_cast<void*>(value))->less_10002c90(current_key)) {
            current = current->left;
            insert_left = true;
        } else {
            current = current->right;
            insert_left = false;
        }
    }

    node->parent = parent;
    if (insert_left) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    rb_rebalance(&tree->sentinel, node);
    ++tree->count;
    *output = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(node));
    return output;
}

// RTS 100028F0: 564 bytes.
std::uint32_t* __thiscall RtsPersistentIdTree::insert_100028f0(std::uint32_t* output, const void* value) {
    auto* tree = reinterpret_cast<RbTreeHeader*>(this);
    auto* pool = static_cast<std::uint8_t*>(persistent_id_pool_10002c20());
    void* raw_node = reinterpret_cast<RtsProfileOpaque*>(pool + 0x18)->allocate_node_100027c0(
        0x18, 1, rts_profile_node_name_1002b190);
    if (raw_node == nullptr) {
        *output = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&tree->sentinel));
        return output;
    }

    reinterpret_cast<RtsProfileOpaque*>(raw_node)->construct_tree_100027f0();
    auto* node = static_cast<RbNode*>(raw_node);
    const auto* src_words = static_cast<const std::uint32_t*>(value);
    auto* dst_words = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(raw_node) + 0x10);
    dst_words[0] = src_words[0];
    dst_words[1] = src_words[1];

    RbNode* parent = &tree->sentinel;
    RbNode* current = tree->sentinel.left;
    bool insert_left = true;
    const std::int32_t key = static_cast<std::int32_t>(src_words[0]);
    while (current != nullptr) {
        parent = current;
        const std::int32_t current_key = *reinterpret_cast<const std::int32_t*>(
            reinterpret_cast<const std::uint8_t*>(current) + 0x10);
        if (key < current_key) {
            current = current->left;
            insert_left = true;
        } else {
            current = current->right;
            insert_left = false;
        }
    }

    node->parent = parent;
    if (insert_left) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    rb_rebalance(&tree->sentinel, node);
    ++tree->count;
    *output = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(node));
    return output;
}

}
