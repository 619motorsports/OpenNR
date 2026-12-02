#include "rts_piff_read_chunk.h"
#include "rts_startup_providers.h"

namespace nr::physics {

// rts.dll 1000D580, 166 bytes.
std::uint32_t __cdecl rts_piff_read_chunk_1000d580(
    void* output, std::uint32_t expected_id, std::uint32_t expected_version,
    std::int32_t expected_size, void* file) {
    std::uint32_t chunk_id = 0;
    std::uint32_t chunk_version = 0;
    std::int32_t chunk_size = 0;

    if (rts_piff_peek_1000d4c0(&chunk_id, &chunk_version, &chunk_size, file) != 1) {
        return 0;
    }
    if (chunk_id != expected_id || chunk_version != expected_version || chunk_size != expected_size) {
        return 0;
    }

    rts_piff_header_1000d530(&chunk_id, &chunk_version, &chunk_size, file);
    if (rts_profile_read_file_10006680(file, output, static_cast<std::uint32_t>(chunk_size)) != 1) {
        return 0;
    }

    const std::uint32_t remainder = static_cast<std::uint32_t>(chunk_size) & 3u;
    if (remainder != 0) {
        if (rts_file_seek_current_10006800(file, static_cast<std::int32_t>(4u - remainder)) != 1) {
            return 0;
        }
    }
    return 1;
}

}
