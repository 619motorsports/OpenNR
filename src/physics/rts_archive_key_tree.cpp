#include "rts_archive_key_tree.h"

namespace nr::physics {
namespace {
template<class T> T volatile& field(void* object, std::uint32_t offset = 0) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void* add(void* pointer, std::uint32_t offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(pointer) + offset);
}
RtsArchiveKeyOpaque* key(void* pointer) { return reinterpret_cast<RtsArchiveKeyOpaque*>(pointer); }
void rotate_left(void* node) {
    auto* pivot = field<void*>(node, 12);
    const auto moved = field<void*>(pivot, 8);
    field<void*>(node, 12) = moved;
    auto* child = field<void*>(pivot, 8);
    if (child != nullptr) field<void*>(child, 4) = node;
    const auto old_parent = field<void*>(node, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = pivot;
    else field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 8) = node;
    field<void*>(node, 4) = pivot;
}
void rotate_right(void* node) {
    auto* pivot = field<void*>(node, 8);
    const auto moved = field<void*>(pivot, 12);
    field<void*>(node, 8) = moved;
    auto* child = field<void*>(pivot, 12);
    if (child != nullptr) field<void*>(child, 4) = node;
    const auto old_parent = field<void*>(node, 4);
    field<void*>(pivot, 4) = old_parent;
    auto* parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = pivot;
    else field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 12) = node;
    field<void*>(node, 4) = pivot;
}
}

// rts.dll 1000AC10, one byte. This is the complete registered native callback.
__declspec(naked) void __cdecl rts_archive_key_exit_1000ac10() { __asm _emit 0xc3 }

// rts.dll 1000ABE0, 41 bytes. No complete allocator or guard owner is inferred.
void* __cdecl rts_archive_key_allocator_1000abe0() {
    const auto guard = field<std::uint8_t>(rts_archive_key_guard_10058f67);
    if ((guard & 1u) == 0) {
        field<std::uint8_t>(rts_archive_key_guard_10058f67) = guard | 1u;
        rts_register_exit_100167b9(rts_archive_key_exit_1000ac10);
    }
    return rts_archive_key_allocator_10058f40;
}

// rts.dll 1000A580, 46 bytes.
void** RtsArchiveKeyOpaque::tree_begin_1000a580(void** output) {
    auto* node = field<void*>(this, 12);
    if (node == nullptr) node = add(this, 4);
    else while (field<void*>(node, 8) != nullptr) node = field<void*>(node, 8);
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = node;
    return destination;
}

// rts.dll 1000A5B0, 12 bytes.
void** RtsArchiveKeyOpaque::tree_end_1000a5b0(void** output) {
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = add(this, 4);
    return destination;
}

// rts.dll 1000A5C0, 236 bytes. Retain the native lower-bound search and its final signed comparison.
void** RtsArchiveKeyOpaque::tree_find_1000a5c0(void** output, void* input) {
    auto* node = field<void*>(this, 12);
    void* candidate = nullptr;
    void* query = nullptr;
    if (node != nullptr) {
        query = *reinterpret_cast<void* volatile*>(&input);
        do {
            if ((rts_archive_key_less_1000adf0(add(node, 16), query) & 255u) != 0) node = field<void*>(node, 12);
            else { candidate = node; node = field<void*>(node, 8); }
        } while (node != nullptr);
    }
    bool before = false;
    if (candidate != nullptr) {
        auto* candidate_key = add(candidate, 16);
        auto* buffer = field<void*>(query, 4);
        if (buffer != nullptr) {
            const auto query_size = field<std::uint32_t>(query);
            auto* text = add(buffer, 8);
            field<std::uint8_t>(text, query_size) = 0;
            if (text != nullptr) {
                if (key(candidate_key)->text_1000ab60() != nullptr) {
                    const auto candidate_size = field<std::uint32_t>(candidate_key);
                    auto remaining = static_cast<std::int32_t>(query_size) < static_cast<std::int32_t>(candidate_size) ? query_size : candidate_size;
                    auto* left = key(query)->text_1000ab60();
                    auto* right = key(candidate_key)->text_1000ab60();
                    while (remaining != 0) {
                        const auto a = field<std::uint8_t>(left);
                        const auto b = field<std::uint8_t>(right);
                        if (a != b) break;
                        left = static_cast<char*>(add(left, 1));
                        right = static_cast<char*>(add(right, 1));
                        --remaining;
                    }
                    const auto a = field<std::int8_t>(left);
                    const auto b = field<std::int8_t>(right);
                    before = a != b ? a < b : field<std::int32_t>(query) < field<std::int32_t>(candidate_key);
                }
            } else before = key(candidate_key)->text_1000ab60() != nullptr;
        } else before = key(candidate_key)->text_1000ab60() != nullptr;
    }
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = candidate != nullptr && !before ? candidate : add(this, 4);
    return destination;
}

