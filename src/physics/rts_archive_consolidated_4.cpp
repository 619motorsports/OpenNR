#include "rts_archive_file.h"
#include "../menus/rts_streaming_source.h"
#include "rts_archive_key_tree.h"

#include <cstring>
#include <new>

// === src/physics/rts_archive_file_read.cpp ===
namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 10009810, 93 bytes. Position calculation precedes the mode check.
std::uint32_t __thiscall RtsArchiveFileOpaque::synchronize_10009810() {
    const auto marker = field<void*>(this, 0x11c);
    std::uint32_t desired;
    if (marker) desired = field<std::uint32_t>(this, 0x108);
    else {
        desired = field<std::uint32_t>(this, 0x114);
        desired += field<std::uint32_t>(this, 0x108);
    }
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    void* slot = field<void*>(this, 0x118);
    if (desired == field<std::uint32_t>(slot, 0x14)) return 1;
    void* file = field<void*>(this, 0x120);
    const auto result = nr2003::menus::seek_stream_file_10006900(file, desired);
    if (result == 1) field<std::uint32_t>(slot, 0x14) = desired;
    return result;
}

// rts.dll 10008AD0, 239 bytes. Produced bytes are captured before the cursor stores.
std::uint32_t __thiscall RtsArchiveFileOpaque::read_at_most_10008ad0(std::uint32_t* produced, void* output, std::uint32_t count) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    auto remaining = field<std::uint32_t>(this, 0x10c);
    remaining -= field<std::uint32_t>(this, 0x114);
    if (count > remaining) count = remaining;
    const auto compressed = field<void*>(this, 0x11c);
    if (compressed) {
        if (count) {
            if (rts_archive_read_compressed_10003a50(add(this, 0x108), produced, output, count) != 1) return 0;
            const auto actual = field<std::uint32_t>(produced);
            field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + actual;
            return 1;
        }
    } else {
        if (synchronize_10009810() != 1) return 0;
        if (count) {
            void* file = field<void*>(this, 0x120);
            if (rts_archive_read_at_most_10006600(file, produced, output, count) != 1) return 0;
            const auto actual = field<std::uint32_t>(produced);
            field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + actual;
            void* slot = field<void*>(this, 0x118);
            field<std::uint32_t>(slot, 0x14) = field<std::uint32_t>(slot, 0x14) + actual;
            return 1;
        }
    }
    field<std::uint32_t>(produced) = 0;
    return 1;
}

// rts.dll 10008BC0, 338 bytes. Oversized requests keep the native partial-read success rule.
std::uint32_t __thiscall RtsArchiveFileOpaque::read_exact_10008bc0(void* output, std::uint32_t requested) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    const auto cursor = field<std::uint32_t>(this, 0x114);
    const auto remaining = field<std::uint32_t>(this, 0x10c) - cursor;
    const bool oversized = requested > remaining;
    if (oversized && remaining == 0) return 0;
    const auto compressed = field<void*>(this, 0x11c);
    const auto count = oversized ? remaining : requested;
    if (compressed) {
        if (rts_archive_read_compressed_exact_10003be0(add(this, 0x108), output, count) != 1) return 0;
        field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + count;
        return 1;
    }
    const auto synchronized = synchronize_10009810();
    if (!oversized && synchronized != 1) return 0;
    void* file = field<void*>(this, 0x120);
    if (rts_profile_read_file_10006680(file, output, count) != 1) return 0;
    field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + count;
    void* slot = field<void*>(this, 0x118);
    field<std::uint32_t>(slot, 0x14) = field<std::uint32_t>(slot, 0x14) + count;
    return 1;
}

// rts.dll 10008D20, 58 bytes. The current-position sum wraps before signed bounds checks.
std::uint32_t __thiscall RtsArchiveFileOpaque::seek_current_10008d20(std::uint32_t distance) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    const auto cursor = field<std::uint32_t>(this, 0x114);
    const auto desired = cursor + distance;
    const auto size = field<std::int32_t>(this, 0x10c);
    if (static_cast<std::int32_t>(desired) > size || static_cast<std::int32_t>(desired) < 0) return 0;
    field<std::uint32_t>(this, 0x114) = desired;
    return synchronize_10009810();
}

