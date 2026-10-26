#include "rts_profile_locale_wrappers.h"

namespace nr::physics {

// rts.dll 0x10058c34/0x10058c3c/0x10058d58, original loader-zero owners.
volatile std::uint32_t rts_locale_codepage{};
volatile std::int32_t rts_lcmap_api{};
volatile std::int32_t rts_string_type_api{};
// RTS 10058EBC and 10058EC0, separate loader-zero DWORD cache cells.
volatile std::int32_t rts_locale_info_w_api{};
volatile std::int32_t rts_locale_info_a_api{};
// RTS 10058DEC..10058DF3, four WCHAR numeric query cells.
wchar_t rts_locale_info_numeric_scratch_10058dec[4]{};
static_assert(sizeof(rts_locale_info_numeric_scratch_10058dec) == 8);
// rts.dll 0x10025670/0x10025674, actual one-character API probe inputs.
const char rts_locale_probe_a[1] = {'\0'};
const wchar_t rts_locale_probe_w[1] = {L'\0'};
static_assert(sizeof(rts_locale_probe_a) == 1 && sizeof(rts_locale_probe_w) == 2,
              "Original native probe input extents");

}
