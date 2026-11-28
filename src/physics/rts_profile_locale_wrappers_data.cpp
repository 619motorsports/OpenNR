#include "rts_profile_locale_wrappers.h"

namespace nr::physics {

// rts.dll 0x10025670/0x10025674, actual one-character API probe inputs.
const char rts_locale_probe_a[1] = {'\0'};
const wchar_t rts_locale_probe_w[1] = {L'\0'};
static_assert(sizeof(rts_locale_probe_a) == 1 && sizeof(rts_locale_probe_w) == 2,
              "Original native probe input extents");

}