// rts.dll 10008D60, 48 bytes. Negative distances remain accepted by the signed native test.
std::uint32_t __thiscall RtsArchiveFileOpaque::seek_end_10008d60(std::uint32_t distance) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    const auto size = field<std::uint32_t>(this, 0x10c);
    if (static_cast<std::int32_t>(distance) > static_cast<std::int32_t>(size)) return 0;
    field<std::uint32_t>(this, 0x114) = size - distance;
    return synchronize_10009810();
}

// rts.dll 10008D90, 46 bytes. This signed test also permits negative positions.
std::uint32_t __thiscall RtsArchiveFileOpaque::seek_start_10008d90(std::uint32_t distance) {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    const auto size = field<std::int32_t>(this, 0x10c);
    if (static_cast<std::int32_t>(distance) > size) return 0;
    field<std::uint32_t>(this, 0x114) = distance;
    return synchronize_10009810();
}

// rts.dll 10008DC0, five bytes. The actual virtual body rejects writes.
std::uint32_t __thiscall RtsArchiveFileOpaque::reject_write_10008dc0(const void*, std::uint32_t) { return 0; }

// rts.dll 10008700, 19 bytes. The mode check gates the logical cursor result.
std::uint32_t __thiscall RtsArchiveFileOpaque::position_10008700() {
    return field<std::uint32_t>(this, 0x124) == 1 ? field<std::uint32_t>(this, 0x114) : 0;
}

// rts.dll 10008DD0, 19 bytes. The mode check gates the logical size result.
std::uint32_t __thiscall RtsArchiveFileOpaque::size_10008dd0() {
    return field<std::uint32_t>(this, 0x124) == 1 ? field<std::uint32_t>(this, 0x10c) : 0;
}

// rts.dll 10008690, 108 bytes.
std::uint32_t __thiscall RtsArchiveFileOpaque::close_10008690() {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    if (field<std::uint8_t>(this, 0x128) == 1) {
        if (field<void*>(this, 0x11c) != nullptr) {
            rts_archive_release_compressed_10003a30(add(this, 0x108));
        }
        archive_detail::manager()->release_file_10009c60(field<void*>(this, 0x120));
        field<std::uint8_t>(this, 0x128) = 0;
        if (rts_file_log_enabled_10007a70() != 0) {
            using GetName = const char* (__thiscall*)(void*);
            void** table = field<void**>(this, 0);
            const auto* name = reinterpret_cast<GetName>(*reinterpret_cast<void* volatile*>(table + 10))(this);
            rts_file_log_10007a80(rts_archive_close_log_1002b3e4, name);
        }
    }
    return 1;
}

// rts.dll 10008630, 41 bytes.
std::uint32_t __thiscall RtsArchiveFileOpaque::destroy_10008630() {
    field<const std::uintptr_t*>(this, 0) = rts_file_archive_table_100252ec;
    close_10008690();
    void* buffer = field<void*>(this, 0x11c);
    if (buffer != nullptr) {
        rts_memory_free_1000c5b0(buffer);
    }
    field<const std::uintptr_t*>(this, 0) = rts_file_base_table_100252b8;
    return 0;
}

// rts.dll 1000A4E0, 34 bytes.
void* __thiscall RtsArchiveFileOpaque::delete_1000a4e0(std::uint32_t flags) {
    destroy_10008630();
    if ((static_cast<std::uint8_t>(flags) & 1u) != 0 && this != nullptr) {
        rts_memory_free_1000c5b0(this);
    }
    return this;
}
}

// === src/physics/rts_archive_key_tree.cpp ===
namespace nr::physics {
namespace archive_detail {
namespace {

struct ArchiveEntryHashSlot {
    std::uint32_t hash;
    void* node;
};

struct ArchiveEntryHashTable {
    ArchiveEntryHashSlot* slots = nullptr;
    std::uint32_t cap = 0;
    std::uint32_t count = 0;
    bool valid = true;

    void clear() {
        if (slots && (count != 0 || !valid)) {
            std::memset(slots, 0, cap * sizeof(ArchiveEntryHashSlot));
        }
        count = 0;
        valid = true;
    }

