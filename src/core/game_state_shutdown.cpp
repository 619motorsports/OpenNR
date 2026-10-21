#include "task_state_exchange.h"

namespace nr2003::core {
// Main 0059DC30..0059DD0C. State 29 follows states 28 through zero.
void __cdecl destroy_game_states_0059dc30() {
    for (std::int32_t index = 28; index >= 0; --index)
        unregister_task_state_005f8b80(static_cast<std::uint32_t>(index));
    unregister_task_state_005f8b80(29);
    // The native tail target at 005F8B40 contains only RET.
}
}
