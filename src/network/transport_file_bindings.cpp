#include "physics/rts_file_scalar_read.h"
#include "physics/rts_piff_read.h"

namespace nr::physics {

// Keep the COFF import names used by standalone recovery links.
extern "C" {
decltype(&rts_file_name_10006a60) file_name
    __asm__("__imp_?fileName@@YAPBDPAVPapyFile@@@Z") = rts_file_name_10006a60;
decltype(&rts_read_float_10006720) file_read_float
    __asm__("__imp_?fileReadFloat@@YA?AW4success@@PAVPapyFile@@PAM@Z") = rts_read_float_10006720;
decltype(&rts_read_uint16_100067c0) file_read_uint16
    __asm__("__imp_?fileReadUint16@@YA?AW4success@@PAVPapyFile@@PAG@Z") = rts_read_uint16_100067c0;
decltype(&rts_read_uint8_100067a0) file_read_uint8
    __asm__("__imp_?fileReadUint8@@YA?AW4success@@PAVPapyFile@@PAE@Z") = rts_read_uint8_100067a0;
decltype(&rts_file_read_int32_10006780) file_read_int32
    __asm__("__imp_?_fileReadInt32@@YA?AW4success@@PAVPapyFile@@PAJ@Z") = rts_file_read_int32_10006780;
decltype(&rts_file_seek_current_10006800) file_seek_current
    __asm__("__imp_?fileSeekFromCurrent@@YA?AW4success@@PAVPapyFile@@J@Z") = rts_file_seek_current_10006800;
decltype(&rts_piff_parse_1000d630) piff_parse_container
    __asm__("__imp_?piffParseContainer@@YA?AW4success@@PAXPAUpiffParseList@@HPAVPapyFile@@@Z") =
        rts_piff_parse_1000d630;
decltype(&rts_piff_peek_1000d4c0) piff_peek_header
    __asm__("__imp_?piffPeekChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z") = rts_piff_peek_1000d4c0;
decltype(&rts_piff_header_1000d530) piff_read_header
    __asm__("__imp_?piffReadChunkHeader@@YA?AW4success@@PAK0PAJPAVPapyFile@@@Z") = rts_piff_header_1000d530;
}

} // namespace nr::physics
