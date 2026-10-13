#include "crt_termination.h"

namespace nr2003::core {

std::uint8_t crt_exit_returns_00f9f234{};
std::int32_t crt_exit_started_00f9f238{};
std::int32_t crt_exit_finished_00f9f23c{};
ExitFunction crt_preterminators_0071e7d0[4] = {
    nullptr, crt_stream_cleanup_006c7c78, crt_handle_cleanup_006dad79, nullptr
};
ExitFunction crt_terminators_0071e7e0[3] = {nullptr, crt_restore_exception_filter_006d3b67, nullptr};

}
