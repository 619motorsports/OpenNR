#include "crt_seh.h"

namespace nr2003::core {

// NR2003.exe 006C8058..006C8079: the local-unwind exception guard.
std::int32_t __cdecl crt_seh_guard_006c8058(
    EXCEPTION_RECORD* exception, void* volatile frame, CONTEXT*, void** volatile dispatcher) {
    const auto flags = static_cast<volatile EXCEPTION_RECORD*>(exception)->ExceptionFlags;
    if ((flags & (EXCEPTION_UNWINDING | EXCEPTION_EXIT_UNWIND)) == 0) {
        return ExceptionContinueSearch;
    }
    *reinterpret_cast<void* volatile*>(dispatcher) = frame;
    return ExceptionCollidedUnwind;
}

}
