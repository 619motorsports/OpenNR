#include "rts_profile_defaults.h"

namespace nr::physics {
// rts.dll 1004CE88..1004CE8B is a zero-filled native pointer word.
void* volatile rts_profile_defaults_head_1004ce88[1]{};
static_assert(sizeof(rts_profile_defaults_head_1004ce88) == 4);
}
