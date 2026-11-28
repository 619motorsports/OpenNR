#include "track_material_profile.h"
#include "core/x87_trig.h"

namespace nr::physics {

extern const float track_one_006e97d8;

// Main 005100C0 returns its float word in ST0.
long double __cdecl track_material_grip_005100c0(std::uint32_t surface) {
    const volatile float* source = &track_one_006e97d8;
    if (surface < 20)
        source = reinterpret_cast<const volatile float*>(&track_material_grips_0074fb30[surface]);
    return nr2003::core::binding_load_float(*source);
}

}
