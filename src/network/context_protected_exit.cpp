#include "context_protected.h"
#include "core/crt_startup.h"

namespace nr2003::network {

using nr2003::core::register_exit_006c4f40;

// Main 005C21A0..005C21AB registers the original cleanup entry.
__declspec(noinline) void __cdecl register_protected_context_exit_005c21a0() {
    register_exit_006c4f40(reinterpret_cast<core::ExitFunction>(&destroy_protected_contexts_005c21b0));
}

}

