#include "crt_stream_state.h"

#include <cassert>

namespace nr2003::core {

void check_crt_stream_data() {
    assert(crt_stream_table_00faec94 == nullptr);
    assert(crt_stream_count_00fafca0 == 0);
}

}
