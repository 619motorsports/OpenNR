#include "../physics/rts_cpu_capability_exports.h"

namespace nr2003::menus {

__declspec(naked) std::uint8_t __cdecl sound_mmx_available_005cfea6() {
    __asm jmp mmxOk
}

}
