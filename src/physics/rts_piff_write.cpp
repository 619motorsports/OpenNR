#include "rts_public_write.h"

namespace nr::physics {
using archive_detail::field;
using nr2003::menus::seek_stream_file_10006900;

// rts.dll 1000D330, 61 bytes. Unaligned padding returns the raw write result.
__declspec(noinline) std::uint32_t __cdecl rts_piff_pad_1000d330(void* file) {
    volatile std::uint32_t spaces = 0x20202020;
    const auto remainder = rts_archive_file_position_100060d0(file) & 3;
    if (!remainder) return 1;
    return rts_archive_file_write_10006a80(file, const_cast<const std::uint32_t*>(&spaces), 4 - remainder);
}

// rts.dll 1000D370, 75 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_piff_header_1000d370(void* file, std::uint32_t identifier, std::uint32_t version, std::int32_t size) {
    if (rts_file_write_uint32_10006cd0(file, identifier) != 1) return 0;
    if (rts_file_write_uint32_10006cd0(file, version) != 1) return 0;
    return rts_file_write_int32_10006c70(file, size) == 1;
}

// rts.dll 1000D3C0, 40 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_piff_start_1000d3c0(void* file, void* bookmark, std::uint32_t identifier, std::uint32_t version) {
    const auto position = rts_archive_file_position_100060d0(file);
    field<std::uint32_t>(bookmark) = position;
    return rts_piff_header_1000d370(file, identifier, version, 0);
}

// rts.dll 1000D3F0, 100 bytes. Both bookmark arithmetic and payload length wrap at 32 bits.
__declspec(noinline) std::uint32_t __cdecl rts_piff_end_1000d3f0(void* file, const void* bookmark) {
    const auto position = rts_archive_file_position_100060d0(file);
    const auto start = field<std::uint32_t>(const_cast<void*>(bookmark));
    const auto size_position = start + 8;
    if (seek_stream_file_10006900(file, size_position) != 1) return 0;
    if (rts_file_write_uint32_10006cd0(file, position - start - 12) != 1) return 0;
    if (seek_stream_file_10006900(file, position) != 1) return 0;
    return rts_piff_pad_1000d330(file);
}

// rts.dll 1000D460, 83 bytes.
__declspec(noinline) std::uint32_t __cdecl rts_piff_write_1000d460(void* file, std::uint32_t identifier, std::uint32_t version, std::int32_t size, const void* payload) {
    if (rts_piff_header_1000d370(file, identifier, version, size) != 1) return 0;
    if (rts_archive_file_write_10006a80(file, payload, static_cast<std::uint32_t>(size)) != 1) return 0;
    return rts_piff_pad_1000d330(file) == 1;
}

}
