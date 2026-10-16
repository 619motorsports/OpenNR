#include "rts_archive_lifecycle.h"

namespace nr::physics {
using archive_detail::field;

namespace {
struct ExistsPacket {
    std::uint8_t padding[3];
    volatile std::uint8_t result;
    std::uint32_t arguments[5];
};
static_assert(sizeof(ExistsPacket) == 24);
static_assert(offsetof(ExistsPacket, result) == 3);
static_assert(offsetof(ExistsPacket, arguments) == 4);
}

__declspec(noinline) std::uint32_t __cdecl archive_exists_slow(const char*) {
    volatile std::uint32_t* words;
    std::uint32_t result;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        mov result, eax
    }
    if (static_cast<std::uint8_t>(result) != 1) {
        __asm {
            call dword ptr [rts_memory_unavailable_1002bb94]
            mov result, eax
        }
        return result & 0xffffff00;
    }
    ExistsPacket packet;
    packet.arguments[4] = 0;
    packet.arguments[1] = 0;
    packet.arguments[2] = 0;
    packet.arguments[3] = 0;
    packet.arguments[0] = reinterpret_cast<std::uintptr_t>(words);
    auto* arguments = packet.arguments;
    auto* output = &packet.result;
    __asm {
        push arguments
        push output
        push offset rts_directory_operation_10005290
        call dword ptr [rts_memory_dispatch_1002bba0]
        add esp, 12
        mov result, eax
    }
    return (result & 0xffffff00) | packet.result;
}

// rts.dll 10005E80, 97 bytes. Both branches retain the actual incoming name word.
__declspec(naked) std::uint32_t __cdecl rts_file_exists_10005e80(const char*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne slow
        jmp rts_directory_raw_10005e50
    slow:
        jmp archive_exists_slow
    }
}

// rts.dll 100096F0, 283 bytes. The drive and archive scratch occupy one native 0x130-byte region.
__declspec(noinline) std::uint32_t __cdecl rts_archive_exists_search_100096f0(const char*) {
    volatile std::uint32_t* words;
    __asm {
        lea eax, [ebp + 8]
        mov words, eax
    }
    struct Scratch { std::uint32_t drive; std::uint8_t file[0x12c]; } scratch;
    static_assert(sizeof(Scratch) == 0x130);
    static_assert(offsetof(Scratch, file) == 4);
    auto result = rts_file_get_drive_100062c0(&scratch.drive);
    if (result != 1) return result & 0xffffff00;
    result = rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_primary_drive_1003deec));
    const auto* name = reinterpret_cast<const char*>(words[0]);
    if (result == 1) {
        result = rts_file_exists_10005e80(name);
        if (static_cast<std::uint8_t>(result)) return (result & 0xffffff00) | 1;
    }
    if (field<std::uint8_t>(rts_file_alternate_enabled_1003def0) &&
        field<std::uint8_t>(rts_file_alternate_active_1003def8)) {
        result = rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_alternate_drive_1003def4));
        if (result == 1) {
            result = rts_file_exists_10005e80(name);
            if (static_cast<std::uint8_t>(result)) return (result & 0xffffff00) | 1;
        }
    }
    auto* file = reinterpret_cast<RtsArchiveFileOpaque*>(scratch.file);
    file->construct_100085b0(name, 0);
    if (file->open_100092a0(field<std::uint32_t>(rts_file_primary_drive_1003deec), name) == 1)
        return (file->destroy_10008630() & 0xffffff00) | 1;
    if (field<std::uint8_t>(rts_file_alternate_enabled_1003def0) &&
        field<std::uint8_t>(rts_file_alternate_active_1003def8)) {
        if (file->open_100092a0(field<std::uint32_t>(rts_file_alternate_drive_1003def4), name) == 1)
            return (file->destroy_10008630() & 0xffffff00) | 1;
    }
    rts_file_set_drive_10006980(*reinterpret_cast<volatile std::uint32_t*>(&scratch.drive));
    return file->destroy_10008630() & 0xffffff00;
}

// rts.dll 10008730 and 10008350, 5 bytes each. Retain both genuine public tail entries.
__declspec(naked) std::uint32_t __cdecl rts_archive_exists_bridge_10008730(const char*) {
    __asm jmp rts_archive_exists_search_100096f0
}
__declspec(naked) std::uint32_t __cdecl rts_archive_exists_10008350(const char*) {
    __asm jmp rts_archive_exists_bridge_10008730
}

}
