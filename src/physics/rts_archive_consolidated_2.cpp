#include "../platform/msvc_alias.h"
#include "rts_archive_file.h"
#include "rts_archive_key_tree.h"
#include "rts_archive_manager.h"
#include "../menus/rts_streaming_source.h"

// === src/physics/rts_archive_cache_tree.cpp ===
namespace nr::physics {
using archive_detail::field;
using archive_detail::add;
namespace {
void* lower_bound(void* cache, void* temporary) {
    auto* node = field<void*>(cache, 0x28);
    void* candidate = nullptr;
    if (node) {
        const auto key = field<std::uint32_t>(temporary);
        do {
            auto* entry = field<void*>(node, 0x10);
            if (field<std::uint32_t>(entry) < key) node = field<void*>(node, 12);
            else { candidate = node; node = field<void*>(node, 8); }
        } while (node);
        if (candidate && key >= field<std::uint32_t>(field<void*>(candidate, 0x10))) return candidate;
    }
    return add(cache, 0x20);
}
}

// rts.dll 10003540, 260 bytes. Tree removal and LRU removal retain separate callback epochs.
void __thiscall RtsArchiveCacheOpaque::remove_10003540(void* key) {
    std::uint32_t temporary[6];
    auto* temp = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(temporary);
    temp->construct_10003340(nullptr, key, 0);
    auto* node = lower_bound(this, temporary);
    if (node != add(this, 0x20)) {
        const auto count = field<std::uint32_t>(this, 0x1c);
        auto* entry = field<void*>(node, 0x10);
        if (count) {
            rts_profile_next_node_100024c0(node);
            field<std::uint32_t>(this, 0x1c) = field<std::uint32_t>(this, 0x1c) - 1;
            reinterpret_cast<RtsProfileOpaque*>(add(this, 0x20))->remove_node_10012af0(node);
            auto guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
            field<void*>(node, 8) = nullptr;
            field<void*>(node, 12) = nullptr;
            field<void*>(node, 4) = nullptr;
            if (!(guard & 1)) {
                field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
                rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
                guard = field<std::uint8_t>(rts_archive_cache_guard_10058f95);
                if (!(guard & 1)) {
                    field<std::uint8_t>(rts_archive_cache_guard_10058f95) = guard | 1;
                    rts_register_exit_100167b9(rts_archive_cache_exit_10004280);
                }
            }
            rts_memory_free_1000c5b0(node);
        }
        auto* next = field<void*>(entry, 0x10);
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        field<void*>(previous, 0x10) = next;
        reinterpret_cast<RtsArchiveCacheEntryOpaque*>(entry)->destroy_10003480();
        rts_memory_free_1000c5b0(entry);
    }
    temp->destroy_10003480();
}

// RTS 10003760. Reuse the key word for the selected cache entry.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveCacheOpaque::activate_10003760(void* volatile key_word) {
    struct Scratch { void* allocated; std::uint32_t temporary[6]; } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 28), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, temporary) == 4), "");
    auto* key = key_word;
    auto* temp = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(scratch.temporary);
    temp->construct_10003340(nullptr, key, 0);
    auto* node = lower_bound(this, scratch.temporary);
    std::uint32_t created = 0;
    void* entry;
    if (node == add(this, 0x20)) {
        const auto bytes = field<std::uint32_t>(key, 4);
        reserve_10003710(bytes);
        const auto allocated = rts_memory_allocate_1000c530(&scratch.allocated, 24);
        auto* storage = allocated ? *reinterpret_cast<void* volatile*>(&scratch.allocated) : nullptr;
        if (!allocated || !storage) {
            key_word = nullptr;
            return temp->destroy_10003480() & 0xffffff00;
        }
        entry = reinterpret_cast<RtsArchiveCacheEntryOpaque*>(storage)->construct_10003340(this, key, bytes);
        key_word = entry;
        if (!entry) return temp->destroy_10003480() & 0xffffff00;
        reinterpret_cast<RtsArchiveCacheTreeOpaque*>(add(this, 0x1c))->insert_10003f70(
            &scratch.allocated, const_cast<void**>(&key_word));
        entry = key_word;
        created = 1;
    } else {
        entry = field<void*>(node, 0x10);
        key_word = entry;
    }
    auto* next = field<void*>(entry, 0x10);
    if (next) {
        auto* previous = field<void*>(entry, 12);
        field<void*>(next, 12) = previous;
        entry = key_word;
    }
    auto* previous = field<void*>(entry, 12);
    if (previous) {
        auto* late_next = field<void*>(entry, 0x10);
        field<void*>(previous, 0x10) = late_next;
        entry = key_word;
    }
    auto* tail = field<void*>(this, 12);
    field<void*>(entry, 12) = tail;
    entry = key_word;
    field<void*>(entry, 0x10) = this;
    entry = key_word;
    field<void*>(tail, 0x10) = entry;
    entry = key_word;
    field<void*>(this, 12) = entry;
    const auto result = temp->destroy_10003480();
    return (result & 0xffffff00) | created;
}

} // namespace nr::physics

