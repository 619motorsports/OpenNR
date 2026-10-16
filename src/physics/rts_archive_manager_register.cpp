#include "rts_archive_manager.h"

namespace nr::physics {
using namespace archive_detail;
namespace {
void assign_literal(void* length_word, void* buffer_word, const char* text, std::uint32_t count, void* temporary) {
    auto* buffer = field<void*>(buffer_word);
    const auto capacity = buffer != nullptr ? field<std::int32_t>(buffer, 4) : 0;
    if (capacity > static_cast<std::int32_t>(count)) {
        rts_archive_copy_bytes_1000ad00(add(field<void*>(buffer_word), 8), text, count);
        field<std::uint32_t>(length_word) = count;
    } else {
        rts_archive_allocate_text_1000ad30(reinterpret_cast<void**>(temporary), text, count, (count + 16u) & ~15u);
        if (field<void*>(temporary) != nullptr) {
            field<std::uint32_t>(length_word) = count;
            key(buffer_word)->assign_reference_1000ac50(reinterpret_cast<void**>(temporary));
        }
        key(temporary)->clear_reference_1000ac80();
    }
}
}

// rts.dll 10009950, 775 bytes. Keep the native slot selection and incoming drive/path scratch words.
__declspec(noinline) std::uint32_t RtsArchiveManagerOpaque::register_file_10009950(void*, std::uint32_t, const char*, const char*) {
    std::uint8_t* incoming;
    __asm {
        lea eax, dword ptr [ebp + 8]
        mov incoming, eax
    }
    alignas(4) std::uint8_t scratch[16];
    field<void*>(scratch, 4) = this;
    auto* existing = find_file_10009d80(field<void*>(incoming));
    if (existing != nullptr) { ++field<std::uint32_t>(existing, 4); return 1; }
    std::uint32_t index = 0;
    field<std::uint32_t>(scratch) = 0;
    while (field<std::uint8_t>(this, index * 61u + 64u) != 0) if (++index == 20) break;
    field<std::uint32_t>(scratch) = index;
    if (index == 20) {
        auto oldest = field<std::int32_t>(this, 0x4d0);
        index = 0;
        for (std::uint32_t candidate = 1; candidate < 20; ++candidate) {
            const auto value = field<std::int32_t>(this, candidate * 61u + 12u);
            if (value < oldest) { index = candidate; oldest = value; }
        }
        release_file_10009c60(field<void*>(this, index * 61u + 16u));
        field<std::uint32_t>(scratch) = index;
    }
    auto* slot = add(this, index * 61u);
    const auto drive = field<std::uint32_t>(incoming, 4);
    field<void*>(slot, 16) = field<void*>(incoming);
    auto* path = field<void*>(incoming, 8);
    field<std::uint8_t>(slot, 64) = 1;
    field<std::uint32_t>(slot, 4) = drive;
    field<std::uint32_t>(slot, 8) = 2;
    field<std::uint32_t>(slot, 24) = 0;
    if (path == nullptr) {
        assign_literal(add(slot, 28), add(slot, 32), rts_archive_unspecified_path_1002b434, length(rts_archive_unspecified_path_1002b434), incoming + 4);
    } else {
        field<std::uint32_t>(scratch, 8) = 0;
        field<void*>(scratch, 12) = nullptr;
        const auto count = length(path);
        auto** reference = rts_archive_allocate_text_1000ad30(reinterpret_cast<void**>(incoming + 4), static_cast<char*>(path), count, (count + 16u) & ~15u);
        key(scratch + 12)->assign_reference_1000ac50(reference);
        key(incoming + 4)->clear_reference_1000ac80();
        if (field<void*>(scratch, 12) != nullptr) field<std::uint32_t>(scratch, 8) = count;
        const auto lower_count = field<std::uint32_t>(scratch, 8);
        lower_text(add(field<void*>(scratch, 12), 8), lower_count);
        if (static_cast<std::int32_t>(lower_count) > 0) index = field<std::uint32_t>(scratch);
        field<std::uint32_t>(slot, 28) = field<std::uint32_t>(scratch, 8);
        auto* replacement = field<void*>(scratch, 12);
        if (replacement != nullptr) ++field<std::uint32_t>(replacement);
        rts_archive_release_buffer_1000acb0(field<void*>(slot, 32));
        replacement = field<void*>(scratch, 12);
        field<void*>(slot, 32) = replacement;
        field<std::uint32_t>(scratch, 8) = 0;
        rts_archive_release_buffer_1000acb0(replacement);
    }
    auto* name = field<void*>(incoming, 12);
    if (name == nullptr) {
        const auto count = rts_archive_text_length_1000ace0(rts_archive_unspecified_name_1002b448);
        assign_literal(add(slot, 36), add(slot, 40), rts_archive_unspecified_name_1002b448, count, incoming + 4);
    } else {
        auto* text_key = key(scratch + 8)->construct_text_1000aa00(static_cast<char*>(name));
        auto* cursor = add(field<void*>(text_key, 4), 8);
        const auto count = field<std::uint32_t>(text_key);
        auto* reference = add(text_key, 4);
        field<void*>(incoming, 8) = reference;
        if (static_cast<std::int32_t>(count) > 0) {
            field<std::uint32_t>(incoming, 4) = count;
            std::uint32_t remaining;
            do {
                const auto byte = field<std::int8_t>(cursor);
                if (rts_archive_is_upper_1001699a(byte) != 0) field<std::uint8_t>(cursor) = static_cast<std::uint8_t>(rts_tolower_10017968(byte));
                cursor = add(cursor, 1);
                remaining = field<std::uint32_t>(incoming, 4) - 1u;
                field<std::uint32_t>(incoming, 4) = remaining;
            } while (remaining != 0);
            reference = field<void*>(incoming, 8);
            index = field<std::uint32_t>(scratch);
        }
        field<std::uint32_t>(slot, 36) = count;
        key(add(slot, 40))->assign_reference_1000ac50(reinterpret_cast<void**>(reference));
        key(scratch + 8)->clear_key_1000ab30();
    }
    reinterpret_cast<RtsArchiveManagerOpaque*>(field<void*>(scratch, 4))->parse_1000a030(field<void*>(incoming), index);
    return 1;
}
}
