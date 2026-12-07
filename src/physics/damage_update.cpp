#include "coefficient_table.h"
#include "damage_update.h"
#include "mechanical_drag.h"
#include "suspension_condition.h"
#include "tire_condition.h"

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered function requires MSVC x86 inline assembly.
#endif

namespace nr::physics {


// Main 00547EC0..00547EC6, seven bytes. Keep one live float read in ST0.
__declspec(noinline) float __cdecl get_damage_scale_00547ec0() {
    return *static_cast<const volatile float*>(&damage_scale_00bef700);
}


}