// === src/physics/rts_archive_key_compare.cpp ===
namespace nr::physics {
namespace {
using archive_detail::field;
using archive_detail::add;
std::uint32_t result_byte(void* pointer, bool value) {
    return (static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer)) & 0xffffff00u) | static_cast<std::uint32_t>(value);
}
struct IncomingKeys {
    void* volatile& first;
    void* volatile& second;
    ~IncomingKeys() { static_cast<void>(first); static_cast<void>(second); }
};
}

// rts.dll 1000AB80, 96 bytes. Retain the pointer-derived upper result bytes and both terminator stores.
std::uint32_t __cdecl rts_archive_key_equal_1000ab80(void* volatile first, void* volatile second) {
    IncomingKeys incoming{first, second};
    auto* left = *reinterpret_cast<void* volatile*>(&first);
    auto* right = *reinterpret_cast<void* volatile*>(&second);
    auto remaining = field<std::uint32_t>(left);
    const auto right_size = field<std::uint32_t>(right);
    if (remaining != right_size) return result_byte(left, false);
    auto* buffer = field<void*>(left, 4);
    void* left_text = nullptr;
    if (buffer != nullptr) {
        field<std::uint8_t>(buffer, remaining + 8u) = 0;
        left_text = add(buffer, 8);
    }
    buffer = field<void*>(right, 4);
    void* right_text = nullptr;
    if (buffer != nullptr) {
        field<std::uint8_t>(buffer, right_size + 8u) = 0;
        right_text = add(buffer, 8);
    }
    while (remaining != 0) {
        const auto left_byte = field<std::uint8_t>(left_text);
        const auto right_byte = field<std::uint8_t>(right_text);
        if (left_byte != right_byte) break;
        left_text = add(left_text, 1);
        right_text = add(right_text, 1);
        --remaining;
    }
    const auto left_byte = field<std::uint8_t>(left_text);
    const auto right_byte = field<std::uint8_t>(right_text);
    return result_byte(right_text, left_byte == right_byte);
}

