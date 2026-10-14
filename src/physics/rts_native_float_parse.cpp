#include "rts_native_float_conversion.h"

namespace nr::physics {

// rts.dll 0x1001f188 and 0x1001f1e3, 45 bytes each. Keep partial parser output uninitialized.
std::int32_t __cdecl rts_atodbl_1001f188(void* output, const char* text) {
    RtsExtended12 value;
    rts_strgtold12_10022243(&value, &text, text, 0, 0, 0, 0);
    return rts_ld12tod_1001f0e2(&value, output);
}
std::int32_t __cdecl rts_atoflt_1001f1e3(void* output, const char* text) {
    RtsExtended12 value;
    rts_strgtold12_10022243(&value, &text, text, 0, 0, 0, 0);
    return rts_ld12tof_1001f0f8(&value, output);
}

// rts.dll 0x1001f0e2 and 0x1001f0f8, 22 bytes each; preserve the backend status.
std::int32_t __cdecl rts_ld12tod_1001f0e2(const RtsExtended12* value, void* output) {
    return rts_ld12cvt_1001ef76(value, output, &rts_double_descriptor_1002ef60);
}
std::int32_t __cdecl rts_ld12tof_1001f0f8(const RtsExtended12* value, void* output) {
    return rts_ld12cvt_1001ef76(value, output, &rts_single_descriptor_1002ef78);
}

}
