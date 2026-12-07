#include "vorbisfile_native.h"

namespace vorbisfile_native {

i64 NR_VF_CDECL truncate_extended_10003300(Extended value) {
    return static_cast<i64>(value);
}

// Native ov_read uses FISTP32 with the caller's rounding mode.
i32 NR_VF_CDECL round_pcm_word(Extended value) {
    return static_cast<i32>(__builtin_lrintl(value));
}
}