// rts.dll 1000ADF0, 174 bytes. Character and length ordering are signed, but the predicate occupies only AL on pointer paths.
std::uint32_t __cdecl rts_archive_key_less_1000adf0(void* volatile first, void* volatile second) {
    IncomingKeys incoming{first, second};
    auto* left = *reinterpret_cast<void* volatile*>(&first);
    auto* left_buffer = field<void*>(left, 4);
    if (left_buffer != nullptr) {
        const auto left_size = field<std::uint32_t>(left);
        auto* left_text = add(left_buffer, 8);
        field<std::uint8_t>(left_buffer, left_size + 8u) = 0;
        if (left_text != nullptr) {
            auto* right = *reinterpret_cast<void* volatile*>(&second);
            auto* right_buffer = field<void*>(right, 4);
            if (right_buffer == nullptr) return result_byte(left_text, false);
            const auto right_size = field<std::uint32_t>(right);
            auto* right_text = add(right_buffer, 8);
            field<std::uint8_t>(right_buffer, right_size + 8u) = 0;
            if (right_text == nullptr) return result_byte(left_text, false);
            auto remaining = static_cast<std::int32_t>(left_size) < static_cast<std::int32_t>(right_size) ? left_size : right_size;
            field<std::uint8_t>(left_buffer, left_size + 8u) = 0;
            field<std::uint8_t>(right_buffer, right_size + 8u) = 0;
            while (remaining != 0) {
                const auto left_byte = field<std::uint8_t>(left_text);
                const auto right_byte = field<std::uint8_t>(right_text);
                if (left_byte != right_byte) break;
                left_text = add(left_text, 1);
                right_text = add(right_text, 1);
                --remaining;
            }
            const auto left_byte = field<std::int8_t>(left_text);
            const auto right_byte = field<std::int8_t>(right_text);
            if (left_byte == right_byte) return static_cast<std::uint32_t>(static_cast<std::int32_t>(left_size) < static_cast<std::int32_t>(right_size));
            return result_byte(left_text, left_byte < right_byte);
        }
    }
    auto* right = *reinterpret_cast<void* volatile*>(&second);
    auto* buffer = field<void*>(right, 4);
    if (buffer == nullptr) return 0;
    const auto size = field<std::uint32_t>(right);
    auto* text = add(buffer, 8);
    field<std::uint8_t>(text, size) = 0;
    return result_byte(text, text != nullptr);
}

}

// === src/physics/rts_archive_manager_lookup.cpp ===
namespace nr::physics {
using namespace archive_detail;

// rts.dll 10009D80, 58 bytes. Search all twenty active records by their actual file word.
void* RtsArchiveManagerOpaque::find_file_10009d80(void* file) {
    auto* requested = *reinterpret_cast<void* volatile*>(&file);
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        if (field<std::uint8_t>(slot, 64) != 0 && field<void*>(slot, 16) == requested) return add(slot, 4);
    }
    return nullptr;
}