// rts.dll 1000A6B0, 572 bytes. Allocation failure returns the real sentinel without changing the tree.
void** RtsArchiveKeyOpaque::tree_insert_1000a6b0(void** output, void* input) {
    auto* allocator = rts_archive_key_allocator_1000abe0();
    auto* node = reinterpret_cast<RtsProfileOpaque*>(add(allocator, 38))->allocate_node_100027c0(38, 1, rts_profile_node_name_1002b190);
    if (node != nullptr) {
        reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
        key(add(node, 16))->copy_record_1000a9a0(*reinterpret_cast<void* volatile*>(&input));
        auto* current = field<void*>(this, 12);
        auto* parent = add(this, 4);
        bool left = true;
        while (current != nullptr) {
            parent = current;
            if ((rts_archive_key_less_1000adf0(*reinterpret_cast<void* volatile*>(&input), add(current, 16)) & 255u) != 0) {
                current = field<void*>(current, 8); left = true;
            } else { current = field<void*>(current, 12); left = false; }
        }
        field<void*>(node, 4) = parent;
        field<void*>(parent, left ? 8u : 12u) = node;
        field<std::uint32_t>(node) = 1;
        auto* working = node;
        auto* sentinel = add(this, 4);
        while (field<void*>(working, 4) != sentinel) {
            auto* parent_node = field<void*>(working, 4);
            if (field<std::uint32_t>(parent_node) != 1) break;
            auto* grandparent = field<void*>(parent_node, 4);
            if (parent_node == field<void*>(grandparent, 8)) {
                auto* uncle = field<void*>(grandparent, 12);
                if (uncle != nullptr && field<std::uint32_t>(uncle) == 1) {
                    field<std::uint32_t>(parent_node) = 0;
                    field<std::uint32_t>(uncle) = 0;
                    parent_node = field<void*>(working, 4);
                    grandparent = field<void*>(parent_node, 4);
                    field<std::uint32_t>(grandparent) = 1;
                    working = field<void*>(field<void*>(working, 4), 4);
                } else {
                    if (working == field<void*>(parent_node, 12)) { working = parent_node; rotate_left(working); }
                    parent_node = field<void*>(working, 4);
                    field<std::uint32_t>(parent_node) = 0;
                    grandparent = field<void*>(field<void*>(working, 4), 4);
                    field<std::uint32_t>(grandparent) = 1;
                    rotate_right(field<void*>(field<void*>(working, 4), 4));
                }
            } else {
                auto* uncle = field<void*>(grandparent, 8);
                if (uncle != nullptr && field<std::uint32_t>(uncle) == 1) {
                    field<std::uint32_t>(parent_node) = 0;
                    field<std::uint32_t>(uncle) = 0;
                    parent_node = field<void*>(working, 4);
                    grandparent = field<void*>(parent_node, 4);
                    field<std::uint32_t>(grandparent) = 1;
                    working = field<void*>(field<void*>(working, 4), 4);
                } else {
                    if (working == field<void*>(parent_node, 8)) { working = parent_node; rotate_right(working); }
                    parent_node = field<void*>(working, 4);
                    field<std::uint32_t>(parent_node) = 0;
                    grandparent = field<void*>(field<void*>(working, 4), 4);
                    field<std::uint32_t>(grandparent) = 1;
                    rotate_left(field<void*>(field<void*>(working, 4), 4));
                }
            }
        }
        field<std::uint32_t>(field<void*>(this, 12)) = 0;
        ++field<std::uint32_t>(this);
    }
    auto** destination = *reinterpret_cast<void** volatile*>(&output);
    *reinterpret_cast<void* volatile*>(destination) = node != nullptr ? node : add(this, 4);
    return destination;
}

// rts.dll 1000A8F0, 168 bytes. Retain both guard checks and callback-driven late child/count reads.
void RtsArchiveKeyOpaque::clear_subtree_1000a8f0(void* input) {
    auto* node = *reinterpret_cast<void* volatile*>(&input);
    if (node == nullptr) return;
    auto* left = field<void*>(node, 8);
    if (left != nullptr) clear_subtree_1000a8f0(left);
    auto* right = field<void*>(node, 12);
    field<void*>(node, 8) = nullptr;
    if (right != nullptr) clear_subtree_1000a8f0(right);
    auto guard = field<std::uint8_t>(rts_archive_key_guard_10058f67);
    field<void*>(node, 12) = nullptr;
    if ((guard & 1u) == 0) {
        field<std::uint8_t>(rts_archive_key_guard_10058f67) = guard | 1u;
        rts_register_exit_100167b9(rts_archive_key_exit_1000ac10);
    }
    field<std::uint32_t>(node, 16) = 0;
    auto* buffer = field<void*>(node, 20);
    if (buffer != nullptr && --field<std::uint32_t>(buffer) == 0) rts_memory_free_1000c5b0(buffer);
    guard = field<std::uint8_t>(rts_archive_key_guard_10058f67);
    field<void*>(node, 20) = nullptr;
    if ((guard & 1u) == 0) {
        field<std::uint8_t>(rts_archive_key_guard_10058f67) = guard | 1u;
        rts_register_exit_100167b9(rts_archive_key_exit_1000ac10);
    }
    rts_memory_free_1000c5b0(node);
    --field<std::uint32_t>(this);
}

}
