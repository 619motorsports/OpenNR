#include "rts_archive_manager.h"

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

// rts.dll 10009DC0, 548 bytes. The two key pairs retain their native positions in the 36-byte scratch frame.
__declspec(noinline) void* RtsArchiveManagerOpaque::find_name_10009dc0(std::uint32_t, const char*, const char*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    alignas(4) std::uint8_t scratch[36];
    field<void*>(scratch, 0) = add(this, 32);
    field<std::uint32_t>(scratch, 8) = 0;
    field<void*>(scratch, 16) = this;
    for (;;) {
        auto* slot_path = field<void*>(scratch, 0);
        if (field<std::uint8_t>(slot_path, 32) != 0 && field<std::uint32_t>(slot_path, 0xffffffe4u) == words[0]) {
            field<std::uint32_t>(scratch, 20) = 0;
            field<void*>(scratch, 24) = nullptr;
            auto* input = reinterpret_cast<char*>(words[1]);
            if (input != nullptr) {
                const auto count = length(input);
                auto** output = rts_archive_allocate_text_1000ad30(reinterpret_cast<void**>(scratch + 4), input, count, (count + 16u) & ~15u);
                key(scratch + 24)->assign_reference_1000ac50(output);
                rts_archive_release_buffer_1000acb0(field<void*>(scratch, 4));
                field<void*>(scratch, 4) = nullptr;
                if (field<void*>(scratch, 24) != nullptr) field<std::uint32_t>(scratch, 20) = count;
            }
            const auto lower_count = field<std::uint32_t>(scratch, 20);
            lower_text(add(field<void*>(scratch, 24), 8), lower_count);
            if (static_cast<std::int32_t>(lower_count) > 0) slot_path = field<void*>(scratch);
            const auto count = field<std::uint32_t>(scratch, 20);
            const auto stored_size = field<std::uint32_t>(slot_path, 0xfffffffcu);
            bool equal = false;
            if (stored_size == count) {
                auto* buffer = field<void*>(slot_path);
                void* first = nullptr;
                if (buffer != nullptr) { field<std::uint8_t>(buffer, stored_size + 8u) = 0; first = add(buffer, 8); }
                auto* second = key(scratch + 20)->text_1000ab60();
                auto remaining = stored_size;
                while (remaining != 0 && field<std::uint8_t>(first) == field<std::uint8_t>(second)) { first = add(first, 1); second = static_cast<char*>(add(second, 1)); --remaining; }
                equal = field<std::uint8_t>(first) == field<std::uint8_t>(second);
            }
            field<std::uint32_t>(scratch, 20) = 0;
            rts_archive_release_buffer_1000acb0(field<void*>(scratch, 24));
            field<void*>(scratch, 24) = nullptr;
            if (equal) {
                field<std::uint32_t>(scratch, 28) = 0;
                field<void*>(scratch, 32) = nullptr;
                input = reinterpret_cast<char*>(words[2]);
                if (input != nullptr) {
                    const auto size = length(input);
                    auto** output = rts_archive_allocate_text_1000ad30(reinterpret_cast<void**>(scratch + 12), input, size, (size + 16u) & ~15u);
                    key(scratch + 32)->assign_reference_1000ac50(output);
                    key(scratch + 12)->clear_reference_1000ac80();
                    if (field<void*>(scratch, 32) != nullptr) field<std::uint32_t>(scratch, 28) = size;
                }
                lower_text(add(field<void*>(scratch, 32), 8), field<std::uint32_t>(scratch, 28));
                const auto result = rts_archive_key_equal_1000ab80(add(field<void*>(scratch), 4), scratch + 28);
                auto* buffer = field<void*>(scratch, 32);
                field<std::uint32_t>(scratch, 28) = 0;
                rts_archive_release_buffer_1000acb0(buffer);
                field<void*>(scratch, 32) = nullptr;
                if ((result & 255u) != 0) return add(field<void*>(scratch, 16), field<std::uint32_t>(scratch, 8) * 61u + 4u);
            }
        }
        field<void*>(scratch) = add(field<void*>(scratch), 61);
        const auto next = field<std::uint32_t>(scratch, 8) + 1u;
        field<std::uint32_t>(scratch, 8) = next;
        if (next >= 20) return nullptr;
    }
}

// rts.dll 10009C60, 281 bytes. File, buffer, and tree reads retain their separate callback epochs.
void RtsArchiveManagerOpaque::release_file_10009c60(void* file) {
    auto* slot = find_file_10009d80(*reinterpret_cast<void* volatile*>(&file));
    if (slot == nullptr || --field<std::uint32_t>(slot, 4) != 0) return;
    auto* opened = field<void*>(slot, 12);
    field<std::uint8_t>(slot, 60) = 0;
    if (rts_profile_close_file_10005bf0(opened) != 0) field<void*>(slot, 12) = nullptr;
    if (rts_archive_log_enabled_10007a50() != 0 && field<void*>(slot, 16) != nullptr) {
        rts_archive_log_text_10009270(field<void*>(slot, 16), rts_archive_log_contents_1002b460);
        key(add(slot, 40))->tree_begin_1000a580(reinterpret_cast<void**>(&file));
        auto* node = *reinterpret_cast<void* volatile*>(&file);
        const auto end = add(slot, 44);
        while (node != end) {
            auto* buffer = field<void*>(node, 20);
            void* text = nullptr;
            if (buffer != nullptr) { text = add(buffer, 8); field<std::uint8_t>(text, field<std::uint32_t>(node, 16)) = 0; }
            rts_archive_log_name_100091f0(field<void*>(slot, 16), static_cast<char*>(text));
            node = rts_profile_next_node_100024c0(node);
        }
        rts_profile_close_file_10005bf0(field<void*>(slot, 16));
    }
    struct ClearScratch { std::uint32_t length; void* pointer; } scratch;
    field<std::uint32_t>(slot, 24) = 0;
    field<std::uint32_t>(&scratch) = 0;
    field<void*>(&scratch, 4) = nullptr;
    rts_archive_release_buffer_1000acb0(field<void*>(slot, 28));
    auto* replacement = field<void*>(&scratch, 4);
    field<void*>(slot, 28) = replacement;
    field<std::uint32_t>(&scratch) = 0;
    rts_archive_release_buffer_1000acb0(replacement);
    field<std::uint32_t>(slot, 32) = 0;
    auto* buffer = field<void*>(slot, 36);
    if (buffer != nullptr && --field<std::uint32_t>(buffer) == 0) {
        rts_archive_buffer_hook_1000acd0();
        rts_memory_free_1000c5b0(buffer);
    }
    field<void*>(slot, 36) = nullptr;
    auto* tree = add(slot, 40);
    key(tree)->clear_subtree_1000a8f0(field<void*>(tree, 12));
    field<void*>(tree, 12) = nullptr;
}
}
