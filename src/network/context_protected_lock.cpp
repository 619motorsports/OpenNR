#include "context_protected.h"

namespace nr2003::network {

void __cdecl lock_protected_005f5890(void* lock) {
    EnterCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
}

void __cdecl unlock_protected_005f58a0(void* lock) {
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
}

}
