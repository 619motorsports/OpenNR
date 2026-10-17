#include "crt_termination.h"

namespace nr2003::core {

// NR2003.exe 006C7BB6..006C7BCF. Reload the end argument after each callback.
void __cdecl crt_run_table_006c7bb6(ExitFunction* start, ExitFunction* end) {
    auto* current = start;
    ExitFunction* volatile& limit = end;
    while (reinterpret_cast<std::uintptr_t>(current) < reinterpret_cast<std::uintptr_t>(limit)) {
        const auto function = *current;
        if (function) function();
        current = reinterpret_cast<ExitFunction*>(reinterpret_cast<std::uintptr_t>(current) + 4);
    }
}

}
