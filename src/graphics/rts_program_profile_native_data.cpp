#include "rts_program_profile_native.h"

namespace nr2003::network {

// rts.dll 100253B0..100253B3; the next table belongs to ProfileValue.
const std::uint32_t rts_program_profile_table_100253b0[1] = {
    reinterpret_cast<std::uint32_t>(&rts_program_profile_delete_1000fd30)
};

}