    bool ensure_capacity() {
        if (!valid) return false;
        if (cap == 0) {
            constexpr std::uint32_t initial_cap = 256;
            slots = new (std::nothrow) ArchiveEntryHashSlot[initial_cap]();
            if (!slots) {
                valid = false;
                return false;
            }
            cap = initial_cap;
            return true;
        }
        if ((count + 1u) * 10u < cap * 7u) return true;
        const std::uint32_t new_cap = cap * 2u;
        auto* const new_slots = new (std::nothrow) ArchiveEntryHashSlot[new_cap]();
        if (!new_slots) {
            valid = false;
            return false;
        }
        const std::uint32_t mask = new_cap - 1u;
        for (std::uint32_t i = 0; i < cap; ++i) {
            if (!slots[i].node) continue;
            std::uint32_t idx = slots[i].hash & mask;
            while (new_slots[idx].node) idx = (idx + 1u) & mask;
            new_slots[idx] = slots[i];
        }
        delete[] slots;
        slots = new_slots;
        cap = new_cap;
        return true;
    }
};

ArchiveEntryHashTable g_archive_hash_tables[20];

inline std::uint8_t ascii_lower(std::uint8_t c) {
    return (c >= 'A' && c <= 'Z') ? static_cast<std::uint8_t>(c + 32u) : c;
}

inline std::uint32_t fnv1a_lower_n(const char* text, std::uint32_t len) {
    std::uint32_t h = 2166136261u;
    for (std::uint32_t i = 0; i < len; ++i) {
        h ^= ascii_lower(static_cast<std::uint8_t>(text[i]));
        h *= 16777619u;
    }
    return h ? h : 1u;
}

inline int slot_index_from_tree(void* tree) {
    const auto base = reinterpret_cast<std::uintptr_t>(rts_archive_manager_1003ca10) + 44u;
    const auto addr = reinterpret_cast<std::uintptr_t>(tree);
    if (addr < base) return -1;
    const auto diff = addr - base;
    if (diff >= 20u * 61u || (diff % 61u) != 0) return -1;
    return static_cast<int>(diff / 61u);
}

inline int slot_index_from_record(void* record) {
    const auto base = reinterpret_cast<std::uintptr_t>(rts_archive_manager_1003ca10) + 4u;
    const auto addr = reinterpret_cast<std::uintptr_t>(record);
    if (addr < base) return -1;
    const auto diff = addr - base;
    if (diff >= 20u * 61u || (diff % 61u) != 0) return -1;
    return static_cast<int>(diff / 61u);
}

inline bool node_matches_lower_query(void* node, const char* query, std::uint32_t query_len) {
    const auto node_len = field<std::uint32_t>(node, 16);
    if (node_len != query_len) return false;
    void* const buf = field<void*>(node, 20);
    if (!buf) return query_len == 0;
    const auto* const node_text = reinterpret_cast<const std::uint8_t*>(add(buf, 8));
    for (std::uint32_t i = 0; i < query_len; ++i) {
        if (node_text[i] != ascii_lower(static_cast<std::uint8_t>(query[i]))) return false;
    }
    return true;
}

} // namespace

void archive_hash_clear_all() {
    for (auto& table : g_archive_hash_tables) table.clear();
}

void archive_hash_clear_tree(void* tree) {
    const int slot = slot_index_from_tree(tree);
    if (slot >= 0) g_archive_hash_tables[slot].clear();
}

void archive_hash_insert_node(void* tree, void* node) {
    const int slot = slot_index_from_tree(tree);
    if (slot < 0) return;
    auto& table = g_archive_hash_tables[slot];
    if (!table.ensure_capacity()) return;
    const auto len = field<std::uint32_t>(node, 16);
    void* const buf = field<void*>(node, 20);
    if (!buf) {
        table.valid = false;
        return;
    }
    const auto* const text = reinterpret_cast<const char*>(add(buf, 8));
    const std::uint32_t h = fnv1a_lower_n(text, len);
    const std::uint32_t mask = table.cap - 1u;
    std::uint32_t idx = h & mask;
    while (table.slots[idx].node) {
        if (table.slots[idx].hash == h && node_matches_lower_query(table.slots[idx].node, text, len)) {
            // Preserve leftmost/earliest node on duplicate keys, matching tree_find_1000a5c0.
            return;
        }
        idx = (idx + 1u) & mask;
    }
    table.slots[idx] = {h, node};
    ++table.count;
}

bool archive_hash_lookup_entry(void* record, const char* entry_name, void** out_node) {
    if (!entry_name) return false;
    if (field<std::int32_t>(&rts_profile_multibyte_width_1002c83c) > 1) return false;
    const int slot = slot_index_from_record(record);
    if (slot < 0) return false;
    const auto& table = g_archive_hash_tables[slot];
    if (!table.valid) return false;
    auto* const tree = add(record, 0x28);
    if (field<std::uint32_t>(tree) == 0) {
        *out_node = add(record, 0x2c);
        return true;
    }
    if (table.count == 0 || !table.slots) return false;
    std::uint32_t len = 0;
    std::uint32_t h = 2166136261u;
    for (const auto* p = reinterpret_cast<const std::uint8_t*>(entry_name); *p != 0; ++p, ++len) {
        if (*p >= 0x80u) return false;
        h ^= ascii_lower(*p);
        h *= 16777619u;
    }
    if (h == 0) h = 1u;
    const std::uint32_t mask = table.cap - 1u;
    std::uint32_t idx = h & mask;
    while (table.slots[idx].node) {
        if (table.slots[idx].hash == h && node_matches_lower_query(table.slots[idx].node, entry_name, len)) {
            *out_node = table.slots[idx].node;
            return true;
        }
        idx = (idx + 1u) & mask;
    }
    *out_node = add(record, 0x2c);
    return true;
}

} // namespace archive_detail
namespace {
using archive_detail::field;
using archive_detail::add;
RtsArchiveKeyOpaque* key(void* pointer) { return reinterpret_cast<RtsArchiveKeyOpaque*>(pointer); }
void rotate_left(void* node) {
    void* pivot = field<void*>(node, 12);
    const auto moved = field<void*>(pivot, 8);
    field<void*>(node, 12) = moved;
    void* child = field<void*>(pivot, 8);
    if (child != nullptr) field<void*>(child, 4) = node;
    const auto old_parent = field<void*>(node, 4);
    field<void*>(pivot, 4) = old_parent;
    void* parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = pivot;
    else field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 8) = node;
    field<void*>(node, 4) = pivot;
}
void rotate_right(void* node) {
    void* pivot = field<void*>(node, 8);
    const auto moved = field<void*>(pivot, 12);
    field<void*>(node, 8) = moved;
    void* child = field<void*>(pivot, 12);
    if (child != nullptr) field<void*>(child, 4) = node;
    const auto old_parent = field<void*>(node, 4);
    field<void*>(pivot, 4) = old_parent;
    void* parent = field<void*>(node, 4);
    if (node == field<void*>(parent, 8)) field<void*>(parent, 8) = pivot;
    else field<void*>(parent, 12) = pivot;
    field<void*>(pivot, 12) = node;
    field<void*>(node, 4) = pivot;
}
}

