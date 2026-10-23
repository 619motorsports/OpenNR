#include "context_protected_startup.h"
#include "context_protected.h"

namespace nr2003::network {
// Main 005C2050, 10 bytes; CRT slot 0071E48C.
void __cdecl initialize_protected_context_startup_005c2050() {
    initialize_protected_contexts_005c2060();
    register_protected_context_exit_005c21a0();
}
}