// rts.dll 10009DC0, 548 bytes.
void* RtsArchiveManagerOpaque::find_name_10009dc0(std::uint32_t drive, const char* directory, const char* archive_name) {
    auto ascii_lower = [](std::uint8_t c) -> std::uint8_t {
        return (c >= 'A' && c <= 'Z') ? static_cast<std::uint8_t>(c + 32u) : c;
    };
    auto is_ascii_str = [](const char* s, std::uint32_t& out_len) -> bool {
        out_len = 0;
        if (!s) return true;
        for (const auto* p = reinterpret_cast<const std::uint8_t*>(s); *p != 0; ++p, ++out_len) {
            if (*p >= 0x80u) return false;
        }
        return true;
    };

    std::uint32_t dir_len = 0;
    std::uint32_t name_len = 0;
    const bool fast_ascii = field<std::int32_t>(&rts_profile_multibyte_width_1002c83c) <= 1 &&
                            directory != nullptr && archive_name != nullptr &&
                            is_ascii_str(directory, dir_len) && is_ascii_str(archive_name, name_len);
    if (fast_ascii) {
        for (std::uint32_t index = 0; index < 20; ++index) {
            auto* slot = add(this, index * 61u);
            if (field<std::uint8_t>(slot, 64) == 0) continue;
            if (field<std::uint32_t>(slot, 4) != drive) continue;

            if (field<std::uint32_t>(slot, 28) != dir_len) continue;
            auto* slot_dir_buf = field<void*>(slot, 32);
            if (!slot_dir_buf) continue;
            const auto* slot_dir = reinterpret_cast<const std::uint8_t*>(add(slot_dir_buf, 8));
            bool match = true;
            for (std::uint32_t i = 0; i < dir_len; ++i) {
                if (slot_dir[i] != ascii_lower(static_cast<std::uint8_t>(directory[i]))) {
                    match = false;
                    break;
                }
            }
            if (!match) continue;

            if (field<std::uint32_t>(slot, 36) != name_len) continue;
            auto* slot_name_buf = field<void*>(slot, 40);
            if (!slot_name_buf) continue;
            const auto* slot_name = reinterpret_cast<const std::uint8_t*>(add(slot_name_buf, 8));
            for (std::uint32_t i = 0; i < name_len; ++i) {
                if (slot_name[i] != ascii_lower(static_cast<std::uint8_t>(archive_name[i]))) {
                    match = false;
                    break;
                }
            }
            if (match) return add(slot, 4);
        }
        return nullptr;
    }

    struct ArchiveKey { std::uint32_t len; void* buf; };
    for (std::uint32_t index = 0; index < 20; ++index) {
        auto* slot = add(this, index * 61u);
        if (field<std::uint8_t>(slot, 64) == 0) continue;
        if (field<std::uint32_t>(slot, 4) != drive) continue;

        ArchiveKey dir_key{0, nullptr};
        if (directory != nullptr) {
            const auto len = length(directory);
            const auto capacity = (len + 16u) & ~15u;
            void* temp = nullptr;
            rts_archive_allocate_text_1000ad30(&temp, directory, len, capacity);
            key(&dir_key.buf)->assign_reference_1000ac50(&temp);
            rts_archive_release_buffer_1000acb0(temp);
            if (dir_key.buf != nullptr) dir_key.len = len;
        }
        lower_text(add(dir_key.buf, 8), dir_key.len);

        bool dir_equal = false;
        const auto slot_dir_len = field<std::uint32_t>(slot, 28);
        if (slot_dir_len == dir_key.len) {
            auto* slot_buf = field<void*>(slot, 32);
            char* left = nullptr;
            if (slot_buf != nullptr) {
                field<std::uint8_t>(slot_buf, slot_dir_len + 8u) = 0;
                left = static_cast<char*>(add(slot_buf, 8));
            }
            char* right = key(&dir_key)->text_1000ab60();
            std::uint32_t remaining = slot_dir_len;
            while (remaining != 0 && *left == *right) {
                ++left;
                ++right;
                --remaining;
            }
            dir_equal = (*left == *right);
        }
        rts_archive_release_buffer_1000acb0(dir_key.buf);
        if (!dir_equal) continue;

        ArchiveKey name_key{0, nullptr};
        if (archive_name != nullptr) {
            const auto len = length(archive_name);
            const auto capacity = (len + 16u) & ~15u;
            void* temp = nullptr;
            rts_archive_allocate_text_1000ad30(&temp, archive_name, len, capacity);
            key(&name_key.buf)->assign_reference_1000ac50(&temp);
            key(&temp)->clear_reference_1000ac80();
            if (name_key.buf != nullptr) name_key.len = len;
        }
        lower_text(add(name_key.buf, 8), name_key.len);

        const bool name_equal = (rts_archive_key_equal_1000ab80(add(slot, 36), &name_key) & 255u) != 0;
        rts_archive_release_buffer_1000acb0(name_key.buf);
        if (name_equal) return add(slot, 4);
    }
    return nullptr;
}

