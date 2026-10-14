#include "rts_native_stdio.h"

namespace nr::physics {

char rts_stdin_buffer_10059380[4096]{};
void* volatile rts_lowio_pages_10059260[64]{};
volatile std::uint32_t rts_lowio_limit_10059360{};
RtsFile* volatile* volatile rts_stream_table_10059364{};
volatile std::int32_t rts_stream_limit_1005a380{};
RtsFile rts_iob_1002c860[20] = {
    {rts_stdin_buffer_10059380, 0, rts_stdin_buffer_10059380, 0x101, 0, 0, 4096, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr}
};

}
