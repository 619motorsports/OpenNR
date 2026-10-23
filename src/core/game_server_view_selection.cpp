#include "game_server_view_selection.h"

namespace nr2003::core {
// Main0056E170,17 bytes. Positive values return unchanged; negative values store zero.
std::int32_t __cdecl server_selection_wait_0056e170() {
    auto& field = *reinterpret_cast<volatile std::int32_t*>(server_selection_wait_0074ee8c);
    const auto value = field;
    if (value >= 0) return value;
    field = 0;
    return 0;
}
}
