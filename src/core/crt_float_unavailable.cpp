#include "crt_math_startup.h"
#include "crt_error_text.h"

namespace nr2003::core {

// 006D7112. The initial float callbacks report an unavailable floating runtime.
void __cdecl crt_float_unavailable_006d7112() {
    crt_message_exit_006c6708(2);
}

}
