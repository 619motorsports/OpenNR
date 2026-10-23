#include "track_graphics_profile.h"

namespace nr2003::core {
// Two native 46-byte float profiles; neighboring state is separate.
alignas(8) std::uint8_t track_shadow_profile_00c71f58[46]{};
alignas(8) std::uint8_t track_light_profile_00c71f98[46]{};
}
