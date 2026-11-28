#include "rts_persistent_archive_lifecycle.h"
#include "rts_archive_hash_insert.h"
#include "rts_persistent_fields.h"
#include "rts_tree_lifecycle.h"
#include "rts_startup_providers.h"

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
