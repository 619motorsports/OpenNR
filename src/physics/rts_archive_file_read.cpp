#include "rts_archive_file.h"
#include "../menus/rts_streaming_source.h"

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
    auto* slot = field<void*>(this, 0x118);
    if (desired == field<std::uint32_t>(slot, 0x14)) return 1;
    auto* file = field<void*>(this, 0x120);
    const auto result = nr2003::menus::seek_stream_file_10006900(file, desired);
    if (result == 1) field<std::uint32_t>(slot, 0x14) = desired;
    return result;
}

// rts.dll 10008AD0, 239 bytes. Produced bytes are captured before the cursor stores.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveFileOpaque::read_at_most_10008ad0(std::uint32_t*, void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    auto remaining = field<std::uint32_t>(this, 0x10c);
    remaining -= field<std::uint32_t>(this, 0x114);
    auto count = words[2];
    if (count > remaining) count = remaining;
    const auto compressed = field<void*>(this, 0x11c);
    if (compressed) {
        if (count) {
            auto* output = reinterpret_cast<void*>(words[1]);
            auto* produced = reinterpret_cast<void*>(words[0]);
            if (rts_archive_read_compressed_10003a50(add(this, 0x108), reinterpret_cast<std::uint32_t*>(produced), output, count) != 1) return 0;
            const auto actual = field<std::uint32_t>(produced);
            field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + actual;
            return 1;
        }
    } else {
        if (synchronize_10009810() != 1) return 0;
        if (count) {
            auto* output = reinterpret_cast<void*>(words[1]);
            auto* file = field<void*>(this, 0x120);
            auto* produced = reinterpret_cast<void*>(words[0]);
            if (rts_archive_read_at_most_10006600(file, reinterpret_cast<std::uint32_t*>(produced), output, count) != 1) return 0;
            const auto actual = field<std::uint32_t>(produced);
            field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + actual;
            auto* slot = field<void*>(this, 0x118);
            field<std::uint32_t>(slot, 0x14) = field<std::uint32_t>(slot, 0x14) + actual;
            return 1;
        }
    }
    field<std::uint32_t>(reinterpret_cast<void*>(words[0])) = 0;
    return 1;
}

// rts.dll 10008BC0, 338 bytes. Oversized requests keep the native partial-read success rule.
__declspec(noinline) std::uint32_t __thiscall RtsArchiveFileOpaque::read_exact_10008bc0(void*, std::uint32_t) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    const auto cursor = field<std::uint32_t>(this, 0x114);
    const auto requested = words[1];
    const auto remaining = field<std::uint32_t>(this, 0x10c) - cursor;
    const bool oversized = requested > remaining;
    if (oversized && remaining == 0) return 0;
    const auto compressed = field<void*>(this, 0x11c);
    const auto count = oversized ? remaining : requested;
    if (compressed) {
        auto* output = reinterpret_cast<void*>(words[0]);
        if (rts_archive_read_compressed_exact_10003be0(add(this, 0x108), output, count) != 1) return 0;
        field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + count;
        return 1;
    }
    const auto synchronized = synchronize_10009810();
    if (!oversized && synchronized != 1) return 0;
    auto* output = reinterpret_cast<void*>(words[0]);
    auto* file = field<void*>(this, 0x120);
    if (rts_profile_read_file_10006680(file, output, count) != 1) return 0;
    field<std::uint32_t>(this, 0x114) = field<std::uint32_t>(this, 0x114) + count;
    auto* slot = field<void*>(this, 0x118);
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

// rts.dll 10008690, 108 bytes. Only the active value one triggers manager release.
std::uint32_t __thiscall RtsArchiveFileOpaque::close_10008690() {
    if (field<std::uint32_t>(this, 0x124) != 1) return 0;
    if (field<std::uint8_t>(this, 0x128) == 1) {
        const auto marker = field<void*>(this, 0x11c);
        if (marker) rts_archive_release_compressed_10003a30(add(this, 0x108));
        auto* file = field<void*>(this, 0x120);
        archive_detail::manager()->release_file_10009c60(file);
        field<std::uint8_t>(this, 0x128) = 0;
        if (rts_file_log_enabled_10007a70()) {
            using Name = const char* (__thiscall*)(void*);
            auto* table = field<void*>(this);
            const auto name = field<Name>(table, 0x28)(this);
            rts_file_log_10007a80(rts_archive_close_log_1002b3e4, name);
        }
    }
    return 1;
}

// rts.dll 10008630, 41 bytes. Both original table transitions surround complete cleanup.
std::uint32_t __thiscall RtsArchiveFileOpaque::destroy_10008630() {
    field<const std::uintptr_t*>(this) = rts_file_archive_table_100252ec;
    std::uint32_t close_ecx, close_edx;
    __asm {
        mov ecx, this
        call RtsArchiveFileOpaque::close_10008690
        mov close_ecx, ecx
        mov close_edx, edx
    }
    auto* marker = field<void*>(this, 0x11c);
    std::uint32_t result = 0;
    if (marker) {
        // The new exists caller consumes the native destructor's full EAX.
        __asm {
            mov eax, marker
            mov ecx, close_ecx
            mov edx, close_edx
            push eax
            call rts_memory_free_1000c5b0
            add esp, 4
            mov result, eax
        }
    }
    field<const std::uintptr_t*>(this) = rts_file_base_table_100252b8;
    return result;
}

// rts.dll 1000A4E0, 34 bytes. The deleting flag reload follows destruction.
__declspec(noinline) void* __thiscall RtsArchiveFileOpaque::delete_1000a4e0(std::uint32_t) {
    volatile std::uint8_t* flags;
    __asm {
        lea eax, [ebp + 8]
        mov flags, eax
    }
    destroy_10008630();
    if ((*flags & 1) && this) rts_memory_free_1000c5b0(this);
    return this;
}
}
