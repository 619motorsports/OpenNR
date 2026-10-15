#include "rts_stream_formatter.h"

namespace nr2003::network {

// rts.dll 10025560/10025550 and writable pointer slots 1002C610/1002C614.
const char rts_format_null_text_10025560[7] = "(null)";
const wchar_t rts_format_null_wide_10025550[7] = L"(null)";
const char* volatile rts_format_null_text_pointer_1002c610 = rts_format_null_text_10025560;
const wchar_t* volatile rts_format_null_wide_pointer_1002c614 = rts_format_null_wide_10025550;
static_assert(sizeof(rts_format_null_wide_10025550) == 14);

}
