#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x1002c618/6 and 0x1002c620/2 bytes, complete writable scanset strings.
char rts_scan_space_set_1002c618[6] = {' ', '\t', '-', '\r', ']', '\0'};
char rts_scan_character_set_1002c620[2] = {']', '\0'};
// rts.dll 0x10058ba0, four loader-zero bytes.
volatile std::uint32_t rts_stream_buffer_requests_10058ba0{};

}