// rts.dll 10009C60, 281 bytes.
void RtsArchiveManagerOpaque::release_file_10009c60(void* file) {
    auto* record = find_file_10009d80(file);
    if (record == nullptr) return;
    const auto ref_count = field<std::uint32_t>(record, 0x04) - 1;
    field<std::uint32_t>(record, 0x04) = ref_count;
    if (ref_count != 0) return;

    field<std::uint8_t>(record, 0x3c) = 0;
    if (rts_profile_close_file_10005bf0(field<void*>(record, 0x0c)) != 0) {
        field<void*>(record, 0x0c) = nullptr;
    }
    if (rts_archive_log_enabled_10007a50() != 0) {
        if (auto* log_file = field<void*>(record, 0x10)) {
            rts_archive_log_text_10009270(log_file, rts_archive_log_contents_1002b460);
            void* node = nullptr;
            key(add(record, 0x28))->tree_begin_1000a580(&node);
            auto* end = add(record, 0x2c);
            while (node != end) {
                auto* buf = field<void*>(node, 0x14);
                char* text = nullptr;
                if (buf != nullptr) {
                    text = static_cast<char*>(add(buf, 8));
                    field<std::uint8_t>(text, field<std::uint32_t>(node, 0x10)) = 0;
                }
                rts_archive_log_name_100091f0(field<void*>(record, 0x10), text);
                node = rts_profile_next_node_100024c0(node);
            }
            rts_profile_close_file_10005bf0(field<void*>(record, 0x10));
        }
    }

    field<std::uint32_t>(record, 0x18) = 0;
    rts_archive_release_buffer_1000acb0(field<void*>(record, 0x1c));
    field<void*>(record, 0x1c) = nullptr;

    field<std::uint32_t>(record, 0x20) = 0;
    auto* name_buf = field<void*>(record, 0x24);
    if (name_buf != nullptr) {
        const auto refs = field<std::uint32_t>(name_buf) - 1;
        field<std::uint32_t>(name_buf) = refs;
        if (refs == 0) {
            rts_archive_buffer_hook_1000acd0();
            rts_memory_free_1000c5b0(name_buf);
        }
    }
    field<void*>(record, 0x24) = nullptr;

    auto* tree = add(record, 0x28);
    key(tree)->clear_subtree_1000a8f0(field<void*>(tree, 0x0c));
    field<void*>(tree, 0x0c) = nullptr;
}
}

// === src/physics/rts_archive_parser.cpp ===
namespace nr::physics {
using namespace archive_detail;

namespace {

#pragma pack(push, 1)
struct ArchiveEntryMetadata {
    std::uint8_t flags0;
    std::uint8_t flags1;
    std::uint32_t uncompressed_size;
    std::uint32_t compressed_size;
    std::uint32_t data_offset;
};
struct ArchiveEntryKey {
    std::uint32_t len;
    void* buf;
};
struct ArchiveEntryRecord {
    ArchiveEntryKey key;
    ArchiveEntryMetadata metadata;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ArchiveEntryMetadata) == 14), "");
NR_ASSERT_LAYOUT_32((sizeof(ArchiveEntryRecord) == 22), "");

bool insert_archive_entry(void* record, const char* name, const ArchiveEntryMetadata& metadata) {
    ArchiveEntryKey entry_key{0, nullptr};
    if (name != nullptr) {
        const auto len = length(name);
        const auto capacity = (len + 16u) & ~15u;
        void* temp = nullptr;
        rts_archive_allocate_text_1000ad30(&temp, name, len, capacity);
        key(&entry_key.buf)->assign_reference_1000ac50(&temp);
        key(&temp)->clear_reference_1000ac80();
        if (entry_key.buf != nullptr) entry_key.len = len;
    }
    lower_text(add(entry_key.buf, 8), entry_key.len);

    ArchiveEntryRecord packed{};
    key(&packed)->copy_key_1000a9e0(&entry_key);
    packed.metadata = metadata;

    auto* tree = add(record, 0x28);
    void* inserted = nullptr;
    key(tree)->tree_insert_1000a6b0(&inserted, &packed);
    key(&packed)->clear_key_1000ab30();
    rts_archive_release_buffer_1000acb0(entry_key.buf);

    if (inserted == add(record, 0x2c)) {
        key(tree)->clear_subtree_1000a8f0(field<void*>(tree, 0x0c));
        field<void*>(tree, 0x0c) = nullptr;
        return false;
    }
    return true;
}

}

