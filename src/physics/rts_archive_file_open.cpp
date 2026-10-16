#include "rts_archive_file.h"

namespace nr::physics {
using namespace archive_detail;

// rts.dll 100092A0, 138 bytes. The archive and directory buffers share the original allocation.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveFileOpaque::open_100092a0(std::uint32_t, const char*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    struct Scratch { char archive[256]; char directory[1028]; } scratch;
    static_assert(sizeof(Scratch) == 0x504);
    static_assert(offsetof(Scratch, directory) == 0x100);
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    const auto drive = words[0];
    rts_file_set_drive_10006980(drive);
    if (rts_file_get_directory_10006140(scratch.directory) != 1) return 0;
    if (rts_archive_name_10009330(scratch.archive, drive) != 1) return 0;
    auto* name = reinterpret_cast<const char*>(words[1]);
    return open_entry_10008df0(drive, scratch.directory, scratch.archive, name) == 1 ? 1u : 0u;
}

// rts.dll 10008DF0, 1021 bytes. The unaligned key fields retain the native 300-byte scratch layout.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveFileOpaque::open_entry_10008df0(std::uint32_t, const char*, const char*, const char*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    std::uint8_t scratch[0x12c];
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    auto* path = reinterpret_cast<const char*>(words[1]);
    const auto drive = words[0];
    auto* archive = reinterpret_cast<const char*>(words[2]);
    field<std::uint8_t>(this, 0x128) = 0;
    auto* slot = manager()->find_name_10009dc0(drive, path, archive);
    field<void*>(scratch) = slot;
    auto fail = [this](std::uint32_t result) {
        if (result == 0) {
            using Close = std::uint32_t (__thiscall*)(void*);
            auto* table = field<void*>(this);
            field<Close>(table, 4)(this);
        }
        return result;
    };
    const char* name;
    if (slot) {
        auto* file = field<void*>(slot, 12);
        field<void*>(this, 0x120) = file;
        const auto age = field<std::uint32_t>(rts_archive_manager_1003ca10) + 1;
        field<std::uint32_t>(rts_archive_manager_1003ca10) = age;
        field<std::uint32_t>(slot, 8) = age;
        if (rts_archive_log_enabled_10007a50()) {
            auto* log = field<void*>(slot, 16);
            if (log) {
                name = reinterpret_cast<const char*>(words[3]);
                rts_archive_log_name_100091f0(log, name);
            } else name = reinterpret_cast<const char*>(words[3]);
        } else name = reinterpret_cast<const char*>(words[3]);
        if (rts_file_log_enabled_10007a70()) rts_file_log_10007a80(rts_archive_cached_log_1002b3ec, name);
        path = reinterpret_cast<const char*>(words[1]);
        const auto late_drive = words[0];
        slot = field<void*>(scratch);
        file = field<void*>(slot, 12);
        const auto registered = manager()->register_file_10009950(file, late_drive, path, archive);
        if (registered != 1) return fail(registered);
        field<std::uint8_t>(this, 0x128) = 1;
    } else {
        const auto opened = rts_file_open_raw_100064c0(reinterpret_cast<void**>(add(this, 0x120)), archive);
        if (opened != 1) return fail(opened);
        path = reinterpret_cast<const char*>(words[1]);
        auto* file = field<void*>(this, 0x120);
        field<std::uint8_t>(this, 0x128) = 1;
        const auto late_drive = words[0];
        const auto registered = manager()->register_file_10009950(file, late_drive, path, archive);
        if (registered != 1) return fail(registered);
        slot = manager()->find_file_10009d80(file);
        field<void*>(scratch) = slot;
        if (!slot) return fail(0);
        if (rts_archive_log_enabled_10007a50()) {
            auto* report = add(scratch, 0x2c);
            copy_text(report, archive);
            const auto size = length(report);
            auto* log_word = add(slot, 16);
            field<std::uint8_t>(report, size - 2) = 'd';
            field<std::uint8_t>(report, size - 1) = 'f';
            if (rts_archive_create_report_10005c60(reinterpret_cast<void**>(log_word), reinterpret_cast<const char*>(report))) {
                auto* log = field<void*>(log_word);
                const auto prefix_size = length(rts_archive_report_measure_1002b3f4);
                rts_archive_file_write_10006a80(log, rts_archive_report_prefix_1002b400, prefix_size);
                const auto archive_size = length(archive);
                rts_archive_file_write_10006a80(log, archive, archive_size);
                rts_archive_file_write_10006a80(log, rts_archive_report_newline_1002b40a, 1);
                auto* late_name = reinterpret_cast<const char*>(words[3]);
                rts_archive_log_name_100091f0(log, late_name);
                slot = field<void*>(scratch);
            } else field<void*>(log_word) = nullptr;
        }
        if (rts_file_log_enabled_10007a70()) {
            auto* late_name = reinterpret_cast<const char*>(words[3]);
            rts_file_log_10007a80(rts_archive_open_log_1002b40c, late_name);
        }
        const auto age = field<std::uint32_t>(rts_archive_manager_1003ca10) + 1;
        field<std::uint32_t>(slot, 8) = age;
        name = reinterpret_cast<const char*>(words[3]);
        field<std::uint32_t>(rts_archive_manager_1003ca10) = age;
    }
    slot = field<void*>(scratch);
    field<void*>(this, 0x118) = slot;
    field<std::uint32_t>(scratch, 4) = 0;
    field<void*>(scratch, 8) = nullptr;
    std::uint32_t text_size = 0;
    void* buffer = nullptr;
    if (name) {
        text_size = length(name);
        const auto capacity = (text_size + 16) & 0xfffffff0;
        auto** reference = rts_archive_allocate_text_1000ad30(reinterpret_cast<void**>(add(scratch, 0x12)), name, text_size, capacity);
        auto* allocated = field<void*>(reference);
        if (allocated) field<std::uint32_t>(allocated) = field<std::uint32_t>(allocated) + 1;
        auto* previous = field<void*>(scratch, 8);
        rts_archive_release_buffer_1000acb0(previous);
        field<void*>(scratch, 8) = allocated;
        key(add(scratch, 0x12))->clear_reference_1000ac80();
        buffer = field<void*>(scratch, 8);
        if (buffer) field<std::uint32_t>(scratch, 4) = text_size;
        else text_size = field<std::uint32_t>(scratch, 4);
    }
    auto* character = add(buffer, 8);
    if (static_cast<std::int32_t>(text_size) > 0) {
        field<std::uint32_t>(scratch, 12) = text_size;
        do {
            const auto byte = field<std::int8_t>(character);
            if (rts_archive_is_upper_1001699a(byte)) field<std::uint8_t>(character) = static_cast<std::uint8_t>(rts_tolower_10017968(byte));
            const auto remaining = field<std::uint32_t>(scratch, 12) - 1;
            character = add(character, 1);
            field<std::uint32_t>(scratch, 12) = remaining;
        } while (field<std::uint32_t>(scratch, 12));
    }
    slot = field<void*>(scratch);
    const auto count = field<std::uint32_t>(slot, 0x28);
    auto* tree = key(add(slot, 0x28));
    void* node;
    if (count) {
        key(add(scratch, 0x16))->copy_key_1000a9e0(add(scratch, 4));
        auto* root = field<void*>(tree, 12);
        auto* metadata = add(root, 0x18);
        field<std::uint32_t>(scratch, 0x1e) = field<std::uint32_t>(metadata);
        field<std::uint32_t>(scratch, 0x22) = field<std::uint32_t>(metadata, 4);
        field<std::uint32_t>(scratch, 0x26) = field<std::uint32_t>(metadata, 8);
        const auto last = field<std::uint16_t>(metadata, 12);
        field<std::uint16_t>(scratch, 0x2a) = last;
        auto** result = tree->tree_find_1000a5c0(reinterpret_cast<void**>(add(scratch, 12)), add(scratch, 0x16));
        node = field<void*>(result);
        key(add(scratch, 0x16))->clear_key_1000ab30();
    } else {
        auto** result = tree->tree_end_1000a5b0(reinterpret_cast<void**>(add(scratch, 12)));
        node = field<void*>(result);
    }
    auto* previous = field<void*>(scratch, 8);
    field<std::uint32_t>(scratch, 4) = 0;
    rts_archive_release_buffer_1000acb0(previous);
    slot = field<void*>(scratch);
    field<void*>(scratch, 8) = nullptr;
    if (node == add(slot, 0x2c)) return fail(0);
    const auto flags = field<std::uint8_t>(node, 0x19) & 7;
    if (flags == 0) {
        const auto size = field<std::uint32_t>(node, 0x1a);
        const auto offset = field<std::uint32_t>(node, 0x22);
        field<std::uint32_t>(this, 0x10c) = size;
        field<std::uint32_t>(this, 0x108) = offset;
        field<std::uint32_t>(this, 0x110) = 0;
        field<std::uint32_t>(this, 0x114) = 0;
    } else if (flags == 2) {
        const auto compressed_size = field<std::uint32_t>(node, 0x1e);
        const auto offset = field<std::uint32_t>(node, 0x22);
        const auto size = field<std::uint32_t>(node, 0x1a);
        field<std::uint32_t>(this, 0x110) = compressed_size;
        field<std::uint32_t>(this, 0x108) = offset;
        field<std::uint32_t>(this, 0x10c) = size;
        field<std::uint32_t>(this, 0x114) = 0;
    } else return fail(0);
    synchronize_10009810();
    return 1;
}
}
