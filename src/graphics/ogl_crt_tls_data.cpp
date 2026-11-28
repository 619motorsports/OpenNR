#include "ogl_crt_tls.h"

namespace nr::graphics {
volatile std::uint32_t ogl_tls_index_10072e30 = 0xffffffffu;

// rend_ogl.dll 100750B0..10075127; signal 8 covers the seven floating-point exceptions.
OglExceptionAction ogl_thread_actions_100750b0[10] = {
    {0xc0000005, 11, 0}, {0xc000001d, 4, 0}, {0xc0000096, 4, 0},
    {0xc000008d, 8, 0}, {0xc000008e, 8, 0}, {0xc000008f, 8, 0}, {0xc0000090, 8, 0},
    {0xc0000091, 8, 0}, {0xc0000092, 8, 0}, {0xc0000093, 8, 0},
};
}
