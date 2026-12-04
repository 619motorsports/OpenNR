#include "ogl_infinite_light.h"
#include "ogl_compiled_state.h"

namespace nr::graphics {
// rend_ogl.dll 100658A0..100658A7 and 100658A8..100658BB, complete concrete interfaces.
void* const ogl_infinite_light_reference_table_100658a0[2] = {
    reinterpret_cast<void*>(&get_ogl_infinite_light_name_100101f0),
    reinterpret_cast<void*>(&delete_ogl_infinite_light_10010200)};
void* const ogl_infinite_light_table_100658a8[5] = {
    reinterpret_cast<void*>(&retain_ogl_light_10010260),reinterpret_cast<void*>(&release_ogl_light_10010270),
    reinterpret_cast<void*>(&set_ogl_infinite_light_direction_10010180),
    reinterpret_cast<void*>(&set_ogl_infinite_light_first_vector_100101b0),
    reinterpret_cast<void*>(&set_ogl_infinite_light_second_vector_100101d0)};
// rend_ogl.dll 100658BC..100658C3, shared two-slot reference base.
void* ogl_pool_table_100658bc[2] = {reinterpret_cast<void*>(&ogl_purecall_1005954c),reinterpret_cast<void*>(&delete_ogl_reference_base_10010240)};
// rend_ogl.dll 1006597C..10065983; the following float has independent x87 readers.
void* ogl_pool_table_1006597c[2] = {reinterpret_cast<void*>(&ogl_purecall_1005954c),reinterpret_cast<void*>(&ogl_purecall_1005954c)};
const char ogl_infinite_light_name_1006ecf8[14] = "InfiniteLight";
}
