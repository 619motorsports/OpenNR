#include "ogl_crt_stream.h"

namespace nr::graphics {

char ogl_input_buffer_10194520[4096]{};
OglCrtStream* volatile* volatile ogl_stream_table_1019450c;
volatile std::int32_t ogl_stream_count_10195520;
OglCrtStream ogl_static_streams_100724d8[20] = {
    {ogl_input_buffer_10194520, 0, ogl_input_buffer_10194520, 0x101, 0, 0, 0x1000, nullptr},
    {nullptr, 0, nullptr, 2, 1, 0, 0, nullptr},
    {nullptr, 0, nullptr, 2, 2, 0, 0, nullptr}
};

}
