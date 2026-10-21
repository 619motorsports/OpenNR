#include "game_server_command_registry.h"

namespace nr2003::core {
alignas(4) std::uint8_t server_command_state_00e0bd38[25]{};
std::uint8_t server_command_guard_00e0bd84{};
std::uint8_t server_command_pool_guard_00fa8d78{};
alignas(4) std::uint8_t server_command_pool_00fa8d80[0xe10]{};
}