// rts.dll 1000AC10, one byte. This is the complete registered native callback.
void __cdecl rts_archive_key_exit_1000ac10() {}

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
    void* node = field<void*>(this, 12);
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
    void* node = field<void*>(this, 12);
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
        void* buffer = field<void*>(query, 4);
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

// rts.dll 1000A6B0, 572 bytes. Allocation failure returns the sentinel without changing the tree.
void** __thiscall RtsArchiveKeyOpaque::tree_insert_1000a6b0(void** output, void* record) {
    auto* allocator = rts_archive_key_allocator_1000abe0();
    auto* node = reinterpret_cast<RtsProfileOpaque*>(add(allocator, 0x26))
        ->allocate_node_100027c0(0x26, 1, rts_profile_node_name_1002b190);
    if (node == nullptr) {
        *reinterpret_cast<void* volatile*>(output) = add(this, 4);
        return output;
    }
    reinterpret_cast<RtsProfileOpaque*>(node)->construct_tree_100027f0();
    key(add(node, 16))->copy_record_1000a9a0(record);
    void* parent = add(this, 4);
    void* cursor = field<void*>(this, 12);
    bool go_left = true;
    while (cursor != nullptr) {
        parent = cursor;
        if ((rts_archive_key_less_1000adf0(record, add(cursor, 16)) & 255u) != 0) {
            cursor = field<void*>(cursor, 8);
            go_left = true;
        } else {
            cursor = field<void*>(cursor, 12);
            go_left = false;
        }
    }
    field<void*>(node, 4) = parent;
    if (go_left) field<void*>(parent, 8) = node;
    else field<void*>(parent, 12) = node;
    field<std::uint32_t>(node) = 1;
    auto* current = node;
    auto* sentinel = add(this, 4);
    while (field<void*>(current, 4) != sentinel && field<std::uint32_t>(field<void*>(current, 4)) == 1) {
        void* p = field<void*>(current, 4);
        void* gp = field<void*>(p, 4);
        if (p == field<void*>(gp, 8)) {
            void* uncle = field<void*>(gp, 12);
            if (uncle != nullptr && field<std::uint32_t>(uncle) == 1) {
                field<std::uint32_t>(p) = 0;
                field<std::uint32_t>(uncle) = 0;
                field<std::uint32_t>(gp) = 1;
                current = gp;
            } else {
                if (current == field<void*>(p, 12)) {
                    current = p;
                    rotate_left(current);
                    p = field<void*>(current, 4);
                    gp = field<void*>(p, 4);
                }
                field<std::uint32_t>(p) = 0;
                field<std::uint32_t>(gp) = 1;
                rotate_right(gp);
            }
        } else {
            void* uncle = field<void*>(gp, 8);
            if (uncle != nullptr && field<std::uint32_t>(uncle) == 1) {
                field<std::uint32_t>(p) = 0;
                field<std::uint32_t>(uncle) = 0;
                field<std::uint32_t>(gp) = 1;
                current = gp;
            } else {
                if (current == field<void*>(p, 8)) {
                    current = p;
                    rotate_right(current);
                    p = field<void*>(current, 4);
                    gp = field<void*>(p, 4);
                }
                field<std::uint32_t>(p) = 0;
                field<std::uint32_t>(gp) = 1;
                rotate_left(gp);
            }
        }
    }
    field<std::uint32_t>(field<void*>(this, 12)) = 0;
    ++field<std::uint32_t>(this);
    archive_detail::archive_hash_insert_node(this, node);
    *reinterpret_cast<void* volatile*>(output) = node;
    return output;
}

