#include "task_state_exchange.h"

namespace nr2003::core {

volatile TaskStateRegistration task_state_registrations_00f72358[64]{};
TaskStateCycles task_state_previous_cycles_00f72698{};
TaskStateCycles task_state_cycles_00f726a0{};
volatile std::int32_t task_state_wait_count_00f726a8{};
volatile std::int32_t task_state_wait_limit_00755cbc = 1;
volatile std::int32_t task_state_background_count_00755cc0 = -1;
char task_state_unregistered_00755cc4[13] = "Unregistered";
char task_state_unregistered_00755cd4[13] = "Unregistered";
volatile std::uint8_t game_foreground_active_00d47db0{};
TaskStateRequest game_foreground_request_00d47db4{};
char game_foreground_begin_text_0074fe54[3] = "FG";
char game_foreground_end_text_0074fe58[3] = "FG";

}
