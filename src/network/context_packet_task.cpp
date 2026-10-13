#include "context_packets.h"

namespace nr2003::network {

static_assert(offsetof(core::TaskSignals, third_signal) == 0x48);

void __cdecl set_background_count_005f7d00(std::int32_t count) {
    core::task_signals_007559b8.counter_bc = count;
    core::acquire_task_signal_005f8f3e(&core::task_signals_007559b8.third_signal);
}

}