// rts.dll 1000A8F0, 166 bytes.
void RtsArchiveKeyOpaque::clear_subtree_1000a8f0(void* node) {
    if (node == nullptr) return;
    archive_detail::archive_hash_clear_tree(this);
    if (void* left = field<void*>(node, 8)) clear_subtree_1000a8f0(left);
    field<void*>(node, 8) = nullptr;
    if (void* right = field<void*>(node, 12)) clear_subtree_1000a8f0(right);
    field<void*>(node, 12) = nullptr;
    auto guard = field<std::uint8_t>(rts_archive_key_guard_10058f67);
    if ((guard & 1u) == 0) {
        field<std::uint8_t>(rts_archive_key_guard_10058f67) = guard | 1u;
        rts_register_exit_100167b9(rts_archive_key_exit_1000ac10);
    }
    field<std::uint32_t>(node, 16) = 0;
    void* buffer = field<void*>(node, 20);
    if (buffer != nullptr) {
        const auto refs = field<std::uint32_t>(buffer) - 1;
        field<std::uint32_t>(buffer) = refs;
        if (refs == 0) rts_memory_free_1000c5b0(buffer);
    }
    field<void*>(node, 20) = nullptr;
    guard = field<std::uint8_t>(rts_archive_key_guard_10058f67);
    if ((guard & 1u) == 0) {
        field<std::uint8_t>(rts_archive_key_guard_10058f67) = guard | 1u;
        rts_register_exit_100167b9(rts_archive_key_exit_1000ac10);
    }
    rts_memory_free_1000c5b0(node);
    field<std::uint32_t>(this) = field<std::uint32_t>(this) - 1;
}

}
