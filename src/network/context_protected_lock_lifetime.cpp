#include "context_protected.h"

namespace nr2003::network {

// Main 005F5870..005F587B, 12 bytes. The caller owns the argument.
void __cdecl initialize_protected_lock_005f5870(void* lock) {
    InitializeCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

// Main 005F5880..005F588B, 12 bytes. The caller owns the argument.
void __cdecl destroy_protected_lock_005f5880(void* lock) {
    DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(lock));
}

}
