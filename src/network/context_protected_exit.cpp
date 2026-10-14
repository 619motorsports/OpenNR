#include "context_protected.h"
#include "core/crt_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::network {

using nr2003::core::register_exit_006c4f40;

__declspec(naked) void __cdecl register_protected_context_exit_005c21a0() {
    __asm {
        push offset destroy_protected_contexts_005c21b0
        call register_exit_006c4f40
        pop ecx
        ret
    }
}

}

