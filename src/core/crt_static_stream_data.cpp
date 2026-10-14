#include "crt_descriptor_state.h"

namespace nr2003::core {

std::uint8_t crt_stdin_buffer_00faeca0[0x1000]{};
CrtStream crt_static_streams_0075cc90[20] = {
    {crt_stdin_buffer_00faeca0, 0, crt_stdin_buffer_00faeca0, 0x101, 0,
        {0, 0, 0, 0, 0, 0x10, 0, 0, 0, 0, 0, 0}},
    {nullptr, 0, nullptr, 2, 1, {}},
    {nullptr, 0, nullptr, 2, 2, {}}
};

}
