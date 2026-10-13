#include "crt_termination.h"

namespace nr2003::core {

void __cdecl crt_stream_cleanup_006c7c78() {
    crt_flush_all_006d2fa6();
    if (crt_exit_returns_00f9f234 != 0) crt_close_all_006d2e6c();
}

}
