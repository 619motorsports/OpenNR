#include "rts_archive_lifecycle.h"
#include "rts_profile_selector.h"

namespace nr::physics {
using archive_detail::field;
using archive_detail::add;

// rts.dll 10005B50, 6 bytes. Only AL changes in the original getter.
__declspec(naked) std::uint32_t __cdecl rts_file_initialized_10005b50() {
    __asm {
        mov al, byte ptr [nr2003::network::rts_file_started_1003bde4]
        ret
    }
}

// rts.dll 10008170, 367 bytes. The byte, file handle and produced count share the native scratch region.
void __cdecl rts_archive_configure_10008170() {
    struct Scratch {
        std::uint8_t padding[3];
        volatile std::uint8_t character;
        void* file;
        volatile std::uint32_t count;
    } scratch;
    static_assert(sizeof(Scratch) == 12);
    static_assert(offsetof(Scratch, character) == 3);
    static_assert(offsetof(Scratch, file) == 4);
    static_assert(offsetof(Scratch, count) == 8);
    field<std::uint8_t>(rts_file_alternate_enabled_1003def0) = 0;
    field<std::uint8_t>(rts_file_alternate_active_1003def8) = 0;
    if (!static_cast<std::uint8_t>(rts_file_exists_10005e80(rts_archive_config_probe_1002b3d4))) return;
    if (rts_file_open_raw_100064c0(&scratch.file, rts_archive_config_name_1002b3dc) != 1) return;
    field<std::uint8_t>(rts_file_alternate_enabled_1003def0) = 1;
    std::uint8_t enabled;
    std::uint8_t character;
    do {
        auto* file = *reinterpret_cast<void* volatile*>(&scratch.file);
        if (rts_profile_read_file_10006680(file, const_cast<std::uint8_t*>(&scratch.character), 1) == 0) {
            enabled = 0;
            field<std::uint8_t>(rts_file_alternate_enabled_1003def0) = 0;
        } else enabled = field<std::uint8_t>(rts_file_alternate_enabled_1003def0);
        character = scratch.character;
    } while ((character == ' ' || character == '\t' || character == '\n' || character == '\r' || character == 0) && enabled == 1);
    if (enabled) {
        auto* file = *reinterpret_cast<void* volatile*>(&scratch.file);
        field<std::uint8_t>(rts_directory_alternate_root_1003bdf8) = character;
        field<std::uint8_t>(rts_file_alternate_enabled_1003def0) = 0;
        field<std::uint8_t>(rts_directory_alternate_root_1003bdf8, 1) = 0;
        scratch.count = 0;
        rts_archive_read_at_most_10006600(file, const_cast<std::uint32_t*>(&scratch.count), add(rts_directory_alternate_root_1003bdf8, 1), 0x403);
        const auto count = scratch.count;
        field<std::uint8_t>(rts_directory_alternate_root_1003bdf8, count + 1) = 0;
        std::uint32_t index = 0;
        auto byte = field<std::uint8_t>(rts_directory_alternate_root_1003bdf8);
        while (byte) {
            if (rts_profile_isspace_10016a3f(field<std::int8_t>(rts_directory_alternate_root_1003bdf8, index)) != 0) break;
            byte = field<std::uint8_t>(rts_directory_alternate_root_1003bdf8, index + 1);
            ++index;
        }
        field<std::uint8_t>(rts_directory_alternate_root_1003bdf8, index) = 0;
        if (field<std::uint8_t>(rts_directory_alternate_root_1003bdf8, 1) == ':' &&
            rts_memory_change_directory_10007ee0(rts_directory_alternate_root_1003bdf8) == 1) {
            rts_strncpy(rts_directory_alternate_base_1003c1fc, rts_directory_alternate_root_1003bdf8, 2);
            const auto letter = field<std::int8_t>(rts_directory_alternate_base_1003c1fc);
            field<std::uint8_t>(rts_directory_alternate_base_1003c1fc, 2) = 0;
            const auto drive = static_cast<std::uint32_t>(rts_toupper(letter)) - 0x41;
            field<std::uint8_t>(rts_file_alternate_enabled_1003def0) = 1;
            field<std::uint32_t>(rts_file_alternate_drive_1003def4) = drive;
            rts_memory_change_directory_10007ee0(rts_memory_start_directory_10008040());
        }
    }
    rts_profile_close_file_10005bf0(*reinterpret_cast<void* volatile*>(&scratch.file));
}

// rts.dll 10008110, 89 bytes. Failed directory changes do not undo native startup side effects.
std::uint32_t __cdecl rts_archive_begin_10008110() {
    if (field<std::uint8_t>(rts_archive_started_1003dee8)) return 1;
    if (!static_cast<std::uint8_t>(rts_file_initialized_10005b50())) {
        nr2003::network::rts_runtime_file_begin_10005b60();
        field<std::uint8_t>(rts_archive_owns_files_1003dee9) = 1;
    }
    archive_detail::manager()->reset_10009ff0();
    rts_archive_cache_begin_10003890();
    if (rts_memory_change_directory_10007ee0(rts_start_directory_1003c608) != 1) return 0;
    rts_archive_configure_10008170();
    field<std::uint8_t>(rts_archive_started_1003dee8) = 1;
    return 1;
}

// rts.dll 100082E0, 94 bytes. Ownership and startup flags reload after the original callbacks.
void __cdecl rts_archive_end_100082e0() {
    if (field<std::uint8_t>(rts_archive_started_1003dee8) != 1) return;
    auto* iterator = field<void*>(rts_archive_iterator_1003dee0);
    if (iterator) rts_memory_free_1000c5b0(iterator);
    rts_archive_cache_end_100039d0();
    archive_detail::manager()->release_all_100098b0();
    archive_detail::manager()->released_1000a010();
    rts_memory_change_directory_10007ee0(rts_start_directory_1003c608);
    if (field<std::uint8_t>(rts_archive_owns_files_1003dee9)) {
        nr2003::network::rts_runtime_file_end_10005dd0();
        field<std::uint8_t>(rts_archive_owns_files_1003dee9) = 0;
    }
    field<std::uint8_t>(rts_archive_started_1003dee8) = 0;
}

}
