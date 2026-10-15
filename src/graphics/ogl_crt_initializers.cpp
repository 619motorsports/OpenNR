#include "ogl_crt_dispatcher.h"

namespace nr::graphics {

// rend_ogl.dll 100595E5, 47 bytes.
void __cdecl initialize_ogl_exit_list_100595e5() {
    auto& begin = reinterpret_cast<OglExitCallback* volatile&>(ogl_exit_list_begin_10195530);
    auto first = static_cast<OglExitCallback*>(allocate_ogl_crt_heap_1005aea9(128));
    begin = first;
    if (!first) {
        ogl_amsg_exit_1005a5ba(24);
        first = begin;
    }
    *reinterpret_cast<volatile std::uint32_t*>(first) &= 0;
    ogl_exit_list_current_1019552c = begin;
}

// rend_ogl.dll 10059A96, 168 bytes.
void __cdecl initialize_ogl_streams_10059a96() {
    auto count = ogl_stream_count_10195520;
    if (!count) {
        count = 512;
        ogl_stream_count_10195520 = count;
    } else if (count < 20) {
        count = 20;
        ogl_stream_count_10195520 = count;
    }
    auto table = static_cast<OglCrtStream**>(allocate_zero_ogl_blocks_1005c32d(count, 4));
    ogl_stream_table_1019450c = table;
    if (!table) {
        ogl_stream_count_10195520 = 20;
        table = static_cast<OglCrtStream**>(allocate_zero_ogl_blocks_1005c32d(20, 4));
        ogl_stream_table_1019450c = table;
        if (!table) ogl_amsg_exit_1005a5ba(26);
    }
    for (unsigned index = 0; index < 20; ++index) {
        ogl_stream_table_1019450c[index] = ogl_static_streams_100724d8 + index;
    }
    for (unsigned index = 0; index < 3; ++index) {
        const auto handle = ogl_descriptor_blocks_10194400[index >> 5][index & 31].handle;
        if (handle == INVALID_HANDLE_VALUE || !handle) {
            ogl_static_streams_100724d8[index].descriptor |= -1;
        }
    }
}

}
