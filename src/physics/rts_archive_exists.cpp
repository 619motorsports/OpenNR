#include "../platform/msvc_alias.h"
#ifndef _WIN32
#include "../platform/ptr32.h"
#endif
#include "rts_archive_lifecycle.h"

namespace nr::physics {
using archive_detail::field;

namespace {
struct ExistsPacket {
    std::uint8_t padding[3];
    volatile std::uint8_t result;
    std::uint32_t arguments[5];
};
NR_ASSERT_LAYOUT_32((sizeof(ExistsPacket) == 24), "");
NR_ASSERT_LAYOUT_32((offsetof(ExistsPacket, result) == 3), "");
NR_ASSERT_LAYOUT_32((offsetof(ExistsPacket, arguments) == 4), "");
}

// rts.dll 10005E80, 97 bytes.
std::uint32_t __cdecl rts_file_exists_10005e80(const char* name) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
#ifndef _WIN32
        return rts_directory_raw_10005e50(nr::platform::ptr_to_u32(name));
#else
        return rts_directory_raw_10005e50(reinterpret_cast<std::uintptr_t>(name));
#endif
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    ExistsPacket packet;
    packet.arguments[0] = reinterpret_cast<std::uintptr_t>(&name);
    packet.arguments[1] = 0;
    packet.arguments[2] = 0;
    packet.arguments[3] = 0;
    packet.arguments[4] = 0;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(const_cast<std::uint8_t*>(&packet.result)), packet.arguments);
    return packet.result;
}

// rts.dll 100096F0, 283 bytes. The drive and archive scratch occupy one native 0x130-byte region.
std::uint32_t __cdecl rts_archive_exists_search_100096f0(const char* name) {
    struct Scratch { std::uint32_t drive; std::uint8_t file[0x12c]; } scratch;
    NR_ASSERT_LAYOUT_32((sizeof(Scratch) == 0x130), "");
    NR_ASSERT_LAYOUT_32((offsetof(Scratch, file) == 4), "");
    auto result = rts_file_get_drive_100062c0(&scratch.drive);
    if (result != 1) return result & 0xffffff00;
    result = rts_file_set_drive_10006980(field<std::uint32_t>(rts_file_primary_drive_1003deec));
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

// rts.dll 10008730 and 10008350, 5 bytes each.
std::uint32_t __cdecl rts_archive_exists_bridge_10008730(const char* name) {
    return rts_archive_exists_search_100096f0(name);
}
std::uint32_t __cdecl rts_archive_exists_10008350(const char* name) {
    return rts_archive_exists_bridge_10008730(name);
}

}
