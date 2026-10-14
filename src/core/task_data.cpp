#include "task_scheduler.h"
#include "game_main.h"

namespace nr2003::core {

TaskScheduler task_scheduler_00f72154{};
std::uint8_t task_flag_00f728fc{};
TaskFunction task_callbacks_007559a8[3]{};
float task_rate_margin_007559a0 = 0.1f;
std::uint64_t cpu_rate_00f72758{};
TaskSignals task_signals_007559b8{
    1.0f, 0, 0, 0, 0, -1, -1, 0, nullptr, nullptr, nullptr, 0,
    {{reinterpret_cast<void*>(default_task_communication_005f7c70),
      nullptr, nullptr, nullptr, nullptr}},
    nullptr, -1, 0, 0, 0, 0, 0
};

std::int32_t __cdecl default_task_communication_005f7c70() {
    return 0;
}

}
