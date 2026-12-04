#pragma once

#include "rts_native_lowio.h"
#include "rts_native_stream_open.h"

namespace nr::physics {
// Genuine scalar views; no state owner is inferred here.
extern volatile std::uint32_t rts_file_default_mode_10058de8;
extern volatile std::uint32_t rts_file_permission_mask_10058b5c;
std::uint32_t __cdecl rts_alloc_osfhandle_1001f89c();
std::int32_t __cdecl rts_set_osfhandle_1001f9bf(std::uint32_t, HANDLE);
std::int32_t __cdecl rts_chsize_lk_10022a3c(std::uint32_t, std::uint32_t);
std::int32_t __cdecl rts_setmode_10023d61(std::uint32_t, std::int32_t);
}
