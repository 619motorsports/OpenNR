#include "crt_thread.h"

namespace nr2003::core {

void __cdecl initialize_thread_data_006cfae6(CrtThreadData* data) {
    data->actions = crt_default_actions_0075d9d8;
    data->random_seed = 1;
}

void __cdecl crt_empty_thread_hook_006c4e79() {
    // Original body is one RET instruction.
}

}
