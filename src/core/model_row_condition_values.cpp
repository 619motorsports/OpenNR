#include "model_row_condition.h"
#include "physics/track_material_profile.h"

namespace nr2003::core {
// Main 00510090, 7 bytes. The native load returns through x87 ST0.
float __cdecl model_row_heat_00510090() {
    return *static_cast<volatile float*>(&nr::physics::track_tire_heat_0074b9dc);
}

// Main 0054B970, 52 bytes. High input bits can set other low twelve bits.
void __thiscall ModelDamageState::set_surface_state_0054b970(
    std::uint32_t index, std::uint32_t value) {
    const auto shift = (index * 2u) & 31u;
    auto* state = reinterpret_cast<volatile std::uint16_t*>(
        reinterpret_cast<std::uintptr_t>(this) + 2u);
    const auto kept = *state & (~(3u << shift) | 0xf000u);
    *state = static_cast<std::uint16_t>(kept | ((value << shift) & 0xfffu));
}
}
