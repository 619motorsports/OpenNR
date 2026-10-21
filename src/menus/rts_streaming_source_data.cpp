#include "rts_streaming_source.h"
#include "../physics/rts_profile.h"

namespace nr2003::menus {
// RTS 10025478..100254F3: three independently installed readonly tables.
const std::uintptr_t stream_buffer_table_10025478[4] = {
    reinterpret_cast<std::uintptr_t>(&retain_stream_buffer_ref_10013400),
    reinterpret_cast<std::uintptr_t>(&release_stream_buffer_ref_10013410),
    reinterpret_cast<std::uintptr_t>(&query_stream_buffer_ref_10013440),
    reinterpret_cast<std::uintptr_t>(&mark_stream_buffer_ref_10013460)
};
const std::uintptr_t stream_buffer_base_table_10025488[4] = {
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732)
};
const std::uintptr_t stream_source_table_10025498[23] = {
    reinterpret_cast<std::uintptr_t>(&clone_stream_source_100142e0),
    reinterpret_cast<std::uintptr_t>(&retain_stream_source_10014360),
    reinterpret_cast<std::uintptr_t>(&release_stream_source_10014370),
    reinterpret_cast<std::uintptr_t>(&dispose_stream_source_10014390),
    reinterpret_cast<std::uintptr_t>(&reset_stream_source_100143a0),
    reinterpret_cast<std::uintptr_t>(&read_stream_source_10014150),
    reinterpret_cast<std::uintptr_t>(&pump_stream_source_10013e50),
    reinterpret_cast<std::uintptr_t>(&pump_stream_capacity_10014140),
    reinterpret_cast<std::uintptr_t>(&set_stream_file_100143b0),
    reinterpret_cast<std::uintptr_t>(&set_stream_offset_100143c0),
    reinterpret_cast<std::uintptr_t>(&set_stream_segment_bytes_100143d0),
    reinterpret_cast<std::uintptr_t>(&get_stream_offset_100143e0),
    reinterpret_cast<std::uintptr_t>(&get_stream_total_10014410),
    reinterpret_cast<std::uintptr_t>(&set_stream_buffer_10014440),
    reinterpret_cast<std::uintptr_t>(&close_stream_source_10014490),
    reinterpret_cast<std::uintptr_t>(&stream_source_prepared_10014510),
    reinterpret_cast<std::uintptr_t>(&retain_stream_buffer_10014420),
    reinterpret_cast<std::uintptr_t>(&copy_stream_pending_10013d60),
    reinterpret_cast<std::uintptr_t>(&set_stream_callback_10013d80),
    reinterpret_cast<std::uintptr_t>(&set_stream_total_100143f0),
    reinterpret_cast<std::uintptr_t>(&get_stream_segment_bytes_10014400),
    reinterpret_cast<std::uintptr_t>(&stream_source_busy_10013c30),
    reinterpret_cast<std::uintptr_t>(&delete_stream_source_10014540)
};
// RTS 1004EA50..53 and 1004EA58..100587E7, initially zero.
void** stream_source_pool_1004ea50{};
alignas(8) std::uint8_t stream_source_pool_storage_1004ea58[0x9d90]{};
static_assert(sizeof(void*) == 4 && sizeof(stream_source_table_10025498) == 92);
static_assert(sizeof(stream_buffer_table_10025478) == 16 && sizeof(stream_buffer_base_table_10025488) == 16);
static_assert(0x10 + 16 * 0x9d8 == sizeof(stream_source_pool_storage_1004ea58));
}
