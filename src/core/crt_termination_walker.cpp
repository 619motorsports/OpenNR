#include "crt_termination.h"

namespace nr2003::core {

void __cdecl crt_run_table_006c7bb6(ExitFunction* current, ExitFunction* end) {
    while (reinterpret_cast<std::uintptr_t>(current) < reinterpret_cast<std::uintptr_t>(end)) {
        const auto function = *current;
        if (function) function();
        current = reinterpret_cast<ExitFunction*>(reinterpret_cast<std::uintptr_t>(current) + 4);
    }
}

}