// rts.dll 1000A030, 1150 bytes.
std::uint32_t RtsArchiveManagerOpaque::parse_1000a030(void* file, std::uint32_t index) {
    auto* record = add(this, index * 61u + 4u);
    std::uint32_t result = 0;
    nr2003::menus::seek_stream_file_10006900(file, 0);
    std::int16_t raw_count = 0;
    if (rts_archive_read_int16_10006760(file, &raw_count) != 1) return 0;

    if (raw_count > 0) {
        const auto table_bytes = static_cast<std::uint32_t>(static_cast<std::int32_t>(raw_count)) * 27u;
        void* raw_table = nullptr;
        if (rts_memory_allocate_1000c530(&raw_table, table_bytes) == 0) return 0;
        auto* table = *reinterpret_cast<std::uint8_t* volatile*>(&raw_table);
        if (table == nullptr) return 0;
        if (rts_profile_read_file_10006680(file, table, table_bytes) == 1) {
            std::int32_t parsed = 0;
            while (parsed < raw_count) {
                auto* entry = table + static_cast<std::uint32_t>(parsed) * 27u;
                ArchiveEntryMetadata meta{};
                meta.flags0 = field<std::uint8_t>(entry, 0);
                meta.flags1 = field<std::uint8_t>(entry, 1);
                meta.uncompressed_size = field<std::uint32_t>(entry, 2);
                meta.compressed_size = field<std::uint32_t>(entry, 6);
                meta.data_offset = field<std::uint32_t>(entry, 23);
                field<std::uint8_t>(entry, 22) = 0;
                if (!insert_archive_entry(record, reinterpret_cast<const char*>(entry + 10), meta)) break;
                ++parsed;
            }
            if (parsed >= raw_count) {
                field<std::uint32_t>(record, 0x14) = rts_archive_file_position_100060d0(file);
                result = 1;
            }
        }
        rts_memory_free_1000c5b0(table);
        return result;
    }

    const auto count = static_cast<std::int16_t>(-raw_count);
    std::uint32_t table_bytes = 0;
    std::uint32_t extra_header = 0;
    if (rts_archive_read_uint32_100067e0(file, &table_bytes) == 0) return 0;
    if (rts_archive_read_uint32_100067e0(file, &extra_header) == 0) return 0;
    if (table_bytes == 0) return 0;
    void* raw_table = nullptr;
    if (rts_memory_allocate_1000c530(&raw_table, table_bytes) == 0) return 0;
    auto* table = *reinterpret_cast<std::uint8_t* volatile*>(&raw_table);
    if (table == nullptr) return 0;
    if (rts_profile_read_file_10006680(file, table, table_bytes) != 0) {
        std::int32_t parsed = 0;
        auto* cursor = table;
        while (parsed < count) {
            const auto name_len = field<std::uint8_t>(cursor, 0x0e);
            const auto stride = static_cast<std::uint32_t>(name_len) + 0x10u;
            ArchiveEntryMetadata meta{};
            meta.flags0 = field<std::uint8_t>(cursor, 0);
            meta.flags1 = field<std::uint8_t>(cursor, 1);
            meta.uncompressed_size = field<std::uint32_t>(cursor, 2);
            meta.compressed_size = field<std::uint32_t>(cursor, 6);
            meta.data_offset = field<std::uint32_t>(cursor, 10);
            field<std::uint8_t>(cursor, static_cast<std::uint32_t>(name_len) + 0x0fu) = 0;
            if (!insert_archive_entry(record, reinterpret_cast<const char*>(cursor + 0x0f), meta)) break;
            cursor += stride;
            ++parsed;
        }
        if (parsed >= count) {
            field<std::uint32_t>(record, 0x14) = rts_archive_file_position_100060d0(file);
            result = 1;
        }
    }
    rts_memory_free_1000c5b0(table);
    return result;
}
}
