#include "rts_profile.h"

namespace nr2003::core {

// rts.dll 0x10002ea0, 10 bytes. The original stores only the low argument byte.
void __thiscall SeriesProfileValue::set_found_in_file_rts_10002ea0(bool found) {
    reinterpret_cast<std::uint8_t*>(this)[0x1c] = found;
}

// rts.dll 0x10002eb0, 10 bytes.
void __thiscall SeriesProfileValue::set_found_on_command_line_rts_10002eb0(bool found) {
    reinterpret_cast<std::uint8_t*>(this)[0x1d] = found;
}

}
