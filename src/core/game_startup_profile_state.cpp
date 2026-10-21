#include "game_startup_text.h"

namespace nr2003::core {
// Main 0072C328 is the DWORD destination of the scaleUI profile at 0043E230.
volatile std::uint32_t session_window_mode_0072c328 = 1;
// Main 00C081A8 is the byte destination of the disable_modem profile at 00559FE0.
std::uint8_t modem_disabled_00c081a8 = 0;
}
